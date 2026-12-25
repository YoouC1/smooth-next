/* Smooth Next: thin Win32 / COM boilerplate.
 *
 * All policy, layout, animation, text and state live in Blood. This file only holds
 * the COM vtable calls that are cleaner in C: DirectComposition + Direct2D/DirectWrite
 * on a WARP device (with a GDI fallback), CoreAudio master volume, the shell link and
 * registry writers, tray icon and window enumeration. It uses its own declarations so
 * the cross-compile needs only the SDK import libraries, never SDK headers.
 */
#include <stdint.h>
#include <stddef.h>

typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef int32_t i32;
typedef int64_t i64; typedef uint64_t u64; typedef uintptr_t usize;
typedef void *HANDLE; typedef void *HWND; typedef void *HDC; typedef void *HICON; typedef void *HMODULE;
typedef void *HINSTANCE; typedef void *HGDIOBJ; typedef void *HBITMAP; typedef void *HRGN; typedef void *HMENU;
typedef i32 BOOL; typedef u32 DWORD; typedef u16 WORD; typedef i64 LPARAM; typedef u64 WPARAM; typedef i64 LRESULT;
typedef const u16 *LPCWSTR; typedef u16 *LPWSTR; typedef const char *LPCSTR;
#define WINAPI __stdcall

typedef struct { i32 left, top, right, bottom; } RECT;
typedef struct { i32 x, y; } POINT;
typedef struct { u32 Data1; u16 Data2; u16 Data3; u8 Data4[8]; } GUID;

/* ---------------------------------------------------------------- imports */
extern HMODULE WINAPI GetModuleHandleW(LPCWSTR);
extern void *WINAPI GetProcAddress(HMODULE, LPCSTR);
extern void WINAPI Sleep(DWORD);
extern DWORD WINAPI GetCurrentProcessId(void);
extern HANDLE WINAPI OpenProcess(DWORD, BOOL, DWORD);
extern DWORD WINAPI WaitForSingleObject(HANDLE, DWORD);
extern BOOL WINAPI CloseHandle(HANDLE);
extern DWORD WINAPI GetLastError(void);
extern HANDLE WINAPI CreateMutexW(void *, BOOL, LPCWSTR);
extern i32 WINAPI MultiByteToWideChar(u32, DWORD, const char *, i32, u16 *, i32);
extern BOOL WINAPI CreateProcessW(LPCWSTR, LPWSTR, void *, void *, BOOL, DWORD, void *, LPCWSTR, void *, void *);

extern HWND WINAPI FindWindowW(LPCWSTR, LPCWSTR);
extern HWND WINAPI FindWindowExW(HWND, HWND, LPCWSTR, LPCWSTR);
extern u32 WINAPI RegisterWindowMessageW(LPCWSTR);
extern BOOL WINAPI PostMessageW(HWND, u32, WPARAM, LPARAM);
extern LRESULT WINAPI SendMessageW(HWND, u32, WPARAM, LPARAM);
extern BOOL WINAPI ShowWindowAsync(HWND, i32);
extern i32 WINAPI ShowWindow(HWND, i32);
extern BOOL WINAPI IsWindowVisible(HWND);
extern BOOL WINAPI IsIconic(HWND);
extern HWND WINAPI GetForegroundWindow(void);
extern BOOL WINAPI SetForegroundWindow(HWND);
extern BOOL WINAPI GetClientRect(HWND, RECT *);
extern i32 WINAPI GetSystemMetrics(i32);
extern u32 WINAPI GetDpiForSystem(void);
extern i32 WINAPI GetWindowLongW(HWND, i32);
extern HWND WINAPI GetWindow(HWND, u32);
extern BOOL WINAPI EnumWindows(BOOL (WINAPI *)(HWND, LPARAM), LPARAM);
extern BOOL WINAPI GetWindowTextW(HWND, LPWSTR, i32);
extern DWORD WINAPI GetWindowThreadProcessId(HWND, DWORD *);
extern BOOL WINAPI ScreenToClient(HWND, POINT *);
extern BOOL WINAPI GetCursorPos(POINT *);
extern HANDLE WINAPI MonitorFromWindow(HWND, DWORD);
extern BOOL WINAPI GetSystemPowerStatus(void *);

/* GDI */
extern HDC WINAPI GetDC(HWND);
extern i32 WINAPI ReleaseDC(HWND, HDC);
extern HGDIOBJ WINAPI SelectObject(HDC, HGDIOBJ);
extern BOOL WINAPI DeleteObject(HGDIOBJ);
extern HGDIOBJ WINAPI CreateSolidBrush(u32);
extern HRGN WINAPI CreateRoundRectRgn(i32, i32, i32, i32, i32, i32);
extern BOOL WINAPI FillRgn(HDC, HRGN, HGDIOBJ);
extern BOOL WINAPI FrameRgn(HDC, HRGN, HGDIOBJ, i32, i32);
extern i32 WINAPI FillRect(HDC, const RECT *, HGDIOBJ);
extern HGDIOBJ WINAPI CreateFontW(i32, i32, i32, i32, i32, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, LPCWSTR);
extern i32 WINAPI DrawTextW(HDC, LPCWSTR, i32, RECT *, u32);
extern DWORD WINAPI SetTextColor(HDC, u32);
extern i32 WINAPI SetBkMode(HDC, i32);
extern BOOL WINAPI DrawIconEx(HDC, i32, i32, HICON, i32, i32, u32, HGDIOBJ, u32);
extern HICON WINAPI LoadIconW(HINSTANCE, LPCWSTR);
extern BOOL WINAPI GetIconInfo(HICON, void *);
extern i32 WINAPI GetObjectW(HGDIOBJ, i32, void *);
extern i32 WINAPI GetDIBits(HDC, HBITMAP, u32, u32, void *, void *, u32);

/* DWM */
extern i32 WINAPI DwmSetWindowAttribute(HWND, u32, const void *, u32);
extern i32 WINAPI DwmExtendFrameIntoClientArea(HWND, const void *);
extern i32 WINAPI DwmGetWindowAttribute(HWND, u32, void *, u32);
typedef struct { i32 cxLeftWidth, cxRightWidth, cyTopHeight, cyBottomHeight; } MARGINS;

/* shell */
extern BOOL WINAPI Shell_NotifyIconW(DWORD, void *);
extern void WINAPI ShellExecuteW(HWND, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, i32);
extern HMENU WINAPI CreatePopupMenu(void);
extern BOOL WINAPI AppendMenuW(HMENU, u32, usize, LPCWSTR);
extern i32 WINAPI TrackPopupMenu(HMENU, u32, i32, i32, i32, HWND, const RECT *);
extern BOOL WINAPI DestroyMenu(HMENU);
extern u64 WINAPI SHAppBarMessage(DWORD, void *);

/* registry */
extern i32 WINAPI RegOpenKeyExW(HANDLE, LPCWSTR, DWORD, DWORD, HANDLE *);
extern i32 WINAPI RegCreateKeyExW(HANDLE, LPCWSTR, DWORD, LPWSTR, DWORD, DWORD, void *, HANDLE *, DWORD *);
extern i32 WINAPI RegSetValueExW(HANDLE, LPCWSTR, DWORD, DWORD, const u8 *, DWORD);
extern i32 WINAPI RegDeleteValueW(HANDLE, LPCWSTR);
extern i32 WINAPI RegDeleteTreeW(HANDLE, LPCWSTR);
extern i32 WINAPI RegCloseKey(HANDLE);
#define HKCU ((HANDLE)(int64_t)-2147483647LL)

/* COM */
extern i32 WINAPI CoInitializeEx(void *, DWORD);
extern i32 WINAPI CoCreateInstance(const GUID *, void *, DWORD, const GUID *, void **);
#define V(o) (*(void ***)(o))
#define REL(o) do { if (o) { ((u32 (WINAPI *)(void *))(V(o)[2]))(o); o = 0; } } while (0)

/* graphics */
extern i32 WINAPI D3D11CreateDevice(void *, u32, HMODULE, u32, const void *, u32, u32, void **, void **, void **);
extern i32 WINAPI D2D1CreateFactory(u32, const GUID *, const void *, void **);
extern i32 WINAPI DWriteCreateFactory(u32, const GUID *, void **);
extern i32 WINAPI DCompositionCreateDevice(void *, const GUID *, void **);
extern i32 WINAPI InternetGetConnectedState(u32 *, u32);

static const GUID IID_IDXGIDevice = {0x54ec77fa,0x1377,0x44e6,{0x8c,0x32,0x88,0xfd,0x5f,0x44,0xc8,0x4c}};
static const GUID IID_IDXGIFactory2 = {0x50c83a1c,0xe072,0x4c48,{0x87,0xb0,0x6d,0x6f,0xa0,0x72,0x08,0x08}};
static const GUID IID_IDXGISurface = {0xcafcb56c,0x6ac3,0x4889,{0xbf,0x47,0x9e,0x23,0xbb,0xd8,0x5e,0x79}};
static const GUID IID_ID2D1Factory1 = {0xbb12d362,0xdaee,0x4b9a,{0xaa,0x1d,0x14,0xba,0x40,0x1c,0xfa,0x1f}};
static const GUID IID_IDCompositionDevice = {0xc37ea93a,0xe7aa,0x450d,{0xb1,0x6f,0x97,0x46,0xcb,0x04,0x07,0xf3}};
static const GUID IID_IDWriteFactory = {0xb859ee5a,0xd838,0x4b5b,{0xa2,0xe8,0x1a,0xdc,0x7d,0x93,0xdb,0x48}};
static const GUID CLSID_MMDeviceEnumerator = {0xbcde0395,0xe52f,0x467c,{0x8e,0x3d,0xc4,0x57,0x92,0x91,0x69,0x2e}};
static const GUID IID_IMMDeviceEnumerator = {0xa95664d2,0x9614,0x4f35,{0xa7,0x46,0xde,0x8d,0xb6,0x36,0x17,0xe6}};
static const GUID IID_IAudioEndpointVolume = {0x5cdf2c82,0x841e,0x4546,{0x97,0x22,0x0c,0xf7,0x40,0x78,0x22,0x9a}};
static const GUID CLSID_ShellLink = {0x00021401,0x0000,0x0000,{0xc0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};
static const GUID IID_IShellLinkW = {0x000214f9,0x0000,0x0000,{0xc0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};
static const GUID IID_IPersistFile = {0x0000010b,0x0000,0x0000,{0xc0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};

/* ---------------------------------------------------------------- events */
typedef struct { u64 code, a, b, c; } Event;
#define EVQ 128
static Event evq[EVQ]; static u32 ev_head, ev_tail;
void sn_event_push(u64 code, u64 a, u64 b, u64 c) {
    u32 next = (ev_head + 1) % EVQ;
    if (next == ev_tail) return;
    evq[ev_head].code = code; evq[ev_head].a = a; evq[ev_head].b = b; evq[ev_head].c = c;
    ev_head = next;
}
static Event last_ev;
int sn_event_pop(void) {
    if (ev_head == ev_tail) return 0;
    last_ev = evq[ev_tail];
    ev_tail = (ev_tail + 1) % EVQ;
    return 1;
}
u64 sn_event_code(void) { return last_ev.code; }
u64 sn_event_a(void) { return last_ev.a; }
u64 sn_event_b(void) { return last_ev.b; }

/* ---------------------------------------------------------------- display list */
/* Header, 56 bytes little endian:
 *   0 u32 op (1 fill rounded rect, 2 stroke rounded rect, 3 text, 4 icon)
 *   4 f32 x, 8 f32 y, 12 f32 w, 16 f32 h, 20 f32 radius
 *   24 f32 r, 28 f32 g, 32 f32 b, 36 f32 a
 *   40 f32 size (font px, stroke width or icon box)
 *   44 u32 align (0 left, 1 center, 2 right)
 *   48 u32 weight (font weight)
 *   52 u32 payload_len
 */
typedef struct {
    u32 op; float x, y, w, h, radius, r, g, b, a, size; u32 align, weight, len;
} Cmd;
typedef struct { float l, t, r, b; } RectF;
typedef struct { RectF rect; float rx, ry; } RoundedRect;
typedef struct { u32 format, alpha; float dpiX, dpiY; u32 opts, pad; void *color; } BitmapProps;
typedef struct { u32 w, h; } SizeU;

/* ---------------------------------------------------------------- graphics state */
static struct {
    int ready, bound, failed;
    HWND hwnd;
    int w, h;
    void *d3d, *dxgi, *d2d_factory, *d2d_device, *ctx, *dcomp, *target, *visual, *swapchain, *bitmap, *dwrite;
    struct { HICON icon; void *bitmap; } icons[48];
    int icons_n;
} G;

static void gfx_release_icons(void) {
    for (int i = 0; i < G.icons_n; i++) REL(G.icons[i].bitmap);
    G.icons_n = 0;
}
static void gfx_teardown_target(void) {
    G.bound = 0;
    gfx_release_icons();
    REL(G.bitmap);
    REL(G.swapchain);
    REL(G.visual);
    REL(G.target);
    G.hwnd = 0;
}
void sn_gfx_stop(void) {
    gfx_teardown_target();
    REL(G.dcomp); REL(G.ctx); REL(G.d2d_device); REL(G.d2d_factory); REL(G.dxgi); REL(G.d3d); REL(G.dwrite);
    G.ready = 0; G.failed = 0; G.w = G.h = 0;
}
int sn_gfx_start(void) {
    if (G.ready) return 1;
    if (G.failed) return 0;
    CoInitializeEx(NULL, 2);
    void *d3d = 0, *d3d_ctx = 0;
    i32 hr = D3D11CreateDevice(NULL, 5, NULL, 0x20, NULL, 0, 7, &d3d, NULL, &d3d_ctx);
    if (hr < 0) hr = D3D11CreateDevice(NULL, 1, NULL, 0x20, NULL, 0, 7, &d3d, NULL, &d3d_ctx);
    if (hr < 0 || !d3d) { G.failed = 1; return 0; }
    G.d3d = d3d;
    REL(d3d_ctx);
    void *dxgi = 0;
    typedef i32 (WINAPI *qi_t)(void *, const GUID *, void **);
    hr = ((qi_t)V(d3d)[0])(d3d, &IID_IDXGIDevice, &dxgi);
    if (hr < 0 || !dxgi) { sn_gfx_stop(); G.failed = 1; return 0; }
    G.dxgi = dxgi;

    void *factory = 0;
    hr = D2D1CreateFactory(0, &IID_ID2D1Factory1, NULL, &factory);
    if (hr < 0 || !factory) { sn_gfx_stop(); G.failed = 1; return 0; }
    G.d2d_factory = factory;
    void *device = 0;
    typedef i32 (WINAPI *create_dev_t)(void *, void *, void **);
    hr = ((create_dev_t)V(factory)[17])(factory, dxgi, &device);
    if (hr < 0 || !device) { sn_gfx_stop(); G.failed = 1; return 0; }
    G.d2d_device = device;
    void *ctx = 0;
    typedef i32 (WINAPI *create_ctx_t)(void *, u32, void **);
    hr = ((create_ctx_t)V(device)[4])(device, 0, &ctx);
    if (hr < 0 || !ctx) { sn_gfx_stop(); G.failed = 1; return 0; }
    G.ctx = ctx;

    void *dc = 0;
    hr = DCompositionCreateDevice(dxgi, &IID_IDCompositionDevice, &dc);
    if (hr < 0 || !dc) { sn_gfx_stop(); G.failed = 1; return 0; }
    G.dcomp = dc;
    void *dw = 0;
    hr = DWriteCreateFactory(0, &IID_IDWriteFactory, &dw);
    if (hr < 0 || !dw) { sn_gfx_stop(); G.failed = 1; return 0; }
    G.dwrite = dw;
    G.ready = 1;
    return 1;
}

static int gfx_target_bitmap(void) {
    void *surface = 0;
    typedef i32 (WINAPI *getbuf_t)(void *, u32, const GUID *, void **);
    i32 hr = ((getbuf_t)V(G.swapchain)[9])(G.swapchain, 0, &IID_IDXGISurface, &surface);
    if (hr < 0 || !surface) return 0;
    BitmapProps bp = { 87, 1, 96.0f, 96.0f, 1, 0, NULL };
    void *bmp = 0;
    typedef i32 (WINAPI *cbfs_t)(void *, void *, const void *, void **);
    hr = ((cbfs_t)V(G.ctx)[62])(G.ctx, surface, &bp, &bmp);
    REL(surface);
    if (hr < 0 || !bmp) return 0;
    REL(G.bitmap);
    G.bitmap = bmp;
    typedef void (WINAPI *sett_t)(void *, void *);
    ((sett_t)V(G.ctx)[74])(G.ctx, bmp);
    return 1;
}

int sn_gfx_attach(HWND hwnd, int w, int h) {
    if (!sn_gfx_start()) return 0;
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    if (G.bound && G.hwnd == hwnd) {
        if (w != G.w || h != G.h) {
            typedef i32 (WINAPI *rb_t)(void *, u32, u32, u32, u32, u32);
            ((rb_t)V(G.swapchain)[13])(G.swapchain, 0, (u32)w, (u32)h, 87, 0);
            G.w = w; G.h = h;
            if (!gfx_target_bitmap()) { gfx_teardown_target(); return 0; }
        }
        return 1;
    }
    gfx_teardown_target();
    void *factory2 = 0;
    typedef i32 (WINAPI *gp_t)(void *, const GUID *, void **);
    i32 hr = ((gp_t)V(G.dxgi)[6])(G.dxgi, &IID_IDXGIFactory2, &factory2);
    if (hr < 0 || !factory2) return 0;
    typedef struct { u32 width, height, format, stereo, count, quality, usage, swap_effect, flags; } Desc1;
    Desc1 d = { (u32)w, (u32)h, 87, 0, 1, 0, 0x20, 3, 0 };
    void *sc = 0;
    typedef i32 (WINAPI *csc_t)(void *, void *, const void *, void *, void **);
    hr = ((csc_t)V(factory2)[24])(factory2, G.d3d, &d, NULL, &sc);
    REL(factory2);
    if (hr < 0 || !sc) return 0;
    G.swapchain = sc; G.w = w; G.h = h;
    void *target = 0, *visual = 0;
    typedef i32 (WINAPI *tg_t)(void *, void *, BOOL, void **);
    hr = ((tg_t)V(G.dcomp)[6])(G.dcomp, hwnd, 1, &target);
    if (hr < 0 || !target) { gfx_teardown_target(); return 0; }
    G.target = target;
    typedef i32 (WINAPI *cv_t)(void *, void **);
    hr = ((cv_t)V(G.dcomp)[7])(G.dcomp, &visual);
    if (hr < 0 || !visual) { gfx_teardown_target(); return 0; }
    G.visual = visual;
    typedef i32 (WINAPI *seto_t)(void *, void *);
    ((seto_t)V(G.visual)[15])(G.visual, G.swapchain); /* SetContent */
    ((seto_t)V(G.target)[3])(G.target, G.visual);     /* SetRoot */
    ((i32 (WINAPI *)(void *))V(G.dcomp)[3])(G.dcomp); /* Commit */
    if (!gfx_target_bitmap()) { gfx_teardown_target(); return 0; }
    G.hwnd = hwnd; G.bound = 1;
    return 1;
}

void sn_gfx_detach(HWND hwnd) {
    if (G.bound && G.hwnd == hwnd) gfx_teardown_target();
}

static void *icon_d2d_bitmap(HICON icon) {
    if (!icon) return 0;
    for (int i = 0; i < G.icons_n; i++) if (G.icons[i].icon == icon) return G.icons[i].bitmap;
    if (G.icons_n >= 48) return 0;
    typedef struct { BOOL fIcon; DWORD x, y; HBITMAP hbmMask, hbmColor; } ICONINFO;
    ICONINFO ii; ii.fIcon = 0; ii.x = 0; ii.y = 0; ii.hbmMask = 0; ii.hbmColor = 0;
    if (!GetIconInfo(icon, &ii)) return 0;
    typedef struct { u32 biSize; i32 biWidth, biHeight; u16 biPlanes, biBitCount; u32 biCompression, biSizeImage; i32 biXPelsPerMeter, biYPelsPerMeter; u32 biClrUsed, biClrImportant; } BITMAPINFOHEADER;
    typedef struct { u32 bmType; i32 bmWidth, bmHeight; u32 bmWidthBytes; u16 bmPlanes, bmBitsPixel; u32 pad; void *bmBits; } BITMAP;
    BITMAP bm; bm.bmWidth = 32; bm.bmHeight = 32;
    if (ii.hbmColor) GetObjectW(ii.hbmColor, sizeof(BITMAP), &bm);
    else if (ii.hbmMask) { GetObjectW(ii.hbmMask, sizeof(BITMAP), &bm); bm.bmHeight /= 2; }
    int w = bm.bmWidth > 0 ? bm.bmWidth : 32, h = bm.bmHeight > 0 ? bm.bmHeight : 32;
    if (w > 64) w = 64;
    if (h > 64) h = 64;
    u8 bits[64 * 64 * 4];
    int npix = w * h * 4;
    for (int i = 0; i < npix; i++) bits[i] = 0;
    HDC dc = GetDC(NULL);
    if (dc && ii.hbmColor) {
        BITMAPINFOHEADER bih; for (u32 i = 0; i < sizeof(bih); i++) ((u8 *)&bih)[i] = 0;
        bih.biSize = sizeof(BITMAPINFOHEADER); bih.biWidth = w; bih.biHeight = -h; bih.biPlanes = 1; bih.biBitCount = 32;
        if (GetDIBits(dc, ii.hbmColor, 0, (u32)h, bits, &bih, 0) == 0) npix = 0;
    }
    if (dc) ReleaseDC(NULL, dc);
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    int any_alpha = 0;
    for (int i = 3; i < npix; i += 4) if (bits[i]) { any_alpha = 1; break; }
    if (!any_alpha) {
        for (int i = 0; i < npix; i += 4) bits[i + 3] = (bits[i] | bits[i + 1] | bits[i + 2]) ? 255 : 0;
    }
    for (int i = 0; i < npix; i += 4) {
        u32 a = bits[i + 3];
        bits[i] = (u8)((bits[i] * a) / 255);
        bits[i + 1] = (u8)((bits[i + 1] * a) / 255);
        bits[i + 2] = (u8)((bits[i + 2] * a) / 255);
    }
    BitmapProps bp = { 87, 1, 96.0f, 96.0f, 0, 0, NULL };
    SizeU su = { (u32)w, (u32)h };
    void *bmp = 0;
    typedef i32 (WINAPI *cb_t)(void *, const void *, const void *, u32, const void *, void **);
    i32 hr = ((cb_t)V(G.ctx)[57])(G.ctx, &su, bits, (u32)(w * 4), &bp, &bmp);
    if (hr < 0 || !bmp) return 0;
    G.icons[G.icons_n].icon = icon;
    G.icons[G.icons_n].bitmap = bmp;
    G.icons_n++;
    return bmp;
}

static int d2d_draw(const u8 *dl, u64 len) {
    float clear[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    typedef void (WINAPI *clear_t)(void *, const float *);
    ((clear_t)V(G.ctx)[47])(G.ctx, clear);
    typedef i32 (WINAPI *beg_t)(void *);
    ((beg_t)V(G.ctx)[48])(G.ctx);
    u64 at = 0;
    while (at + sizeof(Cmd) <= len) {
        const Cmd *c = (const Cmd *)(dl + at);
        const u8 *payload = dl + at + sizeof(Cmd);
        u64 next = at + sizeof(Cmd) + c->len;
        if (next > len) break;
        if (c->op == 1 || c->op == 2) {
            float col[4] = { c->r, c->g, c->b, c->a };
            RoundedRect rr = { { c->x, c->y, c->x + c->w, c->y + c->h }, c->radius, c->radius };
            void *brush = 0;
            typedef i32 (WINAPI *csb_t)(void *, const float *, void *, void **);
            if (((csb_t)V(G.ctx)[8])(G.ctx, col, NULL, &brush) >= 0 && brush) {
                if (c->op == 1) {
                    typedef i32 (WINAPI *frr_t)(void *, const void *, void *);
                    ((frr_t)V(G.ctx)[19])(G.ctx, &rr, brush);
                } else {
                    typedef i32 (WINAPI *drr_t)(void *, const void *, void *, float, void *);
                    ((drr_t)V(G.ctx)[18])(G.ctx, &rr, brush, c->size, NULL);
                }
                REL(brush);
            }
        } else if (c->op == 3 && c->len > 0) {
            u16 wtext[256];
            int n = MultiByteToWideChar(65001, 0, (const char *)payload, (i32)c->len, wtext, 255);
            if (n > 0) {
                const u16 *family = (const u16 *)u"Segoe UI";
                const u16 *locale = (const u16 *)u"en-us";
                void *fmt = 0;
                typedef i32 (WINAPI *ctf_t)(void *, const u16 *, void *, u32, u32, u32, float, const u16 *, void **);
                i32 hr = ((ctf_t)V(G.dwrite)[15])(G.dwrite, family, NULL, c->weight, 0, 5, c->size, locale, &fmt);
                if (hr >= 0 && fmt) {
                    u32 align = c->align == 1 ? 2 : (c->align == 2 ? 1 : 0);
                    typedef i32 (WINAPI *setu_t)(void *, u32);
                    ((setu_t)V(fmt)[3])(fmt, align);
                    ((setu_t)V(fmt)[4])(fmt, 1);
                    ((setu_t)V(fmt)[5])(fmt, 1);
                    float col[4] = { c->r, c->g, c->b, c->a };
                    void *brush = 0;
                    typedef i32 (WINAPI *csb_t)(void *, const float *, void *, void **);
                    if (((csb_t)V(G.ctx)[8])(G.ctx, col, NULL, &brush) >= 0 && brush) {
                        RectF rect = { c->x, c->y, c->x + c->w, c->y + c->h };
                        typedef void (WINAPI *dt_t)(void *, const u16 *, u32, void *, const void *, void *, u32, u32);
                        ((dt_t)V(G.ctx)[27])(G.ctx, wtext, (u32)n, fmt, &rect, brush, 3, 0);
                        REL(brush);
                    }
                    REL(fmt);
                }
            }
        } else if (c->op == 4 && c->len >= 8) {
            u64 hicon = 0;
            for (int i = 0; i < 8; i++) hicon |= ((u64)payload[i]) << (8 * i);
            void *bmp = icon_d2d_bitmap((HICON)(usize)hicon);
            if (bmp) {
                RectF dest = { c->x, c->y, c->x + c->w, c->y + c->h };
                typedef void (WINAPI *db_t)(void *, void *, const void *, float, u32, const void *);
                ((db_t)V(G.ctx)[26])(G.ctx, bmp, &dest, 1.0f, 1, NULL);
            }
        }
        at = next;
    }
    typedef i32 (WINAPI *end_t)(void *, void *, void *);
    i32 hr = ((end_t)V(G.ctx)[49])(G.ctx, NULL, NULL);
    return hr >= 0;
}

int sn_gfx_present(HWND hwnd, const u8 *dl, u64 len) {
    if (!G.ready) return 0;
    if (!G.bound || G.hwnd != hwnd) {
        RECT rc; if (!GetClientRect(hwnd, &rc)) return 0;
        if (!sn_gfx_attach(hwnd, rc.right - rc.left, rc.bottom - rc.top)) return 0;
    }
    if (!d2d_draw(dl, len)) return 0;
    typedef i32 (WINAPI *pres_t)(void *, u32, u32);
    ((pres_t)V(G.swapchain)[8])(G.swapchain, 1, 0);
    ((i32 (WINAPI *)(void *))V(G.dcomp)[3])(G.dcomp);
    return 1;
}

/* ---------------------------------------------------------------- DWM glass */
void sn_win_glass(HWND hwnd, int dark) {
    u32 v = dark ? 1u : 0u;
    DwmSetWindowAttribute(hwnd, 20, &v, 4);
    u32 corner = 2;
    DwmSetWindowAttribute(hwnd, 33, &corner, 4);
    u32 border = 0xFFFFFFFEu;
    DwmSetWindowAttribute(hwnd, 34, &border, 4);
    u32 backdrop = 3;
    DwmSetWindowAttribute(hwnd, 38, &backdrop, 4);
    MARGINS m = { -1, -1, -1, -1 };
    DwmExtendFrameIntoClientArea(hwnd, &m);
}

/* ---------------------------------------------------------------- GDI fallback */
static u32 gdi_blend(float r, float g, float b, float a) {
    if (a < 0.0f) a = 0.0f;
    if (a > 1.0f) a = 1.0f;
    float br = 0.10f, bg = 0.09f, bb = 0.11f;
    u32 rr = (u32)(r * a + br * (1.0f - a)) * 255u;
    u32 gg = (u32)(g * a + bg * (1.0f - a)) * 255u;
    u32 bbv = (u32)(b * a + bb * (1.0f - a)) * 255u;
    if (rr > 255) rr = 255; if (gg > 255) gg = 255; if (bbv > 255) bbv = 255;
    return (rr << 16) | (gg << 8) | bbv;
}

void sn_gdi_present(HWND hwnd, const u8 *dl, u64 len) {
    RECT rc; GetClientRect(hwnd, &rc);
    HDC hdc = GetDC(hwnd);
    if (!hdc) return;
    HGDIOBJ bg = CreateSolidBrush(0x001A1615u);
    RECT full = { 0, 0, rc.right, rc.bottom };
    FillRect(hdc, &full, bg);
    DeleteObject(bg);
    u64 at = 0;
    while (at + sizeof(Cmd) <= len) {
        const Cmd *c = (const Cmd *)(dl + at);
        const u8 *payload = dl + at + sizeof(Cmd);
        u64 next = at + sizeof(Cmd) + c->len;
        if (next > len) break;
        if (c->op == 1 || c->op == 2) {
            i32 x = (i32)c->x, y = (i32)c->y, w = (i32)c->w, h = (i32)c->h;
            u32 col = gdi_blend(c->r, c->g, c->b, c->a);
            HRGN rgn = CreateRoundRectRgn(x, y, x + w + 1, y + h + 1, (i32)(c->radius * 2.0f), (i32)(c->radius * 2.0f));
            HGDIOBJ br = CreateSolidBrush(col);
            if (c->op == 1) FillRgn(hdc, rgn, br);
            else {
                i32 sw = c->size < 1.0f ? 1 : (i32)c->size;
                FrameRgn(hdc, rgn, br, sw, sw);
            }
            DeleteObject(br); DeleteObject(rgn);
        } else if (c->op == 3 && c->len > 0) {
            u16 wtext[256];
            int n = MultiByteToWideChar(65001, 0, (const char *)payload, (i32)c->len, wtext, 255);
            if (n > 0) {
                HGDIOBJ font = CreateFontW(-(i32)c->size, 0, 0, 0, (i32)c->weight, 0, 0, 0, 1, 0, 0, 5, 0, (LPCWSTR)u"Segoe UI");
                HGDIOBJ old = SelectObject(hdc, font);
                SetBkMode(hdc, 1);
                SetTextColor(hdc, gdi_blend(c->r, c->g, c->b, c->a));
                RECT r = { (i32)c->x, (i32)c->y, (i32)(c->x + c->w), (i32)(c->y + c->h) };
                u32 flags = 0x20 | 4 | 0x800; /* singleline | vcenter | noprefix */
                if (c->align == 1) flags |= 1;
                else if (c->align == 2) flags |= 2;
                DrawTextW(hdc, wtext, n, &r, flags);
                SelectObject(hdc, old); DeleteObject(font);
            }
        } else if (c->op == 4 && c->len >= 8) {
            u64 hicon = 0;
            for (int i = 0; i < 8; i++) hicon |= ((u64)payload[i]) << (8 * i);
            DrawIconEx(hdc, (i32)c->x, (i32)c->y, (HICON)(usize)hicon, (i32)c->w, (i32)c->h, 0, NULL, 3);
        }
        at = next;
    }
    ReleaseDC(hwnd, hdc);
}

/* ---------------------------------------------------------------- window enumeration */
typedef struct { HWND hwnd; u16 title[128]; int minimized; } WinInfo;
static WinInfo wins[64]; static int wins_n;
static BOOL WINAPI enum_win_cb(HWND h, LPARAM l) {
    (void)l;
    if (wins_n >= 64) return 1;
    if (!IsWindowVisible(h)) return 1;
    i32 ex = GetWindowLongW(h, -20);
    if (ex & 0x00000080) return 1;       /* WS_EX_TOOLWINDOW */
    if (ex & 0x08000000) return 1;       /* WS_EX_NOACTIVATE */
    if (!(ex & 0x00040000) && GetWindow(h, 4)) return 1;
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId()) return 1;
    u32 cloaked = 0;
    if (DwmGetWindowAttribute(h, 14, &cloaked, 4) >= 0 && cloaked) return 1;
    if (GetWindowTextW(h, wins[wins_n].title, 128) <= 0) return 1;
    wins[wins_n].hwnd = h;
    wins[wins_n].minimized = IsIconic(h) ? 1 : 0;
    wins_n++;
    return 1;
}
int sn_windows_refresh(void) { wins_n = 0; EnumWindows(enum_win_cb, 0); return wins_n; }
u64 sn_window_hwnd(int i) { return (i >= 0 && i < wins_n) ? (u64)(usize)wins[i].hwnd : 0; }
u64 sn_window_title(int i, u16 *buf, usize cap) {
    if (i < 0 || i >= wins_n || cap == 0) return 0;
    usize n = 0;
    while (wins[i].title[n] && n < cap - 1) { buf[n] = wins[i].title[n]; n++; }
    buf[n] = 0;
    return (u64)n;
}
int sn_window_minimized(int i) { return (i >= 0 && i < wins_n) ? wins[i].minimized : 0; }
void sn_window_activate(int i) {
    if (i < 0 || i >= wins_n) return;
    HWND h = wins[i].hwnd;
    if (GetForegroundWindow() == h) { ShowWindow(h, 6); return; }
    if (IsIconic(h)) ShowWindow(h, 9);
    SetForegroundWindow(h);
}
HICON sn_window_icon(int i) {
    if (i < 0 || i >= wins_n) return 0;
    HWND h = wins[i].hwnd;
    HICON ic = (HICON)(usize)SendMessageW(h, 0x007F, 0, 1);
    if (!ic) ic = (HICON)(usize)SendMessageW(h, 0x007F, 0, 0);
    if (!ic) ic = (HICON)(usize)(i64)GetWindowLongW(h, -14);
    return ic;
}
void sn_shell_launch(const u16 *target) { ShellExecuteW(NULL, (const u16 *)u"open", target, NULL, NULL, 5); }

/* ---------------------------------------------------------------- tray */
typedef struct {
    u32 cbSize; HWND hWnd; u32 uID, uFlags, uCallbackMessage; HICON hIcon;
    u16 szTip[128]; u32 dwState, dwStateMask; u16 szInfo[256]; u32 uVersion;
    u16 szInfoTitle[64]; u32 dwInfoFlags; GUID guidItem; HICON hBalloonIcon;
} NotifyIconData;
static NotifyIconData nid;
int sn_tray_add(HWND hwnd, u32 callback, const u16 *tip) {
    nid.cbSize = sizeof(nid); nid.hWnd = hwnd; nid.uID = 1; nid.uFlags = 1 | 2 | 4;
    nid.uCallbackMessage = callback;
    nid.hIcon = LoadIconW(NULL, (LPCWSTR)(usize)32512);
    for (int i = 0; i < 127 && tip[i]; i++) nid.szTip[i] = tip[i];
    nid.szTip[127] = 0;
    return Shell_NotifyIconW(0, &nid) ? 1 : 0;
}
int sn_tray_remove(void) { return Shell_NotifyIconW(2, &nid) ? 1 : 0; }
int sn_tray_menu(HWND hwnd) {
    POINT p; GetCursorPos(&p);
    SetForegroundWindow(hwnd);
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, 0, 1, (const u16 *)u"Show Smooth Next");
    AppendMenuW(m, 0, 2, (const u16 *)u"Restore taskbar");
    AppendMenuW(m, 0, 3, (const u16 *)u"Quit");
    i32 r = TrackPopupMenu(m, 0x0100 | 0x0002, p.x, p.y, 0, hwnd, NULL);
    DestroyMenu(m);
    return r;
}

/* ---------------------------------------------------------------- taskbar */
u64 sn_abm(DWORD op, u64 hwnd, u64 lparam) {
    struct { u32 cbSize; u64 hWnd; u32 uCallbackMessage, uEdge; RECT rc; i64 lParam; } d;
    d.cbSize = sizeof(d); d.hWnd = hwnd; d.uCallbackMessage = 0; d.uEdge = 0;
    d.rc.left = d.rc.top = d.rc.right = d.rc.bottom = 0; d.lParam = (i64)lparam;
    return SHAppBarMessage(op, &d);
}
static u64 bar_list[32]; static int bar_count = 0;
int sn_find_bars(void) {
    int n = 0;
    HWND h = NULL;
    const u16 c1[] = { 'S','h','e','l','l','_','T','r','a','y','W','n','d',0 };
    const u16 c2[] = { 'S','h','e','l','l','_','S','e','c','o','n','d','a','r','y','T','r','a','y','W','n','d',0 };
    while ((h = FindWindowExW(NULL, h, c1, NULL)) != NULL && n < 32) bar_list[n++] = (u64)(usize)h;
    h = NULL;
    while ((h = FindWindowExW(NULL, h, c2, NULL)) != NULL && n < 32) bar_list[n++] = (u64)(usize)h;
    bar_count = n;
    return n;
}
u64 sn_bar_at(int i) { return (i >= 0 && i < bar_count) ? bar_list[i] : 0; }
void sn_show_bar(u64 h, int show) { ShowWindowAsync((HWND)(usize)h, show ? 8 : 0); }
int sn_bar_visible(u64 h) { return IsWindowVisible((HWND)(usize)h) ? 1 : 0; }

/* ---------------------------------------------------------------- single instance */
static HANDLE instance_mutex = 0;
int sn_single_instance(void) {
    const u16 name[] = { 'L','o','c','a','l','\\','S','m','o','o','t','h','N','e','x','t','S','i','n','g','l','e','I','n','s','t','a','n','c','e',0 };
    HANDLE m = CreateMutexW(NULL, 0, name);
    if (!m) return 0;
    if (GetLastError() == 183) { CloseHandle(m); return 0; }
    instance_mutex = m;
    return 1;
}
int sn_try_single_instance(void) { return sn_single_instance(); }
int sn_instance_running(void) {
    extern HANDLE WINAPI OpenMutexW(DWORD, BOOL, LPCWSTR);
    const u16 name[] = { 'L','o','c','a','l','\\','S','m','o','o','t','h','N','e','x','t','S','i','n','g','l','e','I','n','s','t','a','n','c','e',0 };
    HANDLE h = OpenMutexW(0x00100000, 0, name);
    if (!h) return 0;
    CloseHandle(h);
    return 1;
}
int sn_locale(u16 *buf, usize cap) {
    extern int WINAPI GetUserDefaultLocaleName(u16 *, int);
    int n = GetUserDefaultLocaleName(buf, (int)cap);
    return n > 0 ? n : 0;
}

/* ---------------------------------------------------------------- processes */
int sn_pid(void) { return (int)GetCurrentProcessId(); }
void sn_sleep(u32 ms) { Sleep(ms); }
int sn_wait_exit(int pid) {
    HANDLE h = OpenProcess(0x00101000, 0, (DWORD)pid);
    if (!h) return 1;
    WaitForSingleObject(h, 0xFFFFFFFF);
    CloseHandle(h);
    return 1;
}
int sn_proc_alive(int pid) {
    HANDLE h = OpenProcess(0x00100000, 0, (DWORD)pid);
    if (!h) return 0;
    DWORD r = WaitForSingleObject(h, 0);
    CloseHandle(h);
    return r == 0x102 ? 0 : 1;
}
static int spawn_line(const u16 *app, u16 *cmdline, u32 flags) {
    u8 si[104]; for (int i = 0; i < 104; i++) si[i] = 0;
    *(u32 *)si = 104;
    u8 pi[24]; for (int i = 0; i < 24; i++) pi[i] = 0;
    BOOL ok = CreateProcessW(app, cmdline, NULL, NULL, 0, flags, NULL, NULL, si, pi);
    if (!ok) return 0;
    HANDLE hp = *(HANDLE *)pi, ht = *(HANDLE *)(pi + 8);
    if (hp) CloseHandle(hp);
    if (ht) CloseHandle(ht);
    return 1;
}
int sn_spawn(const u16 *path, const u16 *args, int hidden) {
    u16 line[1024]; int n = 0;
    line[n++] = '"';
    for (int i = 0; path[i] && n < 1000; i++) line[n++] = path[i];
    line[n++] = '"'; line[n++] = ' ';
    for (int i = 0; args && args[i] && n < 1020; i++) line[n++] = args[i];
    line[n] = 0;
    return spawn_line(path, line, 0x00000008u | 0x00000200u | (hidden ? 0x08000000u : 0u));
}
int sn_shell_cmd(const u16 *line) {
    u16 buf[1024]; int n = 0;
    for (int i = 0; line[i] && n < 1022; i++) buf[n++] = line[i];
    buf[n] = 0;
    return spawn_line(NULL, buf, 0x08000000u);
}

/* ---------------------------------------------------------------- install */
int sn_make_shortcut(const u16 *lnk, const u16 *target, const u16 *desc, const u16 *args) {
    CoInitializeEx(NULL, 2);
    void *link = 0;
    if (CoCreateInstance(&CLSID_ShellLink, NULL, 23, &IID_IShellLinkW, &link) < 0 || !link) return 0;
    typedef i32 (WINAPI *setstr_t)(void *, const u16 *);
    ((setstr_t)V(link)[20])(link, target);
    if (desc) ((setstr_t)V(link)[7])(link, desc);
    if (args) ((setstr_t)V(link)[11])(link, args);
    void *pf = 0;
    typedef i32 (WINAPI *qi_t)(void *, const GUID *, void **);
    i32 ok = 0;
    if (((qi_t)V(link)[0])(link, &IID_IPersistFile, &pf) >= 0 && pf) {
        typedef i32 (WINAPI *save_t)(void *, const u16 *, BOOL);
        ok = ((save_t)V(pf)[6])(pf, lnk, 1) >= 0;
        REL(pf);
    }
    REL(link);
    return ok ? 1 : 0;
}
int sn_reg_set(const u16 *subkey, const u16 *name, const u16 *value) {
    HANDLE h = 0;
    if (RegCreateKeyExW(HKCU, subkey, 0, NULL, 0, 0x0006, NULL, &h, NULL) != 0 || !h) return 0;
    u32 bytes = 0; while (value[bytes]) bytes++; bytes = (bytes + 1) * 2;
    i32 r = RegSetValueExW(h, name, 0, 1, (const u8 *)value, bytes);
    RegCloseKey(h);
    return r == 0 ? 1 : 0;
}
int sn_reg_set_u32(const u16 *subkey, const u16 *name, u32 value) {
    HANDLE h = 0;
    if (RegCreateKeyExW(HKCU, subkey, 0, NULL, 0, 0x0006, NULL, &h, NULL) != 0 || !h) return 0;
    i32 r = RegSetValueExW(h, name, 0, 4, (const u8 *)&value, 4);
    RegCloseKey(h);
    return r == 0 ? 1 : 0;
}
int sn_reg_delete(const u16 *subkey, const u16 *name) {
    HANDLE h = 0;
    if (RegOpenKeyExW(HKCU, subkey, 0, 0x0002, &h) != 0 || !h) return 1;
    RegDeleteValueW(h, name);
    RegCloseKey(h);
    return 1;
}
int sn_reg_delete_tree(const u16 *subkey) {
    RegDeleteTreeW(HKCU, subkey);
    return 1;
}

/* ---------------------------------------------------------------- audio */
static void *audio_volume(void) {
    CoInitializeEx(NULL, 2);
    void *en = 0;
    if (CoCreateInstance(&CLSID_MMDeviceEnumerator, NULL, 23, &IID_IMMDeviceEnumerator, &en) < 0 || !en) return 0;
    void *dev = 0;
    typedef i32 (WINAPI *ga_t)(void *, u32, u32, void **);
    i32 hr = ((ga_t)V(en)[4])(en, 0, 0, &dev);
    REL(en);
    if (hr < 0 || !dev) return 0;
    void *vol = 0;
    typedef i32 (WINAPI *act_t)(void *, const GUID *, u32, void *, void **);
    hr = ((act_t)V(dev)[3])(dev, &IID_IAudioEndpointVolume, 23, NULL, &vol);
    REL(dev);
    if (hr < 0 || !vol) return 0;
    return vol;
}
int sn_audio_state_packed(void) {
    void *v = audio_volume();
    if (!v) return 0;
    float level = 0.0f; BOOL m = 0;
    typedef i32 (WINAPI *gf_t)(void *, float *);
    typedef i32 (WINAPI *gb_t)(void *, BOOL *);
    i32 hr = ((gf_t)V(v)[9])(v, &level);
    i32 hr2 = ((gb_t)V(v)[15])(v, &m);
    REL(v);
    if (hr < 0) return 0;
    int pct = (int)(level * 100.0f + 0.5f);
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    int muted = (hr2 >= 0 && m) ? 1 : 0;
    return (pct + 1) | (muted << 8);
}
int sn_audio_set(int pct, int muted) {
    void *v = audio_volume();
    if (!v) return 0;
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    float level = (float)pct / 100.0f;
    typedef i32 (WINAPI *sf_t)(void *, float, void *);
    typedef i32 (WINAPI *sb_t)(void *, BOOL, void *);
    ((sf_t)V(v)[7])(v, level, NULL);
    ((sb_t)V(v)[14])(v, (BOOL)(muted != 0), NULL);
    REL(v);
    return 1;
}

/* ---------------------------------------------------------------- network / power */
int sn_net_state(void) {
    u32 f = 0;
    return InternetGetConnectedState(&f, 0) ? 1 : 0;
}
int sn_power_packed(void) {
    u8 s[12]; for (int i = 0; i < 12; i++) s[i] = 0;
    if (!GetSystemPowerStatus(s)) return 0;
    u8 ac = s[0], flag = s[1], pct = s[2];
    int enc = 1; /* available */
    if (pct <= 100) enc |= (pct + 1) << 8;
    if ((flag & 128) == 0 && flag != 255) enc |= 1 << 16; /* battery present */
    if ((flag & 8) != 0) enc |= 1 << 17;                  /* charging */
    if (ac == 1) enc |= 1 << 18;                          /* plugged in */
    return enc;
}

/* ---------------------------------------------------------------- layout helpers */
int sn_dpi(HWND hwnd) {
    HMODULE u = GetModuleHandleW((const u16 *)u"user32.dll");
    if (u) {
        typedef u32 (WINAPI *gw_t)(HWND);
        gw_t f = (gw_t)GetProcAddress(u, "GetDpiForWindow");
        if (f && hwnd) { u32 d = f(hwnd); if (d) return (int)d; }
    }
    return (int)GetDpiForSystem();
}
u64 sn_monitor_packed(HWND hwnd) {
    struct { u32 cbSize; RECT mon; RECT work; u32 flags; } mi;
    mi.cbSize = sizeof(mi);
    HANDLE mon = MonitorFromWindow(hwnd, 1);
    extern BOOL WINAPI GetMonitorInfoW(HANDLE, void *);
    RECT r;
    if (GetMonitorInfoW(mon, &mi)) r = mi.work;
    else { r.left = 0; r.top = 0; r.right = GetSystemMetrics(0); r.bottom = GetSystemMetrics(1); }
    u64 enc = (u64)(u16)(r.left + 32768) | ((u64)(u16)(r.top + 32768) << 16) | ((u64)(u16)(r.right + 32768) << 32) | ((u64)(u16)(r.bottom + 32768) << 48);
    return enc;
}
u64 sn_cursor_client(HWND hwnd) {
    POINT p; GetCursorPos(&p);
    if (hwnd) ScreenToClient(hwnd, &p);
    return ((u64)(u32)p.x << 32) | (u32)p.y;
}

/* Blood cannot take the address of one of its own buffers; this returns the address
 * of a UTF-16 buffer Blood lent it. Nothing is stored: the caller keeps it alive. */
u64 smooth_next_wide_addr(const u16 *text) { return (u64)(usize)text; }
