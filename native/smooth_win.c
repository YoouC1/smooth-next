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
extern void *memcpy(void *, const void *, unsigned long long);
extern void *memset(void *, int, unsigned long long);
extern char *strstr(const char *, const char *);
extern char *strchr(const char *, int);

typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef int32_t i32;
typedef int64_t i64; typedef uint64_t u64; typedef uintptr_t usize;
typedef void *HANDLE; typedef void *HWND; typedef void *HDC; typedef void *HICON; typedef void *HMODULE;
typedef void *HINSTANCE; typedef void *HGDIOBJ; typedef void *HBITMAP; typedef void *HRGN; typedef void *HMENU;
typedef i32 BOOL; typedef u32 DWORD; typedef u16 WORD; typedef i64 LPARAM; typedef u64 WPARAM; typedef i64 LRESULT;
typedef const u16 *LPCWSTR; typedef u16 *LPWSTR; typedef const char *LPCSTR;
#define WINAPI __stdcall

typedef struct { i32 left, top, right, bottom; } RECT;

typedef struct { void *hwnd; u32 message; u64 wParam; i64 lParam; u32 time; i32 x, y; u32 priv; } MSG;
extern void *WINAPI CreateWindowExW(u32, LPCWSTR, LPCWSTR, u32, i32, i32, i32, i32, HANDLE, HANDLE, HINSTANCE, void *);
extern i32 WINAPI GetMessageW(MSG *, HANDLE, u32, u32);
extern i32 WINAPI TranslateMessage(const MSG *);
extern i64 WINAPI DispatchMessageW(const MSG *);
extern i32 WINAPI DestroyWindow(HANDLE);
extern i32 WINAPI SetWindowTextW(HANDLE, LPCWSTR);
extern i32 WINAPI DeleteDC(HDC);
extern i32 WINAPI ReleaseDC(HANDLE, HDC);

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
extern void *WINAPI LocalAlloc(u32, usize);
extern void *WINAPI LocalFree(void *);
extern DWORD WINAPI GetLastError(void);
extern HANDLE WINAPI CreateMutexW(void *, BOOL, LPCWSTR);
extern i32 WINAPI MultiByteToWideChar(u32, DWORD, const char *, i32, u16 *, i32);
extern BOOL WINAPI CreateProcessW(LPCWSTR, LPWSTR, void *, void *, BOOL, DWORD, void *, LPCWSTR, void *, void *);

extern HWND WINAPI FindWindowW(LPCWSTR, LPCWSTR);
extern HWND WINAPI FindWindowExW(HWND, HWND, LPCWSTR, LPCWSTR);
extern u32 WINAPI RegisterWindowMessageW(LPCWSTR);
extern BOOL WINAPI PostMessageW(HWND, u32, WPARAM, LPARAM);
extern LRESULT WINAPI SendMessageW(HWND, u32, WPARAM, LPARAM);
extern LRESULT WINAPI SendMessageTimeoutW(HWND, u32, WPARAM, LPARAM, u32, u32, usize *);
extern HANDLE WINAPI CreateThread(void *, usize, u32 (WINAPI *)(void *), void *, u32, u32 *);
extern BOOL WINAPI PostThreadMessageW(u32, u32, WPARAM, LPARAM);
extern i32 WINAPI SwitchToThisWindow(HWND, BOOL);
extern i32 WINAPI SetThreadPriority(HANDLE, i32);
extern HANDLE WINAPI GetCurrentThread(void);
extern i32 WINAPI GetApplicationUserModelId(HANDLE, u32 *, LPWSTR);
extern u32 WINAPI GetFileAttributesW(LPCWSTR);
extern HANDLE WINAPI GlobalAlloc(u32, usize);
extern HANDLE WINAPI GlobalFree(HANDLE);
extern HWND WINAPI GetLastActivePopup(HWND);
extern BOOL WINAPI IsWindow(HWND);
extern i32 WINAPI SetWindowRgn(HWND, HRGN, BOOL);
extern DWORD WINAPI GetCurrentThreadId(void);
extern DWORD WINAPI GetEnvironmentVariableW(LPCWSTR, LPWSTR, DWORD);
extern DWORD WINAPI SearchPathW(LPCWSTR, LPCWSTR, LPCWSTR, DWORD, LPWSTR, LPWSTR *);
typedef struct { HANDLE hIcon; i32 iIcon; u32 dwAttributes; u16 szDisplayName[260]; u16 szTypeName[80]; } SHFILEINFOW;
extern usize WINAPI SHGetFileInfoW(LPCWSTR, u32, SHFILEINFOW *, u32, u32);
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

/* extra Win32 surface used by Milestone 3 */
extern HANDLE WINAPI CreateFileA(const char *, DWORD, DWORD, void *, DWORD, DWORD, HANDLE);
extern BOOL WINAPI WriteFile(HANDLE, const void *, DWORD, DWORD *, void *);
extern HDC WINAPI CreateCompatibleDC(HDC);
extern BOOL WINAPI DeleteDC(HDC);
extern HBITMAP WINAPI CreateDIBSection(HDC, const void *, u32, void **, HANDLE, DWORD);
extern BOOL WINAPI UpdateLayeredWindow(HWND, HDC, POINT *, void *, HDC, POINT *, u32, const void *, DWORD);
extern u64 WINAPI GetClassLongPtrW(HWND, i32);
extern BOOL WINAPI QueryFullProcessImageNameW(HANDLE, DWORD, LPWSTR, DWORD *);
extern BOOL WINAPI RegisterShellHookWindow(HWND);
extern BOOL WINAPI DeregisterShellHookWindow(HWND);
extern HANDLE WINAPI SetWinEventHook(u32, u32, HMODULE, void *, u32, u32, u32);
extern BOOL WINAPI UnhookWinEvent(HANDLE);
extern BOOL WINAPI EnumDisplayMonitors(HDC, const RECT *, BOOL (WINAPI *)(HANDLE, HDC, RECT *, i64), i64);
extern i32 WINAPI SHQueryUserNotificationState(u32 *);
extern i32 WINAPI DwmGetColorizationColor(u32 *, BOOL *);
extern BOOL WINAPI SystemParametersInfoW(u32, u32, void *, u32);
extern BOOL WINAPI GetProcessTimes(HANDLE, void *, void *, void *, void *);
extern BOOL WINAPI TerminateProcess(HANDLE, u32);
extern i32 WINAPI GetMonitorInfoW(HANDLE, void *);
extern i32 WINAPI GetAdaptersInfo(void *, u32 *);
extern i32 WINAPI RegQueryValueExW(HANDLE, LPCWSTR, u32 *, u32 *, u8 *, u32 *);
extern BOOL WINAPI RemoveDirectoryW(LPCWSTR);
extern BOOL WINAPI TrackMouseEvent(void *);
extern i32 WINAPI GetClassNameW(HANDLE, u16 *, i32);
extern u64 WINAPI LoadLibraryW(LPCWSTR);
extern i64 WINAPI GetWindowLongPtrW(HANDLE, i32);
extern i64 WINAPI SetWindowLongPtrW(HANDLE, i32, i64);
extern BOOL WINAPI SetWindowPos(HANDLE, HANDLE, i32, i32, i32, i32, u32);
extern i32 WINAPI GetAsyncKeyState(i32);
extern i32 WINAPI RegOpenKeyExW(HANDLE, LPCWSTR, u32, u32, HANDLE *);
extern i32 WINAPI RegCloseKey(HANDLE);
extern i32 WINAPI RegDeleteValueW(HANDLE, LPCWSTR);
extern i32 WINAPI RegDeleteTreeW(HANDLE, LPCWSTR);
extern i32 WINAPI DwmSetWindowAttribute(HANDLE, u32, const void *, u32);
extern BOOL WINAPI GetWindowRect(HANDLE, RECT *);
extern HANDLE WINAPI MonitorFromWindow(HANDLE, u32);
extern u32 WINAPI GetWindowThreadProcessId(HANDLE, u32 *);
extern i32 WINAPI RegisterShellHookWindow(HANDLE);
extern u32 WINAPI RegisterWindowMessageW(LPCWSTR);
extern HANDLE WINAPI SetWinEventHook(u32, u32, HANDLE, void *, u32, u32, u32);
extern i32 WINAPI UnhookWinEvent(HANDLE);
extern u64 WINAPI SetTimer(HANDLE, u64, u32, u64);
extern i32 WINAPI KillTimer(HANDLE, u64);
extern i32 WINAPI ShowWindowAsync(HANDLE, i32);
extern HANDLE WINAPI LoadCursorW(HANDLE, LPCWSTR);
extern u16 WINAPI RegisterClassExW(const void *);
extern i64 WINAPI DefWindowProcW(HANDLE, u32, u64, i64);
extern void WINAPI PostQuitMessage(i32);
extern i32 WINAPI SelectClipRgn(HDC, HANDLE);
extern i32 WINAPI IsWindow(HANDLE);
extern void *WINAPI FindFirstFileW(const u16 *, void *);
extern i32 WINAPI FindNextFileW(void *, void *);
extern i32 WINAPI FindClose(void *);
extern u32 WINAPI GetEnvironmentVariableW(LPCWSTR, u16 *, u32);
int sn_wait_exit_code(int pid);
extern i32 WINAPI PrivateExtractIconsW(const u16 *, i32, i32, i32, HICON *, u32 *, u32, u32);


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
static const GUID IID_IUnknown = {0x00000000,0x0000,0x0000,{0xc0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};
static const GUID IID_IInspectable = {0xaf86e2e0,0xb12d,0x4c6a,{0x9c,0x5a,0xd7,0xaa,0x65,0x10,0x1e,0x90}};
static const GUID IID_IGraphicsEffect = {0xcb51c0ce,0x8fe6,0x4636,{0xb2,0x02,0x86,0x1f,0xaa,0x07,0xd8,0xf3}};
static const GUID IID_IGraphicsEffectSource = {0x2d8f9ddc,0x4339,0x4eb9,{0x92,0x16,0xf9,0xde,0xb7,0x56,0x58,0xa2}};
static const GUID IID_IGraphicsEffectD2D1Interop = {0x2fc57384,0xa068,0x44d7,{0xa3,0x31,0x30,0x98,0x2f,0xcf,0x71,0x77}};
static const GUID IID_IPropertyValueStatics = {0x629bdbc8,0xd932,0x4ff4,{0x96,0xb9,0x8d,0x96,0xc5,0xc1,0xe8,0x58}};
static const GUID CLSID_D2D1Saturation = {0x5cb2d9cf,0x327d,0x459f,{0xa0,0xce,0x40,0xc0,0xb2,0x08,0x6b,0xf7}};
static const GUID IID_ICompositionEffectSourceParameterFactory = {0xb3d9f276,0xaba3,0x4724,{0xac,0xf3,0xd0,0x39,0x74,0x64,0xdb,0x1c}};
static const GUID IID_ICompositionBrush = {0xab0d7608,0x30c0,0x40e9,{0xb5,0x68,0xb6,0x0a,0x6b,0xd1,0xfb,0x46}};
static const GUID IID_ICompositor6 = {0x7a38b2bd,0xcec8,0x4eeb,{0x83,0x0f,0xd8,0xd0,0x7a,0xed,0xeb,0xc3}};
static const GUID IID_ICompositionEffectBrush = {0xbf7f795e,0x83cc,0x44bf,{0xa4,0x47,0x3e,0x3c,0x07,0x17,0x89,0xec}};


/* ---------------------------------------------------------------- events */
typedef struct { u64 code, a, b, c; } Event;
#define EVQ 128
/* UI/window events: the window procedure and the event loop both run on the UI
 * thread, so this ring needs no lock at all. */
static Event evq_ui[EVQ]; static u32 ev_ui_head, ev_ui_tail;
/* Low-level keyboard hook: one producer (the dedicated hook thread) and one
 * consumer (the UI thread). Head and tail are the only shared words and move
 * with acquire/release atomics, so the hook callback never spins or waits. */
static Event evq_hk[EVQ]; static volatile u32 ev_hk_head, ev_hk_tail;
static u64 stat_wake = 0, stat_paint = 0;
void sn_event_push(u64 code, u64 a, u64 b, u64 c) {
    stat_wake++;
    u32 next = (ev_ui_head + 1) % EVQ;
    if (next == ev_ui_tail) return;
    evq_ui[ev_ui_head].code = code; evq_ui[ev_ui_head].a = a; evq_ui[ev_ui_head].b = b; evq_ui[ev_ui_head].c = c;
    ev_ui_head = next;
}
static void sn_hook_push(u64 code, u64 a, u64 b, u64 c) {
    stat_wake++;
    u32 head = __atomic_load_n(&ev_hk_head, __ATOMIC_RELAXED);
    u32 next = (head + 1) % EVQ;
    u32 tail = __atomic_load_n(&ev_hk_tail, __ATOMIC_ACQUIRE);
    if (next == tail) return;
    evq_hk[head].code = code; evq_hk[head].a = a; evq_hk[head].b = b; evq_hk[head].c = c;
    __atomic_store_n(&ev_hk_head, next, __ATOMIC_RELEASE);
}
static Event last_ev;
int sn_event_pop(void) {
    if (ev_ui_head != ev_ui_tail) {
        last_ev = evq_ui[ev_ui_tail];
        ev_ui_tail = (ev_ui_tail + 1) % EVQ;
        return 1;
    }
    u32 tail = __atomic_load_n(&ev_hk_tail, __ATOMIC_RELAXED);
    u32 head = __atomic_load_n(&ev_hk_head, __ATOMIC_ACQUIRE);
    if (tail == head) return 0;
    last_ev = evq_hk[tail];
    __atomic_store_n(&ev_hk_tail, (tail + 1) % EVQ, __ATOMIC_RELEASE);
    return 1;
}
u64 sn_event_code(void) { return last_ev.code; }
/* ---------------------------------------------------------------- scene shapes / hit test */
typedef struct {
    HWND hwnd;
    int radius, pad;
    int bar_x, bar_y, bar_w, bar_h;
    int fly_y, fly_h;
} SceneShape;
static SceneShape scene_shapes[32];
static SceneShape *scene_shape_for(HWND hwnd, int create) {
    for (int i = 0; i < 32; i++) {
        if (scene_shapes[i].hwnd == hwnd) return &scene_shapes[i];
    }
    if (!create) return NULL;
    for (int i = 0; i < 32; i++) {
        if (!scene_shapes[i].hwnd) {
            memset(&scene_shapes[i], 0, sizeof(scene_shapes[i]));
            scene_shapes[i].hwnd = hwnd;
            return &scene_shapes[i];
        }
    }
    return NULL;
}
int sn_scene_hit(HWND hwnd, i64 lp) {
    SceneShape *sh = scene_shape_for(hwnd, 0);
    if (!sh) return 1;
    POINT pt; pt.x = (i32)(int16_t)(lp & 0xFFFF); pt.y = (i32)(int16_t)((lp >> 16) & 0xFFFF);
    ScreenToClient(hwnd, &pt);
    i32 x = pt.x; i32 y = pt.y;
    if (sh->bar_w > 0 && x >= sh->bar_x && x < sh->bar_x + sh->bar_w && y >= sh->bar_y && y < sh->bar_y + sh->bar_h) return 1;
    if (sh->fly_h > 0 && x >= sh->bar_x && x < sh->bar_x + sh->bar_w && y >= sh->fly_y && y < sh->fly_y + sh->fly_h) return 1;
    return 0;
}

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
static float rd_f(const u8 *p) {
    u32 u = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
    union { u32 u; float f; } v; v.u = u; return v.f;
}

/* ---------------------------------------------------------------- debug log */
/* Best-effort file log next to the executable; never a message box. */
static void sn_log_text(const char *text) {
    HANDLE f = CreateFileA("smooth-next-debug.log", 4, 3, NULL, 4, 0x80, NULL);
    if (f == (HANDLE)(i64)-1) return;
    DWORD n = 0;
    while (text[n]) n++;
    DWORD w = 0;
    WriteFile(f, text, n, &w, NULL);
    CloseHandle(f);
}
static void sn_log_hr(const char *what, i32 hr) {
    (void)what; (void)hr;
    sn_log_text("smooth-next: graphics fallback\n");
}

/* ---------------------------------------------------------------- Windows.UI.Composition (WinRT) */
typedef struct { float width, height; } WfSize;
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { float x, y; } Vec2;

static const GUID IID_ICompositor = {0xb403ca50,0x7f8c,0x4e83,{0x98,0x5f,0xcc,0x45,0x06,0x00,0x36,0xd8}};
static const GUID IID_ICompositor2 = {0x735081dc,0x5e24,0x45da,{0xa3,0x8f,0xe3,0x2c,0xc3,0x49,0xa9,0xa0}};
static const GUID IID_ICompositor3 = {0xc9dd8ef0,0x6eb1,0x4e3c,{0xa6,0x58,0x67,0x5d,0x9c,0x64,0xd4,0xab}};
static const GUID IID_ICompositor4 = {0xae47e78a,0x7910,0x4425,{0xa4,0x82,0xa0,0x5b,0x75,0x8a,0xdc,0xe9}};
static const GUID IID_ICompositor5 = {0x48ea31ad,0x7fcd,0x4076,{0xa7,0x9c,0x90,0xcc,0x4b,0x85,0x2c,0x9b}};
static const GUID IID_ICompositionTarget = {0xa1bea8ba,0xd726,0x4663,{0x81,0x29,0x6b,0x5e,0x79,0x27,0xff,0xa6}};
static const GUID IID_IVisual = {0x117e202d,0xa859,0x4c89,{0x87,0x3b,0xc2,0xaa,0x56,0x67,0x88,0xe3}};
static const GUID IID_ISpriteVisual = {0x08e05581,0x1ad1,0x4f97,{0x97,0x57,0x40,0x2d,0x76,0xe4,0x23,0x3b}};
static const GUID IID_ISpriteVisual2 = {0x588c9664,0x997a,0x4850,{0x91,0xfe,0x53,0xcb,0x58,0xf8,0x1c,0xe9}};
static const GUID IID_IContainerVisual = {0x02f6bc74,0xed20,0x4773,{0xaf,0xe6,0xd4,0x9b,0x4a,0x93,0xdb,0x32}};
static const GUID IID_ICompositionSurfaceBrush = {0xad016d79,0x1e4c,0x4c0d,{0x9c,0x29,0x83,0x33,0x8c,0x87,0xc1,0x62}};
static const GUID IID_ICompositionDrawingSurface = {0xa166c300,0xfad0,0x4d11,{0x9e,0x67,0xe4,0x33,0x16,0x2f,0xf4,0x9e}};
static const GUID IID_ICompositionGraphicsDevice = {0xfb22c6e1,0x80a2,0x4667,{0x99,0x36,0xdb,0xea,0xf6,0xee,0xfe,0x95}};
static const GUID IID_ICompositionDrawingSurfaceInterop = {0xfd04e6e3,0xfe0c,0x4c3c,{0xab,0x19,0xa0,0x76,0x01,0xa5,0x76,0xee}};
static const GUID IID_ICompositorInterop = {0x25297d5c,0x3ad4,0x4c9c,{0xb5,0xcf,0xe3,0x6a,0x38,0x51,0x23,0x30}};
static const GUID IID_ICompositorDesktopInterop = {0x29e691fa,0x4567,0x4dca,{0xb3,0x19,0xd0,0xf2,0x07,0xeb,0x68,0x07}};
static const GUID IID_IDesktopWindowTarget = {0x6329d6ca,0x3366,0x490e,{0x9d,0xb3,0x25,0x31,0x29,0x29,0xac,0x51}};
static const GUID IID_ID2D1DeviceContext = {0xe8f7fe7a,0x191c,0x466d,{0xad,0x95,0x97,0x56,0x78,0xbd,0xa9,0x98}};
static const GUID IID_ICompositionGraphicsDeviceInterop = {0xa116ff71,0xf8bf,0x4c8a,{0x9c,0x98,0x70,0x77,0x9a,0x32,0xa9,0xc8}};
static const GUID IID_ICompositionGradientBrush = {0x1d9709e0,0xffc6,0x4c0e,{0xa9,0xab,0x34,0x14,0x4d,0x4c,0x90,0x98}};
static const GUID IID_ICompositionLinearGradientBrush = {0x983bc519,0xa9db,0x413c,{0xa2,0xd8,0x2a,0x90,0x56,0xfc,0x52,0x5e}};
static const GUID IID_IShapeVisual = {0xf2bd13c3,0xba7e,0x4b0f,{0x91,0x26,0xff,0xb7,0x53,0x6b,0x81,0x76}};
static const GUID IID_ICompositionSpriteShape = {0x401b61bb,0x0007,0x4363,{0xb1,0xf3,0x6b,0xcc,0x00,0x3f,0xb8,0x3e}};
static const GUID IID_ICompositionRoundedRectangleGeometry = {0x8770c822,0x1d50,0x4b8b,{0xb0,0x13,0x7c,0x9a,0x0e,0x46,0x93,0x5f}};
typedef struct { u8 A, R, G, B; } WfColor;
static int glass_dark = 1;

static int rt_ready = 0;
static int (WINAPI *pRoInitialize)(i32) = NULL;
static i32 (WINAPI *pWindowsCreateString)(const u16 *, u32, void **) = NULL;
static i32 (WINAPI *pRoActivateInstance)(void *, void **) = NULL;
static i32 (WINAPI *pRoGetActivationFactory)(void *, const GUID *, void **) = NULL;
static i32 (WINAPI *pWindowsDeleteString)(void *) = NULL;
static i32 (WINAPI *pCreateDispatcherQueueController)(u32, void *, void **) = NULL;

static int winrt_init(void) {
    if (rt_ready) return 1;
    HMODULE cb = (HMODULE)(usize)LoadLibraryW((const u16 *)u"combase.dll");
    if (!cb) return 0;
    pRoInitialize = (int (WINAPI *)(i32))GetProcAddress(cb, "RoInitialize");
    pWindowsCreateString = (i32 (WINAPI *)(const u16 *, u32, void **))GetProcAddress(cb, "WindowsCreateString");
    pRoActivateInstance = (i32 (WINAPI *)(void *, void **))GetProcAddress(cb, "RoActivateInstance");
    pRoGetActivationFactory = (i32 (WINAPI *)(void *, const GUID *, void **))GetProcAddress(cb, "RoGetActivationFactory");
    pWindowsDeleteString = (i32 (WINAPI *)(void *))GetProcAddress(cb, "WindowsDeleteString");
    pCreateDispatcherQueueController = (i32 (WINAPI *)(u32, void *, void **))GetProcAddress(cb, "CreateDispatcherQueueController");
    if (!pRoInitialize || !pWindowsCreateString || !pRoActivateInstance) return 0;
    pRoInitialize(0);
    HMODULE cmx = (HMODULE)(usize)LoadLibraryW((const u16 *)u"CoreMessaging.dll");
    if (cmx) {
        typedef struct { u32 size; i32 threadType; i32 apartmentType; } DqOpts;
        i32 (WINAPI *mkdq)(DqOpts, void **) = (i32 (WINAPI *)(DqOpts, void **))GetProcAddress(cmx, "CreateDispatcherQueueController");
        if (mkdq) { DqOpts o = { 12u, 2, 2 }; void *dq = NULL; mkdq(o, &dq); }
    }
    rt_ready = 1;
    return 1;
}
static i32 wqi(void *obj, const GUID *iid, void **out) {
    *out = NULL;
    if (!obj) return -1;
    return ((i32 (WINAPI *)(void *, const GUID *, void **))(V(obj)[0]))(obj, iid, out);
}
static void *hstring(const u16 *s) {
    void *h = NULL;
    if (!pWindowsCreateString) return NULL;
    u32 n = 0; while (s[n] && n < 512) n++;
    pWindowsCreateString(s, n, &h);
    return h;
}

/* ---------------------------------------------------------------- saturation effect */
/* A minimal WinRT graphics effect exposing Direct2D's built-in saturation effect.
 * The Compositor only needs the effect id, one float property and one source. */
typedef struct SnEffect {
    void *vt_insp;
    volatile i32 refs;
    float amount;
    void *source;      /* IGraphicsEffectSource */
    void *vt_interop;  /* IGraphicsEffectD2D1Interop subobject */
} SnEffect;

static int guid_eq(const GUID *a, const GUID *b) {
    if (a->Data1 != b->Data1 || a->Data2 != b->Data2 || a->Data3 != b->Data3) return 0;
    for (int i = 0; i < 8; i++) if (a->Data4[i] != b->Data4[i]) return 0;
    return 1;
}
static SnEffect *effect_owner(void *self, int from_interop) {
    if (!self) return NULL;
    if (!from_interop) return (SnEffect *)self;
    return (SnEffect *)((u8 *)self - offsetof(SnEffect, vt_interop));
}
static i32 effect_qi_common(SnEffect *e, int from_interop, const GUID *iid, void **out) {
    if (!out) return (i32)0x80004003;
    *out = NULL;
    if (!e || !iid) return (i32)0x80070057;
    if (guid_eq(iid, &IID_IUnknown) || guid_eq(iid, &IID_IInspectable) ||
        guid_eq(iid, &IID_IGraphicsEffect) || guid_eq(iid, &IID_IGraphicsEffectSource)) {
        *out = (void *)e;
        __atomic_add_fetch(&e->refs, 1, __ATOMIC_RELAXED);
        return 0;
    }
    if (guid_eq(iid, &IID_IGraphicsEffectD2D1Interop)) {
        *out = (void *)&e->vt_interop;
        __atomic_add_fetch(&e->refs, 1, __ATOMIC_RELAXED);
        return 0;
    }
    (void)from_interop;
    return (i32)0x80004002;
}
static u32 effect_addref_common(SnEffect *e) {
    if (!e) return 0;
    return (u32)__atomic_add_fetch(&e->refs, 1, __ATOMIC_RELAXED);
}
static u32 effect_release_common(SnEffect *e) {
    if (!e) return 0;
    i32 n = __atomic_sub_fetch(&e->refs, 1, __ATOMIC_ACQ_REL);
    if (n <= 0) {
        REL(e->source);
        LocalFree(e);
        return 0;
    }
    return (u32)n;
}
static i32 WINAPI effect_qi_insp(void *self, const GUID *iid, void **out) {
    return effect_qi_common(effect_owner(self, 0), 0, iid, out);
}
static u32 WINAPI effect_addref_insp(void *self) { return effect_addref_common(effect_owner(self, 0)); }
static u32 WINAPI effect_release_insp(void *self) { return effect_release_common(effect_owner(self, 0)); }
static i32 WINAPI effect_qi_interop(void *self, const GUID *iid, void **out) {
    return effect_qi_common(effect_owner(self, 1), 1, iid, out);
}
static u32 WINAPI effect_addref_interop(void *self) { return effect_addref_common(effect_owner(self, 1)); }
static u32 WINAPI effect_release_interop(void *self) { return effect_release_common(effect_owner(self, 1)); }
static i32 WINAPI effect_get_iids(void *self, u32 *count, GUID **iids) {
    (void)self;
    if (count) *count = 0;
    if (iids) *iids = NULL;
    return 0;
}
static i32 WINAPI effect_get_runtime_name(void *self, void **name) {
    (void)self;
    if (name) *name = NULL;
    return 0;
}
static i32 WINAPI effect_get_trust(void *self, i32 *level) {
    (void)self;
    if (level) *level = 0;
    return 0;
}
static i32 WINAPI effect_get_name(void *self, void **name) {
    (void)self;
    if (!name) return (i32)0x80004003;
    *name = NULL;
    if (pWindowsCreateString) pWindowsCreateString((const u16 *)u"", 0, name);
    return 0;
}
static i32 WINAPI effect_put_name(void *self, void *name) { (void)self; (void)name; return 0; }
static i32 WINAPI effect_get_id(void *self, GUID *id) {
    (void)self;
    if (!id) return (i32)0x80004003;
    *id = CLSID_D2D1Saturation;
    return 0;
}
static i32 WINAPI effect_get_mapping(void *self, const u16 *name, u32 *index, i32 *mapping) {
    (void)self; (void)name; (void)index; (void)mapping;
    return (i32)0x80070057;
}
static i32 WINAPI effect_property_count(void *self, u32 *count) {
    (void)self;
    if (!count) return (i32)0x80004003;
    *count = 1;
    return 0;
}
static i32 WINAPI effect_get_property(void *self, u32 index, void **value) {
    SnEffect *e = effect_owner(self, 1);
    if (!value) return (i32)0x80004003;
    *value = NULL;
    if (index != 0) return (i32)0x80070057;
    static void *pv_statics = NULL;
    if (!pv_statics && pRoGetActivationFactory) {
        void *hs = hstring((const u16 *)u"Windows.Foundation.PropertyValue");
        if (hs) {
            pRoGetActivationFactory(hs, &IID_IPropertyValueStatics, &pv_statics);
            if (pWindowsDeleteString) pWindowsDeleteString(hs);
        }
    }
    if (!pv_statics) return (i32)0x80004005;
    i32 hr = ((i32 (WINAPI *)(void *, float, void **))(V(pv_statics)[14]))(pv_statics, e->amount, value);
    return hr < 0 ? hr : 0;
}
static i32 WINAPI effect_get_source(void *self, u32 index, void **source) {
    SnEffect *e = effect_owner(self, 1);
    if (!source) return (i32)0x80004003;
    *source = NULL;
    if (index != 0 || !e->source) return (i32)0x80070057;
    ((u32 (WINAPI *)(void *))(V(e->source)[1]))(e->source);
    *source = e->source;
    return 0;
}
static i32 WINAPI effect_source_count(void *self, u32 *count) {
    (void)self;
    if (!count) return (i32)0x80004003;
    *count = 1;
    return 0;
}
static const void *effect_insp_vt[8] = {
    (void *)effect_qi_insp, (void *)effect_addref_insp, (void *)effect_release_insp,
    (void *)effect_get_iids, (void *)effect_get_runtime_name, (void *)effect_get_trust,
    (void *)effect_get_name, (void *)effect_put_name
};
static const void *effect_interop_vt[9] = {
    (void *)effect_qi_interop, (void *)effect_addref_interop, (void *)effect_release_interop,
    (void *)effect_get_id, (void *)effect_get_mapping, (void *)effect_property_count,
    (void *)effect_get_property, (void *)effect_get_source, (void *)effect_source_count
};
static void *effect_make_saturation(void *source, float amount) {
    SnEffect *e = (SnEffect *)LocalAlloc(0x40u, sizeof(SnEffect));
    if (!e) return NULL;
    e->vt_insp = (void *)effect_insp_vt;
    e->refs = 1;
    e->amount = amount;
    e->source = NULL;
    e->vt_interop = (void *)effect_interop_vt;
    if (source) {
        e->source = source;
        ((u32 (WINAPI *)(void *))(V(source)[1]))(source);
    }
    return (void *)e;
}

/* ---------------------------------------------------------------- graphics state */
static struct {
    int ready, bound, failed;
    HWND hwnd;
    int w, h;
    void *d3d, *dxgi, *d2d_factory, *d2d_device, *ctx, *dcomp, *target, *visual, *swapchain, *bitmap, *dwrite;
    void *comp, *comp2, *comp3, *comp4, *comp5, *comp6, *comp_interop, *comp_desktop, *comp_gfx, *comp_root, *comp_target;
    void *comp_surface, *comp_surface_interop, *comp_brush, *comp_visual, *comp_backdrop, *comp_backdrop2, *comp_host_brush, *comp_children, *comp_rim;
    int rim_dark;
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
    if (G.comp_target) {
        void *ct = NULL;
        if (wqi(G.comp_target, &IID_ICompositionTarget, &ct) >= 0 && ct) {
            ((i32 (WINAPI *)(void *, void *))V(ct)[7])(ct, NULL);
            REL(ct);
        }
        static const GUID iid_closable = {0x30d5a829,0x7fa4,0x4026,{0x83,0xbb,0xd7,0x5b,0xae,0x4e,0xa9,0x9e}};
        void *closable = NULL;
        if (wqi(G.comp_target, &iid_closable, &closable) >= 0 && closable) {
            ((i32 (WINAPI *)(void *))V(closable)[6])(closable);
            REL(closable);
        }
    }
    REL(G.bitmap);
    REL(G.comp_children);
    REL(G.comp_rim);
    REL(G.comp_backdrop2);
    REL(G.comp_backdrop);
    REL(G.comp_host_brush);
    REL(G.comp_brush);
    REL(G.comp_visual);
    REL(G.comp_surface_interop);
    REL(G.comp_surface);
    REL(G.comp_target);
    REL(G.comp_root);
    G.hwnd = 0;
    G.w = 0; G.h = 0;
}

/* Keep one composition tree per bar window. The active window is in G. */
#define GFX_WINDOW_FIELDS(X) \
    X(int, bound) X(HWND, hwnd) X(int, w) X(int, h) X(int, rim_dark) \
    X(void *, bitmap) X(void *, comp_root) X(void *, comp_target) \
    X(void *, comp_surface) X(void *, comp_surface_interop) X(void *, comp_brush) \
    X(void *, comp_visual) X(void *, comp_backdrop) X(void *, comp_backdrop2) X(void *, comp_host_brush) \
    X(void *, comp_children) X(void *, comp_rim) X(int, icons_n)

typedef struct {
#define GFX_DECLARE(type, name) type name;
    GFX_WINDOW_FIELDS(GFX_DECLARE)
#undef GFX_DECLARE
    struct { HICON icon; void *bitmap; } icons[48];
} GfxWindow;
#define GFX_MAX_PARKED 31
static GfxWindow gfx_parked[GFX_MAX_PARKED];

static void gfx_swap_window(GfxWindow *slot) {
#define GFX_SWAP(type, name) do { type tmp = G.name; G.name = slot->name; slot->name = tmp; } while (0);
    GFX_WINDOW_FIELDS(GFX_SWAP)
#undef GFX_SWAP
    for (int i = 0; i < 48; i++) {
        HICON icon = G.icons[i].icon;
        void *bitmap = G.icons[i].bitmap;
        G.icons[i].icon = slot->icons[i].icon;
        G.icons[i].bitmap = slot->icons[i].bitmap;
        slot->icons[i].icon = icon;
        slot->icons[i].bitmap = bitmap;
    }
}

static void gfx_drop_parked(GfxWindow *slot) {
    GfxWindow active = {0};
    gfx_swap_window(&active);
    gfx_swap_window(slot);
    gfx_teardown_target();
    gfx_swap_window(&active);
}

static void gfx_select_window(HWND hwnd) {
    if (G.bound && G.hwnd == hwnd) return;
    for (int i = 0; i < GFX_MAX_PARKED; i++) {
        if (gfx_parked[i].bound && !IsWindow(gfx_parked[i].hwnd)) gfx_drop_parked(&gfx_parked[i]);
    }
    if (G.bound && IsWindow(G.hwnd)) {
        int slot = -1;
        for (int i = 0; i < GFX_MAX_PARKED; i++) {
            if (!gfx_parked[i].bound) { slot = i; break; }
        }
        if (slot < 0) {
            /* Preserve the requested window; evict another parked window. */
            slot = 0;
            for (int i = 0; i < GFX_MAX_PARKED; i++) {
                if (gfx_parked[i].hwnd != hwnd) { slot = i; break; }
            }
            gfx_drop_parked(&gfx_parked[slot]);
        }
        gfx_swap_window(&gfx_parked[slot]);
    } else {
        gfx_teardown_target();
    }
    for (int i = 0; i < GFX_MAX_PARKED; i++) {
        if (gfx_parked[i].bound && gfx_parked[i].hwnd == hwnd) {
            gfx_swap_window(&gfx_parked[i]);
            break;
        }
    }
}

void sn_gfx_stop(void) {
    gfx_teardown_target();
    for (int i = 0; i < GFX_MAX_PARKED; i++) {
        if (gfx_parked[i].bound) gfx_drop_parked(&gfx_parked[i]);
    }
    REL(G.comp6); REL(G.comp4); REL(G.comp5); REL(G.comp3); REL(G.comp2); REL(G.comp_gfx); REL(G.comp_desktop); REL(G.comp_interop); REL(G.comp);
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
    void *dw = 0;
    hr = DWriteCreateFactory(0, &IID_IDWriteFactory, &dw);
    if (hr < 0 || !dw) { sn_gfx_stop(); G.failed = 1; return 0; }
    G.dwrite = dw;
    if (!winrt_init()) { sn_gfx_stop(); G.failed = 1; return 0; }
    void *hs = hstring((const u16 *)u"Windows.UI.Composition.Compositor");
    if (!hs) { sn_gfx_stop(); G.failed = 1; return 0; }
    void *insp = NULL;
    hr = pRoActivateInstance(hs, &insp);
    if (hr < 0 || !insp) { sn_gfx_stop(); G.failed = 1; return 0; }
    wqi(insp, &IID_ICompositor, &G.comp);
    REL(insp);
    if (!G.comp) { sn_gfx_stop(); G.failed = 1; return 0; }
    wqi(G.comp, &IID_ICompositor2, &G.comp2);
    wqi(G.comp, &IID_ICompositor3, &G.comp3);
    wqi(G.comp, &IID_ICompositor4, &G.comp4);
    wqi(G.comp, &IID_ICompositor5, &G.comp5);
    wqi(G.comp, &IID_ICompositor6, &G.comp6);
    wqi(G.comp, &IID_ICompositorInterop, &G.comp_interop);
    wqi(G.comp, &IID_ICompositorDesktopInterop, &G.comp_desktop);
    if (!G.comp3 || !G.comp_desktop || !G.comp_interop) { sn_gfx_stop(); G.failed = 1; return 0; }
    hr = ((i32 (WINAPI *)(void *, void *, void **))(V(G.comp_interop)[5]))(G.comp_interop, G.d2d_device, &G.comp_gfx);
    if (hr < 0 || !G.comp_gfx) { sn_gfx_stop(); G.failed = 1; return 0; }
    G.ready = 1;
    return 1;
}

static int comp_make_surface(int w, int h) {
    REL(G.comp_surface_interop);
    REL(G.comp_surface);
    WfSize sz; sz.width = (float)w; sz.height = (float)h;
    i32 hr = ((i32 (WINAPI *)(void *, WfSize, u32, u32, void **))(V(G.comp_gfx)[6]))(G.comp_gfx, sz, 87u, 1u, &G.comp_surface);
    if (hr < 0 || !G.comp_surface) return 0;
    if (wqi(G.comp_surface, &IID_ICompositionDrawingSurfaceInterop, &G.comp_surface_interop) < 0 || !G.comp_surface_interop) return 0;
    return 1;
}


int sn_gfx_shadows_supported(void) {
    return (G.comp6 && G.comp5) ? 1 : 0;
}

static void *comp_make_saturation_brush(void *backdrop) {
    if (!G.comp || !backdrop || !pRoGetActivationFactory) return NULL;
    void *result = NULL, *cls = NULL, *param_factory = NULL, *param = NULL;
    void *src = NULL, *fx = NULL, *factory = NULL, *brush = NULL, *fxb = NULL;
    void *name = NULL, *comp_brush = NULL;
    i32 hr;
    cls = hstring((const u16 *)u"Windows.UI.Composition.CompositionEffectSourceParameter");
    if (!cls) goto done;
    hr = pRoGetActivationFactory(cls, &IID_ICompositionEffectSourceParameterFactory, &param_factory);
    if (hr < 0 || !param_factory) goto done;
    name = hstring((const u16 *)u"behind");
    if (!name) goto done;
    hr = ((i32 (WINAPI *)(void *, void *, void **))(V(param_factory)[6]))(param_factory, name, &param);
    if (hr < 0 || !param) goto done;
    hr = wqi(param, &IID_IGraphicsEffectSource, &src);
    if (hr < 0 || !src) goto done;
    hr = wqi(backdrop, &IID_ICompositionBrush, &comp_brush);
    if (hr < 0 || !comp_brush) goto done;
    fx = effect_make_saturation(src, glass_dark ? 1.55f : 1.35f);
    if (!fx) goto done;
    hr = ((i32 (WINAPI *)(void *, void *, void **))(V(G.comp)[11]))(G.comp, fx, &factory);
    if (hr < 0 || !factory) goto done;
    hr = ((i32 (WINAPI *)(void *, void **))(V(factory)[6]))(factory, &brush);
    if (hr < 0 || !brush) goto done;
    hr = wqi(brush, &IID_ICompositionEffectBrush, &fxb);
    if (hr < 0 || !fxb) goto done;
    hr = ((i32 (WINAPI *)(void *, void *, void *))(V(fxb)[7]))(fxb, name, comp_brush);
    if (hr < 0) goto done;
    result = brush;
    brush = NULL;
done:
    if (pWindowsDeleteString) {
        if (cls) pWindowsDeleteString(cls);
        if (name) pWindowsDeleteString(name);
    }
    REL(param_factory); REL(param); REL(src); REL(fx); REL(factory);
    REL(brush); REL(fxb); REL(comp_brush);
    return result;
}

static void *comp_make_clip(int x, int y, int w, int h, int radius) {
    if (!G.comp5 || !G.comp6) return NULL;
    void *geom = NULL;
    i32 hr = ((i32 (WINAPI *)(void *, void **))(V(G.comp5)[20]))(G.comp5, &geom);
    if (hr < 0 || !geom) return NULL;
    Vec2 off = { (float)x, (float)y }, sz = { (float)w, (float)h }, cr = { (float)radius, (float)radius };
    ((i32 (WINAPI *)(void *, Vec2))(V(geom)[9]))(geom, off);
    ((i32 (WINAPI *)(void *, Vec2))(V(geom)[11]))(geom, sz);
    ((i32 (WINAPI *)(void *, Vec2))(V(geom)[7]))(geom, cr);
    void *clip = NULL;
    hr = ((i32 (WINAPI *)(void *, void *, void **))(V(G.comp6)[7]))(G.comp6, geom, &clip);
    REL(geom);
    if (hr < 0 || !clip) { REL(clip); return NULL; }
    return clip;
}

static void *comp_make_backdrop_visual(void *brush, int full_w, int full_h, int x, int y, int sw, int sh, int radius) {
    void *bv = NULL;
    i32 hr = ((i32 (WINAPI *)(void *, void **))(V(G.comp)[22]))(G.comp, &bv);
    if (hr < 0 || !bv) return NULL;
    ((i32 (WINAPI *)(void *, void *))(V(bv)[7]))(bv, brush);
    void *vv = NULL;
    if (wqi(bv, &IID_IVisual, &vv) >= 0 && vv) {
        Vec2 vsz = { (float)full_w, (float)full_h };
        ((i32 (WINAPI *)(void *, Vec2))(V(vv)[36]))(vv, vsz);
        void *clip = comp_make_clip(x, y, sw, sh, radius);
        if (clip) {
            ((i32 (WINAPI *)(void *, void *))(V(vv)[15]))(vv, clip);
            REL(clip);
        }
        ((u32 (WINAPI *)(void *))(V(vv)[2]))(vv);
        REL(vv);
    }
    return bv;
}

static void comp_add_rim_shape(void *shapes, void *grad, int x, int y, int w, int h, int radius) {
    if (!shapes || !G.comp5) return;
    void *geom = NULL;
    i32 hr = ((i32 (WINAPI *)(void *, void **))(V(G.comp5)[20]))(G.comp5, &geom);
    if (hr < 0 || !geom) return;
    Vec2 gs = { (float)w, (float)h }, go = { (float)x, (float)y }, cr = { (float)radius, (float)radius };
    ((i32 (WINAPI *)(void *, Vec2))(V(geom)[9]))(geom, go);
    ((i32 (WINAPI *)(void *, Vec2))(V(geom)[11]))(geom, gs);
    ((i32 (WINAPI *)(void *, Vec2))(V(geom)[7]))(geom, cr);
    void *shape = NULL;
    hr = ((i32 (WINAPI *)(void *, void *, void **))(V(G.comp5)[23]))(G.comp5, geom, &shape);
    if (hr >= 0 && shape) {
        ((i32 (WINAPI *)(void *, void *))(V(shape)[13]))(shape, grad);
        ((i32 (WINAPI *)(void *, float))(V(shape)[28]))(shape, 1.0f);
        ((i32 (WINAPI *)(void *, void *))(V(shapes)[13]))(shapes, shape);
    }
    REL(shape); REL(geom);
}

static void comp_add_rim(int w, int h, const SceneShape *sh) {
    G.rim_dark = glass_dark;
    if (!G.comp4 || !G.comp5) return;
    void *grad = NULL;
    i32 hr = ((i32 (WINAPI *)(void *, void **))(V(G.comp4)[8]))(G.comp4, &grad);
    if (hr < 0 || !grad) return;
    void *gb = NULL, *lb = NULL;
    wqi(grad, &IID_ICompositionGradientBrush, &gb);
    wqi(grad, &IID_ICompositionLinearGradientBrush, &lb);
    if (gb) {
        void *coll = NULL;
        ((i32 (WINAPI *)(void *, void **))(V(gb)[10]))(gb, &coll);
        void *s0 = NULL, *s1 = NULL;
        WfColor c0 = { glass_dark ? (u8)(0.16f * 255.0f) : (u8)(0.70f * 255.0f), 255, 255, 255 };
        WfColor c1 = { glass_dark ? (u8)(0.048f * 255.0f) : (u8)(0.21f * 255.0f), 255, 255, 255 };
        ((i32 (WINAPI *)(void *, float, WfColor, void **))(V(G.comp4)[7]))(G.comp4, 0.0f, c0, &s0);
        ((i32 (WINAPI *)(void *, float, WfColor, void **))(V(G.comp4)[7]))(G.comp4, 1.0f, c1, &s1);
        if (coll && s0) ((i32 (WINAPI *)(void *, void *))(V(coll)[13]))(coll, s0);
        if (coll && s1) ((i32 (WINAPI *)(void *, void *))(V(coll)[13]))(coll, s1);
        REL(s0); REL(s1); REL(coll);
    }
    if (lb) {
        Vec2 p0 = { 0.0f, 0.0f }, p1 = { 0.0f, 1.0f };
        ((i32 (WINAPI *)(void *, Vec2))(V(lb)[9]))(lb, p0);
        ((i32 (WINAPI *)(void *, Vec2))(V(lb)[7]))(lb, p1);
    }
    void *sv = NULL;
    hr = ((i32 (WINAPI *)(void *, void **))(V(G.comp5)[21]))(G.comp5, &sv);
    if (hr >= 0 && sv) {
        void *ivs = NULL;
        if (wqi(sv, &IID_IShapeVisual, &ivs) >= 0 && ivs) {
            void *vec = NULL;
            ((i32 (WINAPI *)(void *, void **))(V(ivs)[6]))(ivs, &vec);
            if (sh && sh->bar_w > 0) {
                comp_add_rim_shape(vec, grad, sh->bar_x, sh->bar_y, sh->bar_w, sh->bar_h, sh->radius);
                if (sh->fly_h > 0) comp_add_rim_shape(vec, grad, sh->bar_x, sh->fly_y, sh->bar_w, sh->fly_h, sh->radius);
            } else {
                comp_add_rim_shape(vec, grad, 0, 0, w, h, 18);
            }
            REL(vec); REL(ivs);
        }
        void *vv = NULL;
        if (wqi(sv, &IID_IVisual, &vv) >= 0 && vv) {
            Vec2 vsz = { (float)w, (float)h };
            ((i32 (WINAPI *)(void *, Vec2))(V(vv)[36]))(vv, vsz);
            REL(vv);
        }
        if (G.comp_children) {
            void *rim_visual = NULL;
            if (wqi(sv, &IID_IVisual, &rim_visual) >= 0 && rim_visual) {
                if (((i32 (WINAPI *)(void *, void *))(V(G.comp_children)[9]))(G.comp_children, rim_visual) >= 0) {
                    G.comp_rim = rim_visual;
                } else REL(rim_visual);
            }
        }
    }
    REL(sv); REL(gb); REL(lb); REL(grad);
}

static int comp_attach_target(HWND hwnd, int w, int h) {
    gfx_teardown_target();
    if (!G.ready) return 0;
    if (!comp_make_surface(w, h)) return 0;
    void *target = NULL;
    i32 hr = ((i32 (WINAPI *)(void *, HWND, BOOL, void **))(V(G.comp_desktop)[3]))(G.comp_desktop, hwnd, 0, &target);
    if (hr < 0 || !target) { gfx_teardown_target(); return 0; }
    G.comp_target = target;
    void *ct = NULL;
    if (wqi(target, &IID_ICompositionTarget, &ct) < 0 || !ct) { gfx_teardown_target(); return 0; }
    void *root = NULL;
    hr = ((i32 (WINAPI *)(void *, void **))(V(G.comp)[9]))(G.comp, &root);
    if (hr < 0 || !root) { REL(ct); gfx_teardown_target(); return 0; }
    G.comp_root = root;
    void *contain = NULL;
    if (wqi(root, &IID_IContainerVisual, &contain) >= 0 && contain) {
        ((i32 (WINAPI *)(void *, void **))(V(contain)[6]))(contain, &G.comp_children);
        REL(contain);
    }
    SceneShape fallback;
    memset(&fallback, 0, sizeof(fallback));
    fallback.radius = 18; fallback.bar_w = w; fallback.bar_h = h;
    SceneShape *sh = scene_shape_for(hwnd, 0);
    if (!sh) sh = &fallback;
    // host backdrop brush (saturation raised over the DWM host backdrop)
    void *hb = NULL;
    hr = ((i32 (WINAPI *)(void *, void **))(V(G.comp3)[6]))(G.comp3, &hb);
    if (hr < 0 || !hb) {
        WfColor fc = { glass_dark ? 0xE6u : 0xF2u, glass_dark ? 0x18u : 0xF2u, glass_dark ? 0x16u : 0xF2u, glass_dark ? 0x14u : 0xF2u };
        ((i32 (WINAPI *)(void *, WfColor, void **))(V(G.comp)[8]))(G.comp, fc, &hb);
    }
    if (hb) {
        void *paint_brush = comp_make_saturation_brush(hb);
        if (paint_brush) { REL(hb); hb = paint_brush; }
        G.comp_host_brush = hb;
        if (G.comp6 && sh->bar_w > 0) {
            G.comp_backdrop = comp_make_backdrop_visual(hb, w, h, sh->bar_x, sh->bar_y, sh->bar_w, sh->bar_h, sh->radius);
            if (sh->fly_h > 0) {
                G.comp_backdrop2 = comp_make_backdrop_visual(hb, w, h, sh->bar_x, sh->fly_y, sh->bar_w, sh->fly_h, sh->radius);
            }
        } else {
            void *bv = NULL;
            hr = ((i32 (WINAPI *)(void *, void **))(V(G.comp)[22]))(G.comp, &bv);
            if (hr >= 0 && bv) {
                G.comp_backdrop = bv;
                ((i32 (WINAPI *)(void *, void *))(V(bv)[7]))(bv, hb);
                void *vv = NULL;
                if (wqi(bv, &IID_IVisual, &vv) >= 0 && vv) {
                    Vec2 vsz; vsz.x = (float)w; vsz.y = (float)h;
                    ((i32 (WINAPI *)(void *, Vec2))(V(vv)[36]))(vv, vsz);
                    ((u32 (WINAPI *)(void *))(V(vv)[2]))(vv);
                    REL(vv);
                }
            }
        }
    }
    // content sprite with surface brush
    void *brush = NULL;
    hr = ((i32 (WINAPI *)(void *, void *, void **))(V(G.comp)[24]))(G.comp, G.comp_surface, &brush);
    if (hr < 0 || !brush) { REL(ct); gfx_teardown_target(); return 0; }
    G.comp_brush = brush;
    void *cv = NULL;
    hr = ((i32 (WINAPI *)(void *, void **))(V(G.comp)[22]))(G.comp, &cv);
    if (hr < 0 || !cv) { REL(ct); gfx_teardown_target(); return 0; }
    G.comp_visual = cv;
    ((i32 (WINAPI *)(void *, void *))(V(cv)[7]))(cv, brush);
    void *vv = NULL;
    if (wqi(cv, &IID_IVisual, &vv) >= 0 && vv) {
        Vec2 vsz; vsz.x = (float)w; vsz.y = (float)h;
        ((i32 (WINAPI *)(void *, Vec2))(V(vv)[36]))(vv, vsz);
        ((u32 (WINAPI *)(void *))(V(vv)[2]))(vv);
        REL(vv);
    }
    // root children: clipped backdrops bottom, unclipped content above
    if (G.comp_children) {
        if (G.comp_backdrop) ((i32 (WINAPI *)(void *, void *))(V(G.comp_children)[8]))(G.comp_children, G.comp_backdrop);
        if (G.comp_backdrop2) ((i32 (WINAPI *)(void *, void *))(V(G.comp_children)[8]))(G.comp_children, G.comp_backdrop2);
        if (G.comp_visual) ((i32 (WINAPI *)(void *, void *))(V(G.comp_children)[9]))(G.comp_children, G.comp_visual);
    }
    comp_add_rim(w, h, sh);
    ((i32 (WINAPI *)(void *, void *))(V(ct)[7]))(ct, root); /* ICompositionTarget::put_Root */
    REL(ct);
    G.hwnd = hwnd; G.w = w; G.h = h; G.bound = 1;
    return 1;
}
static void gfx_refresh_rim(int w, int h) {
    if (G.comp_rim && G.comp_children) {
        ((i32 (WINAPI *)(void *, void *))V(G.comp_children)[11])(G.comp_children, G.comp_rim);
        REL(G.comp_rim);
    }
    if (!G.comp_rim) comp_add_rim(w, h, scene_shape_for(G.hwnd, 0));
}

int sn_gfx_attach(HWND hwnd, int w, int h) {
    if (!sn_gfx_start()) return 0;
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    gfx_select_window(hwnd);
    if (G.bound && G.hwnd == hwnd) {
        if (w != G.w || h != G.h || G.rim_dark != glass_dark) {
            return comp_attach_target(hwnd, w, h);
        }
        return 1;
    }
    return comp_attach_target(hwnd, w, h);
}
void sn_gfx_detach(HWND hwnd) {
    if (G.bound && G.hwnd == hwnd) {
        gfx_teardown_target();
        return;
    }
    for (int i = 0; i < GFX_MAX_PARKED; i++) {
        if (gfx_parked[i].bound && gfx_parked[i].hwnd == hwnd) {
            gfx_drop_parked(&gfx_parked[i]);
            return;
        }
    }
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

static int d2d_draw(const u8 *dl, u64 len, POINT off) {
    float clear[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    typedef void (WINAPI *clear_t)(void *, const float *);
    typedef void (WINAPI *beg_t)(void *);
    typedef struct { float m11, m12, m21, m22, dx, dy; } DrawMatrix;
    DrawMatrix transform = { 1.0f, 0.0f, 0.0f, 1.0f, (float)off.x, (float)off.y };
    ((void (WINAPI *)(void *, float, float))V(G.ctx)[51])(G.ctx, 96.0f, 96.0f);
    ((beg_t)V(G.ctx)[48])(G.ctx);
    ((void (WINAPI *)(void *, const DrawMatrix *))V(G.ctx)[30])(G.ctx, &transform);
    ((clear_t)V(G.ctx)[47])(G.ctx, clear);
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
        } else if (c->op == 5 && c->len >= 16) {
            float r2 = rd_f(payload), g2 = rd_f(payload + 4), b2 = rd_f(payload + 8), a2 = rd_f(payload + 12);
            typedef struct { float pos, r, g, b, a; } Stop;
            Stop stops[2];
            stops[0].pos = 0.0f; stops[0].r = c->r; stops[0].g = c->g; stops[0].b = c->b; stops[0].a = c->a;
            stops[1].pos = 1.0f; stops[1].r = r2; stops[1].g = g2; stops[1].b = b2; stops[1].a = a2;
            void *coll = 0;
            typedef i32 (WINAPI *gsc_t)(void *, const void *, u32, u32, u32, void **);
            i32 hr = ((gsc_t)V(G.ctx)[9])(G.ctx, stops, 2, 1, 0, &coll);
            if (hr >= 0 && coll) {
                struct { float sx, sy, ex, ey; } props = { c->x, c->y, c->x, c->y + c->h };
                void *brush = 0;
                typedef i32 (WINAPI *clgb_t)(void *, const void *, void *, void *, void **);
                hr = ((clgb_t)V(G.ctx)[10])(G.ctx, &props, coll, NULL, &brush);
                if (hr >= 0 && brush) {
                    RoundedRect rr = { { c->x, c->y, c->x + c->w, c->y + c->h }, c->radius, c->radius };
                    typedef i32 (WINAPI *frr_t)(void *, const void *, void *);
                    ((frr_t)V(G.ctx)[19])(G.ctx, &rr, brush);
                    REL(brush);
                }
                REL(coll);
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
    stat_paint++;
    if (!G.ready) return 0;
    gfx_select_window(hwnd);
    {
        RECT rc; if (!GetClientRect(hwnd, &rc)) return 0;
        if (!sn_gfx_attach(hwnd, rc.right - rc.left, rc.bottom - rc.top)) return 0;
    }
    if (!G.comp_surface_interop) return 0;
    void *dc = NULL;
    POINT off; off.x = 0; off.y = 0;
    i32 hr = ((i32 (WINAPI *)(void *, void *, const GUID *, void **, POINT *))(V(G.comp_surface_interop)[3]))(G.comp_surface_interop, NULL, &IID_ID2D1DeviceContext, &dc, &off);
    if (hr < 0 || !dc) return 0;
    void *saved = G.ctx;
    G.ctx = dc;
    int ok = d2d_draw(dl, len, off);
    G.ctx = saved;
    i32 end_hr = ((i32 (WINAPI *)(void *))(V(G.comp_surface_interop)[4]))(G.comp_surface_interop);
    REL(dc);
    return ok && end_hr >= 0 ? 1 : 0;
}

/* ---------------------------------------------------------------- DWM glass */
void sn_win_glass(HWND hwnd, int dark, int transparent) {
    glass_dark = dark ? 1 : 0;
    u32 v = dark ? 1u : 0u;
    DwmSetWindowAttribute(hwnd, 20, &v, 4);
    u32 corner = 2u;
    DwmSetWindowAttribute(hwnd, 33, &corner, 4);
    u32 host = transparent ? 1u : 0u;
    DwmSetWindowAttribute(hwnd, 17, &host, 4);
    typedef BOOL (WINAPI *swca_t)(HWND, void *);
    HMODULE u32m = (HMODULE)(usize)LoadLibraryW((const u16 *)u"user32.dll");
    swca_t swca = u32m ? (swca_t)GetProcAddress(u32m, "SetWindowCompositionAttribute") : NULL;
    if (swca) {
        struct { i32 state; u32 flags; u32 colour; u32 animation; } accent;
        accent.state = transparent ? 4 : 0;
        accent.flags = 0;
        accent.colour = dark ? 0x22000000u : 0x22FFFFFFu;
        accent.animation = 0;
        struct { u32 which; void *data; usize size; } attr;
        attr.which = 19; attr.data = &accent; attr.size = sizeof(accent);
        swca(hwnd, &attr);
    }
}
int sn_round_region(HWND hwnd, int radius) {
    RECT rc; if (!GetClientRect(hwnd, &rc)) return 0;
    HRGN rgn = CreateRoundRectRgn(0, 0, rc.right + 1, rc.bottom + 1, radius * 2, radius * 2);
    if (!rgn) return 0;
    if (!SetWindowRgn(hwnd, rgn, 1)) { DeleteObject(rgn); return 0; }
    return 1;
}
extern i32 WINAPI CombineRgn(HRGN, HRGN, HRGN, i32);
int sn_scene_region(HWND hwnd, int radius, int pad, int bar_y, int bar_h, int fly_y, int fly_h) {
    RECT rc; if (!GetClientRect(hwnd, &rc)) return 0;
    if (pad < 0) pad = 0;
    int bar_x = pad;
    int bar_w = rc.right - 2 * pad;
    if (bar_w < 1) bar_w = 1;
    SceneShape *sh = scene_shape_for(hwnd, 1);
    if (sh) {
        sh->radius = radius; sh->pad = pad;
        sh->bar_x = bar_x; sh->bar_y = bar_y; sh->bar_w = bar_w; sh->bar_h = bar_h;
        sh->fly_y = fly_y; sh->fly_h = fly_h;
    }
    int grow = (radius + pad) * 2;
    HRGN bar = CreateRoundRectRgn(bar_x - pad, bar_y - pad, bar_x + bar_w + pad + 1, bar_y + bar_h + pad + 1, grow, grow);
    if (!bar) return 0;
    if (fly_h <= 0) {
        if (!SetWindowRgn(hwnd, bar, 1)) { DeleteObject(bar); return 0; }
        return 1;
    }
    HRGN fly = CreateRoundRectRgn(bar_x - pad, fly_y - pad, bar_x + bar_w + pad + 1, fly_y + fly_h + pad + 1, grow, grow);
    if (!fly) { DeleteObject(bar); return 0; }
    i32 combined = CombineRgn(bar, bar, fly, 2 /* RGN_OR */);
    DeleteObject(fly);
    if (!combined) { DeleteObject(bar); return 0; }
    if (!SetWindowRgn(hwnd, bar, 1)) { DeleteObject(bar); return 0; }
    return 1;
}

/* ---------------------------------------------------------------- GDI fallback */
static u32 gdi_blend(float r, float g, float b, float a, u32 base) {
    if (a < 0.0f) a = 0.0f;
    if (a > 1.0f) a = 1.0f;
    float br = (float)((base >> 16) & 255) / 255.0f, bg = (float)((base >> 8) & 255) / 255.0f, bb = (float)(base & 255) / 255.0f;
    u32 rr = (u32)((r * a + br * (1.0f - a)) * 255.0f + 0.5f);
    u32 gg = (u32)((g * a + bg * (1.0f - a)) * 255.0f + 0.5f);
    u32 bbv = (u32)((b * a + bb * (1.0f - a)) * 255.0f + 0.5f);
    if (rr > 255) rr = 255; if (gg > 255) gg = 255; if (bbv > 255) bbv = 255;
    return (rr << 16) | (gg << 8) | bbv;
}
#define GDI_BASE 0x001A1615u

static void gdi_gradient(HDC dc, const Cmd *c, const u8 *payload) {
    float r2 = rd_f(payload), g2 = rd_f(payload + 4), b2 = rd_f(payload + 8), a2 = rd_f(payload + 12);
    i32 x = (i32)c->x, y = (i32)c->y, w = (i32)c->w, h = (i32)c->h;
    HRGN rgn = CreateRoundRectRgn(x, y, x + w + 1, y + h + 1, (i32)(c->radius * 2.0f), (i32)(c->radius * 2.0f));
    SelectClipRgn(dc, rgn);
    int N = 24;
    for (int i = 0; i < N; i++) {
        float t = (float)i / (float)(N - 1);
        u32 col = gdi_blend(c->r + (r2 - c->r) * t, c->g + (g2 - c->g) * t, c->b + (b2 - c->b) * t, c->a + (a2 - c->a) * t, GDI_BASE);
        i32 y0 = y + (i32)((float)h * (float)i / (float)N);
        i32 y1 = y + (i32)((float)h * (float)(i + 1) / (float)N) + 1;
        RECT band = { x, y0, x + w, y1 };
        HGDIOBJ br = CreateSolidBrush(col);
        FillRect(dc, &band, br);
        DeleteObject(br);
    }
    SelectClipRgn(dc, NULL);
    DeleteObject(rgn);
}

static void gdi_render(HDC hdc, const u8 *dl, u64 len, int W, int H) {
    HGDIOBJ bg = CreateSolidBrush(GDI_BASE);
    RECT full = { 0, 0, W, H };
    FillRect(hdc, &full, bg);
    DeleteObject(bg);
    u64 at = 0;
    while (at + sizeof(Cmd) <= len) {
        const Cmd *c = (const Cmd *)(dl + at);
        const u8 *payload = dl + at + sizeof(Cmd);
        u64 next = at + sizeof(Cmd) + c->len;
        if (next > len) break;
        if (c->op == 5) {
            gdi_gradient(hdc, c, payload);
        } else if (c->op == 1 || c->op == 2) {
            i32 x = (i32)c->x, y = (i32)c->y, w = (i32)c->w, h = (i32)c->h;
            u32 col = gdi_blend(c->r, c->g, c->b, c->a, GDI_BASE);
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
                SetTextColor(hdc, gdi_blend(c->r, c->g, c->b, c->a, GDI_BASE));
                RECT r = { (i32)c->x, (i32)c->y, (i32)(c->x + c->w), (i32)(c->y + c->h) };
                u32 flags = 0x20 | 4 | 0x800;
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
}

typedef struct { u8 *bits; HBITMAP bmp; HDC dc; int w, h; } LayerBuf;
static LayerBuf LB;
static void layer_free(void) {
    if (LB.dc) DeleteDC(LB.dc);
    if (LB.bmp) DeleteObject(LB.bmp);
    LB.dc = 0; LB.bmp = 0; LB.bits = 0; LB.w = 0; LB.h = 0;
}
static int layer_ensure(int w, int h) {
    if (LB.w == w && LB.h == h && LB.bits) return 1;
    layer_free();
    HDC screen = GetDC(NULL);
    LB.dc = CreateCompatibleDC(screen);
    if (screen) ReleaseDC(NULL, screen);
    struct { u32 biSize; i32 biWidth, biHeight; u16 biPlanes, biBitCount; u32 biCompression, biSizeImage; i32 xp, yp; u32 clrUsed, clrImportant; } bih;
    u8 *p = (u8 *)&bih; for (u32 i = 0; i < sizeof(bih); i++) p[i] = 0;
    bih.biSize = sizeof(bih); bih.biWidth = w; bih.biHeight = -h; bih.biPlanes = 1; bih.biBitCount = 32; bih.biCompression = 0;
    void *bits = NULL;
    LB.bmp = CreateDIBSection(LB.dc, &bih, 0, &bits, NULL, 0);
    if (!LB.dc || !LB.bmp || !bits) { layer_free(); return 0; }
    SelectObject(LB.dc, LB.bmp);
    LB.bits = (u8 *)bits; LB.w = w; LB.h = h;
    return 1;
}

void sn_gdi_present(HWND hwnd, const u8 *dl, u64 len) {
    stat_paint++;
    RECT rc; GetClientRect(hwnd, &rc);
    int W = rc.right - rc.left, H = rc.bottom - rc.top;
    if (W <= 0 || H <= 0) return;
    int layered = (GetWindowLongW(hwnd, -20) & 0x00080000) != 0;
    if (!layered) {
        extern i32 WINAPI SetWindowLongW(HANDLE, int, i32);
        i32 ex0 = (i32)GetWindowLongW(hwnd, -20);
        SetWindowLongW(hwnd, -20, ex0 | 0x00080000);
        layered = 1;
    }
    if (layered && layer_ensure(W, H)) {
        gdi_render(LB.dc, dl, len, W, H);
        /* Per-pixel alpha: the first fill/gradient is the rounded window shape. */
        float shape_x = 0.0f, shape_y = 0.0f, shape_w = (float)W, shape_h = (float)H, radius = (float)H / 2.0f;
        {
            u64 at = 0; int found = 0; float best_area = 0.0f;
            while (at + sizeof(Cmd) <= len) {
                const Cmd *c = (const Cmd *)(dl + at);
                u64 payload = 0;
                if (c->op == 3) payload = c->len;
                else if (c->op == 4) payload = 8;
                else if (c->op == 5) payload = 16;
                if (c->op == 5) {
                    shape_x = c->x; shape_y = c->y; shape_w = c->w; shape_h = c->h; radius = c->radius; found = 1;
                    break;
                }
                if (c->op == 1) {
                    float area = c->w * c->h;
                    if (area > best_area && c->a > 0.05f) {
                        best_area = area; shape_x = c->x; shape_y = c->y; shape_w = c->w; shape_h = c->h; radius = c->radius; found = 1;
                    }
                }
                at += sizeof(Cmd) + payload;
            }
            if (!found) { shape_x = 0.0f; shape_y = 0.0f; shape_w = (float)W; shape_h = (float)H; radius = (float)H / 2.0f; }
        }
        float hw = shape_w / 2.0f, hh = shape_h / 2.0f;
        float cx = shape_x + hw, cy = shape_y + hh;
        float ix = hw - radius, iy = hh - radius;
        if (ix < 0.0f) ix = 0.0f;
        if (iy < 0.0f) iy = 0.0f;
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                float px = (float)x + 0.5f - cx, py = (float)y + 0.5f - cy;
                float ax = px < 0 ? -px : px, ay = py < 0 ? -py : py;
                float qx = ax - ix, qy = ay - iy;
                if (qx < 0) qx = 0; if (qy < 0) qy = 0;
                float m = ax - ix > ay - iy ? ax - ix : ay - iy;
                if (m > 0) m = 0;
                float d = __builtin_sqrtf(qx * qx + qy * qy) + m - radius;
                float a = 0.5f - d;
                if (a < 0.0f) a = 0.0f;
                if (a > 1.0f) a = 1.0f;
                u8 *px4 = LB.bits + ((usize)y * (usize)W + (usize)x) * 4;
                u32 al = (u32)(a * 255.0f + 0.5f);
                px4[0] = (u8)((u32)px4[0] * al / 255u);
                px4[1] = (u8)((u32)px4[1] * al / 255u);
                px4[2] = (u8)((u32)px4[2] * al / 255u);
                px4[3] = (u8)al;
            }
        }
        POINT dst = { 0, 0 }, src = { 0, 0 };
        struct { int w, h; } size = { W, H };
        struct { u8 op, flags, alpha, format; } blend = { 0, 0, 255, 1 };
        if (UpdateLayeredWindow(hwnd, NULL, NULL, &size, LB.dc, &src, 0, &blend, 2)) return;
    }
    HDC hdc = GetDC(hwnd);
    if (!hdc) return;
    gdi_render(hdc, dl, len, W, H);
    ReleaseDC(hwnd, hdc);
}

/* ---------------------------------------------------------------- window enumeration (worker) */
typedef struct { HWND hwnd; u16 title[128]; int minimized; u32 pid; u16 exe[260]; HICON icon; } WinInfo;
static WinInfo wins[64]; static int wins_n;
static WinInfo tmp_wins[64]; static int tmp_n;
static volatile i32 wins_lock = 0;
static volatile i32 wins_busy = 0, wins_pending = 0;
static HWND wins_hwnd = 0;
static void wlock(void) { while (__atomic_exchange_n(&wins_lock, 1, __ATOMIC_ACQUIRE)) Sleep(0); }
static void wunlock(void) { __atomic_store_n(&wins_lock, 0, __ATOMIC_RELEASE); }
static void proc_exe_path(u32 pid, u16 *buf, usize cap) {
    buf[0] = 0;
    HANDLE p = OpenProcess(0x1000, 0, pid);
    if (!p) return;
    DWORD n = (DWORD)(cap - 1);
    if (!QueryFullProcessImageNameW(p, 0, buf, &n)) buf[0] = 0;
    CloseHandle(p);
}
static int win_title(HWND h, u16 *buf, int cap) {
    if (cap <= 1) return 0;
    buf[0] = 0;
    usize got = 0;
    if (!SendMessageTimeoutW(h, 0x000Du, (WPARAM)cap, (LPARAM)buf, 0x0002u | 0x0001u, 200u, &got)) return 0;
    buf[cap - 1] = 0;
    return got > 0 ? 1 : 0;
}
static HICON shell_item_icon(const u16 *path, int px);
static u16 pkg_keys[64][260];
static HICON pkg_icons[64];
static int pkg_icons_n = 0;
static void win_package_aumid(HWND h, const u16 *exe, u16 *aumid, usize cap) {
    aumid[0] = 0;
    if (!exe) return;
    int is_frame = 0;
    {
        const u16 *needle = (const u16 *)u"applicationframehost.exe";
        int j = 0;
        for (int i = 0; exe[i]; i++) {
            u16 c = exe[i];
            if (c >= 'A' && c <= 'Z') c = (u16)(c + 32);
            if (needle[j] && c == needle[j]) j++;
            else if (c == '\\' || c == '/') j = 0;
        }
        is_frame = (needle[j] == 0);
    }
    if (!is_frame) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    HWND child = FindWindowExW(h, NULL, (const u16 *)u"Windows.UI.Core.CoreWindow", NULL);
    if (child) GetWindowThreadProcessId(child, &pid);
    if (!pid) return;
    HANDLE p = OpenProcess(0x1000, 0, pid);
    if (!p) return;
    u32 n = (u32)(cap - 1);
    if (GetApplicationUserModelId(p, &n, aumid) != 0) aumid[0] = 0;
    CloseHandle(p);
    if (aumid[0]) aumid[cap - 1] = 0;
}
static HICON package_icon(const u16 *aumid) {
    for (int i = 0; i < pkg_icons_n; i++) {
        int same = 1;
        for (int k = 0; k < 260; k++) if (pkg_keys[i][k] != aumid[k]) { same = 0; break; }
        if (same) return pkg_icons[i];
    }
    u16 path[300];
    const u16 *pre = (const u16 *)u"shell:AppsFolder\\";
    int n = 0;
    for (int i = 0; pre[i]; i++) path[n++] = pre[i];
    for (int i = 0; aumid[i] && n < 298; i++) path[n++] = aumid[i];
    path[n] = 0;
    HICON ic = shell_item_icon(path, 32);
    if (ic && pkg_icons_n < 64) {
        for (int k = 0; k < 260; k++) pkg_keys[pkg_icons_n][k] = aumid[k];
        pkg_icons[pkg_icons_n] = ic;
        pkg_icons_n++;
    }
    return ic;
}
static HICON win_icon_for(HWND h, const u16 *exe) {
    usize r = 0;
    HICON ic = 0;
    if (SendMessageTimeoutW(h, 0x007Fu, 1u, 0, 0x0002u | 0x0001u, 200u, &r) && r) ic = (HICON)r;
    if (!ic) ic = (HICON)GetClassLongPtrW(h, -14);
    if (!ic && SendMessageTimeoutW(h, 0x007Fu, 2u, 0, 0x0002u | 0x0001u, 200u, &r) && r) ic = (HICON)r;
    if (!ic && SendMessageTimeoutW(h, 0x007Fu, 0u, 0, 0x0002u | 0x0001u, 200u, &r) && r) ic = (HICON)r;
    if (!ic && exe && exe[0]) {
        u16 aumid[256];
        win_package_aumid(h, exe, aumid, 256);
        if (aumid[0]) ic = package_icon(aumid);
    }
    if (!ic && exe && exe[0]) {
        HICON big = 0;
        if (PrivateExtractIconsW(exe, 0, 32, 32, &big, NULL, 1, 0) > 0) ic = big;
    }
    return ic;
}
static BOOL WINAPI enum_win_cb(HWND h, LPARAM l) {
    (void)l;
    if (tmp_n >= 64) return 1;
    if (!IsWindowVisible(h)) return 1;
    i32 ex = GetWindowLongW(h, -20);
    if (ex & 0x00000080) return 1;
    if (ex & 0x08000000) return 1;
    if (!(ex & 0x00040000) && GetWindow(h, 4)) return 1;
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId()) return 1;
    u32 cloaked = 0;
    if (DwmGetWindowAttribute(h, 14, &cloaked, 4) >= 0 && cloaked) return 1;
    u16 title[128];
    if (!win_title(h, title, 128)) return 1;
    int i = tmp_n;
    for (int k = 0; title[k] && k < 127; k++) tmp_wins[i].title[k] = title[k];
    tmp_wins[i].title[127] = 0;
    tmp_wins[i].hwnd = h;
    tmp_wins[i].minimized = IsIconic(h) ? 1 : 0;
    tmp_wins[i].pid = pid;
    proc_exe_path((u32)pid, tmp_wins[i].exe, 260);
    tmp_wins[i].icon = win_icon_for(h, tmp_wins[i].exe);
    tmp_n++;
    return 1;
}
static u32 WINAPI wins_worker(void *arg) {
    (void)arg;
    for (;;) {
        wins_pending = 0;
        tmp_n = 0;
        EnumWindows(enum_win_cb, 0);
        wlock();
        wins_n = tmp_n;
        for (int i = 0; i < tmp_n; i++) wins[i] = tmp_wins[i];
        wunlock();
        if (wins_hwnd) PostMessageW(wins_hwnd, 0x800Au, 0, 0);
        if (!wins_pending) break;
    }
    wins_busy = 0;
    return 0;
}
void sn_windows_request(HWND hwnd) {
    wins_hwnd = hwnd;
    if (wins_busy) { wins_pending = 1; return; }
    wins_busy = 1;
    HANDLE t = CreateThread(NULL, 0, wins_worker, NULL, 0, NULL);
    if (t) CloseHandle(t); else wins_busy = 0;
}
int sn_windows_refresh(void) { wlock(); int n = wins_n; wunlock(); return n; }
u64 sn_window_hwnd(int i) { wlock(); u64 v = (i >= 0 && i < wins_n) ? (u64)(usize)wins[i].hwnd : 0; wunlock(); return v; }
u64 sn_window_title(int i, u16 *buf, usize cap) {
    wlock();
    if (i < 0 || i >= wins_n || cap == 0) { wunlock(); return 0; }
    usize n = 0;
    while (wins[i].title[n] && n < cap - 1) { buf[n] = wins[i].title[n]; n++; }
    buf[n] = 0;
    wunlock();
    return (u64)n;
}
u64 sn_window_exe(int i, u16 *buf, usize cap) {
    wlock();
    if (i < 0 || i >= wins_n || cap == 0) { wunlock(); return 0; }
    usize n = 0;
    while (wins[i].exe[n] && n < cap - 1) { buf[n] = wins[i].exe[n]; n++; }
    buf[n] = 0;
    wunlock();
    return (u64)n;
}
int sn_window_pid(int i) { wlock(); int v = (i >= 0 && i < wins_n) ? (int)wins[i].pid : 0; wunlock(); return v; }
int sn_window_minimized(int i) { wlock(); int v = (i >= 0 && i < wins_n) ? wins[i].minimized : 0; wunlock(); return v; }
u64 sn_foreground(void) { return (u64)(usize)GetForegroundWindow(); }
void sn_window_activate(int i) {
    wlock();
    if (i < 0 || i >= wins_n) { wunlock(); return; }
    HWND h = wins[i].hwnd;
    wunlock();
    if (GetForegroundWindow() == h) { ShowWindowAsync(h, 6); return; }
    if (IsIconic(h)) { ShowWindowAsync(h, 9); PostMessageW(h, 0x0112u, 0xF120u, 0); }
    HWND pop = GetLastActivePopup(h);
    HWND target = pop ? pop : h;
    if (!SetForegroundWindow(target)) SwitchToThisWindow(target, 1);
}
void sn_window_focus_hwnd(u64 hwnd) {
    HWND h = (HWND)(usize)hwnd;
    if (!h || !IsWindow(h)) return;
    if (GetForegroundWindow() == h) { ShowWindowAsync(h, 6); return; }
    if (IsIconic(h)) { ShowWindowAsync(h, 9); PostMessageW(h, 0x0112u, 0xF120u, 0); }
    HWND pop = GetLastActivePopup(h);
    HWND target = pop ? pop : h;
    if (!SetForegroundWindow(target)) SwitchToThisWindow(target, 1);
}
void sn_window_close_hwnd(u64 hwnd) { PostMessageW((HWND)(usize)hwnd, 0x0010, 0, 0); }
int sn_window_close_pid(int pid) {
    int n = 0;
    wlock();
    for (int i = 0; i < wins_n; i++) if ((int)wins[i].pid == pid) { PostMessageW(wins[i].hwnd, 0x0010, 0, 0); n++; }
    wunlock();
    return n;
}
int sn_process_terminate(int pid) {
    HANDLE p = OpenProcess(0x0001, 0, (DWORD)pid);
    if (!p) return 0;
    BOOL ok = TerminateProcess(p, 1);
    CloseHandle(p);
    return ok ? 1 : 0;
}
HICON sn_window_icon(int i) {
    wlock();
    HICON ic = (i >= 0 && i < wins_n) ? wins[i].icon : 0;
    wunlock();
    return ic;
}
typedef struct { u16 *verb; u16 *target; u16 *args; } LaunchJob;
static DWORD WINAPI launch_worker(void *p) {
    LaunchJob *j = (LaunchJob *)p;
    if (j) {
        /* Shell extensions behind .lnk and shell:AppsFolder launches are COM objects. */
        CoInitializeEx(NULL, 2);
        ShellExecuteW(NULL, j->verb && j->verb[0] ? j->verb : NULL, j->target, j->args, NULL, 5);
        if (j->verb) GlobalFree(j->verb);
        if (j->target) GlobalFree(j->target);
        if (j->args) GlobalFree(j->args);
        GlobalFree(j);
    }
    return 0;
}
static u16 *dup_wide_alloc(const u16 *src) {
    if (!src) return NULL;
    int n = 0; while (src[n] && n < 4096) n++;
    u16 *dst = (u16 *)GlobalAlloc(0x0040u, (usize)(n + 1) * sizeof(u16));
    if (!dst) return NULL;
    for (int i = 0; i <= n; i++) dst[i] = src[i];
    return dst;
}
static int launch_async(const u16 *verb, const u16 *target, const u16 *args) {
    LaunchJob *j = (LaunchJob *)GlobalAlloc(0x0040u, sizeof(LaunchJob));
    if (!j) return 0;
    j->verb = dup_wide_alloc(verb);
    j->target = dup_wide_alloc(target);
    j->args = dup_wide_alloc(args);
    HANDLE t = CreateThread(NULL, 0, launch_worker, j, 0, NULL);
    if (t) { CloseHandle(t); return 1; }
    if (j->verb) GlobalFree(j->verb);
    if (j->target) GlobalFree(j->target);
    if (j->args) GlobalFree(j->args);
    GlobalFree(j);
    return 0;
}
void sn_shell_launch(const u16 *target) { launch_async(NULL, target, NULL); }
void sn_shell_execute(const u16 *verb, const u16 *target, const u16 *args) { launch_async(verb, target, args); }
void sn_show_properties(const u16 *path) {
    const u16 *verb = (const u16 *)u"properties";
    ShellExecuteW(NULL, verb, path, NULL, NULL, 5);
}

/* real icon lookup for pins that have no running window yet */
static u16 app_icon_keys[64][260];
static HICON app_icons[64]; static int app_icons_n = 0;
static void resolve_pin_path(const u16 *target, u16 *out, usize cap) {
    out[0] = 0;
    if (!target || !target[0]) return;
    int has_sep = 0;
    for (int i = 0; target[i]; i++) if (target[i] == '\\' || target[i] == '/' || target[i] == ':') has_sep = 1;
    if (has_sep) {
        usize n = 0; while (target[n] && n < cap - 1) { out[n] = target[n]; n++; } out[n] = 0;
        return;
    }
    u16 base[260]; int bl = 0;
    for (int i = 0; target[i] && bl < 259; i++) {
        u16 c = target[i];
        if (c >= 'A' && c <= 'Z') c = (u16)(c + 32);
        base[bl++] = c;
    }
    base[bl] = 0;
    int is_explorer = (bl == 12 && base[0] == 'e' && base[1] == 'x' && base[2] == 'p' && base[3] == 'l' && base[4] == 'o' && base[5] == 'r' && base[6] == 'e' && base[7] == 'r' && base[8] == '.');
    u16 windir[260]; DWORD wn = GetEnvironmentVariableW((const u16 *)u"WINDIR", windir, 260);
    if (is_explorer && wn > 0 && wn < 250) {
        usize n = 0; for (usize i = 0; i < wn && n < cap - 1; i++) out[n++] = windir[i];
        const u16 *tail = (const u16 *)u"\\explorer.exe";
        for (int i = 0; tail[i] && n < cap - 1; i++) out[n++] = tail[i];
        out[n] = 0; return;
    }
    /* SearchPathW checks PATH and the Windows/System32 directories. */
    if (SearchPathW(NULL, target, NULL, (DWORD)cap, out, NULL) > 0) return;
    u16 lad[260]; DWORD ln = GetEnvironmentVariableW((const u16 *)u"LOCALAPPDATA", lad, 260);
    if (ln > 0 && ln < 200) {
        usize n = 0; for (usize i = 0; i < ln && n < cap - 1; i++) out[n++] = lad[i];
        const u16 *mid = (const u16 *)u"\\Microsoft\\WindowsApps\\";
        for (int i = 0; mid[i] && n < cap - 1; i++) out[n++] = mid[i];
        for (int i = 0; target[i] && n < cap - 1; i++) out[n++] = target[i];
        out[n] = 0;
        if (GetFileAttributesW(out) != 0xFFFFFFFFu) return;
    }
    out[0] = 0;
}
/* IShellItemImageFactory handles .exe, .lnk and shell:AppsFolder\<AUMID> uniformly. */
extern i32 WINAPI SHCreateItemFromParsingName(const u16 *, void *, const GUID *, void **);
extern HBITMAP WINAPI CreateBitmap(i32, i32, u32, u32, const void *);
extern HICON WINAPI CreateIconIndirect(void *);
static const GUID IID_IShellItemImageFactory = {0xbcc18b79,0xba16,0x442f,{0x80,0xc4,0x8a,0x59,0xc3,0x0c,0x46,0x3b}};
typedef struct { i32 cx, cy; } IconSize;
static HICON shell_item_icon(const u16 *path, int px) {
    if (!path || !path[0]) return 0;
    void *factory = 0;
    if (SHCreateItemFromParsingName(path, NULL, &IID_IShellItemImageFactory, &factory) < 0 || !factory) return 0;
    HBITMAP bmp = 0;
    IconSize size = { px, px };
    typedef i32 (WINAPI *getimg_t)(void *, IconSize, i32, HBITMAP *);
    i32 hr = ((getimg_t)V(factory)[3])(factory, size, 0x4 /* SIIGBF_ICONONLY */, &bmp);
    REL(factory);
    if (hr < 0 || !bmp) return 0;
    struct { i32 type, w, h, stride; u16 planes, bpp; void *bits; } bm;
    HICON ic = 0;
    if (GetObjectW(bmp, (i32)sizeof(bm), &bm) && bm.w > 0 && bm.h > 0) {
        HBITMAP mask = CreateBitmap(bm.w, bm.h, 1, 1, NULL);
        struct { BOOL icon; DWORD x, y; HBITMAP mask, color; } ii = { 1, 0, 0, mask, bmp };
        ic = CreateIconIndirect(&ii);
        if (mask) DeleteObject(mask);
    }
    DeleteObject(bmp);
    return ic;
}
static int has_prefix_ci(const u16 *s, const u16 *prefix) {
    for (int i = 0; prefix[i]; i++) {
        u16 a = s[i], b = prefix[i];
        if (a >= 'A' && a <= 'Z') a = (u16)(a + 32);
        if (a != b) return 0;
    }
    return 1;
}
HICON sn_pin_icon(const u16 *target) {
    if (!target || !target[0]) return 0;
    int keylen = 0; while (target[keylen] && keylen < 259) keylen++;
    for (int i = 0; i < app_icons_n; i++) {
        int same = 1;
        for (int k = 0; k <= keylen; k++) if (app_icon_keys[i][k] != target[k]) { same = 0; break; }
        if (same) return app_icons[i];
    }
    u16 resolved[520];
    resolve_pin_path(target, resolved, 520);
    SHFILEINFOW info; info.hIcon = 0; info.iIcon = 0; info.dwAttributes = 0;
    u32 flags = 0x100u; /* SHGFI_ICON | SHGFI_LARGEICON */
    if (resolved[0] && SHGetFileInfoW(resolved, 0, &info, sizeof(info), flags) && info.hIcon) {
        /* got icon */
    }
    HICON ic = info.hIcon;
    if (!ic) {
        CoInitializeEx(NULL, 2);
        const u16 *src = resolved[0] ? resolved : target;
        ic = shell_item_icon(src, 32);
        if (!ic && !resolved[0] && !has_prefix_ci(target, (const u16 *)u"shell:")) {
            /* Store/MSIX apps are pinned by AUMID. */
            u16 apps[400]; int n = 0;
            const u16 *pre = (const u16 *)u"shell:AppsFolder\\";
            for (int i = 0; pre[i] && n < 380; i++) apps[n++] = pre[i];
            for (int i = 0; target[i] && n < 398; i++) apps[n++] = target[i];
            apps[n] = 0;
            ic = shell_item_icon(apps, 32);
        }
    }
    if (!ic && resolved[0]) {
        HICON big = 0;
        if (PrivateExtractIconsW(resolved, 0, 32, 32, &big, NULL, 1, 0) > 0) ic = big;
    }
    if (!ic && !resolved[0] && SHGetFileInfoW(target, 0, &info, sizeof(info), flags | 0x10u) && info.hIcon) {
        ic = info.hIcon; /* generic icon for the file extension */
    }
    /* Never borrow another app's icon (the old fallback showed Explorer's icon for any failure). */
    if (!ic) ic = LoadIconW(NULL, (LPCWSTR)(usize)32512);
    if (app_icons_n < 64) {
        for (int k = 0; k <= keylen; k++) app_icon_keys[app_icons_n][k] = target[k];
        app_icons[app_icons_n] = ic;
        app_icons_n++;
    }
    return ic;
}

/* ---------------------------------------------------------------- application icon */
extern HANDLE WINAPI LoadImageW(HINSTANCE, LPCWSTR, u32, i32, i32, u32);
/* Icon resource 1 (assets/smooth.ico, RT_GROUP_ICON 1) at the system size.
 * small != 0: SM_CXSMICON/SM_CYSMICON (tray, title bar); otherwise SM_CXICON/SM_CYICON.
 * Falls back to the stock application icon only if the resource is missing. */
u64 sn_app_icon(int small) {
    HINSTANCE inst = (HINSTANCE)(usize)GetModuleHandleW(NULL);
    i32 cx = GetSystemMetrics(small ? 49 : 11);
    i32 cy = GetSystemMetrics(small ? 50 : 12);
    HANDLE ic = LoadImageW(inst, (LPCWSTR)(usize)1, 1 /* IMAGE_ICON */, cx, cy, 0);
    if (!ic) ic = (HANDLE)LoadIconW(inst, (LPCWSTR)(usize)1);
    if (!ic) ic = (HANDLE)LoadIconW(NULL, (LPCWSTR)(usize)32512);
    return (u64)(usize)ic;
}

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
    nid.hIcon = (HICON)(usize)sn_app_icon(1);
    for (int i = 0; i < 127 && tip[i]; i++) nid.szTip[i] = tip[i];
    nid.szTip[127] = 0;
    return Shell_NotifyIconW(0, &nid) ? 1 : 0;
}
int sn_tray_remove(void) { return Shell_NotifyIconW(2, &nid) ? 1 : 0; }
int sn_set_a11y_name(HWND hwnd, const u16 *name) { return SetWindowTextW(hwnd, name) ? 1 : 0; }
int sn_tray_menu(HWND hwnd, const u16 *l_settings, const u16 *l_show, const u16 *l_restore, const u16 *l_quit) {
    POINT p; GetCursorPos(&p);
    SetForegroundWindow(hwnd);
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, 0, 4, l_settings);
    AppendMenuW(m, 0, 1, l_show);
    AppendMenuW(m, 0, 2, l_restore);
    AppendMenuW(m, 0, 3, l_quit);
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
static int is_explorer_bar(HWND h) {
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    if (!pid) return 0;
    u16 exe[260];
    proc_exe_path((u32)pid, exe, 260);
    int n = 0; while (exe[n]) n++;
    if (n < 12) return 0;
    const u16 *tail = (const u16 *)u"explorer.exe";
    for (int i = 0; i < 12; i++) {
        u16 c = exe[n - 12 + i];
        if (c >= 'A' && c <= 'Z') c = (u16)(c + 32);
        if (c != tail[i]) return 0;
    }
    return 1;
}
int sn_find_bars(void) {
    int n = 0;
    HWND h = NULL;
    const u16 c1[] = { 'S','h','e','l','l','_','T','r','a','y','W','n','d',0 };
    const u16 c2[] = { 'S','h','e','l','l','_','S','e','c','o','n','d','a','r','y','T','r','a','y','W','n','d',0 };
    while ((h = FindWindowExW(NULL, h, c1, NULL)) != NULL && n < 32) if (is_explorer_bar(h)) bar_list[n++] = (u64)(usize)h;
    h = NULL;
    while ((h = FindWindowExW(NULL, h, c2, NULL)) != NULL && n < 32) if (is_explorer_bar(h)) bar_list[n++] = (u64)(usize)h;
    bar_count = n;
    return n;
}
u64 sn_bar_at(int i) { return (i >= 0 && i < bar_count) ? bar_list[i] : 0; }
u64 sn_tray_hwnd(void) { return sn_find_bars() > 0 ? bar_list[0] : 0; }
void sn_show_bar(u64 h, int show) { ShowWindowAsync((HWND)(usize)h, show ? 8 : 0); }
int sn_bar_visible(u64 h) { return IsWindowVisible((HWND)(usize)h) ? 1 : 0; }
int sn_cursor_inside_bar(void) {
    POINT p; GetCursorPos(&p);
    int n = sn_find_bars();
    for (int i = 0; i < n; i++) {
        RECT r;
        if (GetWindowRect((HWND)(usize)bar_list[i], &r) && p.x >= r.left && p.x < r.right && p.y >= r.top && p.y < r.bottom) return 1;
    }
    return 0;
}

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
    return sn_wait_exit_code(pid);
}
int sn_wait_exit_code(int pid) {
    HANDLE h = OpenProcess(0x00101000, 0, (DWORD)pid);
    if (!h) return -1;
    WaitForSingleObject(h, 0xFFFFFFFF);
    u32 code = 0;
    extern BOOL WINAPI GetExitCodeProcess(HANDLE, u32 *);
    GetExitCodeProcess(h, &code);
    CloseHandle(h);
    return (int)code;
}
int sn_process_lived_ms(int pid) {
    HANDLE h = OpenProcess(0x1000, 0, (DWORD)pid);
    if (!h) return 0;
    u64 c[4]; for (int i = 0; i < 4; i++) c[i] = 0;
    int ok = GetProcessTimes(h, &c[0], &c[1], &c[2], &c[3]);
    CloseHandle(h);
    if (!ok) return 0;
    extern void WINAPI GetSystemTimeAsFileTime(void *);
    u64 now[2] = { 0, 0 };
    GetSystemTimeAsFileTime(&now);
    u64 now100 = now[0];
    if (now100 <= c[0]) return 0;
    return (int)((now100 - c[0]) / 10000ULL);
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
static HWND audio_hwnd = 0;
static void *audio_vol = 0;
void sn_audio_set_hwnd(HWND h) { audio_hwnd = h; }
typedef struct { void *vt; u32 refs; } VolCb;
static i32 WINAPI vcb_qi(void *self, const GUID *iid, void **out) { (void)iid; if (out) *out = self; return 0; }
static u32 WINAPI vcb_addref(void *self) { ((VolCb *)self)->refs++; return ((VolCb *)self)->refs; }
static u32 WINAPI vcb_release(void *self) { ((VolCb *)self)->refs--; return ((VolCb *)self)->refs; }
static i32 WINAPI vcb_notify(void *self, void *data) { (void)self; (void)data; if (audio_hwnd) PostMessageW(audio_hwnd, 0x8007, 0, 0); return 0; }
static void *vcb_vt[4] = { (void *)vcb_qi, (void *)vcb_addref, (void *)vcb_release, (void *)vcb_notify };
static VolCb g_vcb = { vcb_vt, 1 };
static void *audio_volume(void) {
    if (audio_vol) return audio_vol;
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
    typedef i32 (WINAPI *regcb_t)(void *, void *);
    ((regcb_t)V(vol)[3])(vol, &g_vcb);
    audio_vol = vol;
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
    return 1;
}

/* ---------------------------------------------------------------- network / power */
/* Resolved at run time so WININET.dll is not a static import: the network pill only asks
 * Windows whether a connection is configured, and the updater loads WinInet the same way. */
int sn_net_state(void) {
    u32 f = 0;
    typedef i32 (WINAPI *ics_t)(u32 *, u32);
    HMODULE wi = (HMODULE)(usize)LoadLibraryW((const u16 *)u"wininet.dll");
    ics_t connected;
    if (!wi) return 0;
    connected = (ics_t)GetProcAddress(wi, "InternetGetConnectedState");
    if (!connected) return 0;
    return connected(&f, 0) ? 1 : 0;
}
typedef struct { void *Next; u32 ComboIndex; char AdapterName[260]; char Description[132]; u32 AddressLength; u8 Address[8]; u32 Index; u32 Type; u8 rest[704 - 424]; } IPAdapterInfo;
static IPAdapterInfo net_info[8]; static int net_info_n = 0; static int net_info_ok = 0;
static void net_probe(void) {
    if (net_info_ok) return;
    u32 size = sizeof(net_info);
    net_info_n = 0;
    if (GetAdaptersInfo(net_info, &size) == 0) {
        IPAdapterInfo *p = net_info;
        while (p && net_info_n < 8) {
            IPAdapterInfo copy = *p;
            net_info[net_info_n] = copy;
            net_info[net_info_n].Next = NULL;
            net_info_n++;
            p = (IPAdapterInfo *)p->Next;
        }
    }
    net_info_ok = 1;
}
int sn_net_flags(void) {
    int on = sn_net_state();
    net_probe();
    int wireless = 0;
    for (int i = 0; i < net_info_n; i++) if (net_info[i].Type == 71) wireless = 1;
    return (on ? 1 : 0) | (wireless ? 2 : 0);
}
u64 sn_net_name(u16 *buf, usize cap) {
    net_probe();
    const char *name = "";
    for (int i = 0; i < net_info_n; i++) if (net_info[i].Description[0]) { name = net_info[i].Description; break; }
    int n = MultiByteToWideChar(0, 0, name, -1, buf, (int)cap);
    if (n <= 0) { if (cap > 0) buf[0] = 0; return 0; }
    return (u64)(n - 1);
}
u64 sn_net_refresh(void) { net_info_ok = 0; net_probe(); return (u64)net_info_n; }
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

/* ---------------------------------------------------------------- monitors */
typedef struct { RECT rc; RECT work; u32 dpi; int primary; } SnMon;
static SnMon sn_mons[8]; static int sn_mon_n = 0;
typedef i32 (WINAPI *gdfm_t)(HANDLE, i32, u32 *, u32 *);
static int sn_mon_cb(HANDLE m, HDC dc, RECT *r, i64 data) {
    (void)dc; (void)data;
    if (sn_mon_n >= 8 || !r) return 1;
    SnMon *x = &sn_mons[sn_mon_n];
    x->rc = *r;
    extern i32 WINAPI GetMonitorInfoW(HANDLE, void *);
    struct { u32 cbSize; RECT rcMonitor; RECT rcWork; u32 dwFlags; } mi;
    mi.cbSize = sizeof(mi); mi.rcMonitor = *r; mi.rcWork = *r; mi.dwFlags = 0;
    if (GetMonitorInfoW(m, &mi)) x->work = mi.rcWork;
    else x->work = *r;
    x->primary = (mi.dwFlags & 1) ? 1 : 0;
    x->dpi = 96;
    static gdfm_t gdfm = NULL; static int tried = 0;
    if (!tried) { tried = 1; HMODULE sh = (HMODULE)(usize)LoadLibraryW((const u16 *)u"shcore.dll"); if (sh) gdfm = (gdfm_t)GetProcAddress(sh, "GetDpiForMonitor"); }
    if (gdfm) { u32 dx = 96, dy = 96; if (gdfm(m, 0, &dx, &dy) == 0 && dx >= 72) x->dpi = dx; }
    sn_mon_n++;
    return 1;
}
int sn_monitors_refresh(void) {
    sn_mon_n = 0;
    EnumDisplayMonitors(NULL, NULL, sn_mon_cb, 0);
    if (sn_mon_n == 0) {
        SnMon *x = &sn_mons[0];
        x->rc.left = 0; x->rc.top = 0; x->rc.right = GetSystemMetrics(0); x->rc.bottom = GetSystemMetrics(1);
        x->work = x->rc; x->dpi = 96; x->primary = 1; sn_mon_n = 1;
    }
    return sn_mon_n;
}
int sn_monitor_count(void) { if (sn_mon_n == 0) sn_monitors_refresh(); return sn_mon_n; }
i64 sn_monitor_l(int i) { if (i < 0 || i >= sn_mon_n) return 0; return sn_mons[i].rc.left; }
i64 sn_monitor_t(int i) { if (i < 0 || i >= sn_mon_n) return 0; return sn_mons[i].rc.top; }
i64 sn_monitor_r(int i) { if (i < 0 || i >= sn_mon_n) return 0; return sn_mons[i].rc.right; }
i64 sn_monitor_b(int i) { if (i < 0 || i >= sn_mon_n) return 0; return sn_mons[i].rc.bottom; }
i64 sn_monitor_wl(int i) { if (i < 0 || i >= sn_mon_n) return 0; return sn_mons[i].work.left; }
i64 sn_monitor_wt(int i) { if (i < 0 || i >= sn_mon_n) return 0; return sn_mons[i].work.top; }
i64 sn_monitor_wr(int i) { if (i < 0 || i >= sn_mon_n) return 0; return sn_mons[i].work.right; }
i64 sn_monitor_wb(int i) { if (i < 0 || i >= sn_mon_n) return 0; return sn_mons[i].work.bottom; }
int sn_monitor_dpi(int i) { if (i < 0 || i >= sn_mon_n) return 96; return (int)sn_mons[i].dpi; }
int sn_primary_index(void) {
    if (sn_mon_n == 0) sn_monitors_refresh();
    for (int i = 0; i < sn_mon_n; i++) if (sn_mons[i].primary) return i;
    return 0;
}
int sn_fullscreen_monitor(void) {
    if (sn_mon_n == 0) sn_monitors_refresh();
    HWND h = GetForegroundWindow();
    if (!h) return 0;
    u16 cls[64];
    if (GetClassNameW(h, cls, 64) <= 0) return 0;
    struct { const u16 *n; } skip[6] = {
        { (const u16 *)u"Progman" }, { (const u16 *)u"WorkerW" }, { (const u16 *)u"Shell_TrayWnd" },
        { (const u16 *)u"Shell_SecondaryTrayWnd" }, { (const u16 *)u"MultitaskingViewFrame" }, { (const u16 *)u"Windows.UI.Core.CoreWindow" }
    };
    for (int i = 0; i < 6; i++) {
        int k = 0;
        while (skip[i].n[k] && cls[k] == skip[i].n[k]) k++;
        if (skip[i].n[k] == 0 && cls[k] == 0) return 0;
    }
    RECT r;
    if (!GetWindowRect(h, &r)) return 0;
    for (int i = 0; i < sn_mon_n; i++) {
        RECT b = sn_mons[i].rc;
        if (r.left <= b.left && r.top <= b.top && r.right >= b.right && r.bottom >= b.bottom) return i + 1;
    }
    return 0;
}

/* ---------------------------------------------------------------- appbar strip */
int sn_strip_set(HWND hwnd, int edge, int size, int reserve) {
    struct { u32 cbSize; u64 hWnd; u32 uCallbackMessage, uEdge; RECT rc; i64 lParam; } d;
    d.cbSize = sizeof(d); d.hWnd = (u64)(usize)hwnd; d.uCallbackMessage = 0; d.uEdge = (u32)edge;
    d.rc.left = d.rc.top = d.rc.right = d.rc.bottom = 0; d.lParam = 0;
    SHAppBarMessage(0, &d);
    if (!reserve) { SHAppBarMessage(1, &d); return 1; }
    int x = GetSystemMetrics(0), y = GetSystemMetrics(1);
    if (edge == 0) { d.rc.left = 0; d.rc.top = 0; d.rc.right = x; d.rc.bottom = size; }
    else if (edge == 1) { d.rc.left = 0; d.rc.top = y - size; d.rc.right = x; d.rc.bottom = y; }
    else if (edge == 2) { d.rc.left = 0; d.rc.top = 0; d.rc.right = size; d.rc.bottom = y; }
    else { d.rc.left = x - size; d.rc.top = 0; d.rc.right = x; d.rc.bottom = y; }
    SHAppBarMessage(2, &d);
    return 1;
}
int sn_strip_remove(HWND hwnd) {
    struct { u32 cbSize; u64 hWnd; u32 uCallbackMessage, uEdge; RECT rc; i64 lParam; } d;
    d.cbSize = sizeof(d); d.hWnd = (u64)(usize)hwnd; d.uCallbackMessage = 0; d.uEdge = 0;
    d.rc.left = d.rc.top = d.rc.right = d.rc.bottom = 0; d.lParam = 0;
    SHAppBarMessage(1, &d);
    return 1;
}

/* ---------------------------------------------------------------- settle */
int sn_taskbar_settle(int edge, int size) {
    int n = sn_find_bars();
    int visible = 0;
    for (int i = 0; i < n; i++) if (sn_bar_visible(bar_list[i])) visible++;
    if (visible == 0) return 0;
    return 1;
}

/* ---------------------------------------------------------------- registry / theme */
u32 sn_reg_dword(const u16 *subkey, const u16 *name, u32 fallback) {
    HANDLE h = 0;
    if (RegOpenKeyExW(HKCU, subkey, 0, 0x0001, &h) != 0 || !h) return fallback;
    u32 v = 0, type = 0, sz = 4;
    i32 r = RegQueryValueExW(h, name, NULL, &type, (u8 *)&v, &sz);
    RegCloseKey(h);
    if (r != 0 || type != 4) return fallback;
    return v;
}
int sn_reg_binary(const u16 *subkey, const u16 *name, u8 *buf, u32 cap) {
    HANDLE h = 0;
    if (RegOpenKeyExW(HKCU, subkey, 0, 0x0001, &h) != 0 || !h) return 0;
    u32 type = 0, sz = cap;
    i32 r = RegQueryValueExW(h, name, NULL, &type, buf, &sz);
    RegCloseKey(h);
    if (r != 0 || type != 3) return 0;
    return (int)sz;
}
int sn_apps_light_theme(void) {
    const u16 *k = (const u16 *)u"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    const u16 *n = (const u16 *)u"AppsUseLightTheme";
    return (int)sn_reg_dword(k, n, 0);
}
int sn_transparency_enabled(void) {
    const u16 *k = (const u16 *)u"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    const u16 *n = (const u16 *)u"EnableTransparency";
    return (int)sn_reg_dword(k, n, 1);
}
u32 sn_colorization(void) {
    const u16 *k = (const u16 *)u"Software\\Microsoft\\Windows\\DWM";
    const u16 *n = (const u16 *)u"ColorizationColor";
    return sn_reg_dword(k, n, 0xC40078D7u);
}
int sn_startup_approved_disabled(const u16 *name) {
    u8 data[8];
    const u16 *k1 = (const u16 *)u"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\StartupApproved\\StartupFolder";
    const u16 *k2 = (const u16 *)u"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\StartupApproved\\Run";
    int n = -1;
    n = sn_reg_binary(k1, name, data, 8);
    if (n <= 0) n = sn_reg_binary(k2, name, data, 8);
    if (n <= 0) return 0;
    return (data[0] & 1) ? 1 : 0;
}
int sn_remove_dir_if_empty(const u16 *path) {
    return RemoveDirectoryW(path) ? 1 : 0;
}
void sn_set_window_dark(HWND hwnd, int dark) {
    u32 v = dark ? 1u : 0u;
    DwmSetWindowAttribute(hwnd, 20, &v, 4);
}

/* ---------------------------------------------------------------- hooks */
static HWND hook_hwnd = 0;
static u32 hook_msg = 0;
static void WINAPI sn_win_event_proc(HWND hwnd, u32 ev, HWND idobj, i32 idchild, u32 thread, u32 time) {
    (void)hwnd; (void)ev; (void)idobj; (void)idchild; (void)thread; (void)time;
    if (hook_hwnd) PostMessageW(hook_hwnd, 0x8008, 0, 0);
}
static HANDLE win_ev_hook = NULL;
int sn_shell_hook(HWND hwnd) {
    hook_hwnd = hwnd;
    RegisterShellHookWindow(hwnd);
    hook_msg = RegisterWindowMessageW((const u16 *)u"SHELLHOOK");
    return (int)hook_msg;
}
int sn_shell_msg(void) { return (int)hook_msg; }
void sn_shell_unhook(HWND hwnd) { (void)hwnd; }
int sn_win_event_hook(HWND hwnd) {
    hook_hwnd = hwnd;
    if (!win_ev_hook) win_ev_hook = (HANDLE)(usize)SetWinEventHook(3, 3, NULL, (void *)sn_win_event_proc, 0, 0, 0);
    return win_ev_hook ? 1 : 0;
}
void sn_win_event_unhook(void) {
    if (win_ev_hook) { UnhookWinEvent(win_ev_hook); win_ev_hook = NULL; }
}
int sn_track_leave(HWND hwnd) {
    struct { u32 cbSize; u32 dwFlags; HANDLE hwndTrack; u32 dwHoverTime; } t;
    t.cbSize = sizeof(t); t.dwFlags = 2; t.hwndTrack = hwnd; t.dwHoverTime = 400;
    return TrackMouseEvent(&t) ? 1 : 0;
}
int sn_shortcut_icon(const u16 *lnk, const u16 *icon, int idx) {
    void *link = 0;
    i32 hr = CoCreateInstance(&CLSID_ShellLink, NULL, 23, &IID_IShellLinkW, &link);
    if (hr < 0 || !link) return 0;
    typedef i32 (WINAPI *sil_t)(void *, const u16 *, int);
    ((sil_t)V(link)[17])(link, icon, idx);
    void *pf = 0;
    hr = ((i32 (WINAPI *)(void *, const GUID *, void **))V(link)[0])(link, &IID_IPersistFile, &pf);
    int ok = 0;
    if (hr >= 0 && pf) {
        typedef i32 (WINAPI *save_t)(void *, const u16 *, i32);
        ok = ((save_t)V(pf)[6])(pf, lnk, 1) >= 0;
        REL(pf);
    }
    REL(link);
    return ok ? 1 : 0;
}

/* ---------------------------------------------------------------- extras for the event-driven shell */
int sn_cursor_edge(int edge, int zone) {
    POINT p; GetCursorPos(&p);
    if (sn_mon_n == 0) sn_monitors_refresh();
    int pi = sn_primary_index();
    RECT r = pi < sn_mon_n ? sn_mons[pi].rc : sn_mons[0].rc;
    if (p.x < r.left || p.x >= r.right || p.y < r.top || p.y >= r.bottom) return 0;
    if (edge == 0) return p.y - r.top <= zone ? 1 : 0;
    return r.bottom - 1 - p.y <= zone ? 1 : 0;
}
int sn_animations_enabled(void) {
    extern i32 WINAPI SystemParametersInfoW(u32, u32, void *, u32);
    BOOL on = 1;
    if (!SystemParametersInfoW(0x1042u, 0, &on, 0)) return 1;
    return on ? 1 : 0;
}
int sn_spawn_detached(const u16 *path, const u16 *args) {
    return launch_async(NULL, path, args && args[0] ? args : NULL);
}
int sn_open_uri(const u16 *target) { return launch_async((const u16 *)u"open", target, NULL); }
int sn_open_file_location(const u16 *path) {
    return sn_open_uri(path);
}
static u16 start_names[128][64];
static u16 start_targets[128][320];
static int start_n = 0;
static int start_ok = 0;
static void start_scan_dir(const u16 *dir, int depth) {
    if (start_n >= 128 || depth > 4) return;
    u16 pat[512]; int n = 0;
    for (int i = 0; dir[i] && n < 500; i++) pat[n++] = dir[i];
    if (n > 0 && pat[n - 1] != '\\') pat[n++] = '\\';
    pat[n++] = '*'; pat[n++] = 0;
    struct { u32 attr; u64 ct, at, wt; u32 hi; u32 lo, hi2; u32 a, b, c; u16 name[260]; } fd;
    void *h = FindFirstFileW(pat, &fd);
    if (!h || h == (void *)(i64)-1) return;
    do {
        if (fd.name[0] == '.' && (fd.name[1] == 0 || (fd.name[1] == '.' && fd.name[2] == 0))) continue;
        u16 full[512]; int m = 0;
        for (int i = 0; dir[i] && m < 500; i++) full[m++] = dir[i];
        if (m > 0 && full[m - 1] != '\\') full[m++] = '\\';
        int nl = 0; while (fd.name[nl] && m < 505) { full[m++] = fd.name[nl++]; }
        full[m] = 0;
        if (fd.attr & 0x10) { start_scan_dir(full, depth + 1); continue; }
        if (start_n >= 128) break;
        int tl = 0; while (fd.name[tl] && tl < 120) tl++;
        int lowerlnk = tl >= 4;
        if (lowerlnk) {
            const u16 *t = fd.name + tl - 4;
            if (!((t[0] | 32) == 'l' && (t[1] | 32) == 'n' && (t[2] | 32) == 'k')) lowerlnk = 0;
        }
        if (lowerlnk) {
            int k = 0;
            for (; k < tl - 4 && k < 63; k++) start_names[start_n][k] = fd.name[k];
            start_names[start_n][k] = 0;
            for (int j = 0; full[j] && j < 319; j++) start_targets[start_n][j] = full[j];
            for (int j = 0; j < 320; j++) if (j >= m) { start_targets[start_n][j] = 0; break; } else if (j == m) start_targets[start_n][j] = 0;
            start_targets[start_n][319] = 0;
            start_n++;
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}
int sn_start_apps_refresh(void) {
    if (!start_ok) {
        start_n = 0;
        const u16 *a = (const u16 *)u"C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs";
        const u16 *b = (const u16 *)u"C:\\Users\\Public\\Start Menu\\Programs";
        start_scan_dir(a, 0);
        start_scan_dir(b, 0);
        u16 appdata[260]; u32 n = 0;
        extern u32 WINAPI GetEnvironmentVariableW(LPCWSTR, u16 *, u32);
        n = GetEnvironmentVariableW((const u16 *)u"APPDATA", appdata, 260);
        if (n > 0 && n < 255) {
            u16 dir[400]; int k = 0;
            for (; k < (int)n && k < 300; k++) dir[k] = appdata[k];
            const u16 *tail = (const u16 *)u"\\Microsoft\\Windows\\Start Menu\\Programs";
            for (int j = 0; tail[j]; j++) dir[k++] = tail[j];
            dir[k] = 0;
            start_scan_dir(dir, 0);
        }
        start_ok = 1;
    }
    return start_n;
}
int sn_start_app_name(int i, u16 *buf, int cap) {
    if (i < 0 || i >= start_n) return 0;
    int k = 0; for (; start_names[i][k] && k < cap - 1; k++) buf[k] = start_names[i][k];
    buf[k] = 0; return k;
}
int sn_start_app_target(int i, u16 *buf, int cap) {
    if (i < 0 || i >= start_n) return 0;
    int k = 0; for (; start_targets[i][k] && k < cap - 1; k++) buf[k] = start_targets[i][k];
    buf[k] = 0; return k;
}

u64 sn_stats_packed(void) { return (stat_wake << 32) | (stat_paint & 0xFFFFFFFFULL); }
void sn_stats_reset(void) { stat_wake = 0; stat_paint = 0; }

int sn_running_wine(void) {
    HMODULE m = (HMODULE)(usize)GetModuleHandleW((const u16 *)u"ntdll.dll");
    if (!m) return 0;
    return GetProcAddress(m, "wine_get_version") ? 1 : 0;
}

/* ---------------------------------------------------------------- uninstall helpers */
extern HANDLE WINAPI CreateToolhelp32Snapshot(DWORD, DWORD);
extern BOOL WINAPI Process32FirstW(HANDLE, void *);
extern BOOL WINAPI Process32NextW(HANDLE, void *);
extern BOOL WINAPI QueryFullProcessImageNameW(HANDLE, DWORD, LPWSTR, DWORD *);

typedef struct {
    DWORD dwSize; DWORD cntUsage; DWORD th32ProcessID; u32 pad0;
    u64 th32DefaultHeapID; DWORD th32ModuleID; DWORD cntThreads;
    DWORD th32ParentProcessID; i32 pcPriClassBase; DWORD dwFlags;
    u16 szExeFile[260];
} SN_PE32W;

static u16 sn_lower(u16 c) { return (c >= 'A' && c <= 'Z') ? (u16)(c + 32) : c; }

static int sn_path_eq(const u16 *a, const u16 *b) {
    while (*a && *b) {
        u16 x = sn_lower(*a), y = sn_lower(*b);
        if (x == '/') x = '\\';
        if (y == '/') y = '\\';
        if (x != y) return 0;
        a++; b++;
    }
    return *a == 0 && *b == 0;
}

/* Visit every process whose executable is `path`, except this process.
 * mode 0: count them. mode 1: terminate them (and wait briefly for exit). */
static int sn_image_procs(const u16 *path, int mode) {
    if (!path || !*path) return 0;
    HANDLE snap = CreateToolhelp32Snapshot(2 /* TH32CS_SNAPPROCESS */, 0);
    if (!snap || snap == (HANDLE)(i64)-1) return 0;
    SN_PE32W pe;
    for (usize i = 0; i < sizeof pe; i++) ((u8 *)&pe)[i] = 0;
    pe.dwSize = (DWORD)sizeof pe;
    DWORD self = GetCurrentProcessId();
    int n = 0;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (pe.th32ProcessID == self || pe.th32ProcessID == 0) continue;
            HANDLE p = OpenProcess(0x1000 | 0x0001 | 0x00100000, 0, pe.th32ProcessID);
            if (!p) continue;
            u16 buf[1024];
            DWORD cap = 1024;
            if (QueryFullProcessImageNameW(p, 0, buf, &cap) && sn_path_eq(buf, path)) {
                n++;
                if (mode == 1) {
                    TerminateProcess(p, 0);
                    WaitForSingleObject(p, 3000);
                }
            }
            CloseHandle(p);
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return n;
}

/* Number of other running processes whose executable file is `path`. */
int sn_image_running(const u16 *path) { return sn_image_procs(path, 0); }

/* Terminate every other process running `path` (bar, --guard and --watch helpers). */
int sn_stop_image(const u16 *path) { return sn_image_procs(path, 1); }

/* ================================================================ M3b/M4 plumbing */
extern i32 WINAPI SetWindowsHookExW(i32, void *, HMODULE, u32);
extern i32 WINAPI CallNextHookEx(HANDLE, i32, u64, i64);
extern i32 WINAPI UnhookWindowsHookEx(HANDLE);
extern HANDLE WINAPI SetClipboardData(u32, HANDLE);
extern HANDLE WINAPI GetClipboardData(u32);
extern i32 WINAPI OpenClipboard(HANDLE);
extern i32 WINAPI CloseClipboard(void);
extern i32 WINAPI EmptyClipboard(void);
extern i32 WINAPI IsClipboardFormatAvailable(u32);
extern HANDLE WINAPI GlobalAlloc(u32, usize);
extern void *WINAPI GlobalLock(HANDLE);
extern i32 WINAPI GlobalUnlock(HANDLE);
extern HANDLE WINAPI GlobalFree(HANDLE);
extern u32 WINAPI RegisterClipboardFormatW(LPCWSTR);
extern i32 WINAPI AddClipboardFormatListener(HANDLE);
extern i32 WINAPI RemoveClipboardFormatListener(HANDLE);
extern u32 WINAPI DragQueryFileW(HANDLE, u32, u16 *, u32);
extern i32 WINAPI GetWindowRect(HANDLE, RECT *);
extern i32 WINAPI SetForegroundWindow(HANDLE);
extern HANDLE WINAPI SetFocus(HANDLE);
extern HANDLE WINAPI SetCapture(HANDLE);
extern i32 WINAPI ReleaseCapture(void);
extern u32 WINAPI GetMessagePos(void);
extern HANDLE WINAPI CreateCompatibleDC(HDC);
extern HANDLE WINAPI CreateCompatibleBitmap(HDC, i32, i32);
extern HANDLE WINAPI SelectObject(HDC, HANDLE);
extern i32 WINAPI BitBlt(HDC, i32, i32, i32, i32, HDC, i32, i32, u32);
extern HDC WINAPI GetDC(HANDLE);
extern i32 WINAPI ReleaseDC(HANDLE, HDC);
extern i32 WINAPI GetDIBits(HDC, HANDLE, u32, u32, void *, void *, u32);
extern HANDLE WINAPI CreateDIBSection(HDC, const void *, u32, void **, HANDLE, u32);
extern i32 WINAPI GetSystemMetrics(i32);
extern i32 WINAPI InvalidateRect(HANDLE, const RECT *, i32);
extern i32 WINAPI FillRect(HDC, const RECT *, HANDLE);
typedef void * (WINAPI *InternetOpenW_t)(LPCWSTR, u32, LPCWSTR, LPCWSTR, u32);
typedef void * (WINAPI *InternetOpenUrlW_t)(void *, LPCWSTR, LPCWSTR, u32, u32, usize);
typedef i32 (WINAPI *InternetReadFile_t)(void *, void *, u32, u32 *);
typedef i32 (WINAPI *InternetCloseHandle_t)(void *);
typedef i32 (WINAPI *CryptAcquireContextW_t)(usize *, LPCWSTR, LPCWSTR, u32, u32);
typedef i32 (WINAPI *CryptCreateHash_t)(usize, u32, usize, u32, usize *);
typedef i32 (WINAPI *CryptHashData_t)(usize, const u8 *, u32, u32);
typedef i32 (WINAPI *CryptGetHashParam_t)(usize, u32, u8 *, u32 *, u32);
typedef i32 (WINAPI *CryptDestroyHash_t)(usize);
typedef i32 (WINAPI *CryptReleaseContext_t)(usize, u32);
extern HANDLE WINAPI CreateFileW(LPCWSTR, u32, u32, void *, u32, u32, HANDLE);
extern i32 WINAPI WriteFile(HANDLE, const void *, u32, u32 *, void *);
extern i32 WINAPI CloseHandle(HANDLE);
extern u32 WINAPI MoveFileExW(LPCWSTR, LPCWSTR, u32);
extern i32 WINAPI SHQueryUserNotificationState(u32 *);
extern i64 WINAPI DwmRegisterThumbnail(HANDLE, HANDLE);
extern i32 WINAPI DwmUnregisterThumbnail(i64);
extern i32 WINAPI DwmUpdateThumbnailProperties(i64, const void *);
extern u32 WINAPI MapVirtualKeyW(u32, u32);

void sn_activate(HWND hwnd) {
    ShowWindowAsync(hwnd, 9);
    if (!SetForegroundWindow(hwnd)) SwitchToThisWindow(hwnd, 1);
    SetFocus(hwnd);
}

/* ---- keyboard hook: dedicated thread so typing never waits on the bar ---- */
static HANDLE key_hook = NULL;
static HANDLE key_thread = NULL;
static volatile i32 key_hook_on = 0;
static volatile u32 key_tid = 0;
static int tab_swallow = 0;
static i32 WINAPI key_proc(int code, u64 wparam, i64 lparam) {
    if (code >= 0 && lparam) {
        struct { u32 vk, scan, flags, time; usize extra; } *k = (void *)lparam;
        u32 vk = k->vk;
        int down = (wparam == 0x100 || wparam == 0x104);
        int up = (wparam == 0x101 || wparam == 0x105);
        int win = (GetAsyncKeyState(0x5B) & 0x8000) != 0 || (GetAsyncKeyState(0x5C) & 0x8000) != 0;
        int alt = (GetAsyncKeyState(0x12) & 0x8000) != 0;
        int shift = (GetAsyncKeyState(0x10) & 0x8000) != 0;
        if (vk == 0x5B || vk == 0x5C) {
            if (down && !(k->flags & 0x80)) sn_hook_push(0x9101, 0, 0, 0);
            return CallNextHookEx(key_hook, code, wparam, lparam);
        }
        if (vk == 0x09 && alt) {
            if (down) { sn_hook_push(0x9102, shift ? 1 : 0, 0, 0); tab_swallow = 1; return 1; }
            if (up && tab_swallow) { tab_swallow = 0; sn_hook_push(0x9102, 2, 0, 0); return 1; }
        }
        if (vk == 0x56 && win && down) { sn_hook_push(0x9103, 0, 0, 0); return 1; }
        if (vk == 0x53 && win && shift && down) { sn_hook_push(0x9104, 0, 0, 0); return 1; }
    }
    return CallNextHookEx(key_hook, code, wparam, lparam);
}
static u32 WINAPI key_thread_proc(void *arg) {
    (void)arg;
    key_tid = GetCurrentThreadId();
    SetThreadPriority(GetCurrentThread(), 15);
    key_hook = (HANDLE)(usize)SetWindowsHookExW(13, (void *)key_proc, (HMODULE)(usize)GetModuleHandleW(NULL), 0);
    if (!key_hook) { key_hook_on = 0; key_tid = 0; return 1; }
    key_hook_on = 1;
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    UnhookWindowsHookEx(key_hook);
    key_hook = NULL;
    key_hook_on = 0;
    key_tid = 0;
    return 0;
}
int sn_hook_keys(int enable) {
    if (enable && !key_thread) {
        key_thread = CreateThread(NULL, 0, key_thread_proc, NULL, 0, NULL);
        for (int i = 0; i < 100 && !key_hook_on && key_thread; i++) Sleep(10);
    } else if (!enable && key_thread) {
        if (key_tid) PostThreadMessageW(key_tid, 0x0012u, 0, 0);
        CloseHandle(key_thread);
        key_thread = NULL;
        key_hook_on = 0;
    }
    return key_hook_on;
}
int sn_hook_active(void) { return key_hook_on; }
int sn_key_down(int vk) { return (GetAsyncKeyState(vk) & 0x8000) ? 1 : 0; }

/* ---- clipboard ---- */
int sn_clipboard_listen(HWND hwnd, int enable) {
    return enable ? AddClipboardFormatListener(hwnd) : RemoveClipboardFormatListener(hwnd);
}
static int clip_excluded(void) {
    u32 ex = RegisterClipboardFormatW((const u16 *)u"ExcludeClipboardContentFromMonitorProcessing");
    if (ex && IsClipboardFormatAvailable(ex)) return 1;
    u32 can = RegisterClipboardFormatW((const u16 *)u"CanIncludeInClipboardHistory");
    if (can && IsClipboardFormatAvailable(can)) {
        HANDLE h = GetClipboardData(can);
        if (h) {
            void *p = GlobalLock(h);
            if (p) {
                u32 v = *(u32 *)p;
                GlobalUnlock(h);
                if (v == 0) return 1;
            }
        }
    }
    return 0;
}
u64 sn_clipboard_read_text(u16 *buf, usize cap) {
    if (cap == 0) return 0;
    buf[0] = 0;
    if (!OpenClipboard(NULL)) return 0;
    u64 n = 0;
    if (!clip_excluded() && IsClipboardFormatAvailable(13)) {
        HANDLE h = GetClipboardData(13);
        if (h) {
            const u16 *p = (const u16 *)GlobalLock(h);
            if (p) {
                usize k = 0;
                while (p[k] && k + 1 < cap) { buf[k] = p[k]; k++; }
                buf[k] = 0; n = (u64)k;
                GlobalUnlock(h);
            }
        }
    }
    CloseClipboard();
    return n;
}
int sn_clipboard_write_text(const u16 *text) {
    usize n = 0; while (text[n]) n++;
    u32 bytes = (u32)((n + 1) * 2);
    if (!OpenClipboard(NULL)) return 0;
    EmptyClipboard();
    HANDLE h = GlobalAlloc(0x0002, bytes);
    int ok = 0;
    if (h) {
        void *p = GlobalLock(h);
        if (p) { memcpy(p, text, bytes); GlobalUnlock(h); ok = SetClipboardData(13, h) ? 1 : 0; }
        if (!ok) GlobalFree(h);
    }
    CloseClipboard();
    return ok;
}
u64 sn_clipboard_read_files(u16 *buf, usize cap) {
    if (cap == 0) return 0;
    buf[0] = 0;
    if (!OpenClipboard(NULL)) return 0;
    u64 used = 0;
    if (IsClipboardFormatAvailable(15)) {
        HANDLE h = GetClipboardData(15);
        if (h) {
            u32 cnt = DragQueryFileW(h, 0xFFFFFFFFu, NULL, 0);
            for (u32 i = 0; i < cnt && used + 4 < cap; i++) {
                u16 tmp[520];
                DragQueryFileW(h, i, tmp, 519);
                if (i > 0) buf[used++] = 10;
                for (int k = 0; tmp[k] && used + 1 < cap; k++) buf[used++] = tmp[k];
            }
            buf[used] = 0;
        }
    }
    CloseClipboard();
    return used;
}
int sn_clipboard_write_files(const u16 *list) {
    // Build DROPFILES + double-NUL-terminated wide path list.
    u16 paths[2048]; usize n = 0;
    for (int i = 0; list[i] && n + 4 < 2040; i++) { paths[n++] = list[i] == 10 ? 0 : list[i]; }
    paths[n++] = 0; paths[n++] = 0;
    u32 bytes = (u32)(20 + n * 2);
    HANDLE h = GlobalAlloc(0x0042, bytes); /* GMEM_MOVEABLE | GMEM_ZEROINIT */
    if (!h) return 0;
    u8 *p = (u8 *)GlobalLock(h);
    if (!p) return 0;
    u32 *df = (u32 *)p;
    df[0] = 20; df[1] = 0; df[2] = 0; df[3] = 0; df[4] = 1; /* pFiles, pt, fNC, fWide */
    memcpy(p + 20, paths, n * 2);
    GlobalUnlock(h);
    if (!OpenClipboard(NULL)) return 0;
    EmptyClipboard();
    int ok = SetClipboardData(15, h) ? 1 : 0;
    CloseClipboard();
    if (!ok) GlobalFree(h);
    return ok;
}
int sn_clipboard_has_image(void) {
    if (!OpenClipboard(NULL)) return 0;
    int ok = (IsClipboardFormatAvailable(8) || IsClipboardFormatAvailable(17)) ? 1 : 0;
    CloseClipboard();
    return ok;
}
int sn_clipboard_save_image(const u16 *path) {
    if (!OpenClipboard(NULL)) return 0;
    int ok = 0;
    if (IsClipboardFormatAvailable(8)) {
        HANDLE h = GetClipboardData(8);
        if (h) {
            const u8 *dib = (const u8 *)GlobalLock(h);
            if (dib) {
                const u8 *p = dib;
                u32 hdr = *(const u32 *)p;
                u32 bpp = *(const u16 *)(p + 14);
                u32 clr = *(const u32 *)(p + 32);
                u32 off = 14 + hdr + clr * 4;
                u32 total = 0;
                if (hdr == 40) total = off + *(const u32 *)(p + 20);
                else total = off + *(const u32 *)(p + 20);
                u8 fh[14] = { 'B','M', 0,0,0,0, 0,0,0,0, 54,0,0,0 };
                u32 fsize = 14 + total;
                fh[2] = (u8)(fsize & 255); fh[3] = (u8)((fsize >> 8) & 255); fh[4] = (u8)((fsize >> 16) & 255); fh[5] = (u8)((fsize >> 24) & 255);
                u8 fixed[40];
                memset(fixed, 0, 40);
                memcpy(fixed, dib, hdr > 40 ? 40 : hdr);
                *(u32 *)(fixed + 0) = 40;
                u32 dataoff = 14 + 40 + clr * 4;
                *(u32 *)(fixed + 10) = dataoff;
                HANDLE f = CreateFileW(path, 0x40000000, 0, NULL, 2, 0x80, NULL);
                if (f && f != (HANDLE)(i64)-1) {
                    u32 w = 0;
                    WriteFile(f, fh, 14, &w, NULL);
                    WriteFile(f, fixed, 40, &w, NULL);
                    if (clr > 0) WriteFile(f, p + 40, clr * 4, &w, NULL);
                    const u8 *bits = p + hdr + clr * 4;
                    u32 bitlen = total - off;
                    WriteFile(f, bits, bitlen, &w, NULL);
                    CloseHandle(f);
                    ok = 1;
                }
                GlobalUnlock(h);
            }
        }
    }
    CloseClipboard();
    return ok;
}
int sn_clipboard_write_image(const u16 *path) {
    HANDLE f = CreateFileW(path, 0x80000000, 1, NULL, 3, 0x80, NULL);
    if (!f || f == (HANDLE)(i64)-1) return 0;
    u8 head[54]; u32 rd = 0;
    typedef i32 (WINAPI *ReadFile_t)(HANDLE, void *, u32, u32 *, void *);
    ReadFile_t rf = (ReadFile_t)(usize)GetProcAddress((HMODULE)(usize)GetModuleHandleW((const u16 *)u"kernel32.dll"), "ReadFile");
    if (!rf || !rf(f, head, 54, &rd, NULL)) { CloseHandle(f); return 0; }
    u32 off = *(u32 *)(head + 10);
    u32 size = *(u32 *)(head + 2);
    u32 dib = (size > off ? size - off : 4096) + 64;
    HANDLE h = GlobalAlloc(0x0002, dib);
    int ok = 0;
    if (h) {
        u8 *p = (u8 *)GlobalLock(h);
        if (p) {
            memcpy(p, head + 14, 40);
            u32 clr = *(u32 *)(p + 32);
            u32 hdr = *(u32 *)p;
            u32 bits = clr * 4;
            u32 rest = size - 54 - bits;
            if (rf(f, p + 40, rest, &rd, NULL) && rd == rest) {
                if (OpenClipboard(NULL)) {
                    EmptyClipboard();
                    ok = SetClipboardData(8, h) ? 1 : 0;
                    CloseClipboard();
                }
            }
            GlobalUnlock(h);
        }
        if (!ok) GlobalFree(h);
    }
    CloseHandle(f);
    return ok;
}

/* ---- DWM live thumbnails for the Alt+Tab switcher ---- */
static i64 thumbs[16]; static int thumbs_n = 0;
int sn_thumb_add(HWND dest, HWND src, int x, int y, int w, int h) {
    if (thumbs_n >= 16) return 0;
    i64 th = DwmRegisterThumbnail(dest, src);
    if (!th) return 0;
    struct {
        u32 flags; RECT dst; RECT src; u8 opacity; BOOL visible; BOOL client;
    } props;
    props.flags = 0x1 | 0x2 | 0x4 | 0x8 | 0x10; /* RECTDESTINATION|RECTSOURCE|OPACITY|VISIBLE|SOURCE_CLIENT_AREA_ONLY */
    props.dst.left = x; props.dst.top = y; props.dst.right = x + w; props.dst.bottom = y + h;
    props.src.left = 0; props.src.top = 0; props.src.right = 0; props.src.bottom = 0;
    props.opacity = 255; props.visible = 1; props.client = 0;
    DwmUpdateThumbnailProperties(th, &props);
    thumbs[thumbs_n++] = th;
    return 1;
}
void sn_thumb_clear(void) {
    for (int i = 0; i < thumbs_n; i++) DwmUnregisterThumbnail(thumbs[i]);
    thumbs_n = 0;
}

/* ---- screenshot: drag-select overlay and capture ---- */
static int shot_sel_active = 0, shot_done = 0;
static int shot_x0 = 0, shot_y0 = 0, shot_x1 = 0, shot_y1 = 0;
static i32 WINAPI shot_proc(HWND h, u32 msg, u64 wp, i64 lp) {
    if (msg == 0x0201) { /* WM_LBUTTONDOWN */
        POINT p; GetCursorPos(&p); shot_x0 = p.x; shot_y0 = p.y; shot_x1 = p.x; shot_y1 = p.y; shot_sel_active = 1; InvalidateRect(h, NULL, 1); return 0;
    }
    if (msg == 0x0200 && shot_sel_active) { POINT p; GetCursorPos(&p); shot_x1 = p.x; shot_y1 = p.y; InvalidateRect(h, NULL, 1); return 0; }
    if (msg == 0x0202) { POINT p; GetCursorPos(&p); shot_x1 = p.x; shot_y1 = p.y; shot_sel_active = 0; shot_done = 1; PostQuitMessage(0); return 0; }
    if (msg == 0x0100 && wp == 0x1B) { shot_done = 2; PostQuitMessage(0); return 0; }
    if (msg == 0x0010 || msg == 0x0002) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(h, msg, wp, lp);
}
int sn_screenshot_select(void) {
    shot_done = 0; shot_sel_active = 0;
    const u16 *cls = (const u16 *)u"SmoothNextShot";
    struct {
        u32 cbSize, style; void *lpfnWndProc; i32 cbClsExtra, cbWndExtra;
        HINSTANCE hInstance; HICON hIcon; HANDLE hCursor; HANDLE hbrBackground;
        LPCWSTR lpszMenuName; LPCWSTR lpszClassName; HICON hIconSm;
    } wc;
    memset(&wc, 0, sizeof(wc));
    wc.cbSize = sizeof(wc); wc.style = 3; wc.lpfnWndProc = (void *)shot_proc;
    wc.hInstance = (HINSTANCE)(usize)GetModuleHandleW(NULL);
    wc.hCursor = (HANDLE)(usize)LoadCursorW(NULL, (LPCWSTR)(usize)32512);
    wc.hIcon = (HICON)(usize)sn_app_icon(0);
    wc.hIconSm = (HICON)(usize)sn_app_icon(1);
    wc.lpszClassName = cls;
    RegisterClassExW(&wc);
    HWND h = CreateWindowExW(0x08080088u, cls, (const u16 *)u"Smooth Next capture", 0x80000000u, 0, 0, GetSystemMetrics(0), GetSystemMetrics(1), NULL, NULL, wc.hInstance, NULL);
    if (!h) return 0;
    HDC dc = GetDC(h);
    HDC mem = CreateCompatibleDC(dc);
    HDC scr = GetDC(NULL);
    HBITMAP bmp = CreateCompatibleBitmap(scr, GetSystemMetrics(0), GetSystemMetrics(1));
    SelectObject(mem, bmp);
    BitBlt(mem, 0, 0, GetSystemMetrics(0), GetSystemMetrics(1), scr, 0, 0, 0x00CC0020);
    ReleaseDC(NULL, scr);
    ReleaseDC(h, dc);
    SelectObject(mem, bmp);
    SetForegroundWindow(h); SetFocus(h);
    MSG m; while (GetMessageW(&m, NULL, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageW(&m); }
    DestroyWindow(h);
    if (shot_done != 1) return 0;
    int l = shot_x0 < shot_x1 ? shot_x0 : shot_x1, t = shot_y0 < shot_y1 ? shot_y0 : shot_y1;
    int r = shot_x0 > shot_x1 ? shot_x0 : shot_x1, b = shot_y0 > shot_y1 ? shot_y0 : shot_y1;
    if (r - l < 2 || b - t < 2) return 0;
    shot_x0 = l; shot_y0 = t; shot_x1 = r; shot_y1 = b;
    return 1;
}
int sn_shot_x(void) { return shot_x0; }
int sn_shot_y(void) { return shot_y0; }
int sn_shot_w(void) { return shot_x1 - shot_x0; }
int sn_shot_h(void) { return shot_y1 - shot_y0; }
static u8 *grab_bits = NULL; static int grab_w = 0, grab_h = 0;
int sn_screenshot_capture(int x, int y, int w, int h, const u16 *path, int note) {
    (void)note;
    if (w <= 0 || h <= 0) return 0;
    HDC scr = GetDC(NULL);
    HDC mem = CreateCompatibleDC(scr);
    void *bits = NULL;
    struct { u32 biSize; i32 biWidth, biHeight; u16 biPlanes, biBitCount; u32 biCompression, biSizeImage; i32 xp, yp; u32 cu, ci; } bih;
    memset(&bih, 0, sizeof(bih));
    bih.biSize = sizeof(bih); bih.biWidth = w; bih.biHeight = -h; bih.biPlanes = 1; bih.biBitCount = 32; bih.biCompression = 0;
    HBITMAP bmp = CreateDIBSection(mem, &bih, 0, &bits, NULL, 0);
    HGDIOBJ old = SelectObject(mem, bmp);
    BitBlt(mem, 0, 0, w, h, scr, x, y, 0x00CC0020 | 0x40000000);
    /* Annotation: a subtle accent border drawn into the captured pixels. */
    if (note) {
        u8 *p = (u8 *)bits;
        for (int t = 0; t < 3; t++) {
            for (int i = 0; i < w; i++) {
                u32 *a = (u32 *)(p + ((usize)t * w + i) * 4);
                u32 *b = (u32 *)(p + ((usize)(h - 1 - t) * w + i) * 4);
                *a = 0xFFD77800u; *b = 0xFFD77800u;
            }
            for (int j = 0; j < h; j++) {
                u32 *a = (u32 *)(p + ((usize)j * w + t) * 4);
                u32 *b = (u32 *)(p + ((usize)j * w + (w - 1 - t)) * 4);
                *a = 0xFFD77800u; *b = 0xFFD77800u;
            }
        }
    }
    /* Clipboard DIB (bottom-up). */
    struct { u32 biSize; i32 biWidth, biHeight; u16 biPlanes, biBitCount; u32 biCompression, biSizeImage; i32 xp, yp; u32 cu, ci; } db;
    memset(&db, 0, sizeof(db));
    db.biSize = 40; db.biWidth = w; db.biHeight = h; db.biPlanes = 1; db.biBitCount = 32; db.biCompression = 0; db.biSizeImage = (u32)(w * h * 4);
    u32 total = 40 + (u32)(w * h * 4);
    HANDLE hmem = GlobalAlloc(0x0042, total);
    if (hmem) {
        u8 *p = (u8 *)GlobalLock(hmem);
        if (p) {
            memcpy(p, &db, 40);
            const u8 *src = (const u8 *)bits;
            for (int j = 0; j < h; j++) memcpy(p + 40 + (usize)j * (usize)w * 4, src + (usize)(h - 1 - j) * (usize)w * 4, (usize)w * 4);
            GlobalUnlock(hmem);
            if (OpenClipboard(NULL)) {
                EmptyClipboard();
                if (!SetClipboardData(8, hmem)) GlobalFree(hmem);
                CloseClipboard();
            } else GlobalFree(hmem);
        }
    }
    /* Save BMP file. */
    int ok = 0;
    if (path && path[0]) {
        u32 pixel_bytes = (u32)(w * h * 4);
        u32 size = 54 + pixel_bytes;
        u8 fh[54]; memset(fh, 0, 54);
        fh[0] = 'B'; fh[1] = 'M';
        fh[2] = (u8)(size & 255); fh[3] = (u8)((size >> 8) & 255); fh[4] = (u8)((size >> 16) & 255); fh[5] = (u8)((size >> 24) & 255);
        fh[10] = 54;
        u8 *bi = fh + 14;
        *(u32 *)(bi + 0) = 40; *(i32 *)(bi + 4) = w; *(i32 *)(bi + 8) = h; *(u16 *)(bi + 12) = 1; *(u16 *)(bi + 14) = 32;
        *(u32 *)(bi + 20) = pixel_bytes;
        HANDLE f = CreateFileW(path, 0x40000000, 0, NULL, 2, 0x80, NULL);
        if (f && f != (HANDLE)(i64)-1) {
            u32 wr = 0;
            WriteFile(f, fh, 54, &wr, NULL);
            const u8 *src = (const u8 *)bits;
            for (int j = 0; j < h; j++) WriteFile(f, src + (usize)(h - 1 - j) * (usize)w * 4, (u32)(w * 4), &wr, NULL);
            CloseHandle(f); ok = 1;
        }
    }
    SelectObject(mem, old);
    DeleteObject(bmp); DeleteDC(mem); ReleaseDC(NULL, scr);
    return ok ? 2 : 1; /* 2 = saved, 1 = clipboard only */
}

/* ---- WinInet download + SHA-256 (CryptoAPI) ---- */
int sn_http_download(const u16 *url, const u16 *path) {
    HMODULE wi = (HMODULE)(usize)LoadLibraryW((const u16 *)u"wininet.dll");
    if (!wi) return 0;
    InternetOpenW_t open = (InternetOpenW_t)GetProcAddress(wi, "InternetOpenW");
    InternetOpenUrlW_t openurl = (InternetOpenUrlW_t)GetProcAddress(wi, "InternetOpenUrlW");
    InternetReadFile_t readf = (InternetReadFile_t)GetProcAddress(wi, "InternetReadFile");
    InternetCloseHandle_t closeh = (InternetCloseHandle_t)GetProcAddress(wi, "InternetCloseHandle");
    if (!open || !openurl || !readf || !closeh) return 0;
    void *inet = open((const u16 *)u"Smooth Next", 0, NULL, NULL, 0);
    if (!inet) return 0;
    void *req = (void *)openurl(inet, url, NULL, 0, 0x80000000u, 0);
    if (!req) { closeh(inet); return 0; }
    HANDLE f = CreateFileW(path, 0x40000000, 0, NULL, 2, 0x80, NULL);
    int ok = 0;
    if (f && f != (HANDLE)(i64)-1) {
        u8 buf[8192]; u32 got = 0; ok = 1;
        while (readf(req, buf, sizeof(buf), &got) && got > 0) {
            u32 wr = 0;
            if (!WriteFile(f, buf, got, &wr, NULL) || wr != got) { ok = 0; break; }
        }
        CloseHandle(f);
    }
    closeh(req); closeh(inet);
    return ok;
}
int sn_sha256_file(const u16 *path, u16 *hexout, int cap) {
    HMODULE adv = (HMODULE)(usize)LoadLibraryW((const u16 *)u"advapi32.dll");
    if (!adv) return 0;
    CryptAcquireContextW_t acq = (CryptAcquireContextW_t)GetProcAddress(adv, "CryptAcquireContextW");
    CryptCreateHash_t cch = (CryptCreateHash_t)GetProcAddress(adv, "CryptCreateHash");
    CryptHashData_t chd = (CryptHashData_t)GetProcAddress(adv, "CryptHashData");
    CryptGetHashParam_t cgp = (CryptGetHashParam_t)GetProcAddress(adv, "CryptGetHashParam");
    CryptDestroyHash_t cdh = (CryptDestroyHash_t)GetProcAddress(adv, "CryptDestroyHash");
    CryptReleaseContext_t crc = (CryptReleaseContext_t)GetProcAddress(adv, "CryptReleaseContext");
    if (!acq || !cch || !chd || !cgp || !cdh || !crc) return 0;
    HANDLE f = CreateFileW(path, 0x80000000, 1, NULL, 3, 0x80, NULL);
    if (!f || f == (HANDLE)(i64)-1) return 0;
    usize prov = 0;
    if (!acq(&prov, NULL, NULL, 24, 0xF0000000u)) { CloseHandle(f); return 0; }
    usize h = 0;
    if (!cch(prov, 0x800C, 0, 0, &h)) { crc(prov, 0); CloseHandle(f); return 0; }
    typedef i32 (WINAPI *ReadFile2_t)(HANDLE, void *, u32, u32 *, void *);
    ReadFile2_t rf = (ReadFile2_t)(usize)GetProcAddress((HMODULE)(usize)GetModuleHandleW((const u16 *)u"kernel32.dll"), "ReadFile");
    u8 buf[8192]; u32 got = 0; int ok = 1;
    while (rf && rf(f, buf, sizeof(buf), &got, NULL) && got > 0) {
        if (!chd(h, buf, got, 0)) { ok = 0; break; }
    }
    u8 digest[32]; u32 dl = 32;
    if (ok) ok = cgp(h, 2, digest, &dl, 0);
    cdh(h); crc(prov, 0); CloseHandle(f);
    if (!ok) return 0;
    const char *hex = "0123456789abcdef";
    for (int i = 0; i < 32 && i * 2 + 1 < cap; i++) {
        hexout[i * 2] = (u16)hex[(digest[i] >> 4) & 15];
        hexout[i * 2 + 1] = (u16)hex[digest[i] & 15];
    }
    if (cap > 64) hexout[64] = 0;
    return 1;
}
int sn_file_replace(const u16 *from, const u16 *to) {
    return MoveFileExW(from, to, 1u | 2u) ? 1 : 0;
}
/* ---- Steam library game list ---- */
static u16 steam_names[128][96];
static u16 steam_targets[128][64];
static int steam_n = 0; static int steam_ok = 0;
static void steam_scan(const u16 *dir) {
    u16 pat[512]; int n = 0;
    for (int i = 0; dir[i] && n < 500; i++) pat[n++] = dir[i];
    if (n > 0 && pat[n - 1] != '\\') pat[n++] = '\\';
    pat[n++] = 'a'; pat[n++] = 'p'; pat[n++] = 'p'; pat[n++] = 'm'; pat[n++] = 'a'; pat[n++] = 'n';
    pat[n++] = 'i'; pat[n++] = 'f'; pat[n++] = 'e'; pat[n++] = 's'; pat[n++] = 't'; pat[n++] = '_';
    pat[n++] = '*'; pat[n++] = '.'; pat[n++] = 'a'; pat[n++] = 'c'; pat[n++] = 'f'; pat[n++] = 0;
    struct { u32 attr; u64 ct, at, wt; u32 hi; u32 lo, hi2; u32 a, b, c; u16 name[260]; } fd;
    void *h = FindFirstFileW(pat, &fd);
    if (!h || h == (void *)(i64)-1) return;
    do {
        if (steam_n >= 128) break;
        u16 full[512]; int m = 0;
        for (int i = 0; dir[i] && m < 500; i++) full[m++] = dir[i];
        if (m > 0 && full[m - 1] != '\\') full[m++] = '\\';
        for (int i = 0; fd.name[i] && m < 505; i++) full[m++] = fd.name[i];
        full[m] = 0;
        HANDLE f = CreateFileW(full, 0x80000000, 1, NULL, 3, 0x80, NULL);
        if (!f || f == (HANDLE)(i64)-1) continue;
        char data[8192]; u32 got = 0;
        typedef i32 (WINAPI *ReadFile3_t)(HANDLE, void *, u32, u32 *, void *);
        ReadFile3_t rf = (ReadFile3_t)(usize)GetProcAddress((HMODULE)(usize)GetModuleHandleW((const u16 *)u"kernel32.dll"), "ReadFile");
        if (rf) rf(f, data, sizeof(data) - 1, &got, NULL);
        CloseHandle(f);
        data[got] = 0;
        /* appid from filename appmanifest_<id>.acf */
        u16 idbuf[24]; int il = 0;
        for (int i = 12; fd.name[i] && fd.name[i] != '.' && il < 20; i++) idbuf[il++] = fd.name[i];
        idbuf[il] = 0;
        char *p = strstr(data, "\"name\"");
        if (!p) continue;
        p = strchr(p, '"'); if (!p) continue; p = strchr(p + 1, '"'); if (!p) continue; p++;
        char *e = strchr(p, '"'); if (!e) continue;
        int nl = (int)(e - p); if (nl <= 0 || nl > 90) continue;
        u16 wname[96]; for (int i = 0; i < nl; i++) wname[i] = (u16)(u8)p[i];
        wname[nl] = 0;
        for (int i = 0; i <= nl; i++) steam_names[steam_n][i] = wname[i];
        const u16 *prefix = (const u16 *)u"steam://rungameid/";
        int k = 0; for (; prefix[k]; k++) steam_targets[steam_n][k] = prefix[k];
        for (int i = 0; i < il && k < 60; i++) steam_targets[steam_n][k++] = idbuf[i];
        steam_targets[steam_n][k] = 0;
        steam_n++;
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}
int sn_steam_games_refresh(void) {
    if (!steam_ok) {
        steam_n = 0;
        const u16 *paths[3] = {
            (const u16 *)u"C:\\Program Files (x86)\\Steam\\steamapps",
            (const u16 *)u"C:\\Program Files\\Steam\\steamapps",
            (const u16 *)u"C:\\SteamLibrary\\steamapps"
        };
        for (int i = 0; i < 3; i++) steam_scan(paths[i]);
        steam_ok = 1;
    }
    return steam_n;
}
int sn_steam_game_name(int i, u16 *buf, int cap) {
    if (i < 0 || i >= steam_n) return 0;
    int k = 0; for (; steam_names[i][k] && k < cap - 1; k++) buf[k] = steam_names[i][k];
    buf[k] = 0; return k;
}
int sn_steam_game_target(int i, u16 *buf, int cap) {
    if (i < 0 || i >= steam_n) return 0;
    int k = 0; for (; steam_targets[i][k] && k < cap - 1; k++) buf[k] = steam_targets[i][k];
    buf[k] = 0; return k;
}
