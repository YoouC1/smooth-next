#!/usr/bin/env python3
"""Merge compiled Windows resources (native/smooth.res) into a linked smooth.exe.

Why a post-link merge: Blood 0.0.26 always links its own resource object
(RT_MANIFEST + a generic RT_VERSION) into Windows executables, and lld-link
rejects a second resource object ("more than one resource obj file not allowed").
Blood only skips its own resources when a ".res" input is supplied, and a
package manifest cannot pass one. So the build links normally, then this script
replaces the resource directory with the contents of the compiled .res
(application icon, full VERSIONINFO, application manifest).

Usage:
    python scripts/embed_resources.py dist/smooth.exe native/smooth.res
    python scripts/embed_resources.py dist/smooth.exe --check [version]

Pure Python 3, no third-party modules; runs on Windows, Linux and macOS.
The merge is deterministic and idempotent: running it twice yields the same bytes.
"""
import re
from pathlib import Path
import struct
import sys

RT_ICON = 3
RT_GROUP_ICON = 14
RT_VERSION = 16
RT_MANIFEST = 24


def align(v, a):
    return (v + a - 1) // a * a


# ---------------------------------------------------------------- .res reader
def read_res(path):
    d = open(path, "rb").read()
    out = []
    pos = 0
    while pos + 8 <= len(d):
        data_size, header_size = struct.unpack_from("<II", d, pos)
        if data_size == 0 and header_size == 0:
            break
        p = pos + 8

        def read_name(p):
            if struct.unpack_from("<H", d, p)[0] == 0xFFFF:
                return struct.unpack_from("<H", d, p + 2)[0], p + 4
            e = p
            chars = []
            while True:
                c = struct.unpack_from("<H", d, e)[0]
                e += 2
                if c == 0:
                    break
                chars.append(chr(c))
            return "".join(chars), e

        rtype, p = read_name(p)
        rname, p = read_name(p)
        p = align(p, 4)
        memflags, lang = struct.unpack_from("<HH", d, p + 4)  # skip DataVersion
        data_start = pos + header_size
        data = d[data_start:data_start + data_size]
        if not (data_size == 0 and not out and rtype == 0):
            out.append({"type": rtype, "name": rname, "lang": lang, "flags": memflags, "data": data})
        pos = align(data_start + data_size, 4)
    return out


# ---------------------------------------------------------------- PE helpers
class PE:
    def __init__(self, data):
        self.d = bytearray(data)
        if self.d[:2] != b"MZ":
            raise SystemExit("not a PE file (missing MZ)")
        self.pe = struct.unpack_from("<I", self.d, 0x3C)[0]
        if self.d[self.pe:self.pe + 4] != b"PE\0\0":
            raise SystemExit("not a PE file (missing PE signature)")
        self.nsec = struct.unpack_from("<H", self.d, self.pe + 6)[0]
        self.optsz = struct.unpack_from("<H", self.d, self.pe + 20)[0]
        self.opt = self.pe + 24
        magic = struct.unpack_from("<H", self.d, self.opt)[0]
        if magic != 0x20B:
            raise SystemExit("expected a PE32+ (64-bit) image")
        self.dd = self.opt + 112
        self.sect = self.opt + self.optsz

    def sections(self):
        res = []
        for i in range(self.nsec):
            off = self.sect + i * 40
            name = bytes(self.d[off:off + 8]).rstrip(b"\0").decode("latin-1")
            vsz, va, rsz, rp = struct.unpack_from("<IIII", self.d, off + 8)
            res.append({"i": i, "off": off, "name": name, "vsz": vsz, "va": va, "rsz": rsz, "rp": rp})
        return res

    def rva_to_off(self, rva):
        for s in self.sections():
            if s["va"] <= rva < s["va"] + max(s["vsz"], s["rsz"]):
                return s["rp"] + (rva - s["va"])
        raise SystemExit("RVA %x not in any section" % rva)

    def resources(self):
        """Return list of (type, name, lang, bytes) from the image resource directory."""
        rva, size = struct.unpack_from("<II", self.d, self.dd + 16)
        if not rva:
            return []
        base = self.rva_to_off(rva)
        d = self.d

        def entries(off):
            nn, ni = struct.unpack_from("<HH", d, off + 12)
            out = []
            for i in range(nn + ni):
                nm, o = struct.unpack_from("<II", d, off + 16 + i * 8)
                if nm & 0x80000000:
                    so = base + (nm & 0x7FFFFFFF)
                    ln = struct.unpack_from("<H", d, so)[0]
                    name = bytes(d[so + 2:so + 2 + 2 * ln]).decode("utf-16le")
                else:
                    name = nm
                out.append((name, o))
            return out

        res = []
        for t, o in entries(base):
            for n, o2 in entries(base + (o & 0x7FFFFFFF)):
                for lang, o3 in entries(base + (o2 & 0x7FFFFFFF)):
                    drva, dsz, cp, _ = struct.unpack_from("<IIII", d, base + o3)
                    doff = self.rva_to_off(drva)
                    res.append((t, n, lang, bytes(d[doff:doff + dsz])))
        return res


# ---------------------------------------------------------------- .rsrc builder
def key_of(v):
    # Named entries sort before numeric ids, as rc.exe / the linker do.
    return (0, v.upper(), 0) if isinstance(v, str) else (1, "", v)


def build_rsrc(resources, section_rva):
    tree = {}
    for r in resources:
        tree.setdefault(r["type"], {}).setdefault(r["name"], {})[r["lang"]] = r
    dir_blob = bytearray()
    data_entries = []  # (position of RVA field, resource)
    leaf_blobs = []

    def emit_dir(count_named, count_id):
        pos = len(dir_blob)
        dir_blob.extend(struct.pack("<IIHHHH", 0, 0, 0, 0, count_named, count_id))
        dir_blob.extend(b"\0" * (8 * (count_named + count_id)))
        return pos

    strings = bytearray()
    strings_base = [0]

    def name_field(v):
        if isinstance(v, str):
            off = len(strings)
            strings.extend(struct.pack("<H", len(v)) + v.encode("utf-16le"))
            return 0x80000000 | off
        return v

    # Layout: directories breadth-first is not required; compute offsets after building.
    root = emit_dir(sum(isinstance(t, str) for t in tree), sum(isinstance(t, int) for t in tree))
    type_dirs = {}
    for ti, t in enumerate(sorted(tree, key=key_of)):
        names = tree[t]
        td = emit_dir(sum(isinstance(n, str) for n in names), sum(isinstance(n, int) for n in names))
        type_dirs[t] = td
        struct.pack_into("<II", dir_blob, root + 16 + ti * 8, name_field(t), 0x80000000 | td)
        for ni, n in enumerate(sorted(names, key=key_of)):
            langs = names[n]
            ld = emit_dir(0, len(langs))
            struct.pack_into("<II", dir_blob, td + 16 + ni * 8, name_field(n), 0x80000000 | ld)
            for li, lang in enumerate(sorted(langs)):
                de_index = len(data_entries)
                data_entries.append(langs[lang])
                struct.pack_into("<II", dir_blob, ld + 16 + li * 8, lang, 0)  # patched below
                leaf_blobs.append((ld + 16 + li * 8 + 4, de_index))
    dir_len = len(dir_blob)
    de_start = align(dir_len, 4)
    de_blob = bytearray(16 * len(data_entries))
    for pos, idx in leaf_blobs:
        struct.pack_into("<I", dir_blob, pos, de_start + idx * 16)
    # string table after data entries
    str_start = de_start + len(de_blob)
    # fix string offsets in name fields
    if strings:
        for off in range(0, len(dir_blob)):
            pass
    blob = bytearray(dir_blob) + b"\0" * (de_start - dir_len) + de_blob + strings
    if strings:
        # add str_start to every string offset
        def fix(dir_off):
            nn, ni = struct.unpack_from("<HH", blob, dir_off + 12)
            for i in range(nn + ni):
                nm, o = struct.unpack_from("<II", blob, dir_off + 16 + i * 8)
                if nm & 0x80000000:
                    struct.pack_into("<I", blob, dir_off + 16 + i * 8, 0x80000000 | ((nm & 0x7FFFFFFF) + str_start))
                if o & 0x80000000:
                    fix(o & 0x7FFFFFFF)
        fix(root)
    data_start = align(len(blob), 8)
    blob.extend(b"\0" * (data_start - len(blob)))
    for idx, r in enumerate(data_entries):
        off = len(blob)
        struct.pack_into("<IIII", blob, de_start + idx * 16, section_rva + off, len(r["data"]), 0, 0)
        blob.extend(r["data"])
        blob.extend(b"\0" * (align(len(blob), 8) - len(blob)))
    return bytes(blob)


# ---------------------------------------------------------------- merge
def merge(exe_path, res_path):
    pe = PE(open(exe_path, "rb").read())
    resources = read_res(res_path)
    if not resources:
        raise SystemExit("no resources in " + res_path)
    sects = pe.sections()
    file_align = struct.unpack_from("<I", pe.d, pe.opt + 36)[0]
    sect_align = struct.unpack_from("<I", pe.d, pe.opt + 32)[0]
    existing = [s for s in sects if s["name"] == ".rsrc"]
    # Idempotency: if a previous merge appended our own trailing .rsrc, drop it first.
    if len(existing) >= 1 and existing[-1] is sects[-1] and bytes(pe.d[existing[-1]["off"] + 36 - 0:existing[-1]["off"]][:0]) == b"":
        pass
    # Idempotency: a previous merge left the old Blood resources renamed to .rsrc0 and
    # appended its own .rsrc as the last section. Drop that appended section first.
    if any(x["name"] == ".rsrc0" for x in sects) and sects[-1]["name"] == ".rsrc":
        last = sects[-1]
        del pe.d[last["rp"]:]
        pe.d[last["off"]:last["off"] + 40] = b"\0" * 40
        pe.nsec -= 1
        struct.pack_into("<H", pe.d, pe.pe + 6, pe.nsec)
        sects = pe.sections()
        for x in sects:
            if x["name"] == ".rsrc0":
                pe.d[x["off"]:x["off"] + 8] = b".rsrc\0\0\0"
        sects = pe.sections()
    old_rsrc = [s for s in sects if s["name"] == ".rsrc"]
    # New section placed after the last section.
    last = sects[-1]
    new_va = align(last["va"] + max(last["vsz"], last["rsz"]), sect_align)
    new_rp = align(len(pe.d), file_align)
    blob = build_rsrc(resources, new_va)
    # section header slot
    hdr_off = pe.sect + pe.nsec * 40
    size_of_headers = struct.unpack_from("<I", pe.d, pe.opt + 60)[0]
    first_raw = min(s["rp"] for s in sects if s["rp"])
    if hdr_off + 40 > min(size_of_headers, first_raw) or any(pe.d[hdr_off:hdr_off + 40]):
        raise SystemExit("no room in the PE header for another section header")
    raw_size = align(len(blob), file_align)
    chars = 0x40000040  # initialized data, readable
    pe.d[hdr_off:hdr_off + 40] = struct.pack("<8sIIIIIIHHI", b".rsrc", len(blob), new_va, raw_size, new_rp, 0, 0, 0, 0, chars)
    pe.nsec += 1
    struct.pack_into("<H", pe.d, pe.pe + 6, pe.nsec)
    pe.d.extend(b"\0" * (new_rp - len(pe.d)))
    pe.d.extend(blob)
    pe.d.extend(b"\0" * (raw_size - len(blob)))
    struct.pack_into("<II", pe.d, pe.dd + 16, new_va, len(blob))
    struct.pack_into("<I", pe.d, pe.opt + 56, align(new_va + len(blob), sect_align))  # SizeOfImage
    init = struct.unpack_from("<I", pe.d, pe.opt + 8)[0]
    # SizeOfInitializedData: replace old resource contribution approximately by recomputing from sections
    total_init = sum(s["rsz"] for s in pe.sections() if struct.unpack_from("<I", pe.d, s["off"] + 36)[0] & 0x40)
    struct.pack_into("<I", pe.d, pe.opt + 8, total_init)
    struct.pack_into("<I", pe.d, pe.opt + 64, 0)  # checksum (0 = not set, as Blood emits)
    # Drop the old Blood resource section content from the directory's reach: rename it so only one .rsrc exists.
    for s in old_rsrc:
        pe.d[s["off"]:s["off"] + 8] = b".rsrc0\0\0"
    open(exe_path, "wb").write(pe.d)
    return None


def version_strings(data):
    """Parse VS_VERSION_INFO string table into a dict."""
    out = {}
    # walk: find UTF-16 keys we care about by scanning String structures is overkill; search keys
    keys = ["CompanyName", "FileDescription", "FileVersion", "InternalName", "LegalCopyright",
            "OriginalFilename", "ProductName", "ProductVersion"]
    for k in keys:
        needle = (k + "\0").encode("utf-16le")
        i = data.find(needle)
        if i < 0:
            continue
        # String structure: wLength, wValueLength, wType, szKey, padding, value
        start = i - 6
        if start < 0:
            continue
        wlen, vlen, wtype = struct.unpack_from("<HHH", data, start)
        p = i + len(needle)
        p = align(p, 4)
        val = data[p:p + max(vlen, 1) * 2].decode("utf-16le", "replace").rstrip("\0")
        out[k] = val
    if len(data) >= 8 + 52:
        sig_off = data.find(struct.pack("<I", 0xFEEF04BD))
        if sig_off >= 0:
            fvms, fvls, pvms, pvls = struct.unpack_from("<IIII", data, sig_off + 8)
            out["_FILEVERSION"] = "%d.%d.%d.%d" % (fvms >> 16, fvms & 0xFFFF, fvls >> 16, fvls & 0xFFFF)
            out["_PRODUCTVERSION"] = "%d.%d.%d.%d" % (pvms >> 16, pvms & 0xFFFF, pvls >> 16, pvls & 0xFFFF)
    return out


def package_version():
    manifest = Path(__file__).resolve().parents[1] / "package.blood"
    versions = re.findall(r'^    version:\s*"([^"]+)"', manifest.read_text(encoding="utf-8"), re.MULTILINE)
    if len(versions) != 1:
        raise SystemExit("expected exactly one package version in %s" % manifest)
    return versions[0]


def check(exe_path, expect_version=None):
    if expect_version is None:
        expect_version = package_version()
    pe = PE(open(exe_path, "rb").read())
    res = pe.resources()
    types = {}
    for t, n, lang, data in res:
        types.setdefault(t, []).append((n, lang, data))
    ok = True
    names = {3: "RT_ICON", 14: "RT_GROUP_ICON", 16: "RT_VERSION", 24: "RT_MANIFEST"}
    for t in sorted(types, key=lambda x: str(x)):
        print("  %-14s x%d" % (names.get(t, str(t)), len(types[t])))
    groups = types.get(RT_GROUP_ICON, [])
    if not any(n == 1 for n, _, _ in groups):
        print("FAIL: RT_GROUP_ICON id 1 missing"); ok = False
    else:
        for n, _, data in groups:
            cnt = struct.unpack_from("<H", data, 4)[0]
            sizes = []
            for k in range(cnt):
                w, h = data[6 + k * 14], data[7 + k * 14]
                sizes.append(w or 256)
            print("  group icon %s sizes: %s" % (n, sizes))
            if sorted(sizes) != [16, 24, 32, 48, 64, 128, 256]:
                print("FAIL: unexpected icon sizes"); ok = False
    vers = types.get(RT_VERSION, [])
    if len(vers) != 1:
        print("FAIL: expected exactly one RT_VERSION, found %d" % len(vers)); ok = False
    for _, _, data in vers:
        vs = version_strings(data)
        for k in sorted(vs):
            print("  %-18s %s" % (k, vs[k]))
        if vs.get("ProductVersion") != expect_version or vs.get("_FILEVERSION") != expect_version + ".0":
            print("FAIL: version mismatch"); ok = False
        if vs.get("FileDescription") != "Smooth Next - Floating Glass Bar for Windows 11":
            print("FAIL: FileDescription mismatch"); ok = False
    mans = types.get(RT_MANIFEST, [])
    if len(mans) != 1:
        print("FAIL: expected exactly one RT_MANIFEST, found %d" % len(mans)); ok = False
    for _, _, data in mans:
        xml = data.decode("utf-8", "replace")
        for needle in ("PerMonitorV2", "asInvoker", "UTF-8</activeCodePage>", "{8e0f7a12-bfb3-4fe8-b9a5-48fd50a15a9a}"):
            if needle not in xml:
                print("FAIL: manifest lacks " + needle); ok = False
        print("  manifest: PerMonitorV2, asInvoker, UTF-8, Windows 10/11 compatibility: %s" %
              ("ok" if all(n in xml for n in ("PerMonitorV2", "asInvoker", "UTF-8</activeCodePage>")) else "MISSING"))
    print("resource check: " + ("PASS" if ok else "FAIL"))
    return ok


def main(argv):
    if len(argv) >= 3 and argv[2] == "--check":
        ver = argv[3] if len(argv) > 3 else package_version()
        return 0 if check(argv[1], ver) else 1
    if len(argv) != 3:
        print(__doc__)
        return 2
    merge(argv[1], argv[2])
    print("merged %s into %s" % (argv[2], argv[1]))
    return 0 if check(argv[1]) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
