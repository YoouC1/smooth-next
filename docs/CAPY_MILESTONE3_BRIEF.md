# Smooth Next — Milestone 3 Brief (for Capy / Particle-1)

Audit base: `/workspace/smooth-next` at `bead8c3` ("Milestone 2: glass taskbar replacement, guard, tray, pills and installer").
Reference: `/workspace/smooth-ref` (`fursonek/smooth` 0.4.0, commit `bb7839b`).
Audited 2026-12-26 (UTC+8) by reading every file under `src/` and `native/smooth_win.c`, comparing with the reference crates, rebuilding `bead8c3` in a scratch clone, and running Wine smoke tests in a private Wine prefix.

**DO NOT touch `/workspace/smooth-blood`** (abandoned). Read `/workspace/smooth-ref` freely; never modify it.

---

## 0. Hard toolchain, build and commit rules

- Compiler: `/home/box/.blood/bin/blood` (**Blood 0.0.23**, `#304e45c1`). Do not use older Blood versions.
- Keep the local `mihomo` proxy stopped. Use Capy model **Particle-1**.
- Windows SDK import libs:
  `LIB="/workspace/smooth-win-probe/xwin/sdk/sdk/lib/um/x86_64;/workspace/smooth-win-probe/xwin/sdk/sdk/lib/ucrt/x86_64;/workspace/smooth-win-probe/xwin/sdk/crt/lib/x86_64"`
- Blood 0.0.23 rules: no `let mut` (locals are mutable until borrowed); a layer states `needs` on its header and cannot `provide { std.sys.Host }`; `@c_fn` callbacks must `provide` the extern services they call; integer literals need a type suffix when nothing fixes the type; Blood cannot take the address of its own buffer (use `smooth_next_wide_addr`, keep buffers alive with `defer keep(...)`).
- Native code: `native/smooth_win.c` (or small extra `.c` files under `native/`, listed in `package.blood`) holds only thin Win32/COM/DirectComposition/D2D/DWrite/CoreAudio/Shell boilerplate. State machines, layout, springs, palettes, config parsing, policies and tests stay in Blood.
- Quality bar: zero errors, world-class software. The result must be the complete installable end-user shell, not a headless core.
- Commit locally on `main` in `/workspace/smooth-next`. **Do not push.**

---

## 1. Verified status of Milestone 2 (`bead8c3`)

### 1.1 Gates re-run on a scratch clone of `bead8c3`

| Gate | Result |
|---|---|
| `blood check` | `ok: check` |
| `blood lint` | `ok: 0 lint findings` |
| `blood test` | 40/40 passed |
| `blood build --release --target windows-x64 -o dist/smooth.exe` | 398,848 bytes, `PE32+ executable for MS Windows 6.00 (GUI), x86-64`; SHA-256 identical to the committed `dist/smooth.exe` |
| Wine `--version` / `--help` | prints `Smooth Next 0.2.0`, exit 0 |
| Wine `--try` then `--quit` | starts and exits cleanly, no output |
| Wine `--install` | copies to `%LOCALAPPDATA%\Programs\Smooth Next\smooth.exe`, writes `Smooth Next.lnk` in the Start Menu, creates `HKCU\...\Uninstall\SmoothNext` (DisplayName, DisplayVersion 0.2.0, Publisher, DisplayIcon, InstallLocation, UninstallString, EstimatedSize, NoModify, NoRepair) and Run value `SmoothNext`; launches the installed copy, which writes `taskbar.txt` and starts `--guard` |
| Wine `--uninstall` from the downloaded copy | removes shortcut, Uninstall key and Run value, **but leaves the installed `smooth.exe` on disk** (defect D9) |
| Wine `--uninstall` from the installed copy | delayed `cmd` self-delete works; file and folder removed |

No real Windows 11 machine was available. Everything about glass appearance, DWM backdrop and multi-monitor behaviour below is from code reading, not from a Windows 11 screenshot.

### 1.2 What is real

- **CLI**: `--try --install --uninstall --quit --restore --guard <pid> --version --help`, pure parser with tests.
- **Single instance**: named mutex `Local\SmoothNextSingleInstance`; a second launch posts `WM_SHOW_BAR` to the existing bar and exits.
- **Taskbar replacement**: outside `--try`, saves the appbar state to `%LOCALAPPDATA%\Smooth Next\taskbar.txt` before hiding, sets `ABS_AUTOHIDE`, hides every `Shell_TrayWnd` / `Shell_SecondaryTrayWnd` with `ShowWindowAsync(SW_HIDE)`; re-covers after `TaskbarCreated`; restores visibility and saved state on normal exit, `--restore`, `--uninstall`. Mirrors `smooth-ref/crates/platform/src/taskbar.rs` except for the gaps in 1.3.
- **Guard**: `--guard <pid>` opens the parent with `SYNCHRONIZE | QUERY_LIMITED_INFORMATION`, waits `INFINITE`, restores the taskbar if no other instance holds the mutex, then retries for ~15 s while Explorer is down. Spawned detached with a new process group.
- **Rendering path exists**: D3D11 WARP device (hardware fallback), `ID2D1DeviceContext`, DirectComposition target/visual/swapchain, DirectWrite "Segoe UI"; display list of 4 ops (fill rounded rect, stroke rounded rect, text, icon) produced in Blood. GDI fallback draws the same list.
- **DWM attributes**: dark mode (20), rounded corners (33), no border (34), `DWMWA_SYSTEMBACKDROP_TYPE = 3` (transient/acrylic), frame extended into the client area.
- **Springs**: closed-form under/critical/over-damped spring, interruptible `Animated`, motion tokens (panel, retreat, follow, feedback, bounce, emerge, sink), reduced flag. Used for hover and the appear lift.
- **Palettes**: dark/light glass palettes derived from an accent; wallpaper accent extraction from BGRA exists and is tested, but is never called at runtime.
- **Window list**: `EnumWindows` with filters (visible, tool window, no-activate, owned without appwindow, own process, DWM-cloaked, untitled), minimised flag, click toggles: foreground window is minimised, minimised window restored, otherwise `SetForegroundWindow`.
- **Icons**: `WM_GETICON` then class icon, `HICON` → `GetIconInfo`/`GetDIBits` → premultiplied D2D bitmap, cached by handle (48 entries); GDI path uses `DrawIconEx`.
- **Pills read real APIs**: clock/date from `GetLocalTime` with EN/ZH/PL date labels from `GetUserDefaultLocaleName`; volume/mute from Core Audio `IAudioEndpointVolume` (click toggles mute, wheel ±5 %); network from `InternetGetConnectedState` (online/offline only); power from `GetSystemPowerStatus` (percent, battery present, charging).
- **Tray**: own notification icon (stock `IDI_APPLICATION`) with menu Show / Restore taskbar / Quit. This is Smooth Next's own icon, not the Windows notification-area icons of other programs.
- **Installer**: as in 1.1; `scripts/install.ps1` downloads the release, checks SHA-256, runs `--install` or `--try`.
- **DPI / display messages**: `WM_DPICHANGED` and `WM_DISPLAYCHANGE` reposition the single bar using `GetDpiForWindow` and the work area of the bar's monitor.

### 1.3 Defects, stubs and gaps (verified in code)

| # | Area | Finding | Evidence |
|---|---|---|---|
| D1 | Glass | **Composition swap-chain descriptor is wrong.** `DXGI_SWAP_CHAIN_DESC1` has 12 fields (Width, Height, Format, Stereo, SampleDesc.Count, SampleDesc.Quality, BufferUsage, BufferCount, Scaling, SwapEffect, AlphaMode, Flags). The C struct declares 9 and initialises `{ w, h, 87, 0, 1, 0, 0x20, 3, 0 }`, so the C field named `swap_effect` (value 3) actually lands in the real `BufferCount`, and the C field named `flags` (value 0) lands in the real `Scaling`; **SwapEffect, AlphaMode and Flags are read from uninitialised stack**. Composition swap chains need a flip SwapEffect and `DXGI_ALPHA_MODE_PREMULTIPLIED`. | `native/smooth_win.c:277-278`, SDK `dxgi1_2.h` |
| D2 | Glass | Bar window lacks `WS_EX_NOREDIRECTIONBITMAP` (0x00200000) and `WS_EX_LAYERED`; the redirection surface can hide the DWM backdrop and break per-pixel alpha. | `src/win32.blood:608` |
| D3 | Glass | No blur of its own, no rim gradient, no shadow, no specular highlight. The "glass" is one flat translucent rounded rect plus a 1 px uniform stroke; islands are flat fills. DWM acrylic on the whole rectangular window means the area outside the rounded bar is also backdrop-painted unless the window is shaped. | `src/render.blood`, `native/smooth_win.c sn_win_glass` |
| D4 | Glass | `SMOOTH_NEXT_LIGHT=1` switches the palette but `sn_win_glass(hwnd, 1)` always requests dark mode. System theme / transparency settings are not read. | `src/win32.blood` run_bar |
| D5 | Glass | GDI fallback fills the whole window with an opaque dark colour, so the fallback is a solid rectangle, not glass. | `sn_gdi_present` |
| D6 | Icons | Requests `WM_GETICON` with `ICON_SMALL` (wParam 0) first, then `ICON_SMALL` again, then `GCLP_HICON`; never `ICON_BIG` (1), `ICON_SMALL2` (2) or the exe icon. Expect 16 px icons upscaled to 22–32 px. Icons are capped at 64 px and the cache never evicts dead handles. | `sn_window_icon`, `icon_d2d_bitmap` |
| D7 | Icons | Pinned apps are hard-coded Explorer / Notepad / Terminal and drawn as **letter medallions**, never icons. The user's Windows taskbar pins (`Taskband\Favorites`) are not read. | `src/render.blood pinned_apps` |
| D8 | Apps | One button per window, no grouping by app, no active-window indicator, no flashing/attention state (reference handles shell hook `HSHELL_FLASH` 0x8006), no tooltips with titles, no middle-click new window, no right-click menu, no drag reorder, no overflow when buttons exceed the fixed-width bar (extra buttons are silently dropped). | `src/layout.blood`, `src/win32.blood` |
| D9 | Installer | `--uninstall` run from a non-installed copy leaves the installed `smooth.exe` (observed under Wine twice). Self-uninstall from the installed copy works. | Wine smoke |
| D10 | Guard | `sn_wait_exit` never returns the exit code, and `guard_should_relaunch` is only unit-tested, never called: **no restart after a crash**, unlike the reference. Guard retries ~15 s, reference waits up to 600 s for Explorer. No `settle()` for a stuck auto-hide taskbar. Guard is a direct child, so "End process tree" can kill it (reference detaches through `--watch`). | `src/win32.blood run_guard`, `src/taskbar.blood` |
| D11 | Taskbar | `sn_find_bars` does not check that the owner is `explorer.exe` (reference does), and `ABM_GETSTATE/SETSTATE` is called with `hWnd = 0`. | `native/smooth_win.c` |
| D12 | Work area | No appbar strip (`ABM_NEW`/`ABM_SETPOS`). With Explorer's taskbar auto-hidden, maximised windows extend under the floating bar. | missing; reference `taskbar.rs Strip` |
| D13 | Fullscreen | No fullscreen / maximised / presentation / D3D-fullscreen detection, no auto-hide, no edge reveal. | missing; reference `wins.rs fullscreen`, `app.rs` |
| D14 | Monitors | Exactly one bar window, placed on the monitor of that window (primary at creation). No `EnumDisplayMonitors`, no per-monitor DPI (`GetDpiForMonitor`), no handling of monitor plug/unplug beyond `WM_DISPLAYCHANGE`. | `src/win32.blood` |
| D15 | Layout | Bar width is a fixed third of the screen (320–960 px at 96 DPI), not sized to its content; not "always centred whatever is on it" in the Smooth sense of islands. No Start button, no centre pill. | `src/geom.blood` |
| D16 | Motion | `press_t` is never changed; `WM_LBUTTONDOWN` is queued and ignored. No icon grow/hop, no press squash. No `WM_MOUSELEAVE` tracking, so hover can stick when the pointer leaves. Reduced motion is never read from `SPI_GETCLIENTAREAANIMATION`. | `src/win32.blood` |
| D17 | Pills | Audio: polled once a second, COM enumerator created and released every poll; no device-change notification, no volume flyout/slider, no per-app sessions, no output-device picker. Network: online/offline only, no Wi-Fi/Ethernet distinction, SSID or signal, no flyout. Clock: no click action, no calendar. Power: display only, no flyout. No Start/Search entry point. | `src/win32.blood`, `native/smooth_win.c` |
| D18 | Menus | Right-click on the bar does nothing (`WM_RBUTTONUP` is only read from the tray callback). Tray menu is a native Win32 popup, English only, 3 items. | `wndproc` |
| D19 | Config | No config file. Only env vars `SMOOTH_NEXT_EDGE`, `SMOOTH_NEXT_ACCENT`, `SMOOTH_NEXT_LIGHT`, `SMOOTH_NEXT_GDI`. Reference persists `config.toml` with general/look/bar sections. | grep |
| D20 | Idle | A 1 s timer always runs and, every second, re-enumerates all windows, recreates the Core Audio enumerator, queries network and power, rebuilds and re-presents the frame even when nothing changed. Event queue holds 128 entries and silently drops overflow. Not busy-waiting, but not event-driven either. | `run_bar` loop, `sn_event_push` |
| D21 | Accent | Wallpaper accent extraction is dead code at runtime; accent only from env. | `src/shapes.blood` |
| D22 | Tray icon | Uses stock `IDI_APPLICATION`; the exe embeds no icon resource. | `sn_tray_add` |

### 1.4 Reference feature set vs `bead8c3`

| Reference (`fursonek/smooth` 0.4.0) | smooth-next `bead8c3` |
|---|---|
| Glass = backdrop (live host backdrop / blurred wallpaper / solid) + tint + gradient rim + soft shadow, all bound to one shape | Flat tint + uniform stroke on a DWM acrylic window; swap-chain descriptor bug D1 |
| Bar on every screen, bottom or top, content-sized islands, centred | One screen, fixed width |
| Auto-hide (always / when a window reaches the bar), edge reveal from the pointer | None |
| Work-area reservation strip | None |
| Fullscreen and D3D game detection hides the bar | None |
| Real app icons from files, grouped apps, active indicator, amber attention, hover grow, live previews, drag reorder | Per-window small icons, letter pins, minimised dot only |
| Pins from Windows taskbar, pin/unpin | 3 hard-coded letter pins |
| Islands: date/weather, memory, CPU, disks, network speeds, AI limits, GitHub, screen time, wallpaper; centre pill (media, timer, events, notifications, volume, mic/camera, codes) | Clock, volume text, online/offline, battery text |
| Quick settings (Wi-Fi, Bluetooth, sound output, per-app volume, brightness, power mode, night light, tray icons) | None |
| Right-click menus on apps, bar, tray icons | Tray menu only |
| Start/search on Win, Alt+Tab, Win+V clipboard, screenshots, calculator, quick add | None (planned later) |
| `config.toml`, settings UI, EN/PL, reduced motion and transparency from Windows | Env vars only; EN/ZH/PL date labels |
| Guard restarts after crash, detached, waits for Explorer up to 600 s, settles auto-hide | Guard restores only |
| Event-driven loop, sleeps in `GetMessageW` | 1 s polling timer + full refresh |
| Self-update | Stub (`UpdaterOs.Live` returns false) |

---

## 2. Milestone 3 goal

Make the installed `smooth.exe` a real Windows 11 glass taskbar replacement that **matches and visibly surpasses** `fursonek/smooth` on the bar itself: correct transparent composition, authentic glass, crisp real icons, every monitor, fullscreen manners, work-area reservation, interactive pills and flyouts, right-click menus, persistent config, crash restart, and an idle loop that sleeps. Launcher/Start search, Alt+Tab, clipboard, screenshots and self-update stay in later milestones, but Milestone 3 must leave clean hooks for them (a centre pill region, a flyout/panel window mechanism, config keys).

Scope note: where the architecture doc calls "Milestone 3" the launcher, this brief follows the audited priority: bar parity and superiority first. Keep the architecture doc's later items for Milestone 4.

---

## 3. Work packages

Each package lists acceptance checks. All packages are required.

### WP0 — Fix the composition foundation (D1, D2, D5)
- Declare the full 12-field `DXGI_SWAP_CHAIN_DESC1`; set `BufferCount = 2`, `Scaling = DXGI_SCALING_STRETCH`, `SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL`, `AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED`, `Flags = 0`. Add a startup self-check that logs (to a debug channel, never a message box) when swap-chain creation fails, and fall back to GDI only then.
- Create every bar/flyout window with `WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE`.
- Stop applying `DWMWA_SYSTEMBACKDROP_TYPE` to the whole rectangular window if it paints outside the rounded bar; the backdrop must be clipped to the bar shape (composition clip or window region), or replaced by the WP1 backdrop.
- GDI fallback: per-pixel alpha through `UpdateLayeredWindow` with a premultiplied 32-bit DIB, rounded shape, no opaque rectangle.
- Accept: under Wine the bar shows rounded transparent corners (screenshot in the verification notes); on Windows 11 the desktop is visible around the rounded bar.

### WP1 — Authentic Windows 11 glass + specular rim + shadow (D3, D4, D21)
- Port the reference glass model (`crates/compose/src/glass.rs`): backdrop + tint + rim + shadow tied to one rounded shape.
  - Backdrop modes: **live** blur (DirectComposition backdrop brush, `CreateHostBackdropBrush`, Gaussian blur), **wallpaper** (blurred wallpaper bitmap painted once, cheapest), **solid** (when transparency is off: read `HKCU\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize\EnableTransparency`).
  - Tint from the palette (dark/light), following the wallpaper accent: read the wallpaper path (`SPI_GETDESKWALLPAPER`), decode and downscale it, run the existing `accent_from_bgra`; fall back to `DwmGetColorizationColor`, then the default accent. Re-read on `WM_SETTINGCHANGE` / `WM_DWMCOLORIZATIONCOLORCHANGED`.
  - Rim: 1 px gradient stroke, bright at the top fading to ~30 % at the bottom (reference), plus a subtle specular highlight along the top edge.
  - Shadow: nine-grid soft shadow sprite (wide fall-off + tight contact shadow) behind each island; window must be large enough for the shadow reach.
  - Theme: follow `AppsUseLightTheme` unless config overrides; pass the real theme to dark-mode attribute.
- Islands float separately (apps island, pins island, centre pill placeholder, status island) on a transparent full-width overlay per monitor, like the reference's showing/input window pair, **or** one shaped window per island; clicks outside islands must reach the windows below (input region or `WM_NCHITTEST` → `HTTRANSPARENT`).
- Accept: unit tests for palette/rim/shadow parameters; screenshots of dark and light glass.

### WP2 — Real icons and app model (D6, D7, D8)
- Icon lookup order per window: `WM_GETICON ICON_BIG`, `GetClassLongPtr GCLP_HICON`, `WM_GETICON ICON_SMALL2`, `WM_GETICON ICON_SMALL`, then the process executable icon via `SHDefExtractIconW` / `PrivateExtractIconsW` at the needed pixel size (DPI × 24–32 px), then `ExtractIconExW`. Prefer the largest source and downscale with high-quality D2D interpolation. Do not use `IShellItemImageFactory` for bulk loading (reference notes its shell cache cost).
- Cache icons by exe path + size, evict when no window of that app remains; release GDI bitmaps from `GetIconInfo`.
- Group windows by application (exe path, AppUserModelID when available): one button per app, multiple-window indicator, click cycles or focuses; middle click opens a new window.
- Active app indicator (accent underline/pill), minimised state, **attention/flashing** state via `RegisterShellHookWindow` (`HSHELL_FLASH`) shown in amber, cleared on activation.
- Hover: icon grows slightly with the follow spring; press squashes (`press_t`, handle `WM_LBUTTONDOWN`); launch/restore hop. Track `WM_MOUSELEAVE` with `TrackMouseEvent`.
- Tooltips with window titles (custom glass tooltip, delayed).
- Pinned apps: read the user's Windows taskbar pins from `HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\Taskband` value `Favorites` (parse the ITEMIDLIST records as the reference does) unless config defines pins; draw their real icons; a pinned app that is running merges with its running group.
- Overflow: when buttons do not fit, shrink spacing, then show an overflow affordance; never drop silently.
- Drag to reorder apps and pins, persisted in config.
- Accept: tests for grouping, pin blob parsing (including truncated/corrupt blobs), overflow layout, attention state transitions.

### WP3 — Monitors, per-monitor DPI, placement (D14, D15)
- Enumerate monitors with `EnumDisplayMonitors` + `GetMonitorInfoW`; per-monitor effective DPI with `GetDpiForMonitor`.
- One bar (overlay) per monitor when `all_screens` is true (default), otherwise the primary only; create/destroy bars on `WM_DISPLAYCHANGE` and device arrival.
- Handle `WM_DPICHANGED` per window; recompute layout in physical pixels for that monitor.
- Content-sized islands, the whole group centred on each monitor, top or bottom edge from config.
- Accept: pure layout tests for 1–3 monitors with mixed DPI (100/125/150/200 %), top and bottom.

### WP4 — Fullscreen, maximised windows, auto-hide, work area (D12, D13)
- Detect fullscreen windows per monitor as the reference does (`wins::fullscreen`: visible, not cloaked, not shell classes, covers the monitor rect, not a maximised captioned window) and D3D fullscreen via `SHQueryUserNotificationState == QUNS_RUNNING_D3D_FULL_SCREEN`.
- React to foreground/show/move changes through `SetWinEventHook` (out of context) instead of polling; hide the bar on that monitor while fullscreen, restore afterwards with the appear spring.
- Auto-hide modes from config: never, always, when a window reaches the bar. Reveal by touching the screen edge; emerge from the pointer as in the reference.
- Work-area reservation: appbar strip per monitor (`ABM_NEW`, `ABM_SETPOS`, `ABM_REMOVE`) when `reserve_space` is on and the bar never hides, so maximised windows stop above the bar. Remove strips on exit, crash restore and uninstall.
- Accept: tests for fullscreen classification inputs, hide-mode state machine, strip rectangle math for top/bottom and each monitor.

### WP5 — Crash safety completion (D10, D11)
- `sn_wait_exit` returns the exit code; guard restarts the shell after a crash (exit 101 or ≥ 0xC0000000) if it lived more than 60 s, never in a loop, never after a normal quit.
- Detach the guard the way the reference does (intermediate process that exits immediately, `--watch <pid>`), so ending the process tree does not kill it.
- Keep retrying restore while Explorer is down for up to 600 s, unless another instance took over; run the `settle()` fix for a stuck auto-hide taskbar.
- Only touch taskbar windows owned by `explorer.exe`; pass the Explorer tray `hWnd` to `SHAppBarMessage`.
- Remove work-area strips and restore the taskbar on uninstall.
- Accept: fake-layer tests for crash restart, short-lived crash, normal exit, Explorer down, newer instance running.

### WP6 — Interactive pills, Start entry, flyouts (D17)
- Audio: keep one `IAudioEndpointVolume` and register `IAudioEndpointVolumeCallback` + `IMMNotificationClient` so volume/mute/device changes arrive as events. Click opens a glass volume flyout with a draggable slider, mute button, output-device list and per-app session volumes (`IAudioSessionManager2`); wheel still changes volume.
- Network: use IP Helper (`NotifyIpInterfaceChange` / `GetAdaptersAddresses`) for change events; distinguish Wi-Fi, Ethernet, disconnected; Wi-Fi SSID and signal through WLAN API when available. Click opens a network flyout listing Wi-Fi networks (connect through `WlanConnect` where permitted) and a shortcut to Windows network settings.
- Clock: click opens a glass calendar flyout (month view, today highlight, week start from config/locale).
- Power: click opens a flyout with battery details and power mode if available.
- Status island groups network, volume, battery like Windows 11; centre pill placeholder reserved for later media/timer features.
- Start button with the Windows logo glyph on the apps island; click (and the Windows key when not in `--try`, unless handed back in config) opens a Start/search panel placeholder that lists installed apps from the Start Menu folders and launches them. Full search ranking can follow later, but the panel must be real and usable.
- Flyouts are separate composition windows with the WP1 glass, open/close with panel/retreat springs, close on outside click or Esc, positioned above the bar (below it when the bar is at the top), clamped to the monitor.
- Accept: tests for flyout placement, slider value mapping, calendar grid generation, network classification.

### WP7 — Right-click menus and tray (D18, D22)
- Right-click on an app/pin opens a glass menu: Open / New window, Run as administrator, Pin/Unpin, Hide from the bar, Open file location, Close / Close all windows, End task (not for Explorer).
- Right-click on empty bar: Settings (open config file), Task Manager, Top/Bottom, Auto-hide mode, Restore Windows taskbar, Quit.
- Tray icon: embed a proper icon resource in `smooth.exe`; tray menu uses the same items; left click on tray icon shows the bar.
- Keyboard navigation in menus.
- Accept: tests for menu item sets per target and action mapping.

### WP8 — Persistent config (D19)
- `%LOCALAPPDATA%\Smooth Next\config.toml` (TOML subset parser in Blood is fine): `[general]` language, replace_taskbar; `[look]` theme (auto/dark/light), glass (live/wallpaper/solid), tint, accent (auto or #rrggbb), style, speed; `[bar]` edge, all_screens, hide, reserve_space, magnify, pins, hidden_apps, order.
- Write defaults on first run; reload on file change (`ReadDirectoryChangesW` or directory notification), atomic writes (temp + replace); invalid file kept as `config.broken.toml` and defaults used.
- Environment variables remain overrides for testing only.
- Accept: parser round-trip tests, unknown keys ignored, broken file recovery, defaults.

### WP9 — Event-driven idle loop (D20)
- No periodic timer while idle. Clock updates scheduled for the next minute boundary (one-shot timer). Window list changes from shell hooks / WinEvents; audio, network, power (`WM_POWERBROADCAST`), theme and settings from their notifications.
- Repaint only when a topic changed; animation frames only while something moves, paced by the compositor (`DCompositionWaitForCompositorClock` or `DwmFlush`), supporting 120/240 Hz; stop requesting frames when settled.
- Sleep in `GetMessageW`. Grow the event queue or make it lossless (coalesce mouse moves).
- Device loss (`D2DERR_RECREATE_TARGET`) rebuilds devices without crashing.
- Accept: idle measurement under Wine is not meaningful; add a debug counter of wakeups and repaints exposed by `--stats` or a log, and document it.

### WP10 — Installer fixes and polish (D9)
- Fix `--uninstall` from a non-installed copy leaving the installed exe; after removal, delete the install folder if empty; remove config only on explicit request.
- Autostart respects `StartupApproved` disabled state; do not re-enable if the user disabled it.
- Shortcut gets the app icon.
- Accept: Wine install → uninstall from both locations leaves no exe, shortcut, Run value or Uninstall key.

### WP11 — Superiority extras (only after WP0–WP10 pass)
- Chinese, English and Polish UI strings for menus, flyouts and tooltips (reference has EN/PL).
- `--render <view> out.png` offscreen rendering of bar/flyouts with sample data for visual regression checks, if feasible within Blood; otherwise a deterministic display-list dump compared in tests.
- Reduced motion and reduced transparency honoured from Windows settings.

---

## 4. Strict quality gates (all must pass before commit)

```bash
export PATH="/home/box/.blood/bin:$PATH"
export LIB="/workspace/smooth-win-probe/xwin/sdk/sdk/lib/um/x86_64;/workspace/smooth-win-probe/xwin/sdk/sdk/lib/ucrt/x86_64;/workspace/smooth-win-probe/xwin/sdk/crt/lib/x86_64"
blood check        # ok: check
blood lint         # ok: 0 lint findings
blood test         # all pass; test count must grow well beyond the current 40 with the tests named in each WP
blood build --release --target windows-x64 -o dist/smooth.exe
file dist/smooth.exe   # PE32+ executable (GUI) x86-64
```

Wine smoke tests (use a private prefix under `/workspace`, never `/tmp`, e.g. `WINEPREFIX=/workspace/.wine-smooth-m3`; another installed copy may be running in the default prefix, so never send `--quit` against the default prefix):
- `wine dist/smooth.exe --version`, `--help`
- `--try`, interact is optional, then `--quit`
- `--install`, check files and registry, `--uninstall` from the downloaded copy **and** from the installed copy; nothing left behind
- `--restore` exits 0
- Screenshot of the `--try` bar under Wine saved to the verification notes, showing rounded transparent corners and real icons.

Then:
- Update `README.md` honestly (what is real, what is not, measured exe size) and `docs/ARCHITECTURE.md`.
- Commit on `main` locally with message `Milestone 3: ...`. **Do not push.**
- Report any item that could not be verified on real Windows 11 as unverified; do not claim visual parity without a Windows 11 screenshot.
