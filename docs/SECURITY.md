# Security and antivirus notes

Smooth Next is an open-source (GPL-3.0-only) Windows 11 shell: a floating glass bar that replaces the taskbar,
plus a Start/search launcher, Alt+Tab switcher, clipboard history, screenshot capture, settings and a
self-updater. This page explains which sensitive Windows APIs the program uses and why, what changed to reduce
heuristic antivirus false positives, and how to verify that a downloaded `smooth.exe` was built from this source.

## Why an unsigned build can be flagged

`smooth.exe` is not code-signed yet. Heuristic and machine-learning engines score unsigned files from a young
project more harshly, especially when the import table combines APIs that malware also uses. Smooth Next is a
desktop shell, so it legitimately needs some of those APIs. The 0.5.0 release reduces avoidable signals:

- **Application icon and version information are embedded.** Earlier builds had no icon and only Blood's generic
  version block (`FileDescription: smooth`, `ProductName: smooth-next`). 0.4.1 embeds a multi-resolution icon
  (16, 24, 32, 48, 64, 128, 256 px) and full `VERSIONINFO` (company, description, version, copyright, original
  filename) from `native/smooth.rc`.
- **`WININET.dll` is no longer a static import.** The network status pill used `InternetGetConnectedState`, and
  the updater already loaded WinInet dynamically. The pill now resolves the same function with
  `LoadLibraryW`/`GetProcAddress`, so the import table no longer lists WinInet at all.
- **Unused libraries removed from the link line** (`wininet`). `dxgi` and `uuid` stay listed but contribute no
  imports.

No feature was removed. The remaining sensitive APIs are listed below.

## Sensitive Win32 APIs and why they are needed

| API | Where | Why Smooth Next needs it |
| --- | --- | --- |
| `SetWindowsHookExW` (`WH_KEYBOARD_LL`), `CallNextHookEx`, `UnhookWindowsHookEx` | `native/smooth_win.c` `sn_hook_keys` / `key_thread_proc` | Global shortcuts that Windows reserves for itself: the bare Windows key (launcher), Alt+Tab (switcher), Win+V (clipboard history) and Win+Shift+S (screenshot). `RegisterHotKey` cannot take these combinations. Since 0.5.0 the hook runs on a dedicated thread so typing never waits on bar work. It only inspects those virtual-key codes and modifier state, forwards an event code, and passes every other key on unchanged. It does not record, store or transmit keystrokes. Removed on exit; never installed in `--try` mode. |
| `GetAsyncKeyState` | keyboard hook, panel navigation | Reads whether Win, Alt or Shift is currently held so a shortcut can be recognised, and whether a navigation key is down while a panel is open. It does not poll or log typed characters. |
| `AddClipboardFormatListener`, `RemoveClipboardFormatListener` | clipboard history | Asks Windows to notify the bar when the clipboard changes, instead of polling it. |
| `GetClipboardData`, `SetClipboardData`, `OpenClipboard`, `CloseClipboard`, `EmptyClipboard` | clipboard history, screenshot, paste | Reads the new clipboard content when the user copies something (history is stored locally only and can be disabled), and writes back the item the user picks, or the screenshot. Formats marked to be excluded from history (for example password managers) are respected. |
| `BitBlt`, `GetDC`, `CreateCompatibleBitmap` | screenshot capture, GDI fallback painting | Copies screen pixels only when the user starts a screenshot (Win+Shift+S or the launcher command), and paints the bar when the Direct2D path is unavailable (for example under Wine). |
| `RegisterShellHookWindow`, `SetWinEventHook` | running-app buttons | Receives window created/destroyed/activated notifications so the bar's app buttons stay in sync. These are window events, not input events. |
| `RegSetValueExW`, `RegCreateKeyExW`, `RegDeleteValueW`, `RegDeleteTreeW` (HKCU only) | install, uninstall, autostart, settings | Writes the per-user uninstall entry (`HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\SmoothNext`), the optional per-user Run entry for autostart, and removes them on uninstall. Nothing is written under HKLM and no administrator rights are requested (manifest: `asInvoker`). |
| `CreateProcessW` | guard, updater, helpers | Starts the crash-safe helper processes. |
| `ShellExecuteW` | launcher, pinned apps, links | Runs on a worker thread to open apps, `.lnk`, `shell:AppsFolder`, files, folders and URLs the user clicked. |
| `SendMessageTimeoutW`, `EnumWindows`, `GetClassLongPtrW`, `PrivateExtractIconsW`, `SHGetFileInfoW`, `SearchPathW` | window enumeration and icons | Run on a worker thread with 200 ms bounds so a hung window cannot block the UI or keyboard hook. |
| `OpenProcess`, `QueryFullProcessImageNameW`, `CreateToolhelp32Snapshot`, `TerminateProcess` | app buttons, single instance, uninstall/update | Finds which executable owns a window (to group buttons and load its icon), checks whether another Smooth Next process is alive, and stops leftover Smooth Next helper processes (`--guard`, `--watch`) that belong to the same executable path during quit, uninstall or update. It does not terminate other programs. |
| `LoadLibraryW`, `GetProcAddress` | WinInet, shcore, shell32, CryptoAPI | Loads optional system DLLs on demand (update download, per-monitor DPI, SHA-256 verification). |
| WinInet download (`InternetOpenW`, `InternetOpenUrlW`, `InternetReadFile`) | self-updater | Downloads `smooth.exe` and `SHA256SUMS.txt` from this repository's GitHub Releases only when the user checks for or confirms an update. The download is verified against its SHA-256 before it is staged. |
| `IPHLPAPI` `GetAdaptersInfo` | network pill | Shows the active adapter name and connection state. |
| `WS2_32` (ordinal imports) | Blood runtime | Pulled in by the Blood runtime, not by Smooth Next code. |

## Verify a download

Every GitHub Release contains `smooth.exe` and `SHA256SUMS.txt`.

PowerShell:

```powershell
(Get-FileHash .\smooth.exe -Algorithm SHA256).Hash.ToLowerInvariant()
Get-Content .\SHA256SUMS.txt
```

Linux/macOS:

```sh
sha256sum -c SHA256SUMS.txt
```

Release builds also carry a GitHub artifact attestation (build provenance). Verify it with the GitHub CLI:

```sh
gh attestation verify smooth.exe --repo YoouC1/smooth-next
gh attestation verify SHA256SUMS.txt --repo YoouC1/smooth-next
```

The attestation proves the file was produced by this repository's release workflow from the tagged commit.

Inspect the embedded resources yourself:

```sh
python scripts/embed_resources.py dist/smooth.exe --check
```

## Build resources

Blood 0.0.26 links its own resource object (application manifest plus a generic version block) into every Windows
executable, and `lld-link` accepts only one resource object per image. A package manifest cannot pass a `.res`
file. The build therefore links normally, then `scripts/embed_resources.py` replaces the resource directory with
the compiled `native/smooth.rc` (icon, full version information, and the same manifest settings Blood emits:
`asInvoker`, PerMonitorV2 DPI awareness, UTF-8 code page, long paths, Windows 10/11 compatibility).

```powershell
rc.exe /nologo /fo native\smooth.res native\smooth.rc
blood build --release -o dist/smooth.exe
python scripts/embed_resources.py dist/smooth.exe native/smooth.res
```

## Reporting a false positive

If an antivirus product flags an official release, please open an issue with the product name, engine version and
detection name, and include the SHA-256 of the file. Vendors accept false-positive submissions for unsigned files.
