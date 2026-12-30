# Smooth Next architecture

Clean-slate Windows 11 desktop shell in Blood 0.0.26. Target: match `fursonek/smooth` and beat it on
startup, memory, idle CPU, frame pacing and languages, as one installable `smooth.exe`.

## 1. Shape of the program

- **One executable, one language.** All logic is Blood. Win32 is called directly from Blood through
  `extern service` declarations. Window procedures are Blood `@c_fn` functions; their address is taken at link
  time with `@c_symbol` and stored as `std.ffi.CFn`. COM objects (DirectComposition, Direct2D, DirectWrite,
  WinRT media/SMTC, UI Automation) are called through `@indirect` vtable ops: read the vtable pointer from the
  object, index the slot, call it. `"@indirect"` must be listed in `ffi.symbols`.
- **Minimal C.** `native/smooth_win.c` holds one function, `smooth_next_wide_addr`, because Blood cannot take the
  address of its own buffer and `WNDCLASSEXW.lpszClassName` stores a pointer. Add C only where WinRT activation or
  COM boilerplate is genuinely cleaner in C, and keep it behind a Blood declaration.
- **GUI subsystem.** `-Wl,/SUBSYSTEM:WINDOWS`. Text output (`--version`, `--help`) attaches to the parent console
  with `AttachConsole(ATTACH_PARENT_PROCESS)` and writes to `STD_OUTPUT_HANDLE`; redirected stdout works too.
- **Arguments.** `std.os.args()` returns the arguments after the program name, including in a GUI exe.

### Source layout (Milestone 1)

| File | Role |
|---|---|
| `src/cli.blood` | Pure flag parser, version and help text |
| `src/geom.blood` | Pure bar geometry and DPI scaling |
| `src/os.blood` | OS boundary services and shell lifecycle (`start_shell`, `restore_taskbar`) |
| `src/win32.blood` | Win32 declarations, `@c_fn` WndProc, UTF-16 helpers, live layers, panel input wiring |
| `src/calc.blood` | Calculator, natural-language quick add, usage rings |
| `src/launcher.blood` | Launcher/settings rows, filtering, version compare |
| `src/clipboard.blood` | Clipboard item model, categories, pins, privacy filters |
| `src/switcher.blood` | Alt+Tab switcher model |
| `src/screenshot.blood` | Screenshot region and annotation strokes |
| `src/updater.blood` | Release metadata, checksum parsing, update phases |
| `src/panels.blood` | Panel layout and rendering for launcher/switcher/clipboard/settings |
| `src/install.blood` | Per-user install paths and live install layer |
| `src/main.blood` | Entry point and dispatch |
| `src/core_tests.blood` | Unit tests, including in-memory OS layers |

Later milestones add `src/render/` (DirectComposition scene), `src/motion/` (springs), `src/features/`
(pills, launcher, clipboard, screenshots), `src/i18n/` and `src/update/`.

## 2. Effect-based OS boundary

Every desktop side effect goes through a service, so safety logic is tested without a live desktop:

| Service | Responsibility |
|---|---|
| `TaskbarOs` | hide / show / query the Windows taskbars (`Shell_TrayWnd`, `Shell_SecondaryTrayWnd`), remember auto-hide state |
| `WindowOs` | bar windows, single-instance channel, `--quit`, message loop |
| `CompositorOs` | DirectComposition / Direct2D device lifetime and device-loss recovery |
| `UpdaterOs` | stage, commit and roll back self-updates |
| `InstallOs` | per-user files, shortcut, Installed apps entry, autostart |

Live layers (`*.Live`) call Win32. Tests provide in-memory layers backed by
`std.sync.Shared<std.sync.Mutex<State>>` and assert sequences: trial never hides the taskbar, normal exit always
shows it again, start repairs a taskbar left hidden by a crashed copy, restore is idempotent.

Rules for layers in Blood 0.0.26: a layer states its `needs` once on its header, not on each op; a layer cannot
`provide { std.sys.Host }`; pass shared state to a layer directly (not through `Shared.share`) and release it with
`Shared.release_mutex`.

### Crash safety (`--guard`)

1. Before hiding the taskbar, write a restore record (taskbar visibility and auto-hide state) to the data folder.
2. Start `smooth.exe --guard <pid>` detached (own process group). It waits on the shell process handle.
3. When the shell ends for any reason, the guard restores the taskbar from the record, unless a newer copy is running.
4. On the next start outside trial mode, restore first, then start the guard.
5. Tests drive the same policy through fake layers, including guard killed, shell killed, and Explorer restart.

## 3. Targets against Smooth

Baseline: `fursonek/smooth` v0.4.x (the local reference checkout is 0.4.0): about 3.4 MB exe, 120-150 ms startup,
about 25 MB RAM, 0.4-0.9% idle CPU.

| Metric | Smooth | Smooth Next target | How to measure |
|---|---|---|---|
| `smooth.exe` size | ~3.4 MB | <= 1.5 MB | file size of release build |
| Cold startup to first frame | 120-150 ms | <= 60 ms | ETW / `QueryPerformanceCounter` from process start to first `Commit` |
| Private working set, idle | ~25 MB | <= 15 MB | `GetProcessMemoryInfo` after 60 s idle |
| Idle CPU | 0.4-0.9% | <= 0.2%, 0 wakeups when nothing animates | no timers while idle; event driven |
| Animation | 60 Hz springs | 120/240 Hz, interruptible springs, frame pacing on compositor clock | frame time histogram |

Milestone 4 / 0.5.0 today: 948,736 bytes (926.5 KiB) with embedded icon and version resources, GUI subsystem, 87 passing tests, 0 lint findings. Wine smoke verified CLI, launcher, settings apply/scroll, updater success/checksum failure/download failure and atomic apply/rollback; real Windows 11 DWM visuals, keyboard hooks and tray menu remain unverified.

### Parity and upgrades

Parity: floating glass bar on every screen, islands (apps, clock/date/weather, memory, CPU, disks, network, AI limits,
GitHub, screen time, wallpaper), centre pill (media, timer, events, notifications, volume, mic/camera, login codes),
home panel, Start/search launcher, Alt+Tab switcher, Win+V clipboard, screenshots, calculator, natural-language
quick add, iCalendar, tray, settings, auto-hide, drag reorder, crash-safe taskbar restore, install/uninstall, self-update.

Upgrades: Chinese, English and Polish UI; one-line PowerShell installer with SHA-256 check; richer AI pills
(per-account rings, pace forecast, agent status); command bar with calculator, quick add and web shortcuts in one field;
WARP software rendering fallback by default when no GPU device is available; compositor springs tuned for 120/240 Hz.

## 4. Milestones

### Milestone 1 - foundation (done)
Repo, GPL-3.0-only licence, pinned Blood 0.0.26 manifest, GUI-subsystem Windows exe, CLI parser for
`--version --try --install --uninstall --quit --restore --guard --help`, frameless bottom-centre bar window with a
Blood `@c_fn` WndProc and message loop, OS boundary services with fake-layer tests, per-user copy install,
PowerShell installer, CI and release workflows.

### Milestone 2 - glass bar and taskbar replacement
- DirectComposition + Direct2D + DirectWrite scene through `@indirect` COM vtables; acrylic/blur backdrop;
  rounded glass islands; WARP fallback.
- Replace the taskbar: hide it outside `--try`, handle Explorer restart (`TaskbarCreated`), multiple monitors,
  top/bottom placement, DPI changes.
- Real `--guard` process and restore record; `--restore` full restore.
- Tray icon and menu; clock, audio, network and power pills.
- Install: Start menu shortcut, Installed apps registry entry, autostart; uninstall removes them and self-deletes the installed exe.

### Milestone 3 - bar parity and superiority (done, with limits)
- Full 12-field swap chain (flip-sequential, premultiplied, 2 buffers), `WS_EX_NOREDIRECTIONBITMAP`, no whole-window
  system backdrop, and per-pixel `UpdateLayeredWindow` GDI fallback.
- Glass: shadow rings, gradient tint, rim and specular highlight, system theme/transparency/accent.
- App model: grouping by exe, active/attention/minimised states, real icons, Taskband pins, overflow, Start list.
- Policies: fullscreen detection, hide modes with edge reveal, appbar work-area strip.
- Flyouts and menus: volume, calendar, network, power, Start, app/bar right-click menus, EN/ZH/PL labels.
- Config (`config.toml`, defaults, broken-file recovery), event-driven loop, detached `--watch` guard with crash
  restart and 10-minute Explorer retry, installer shortcut icon / StartupApproved / uninstall cleanup.
- Limits: one bar window on the primary monitor; real Windows 11 visual verification pending.

### Milestone 3b - launcher and productivity (done)
- Start/search launcher on the Windows key: installed apps, Steam games, calculator, quick timer, web/YouTube/Channel
  shortcuts, ranked filtering.
- Alt+Tab switcher with DWM thumbnails, type-to-filter, digits and delete.
- Win+V clipboard history (text/links/colours/files/images), category/search filtering, pin/delete/paste, privacy
  markers and a local-only opt-out.
- Win+Shift+S screenshot capture with region drag, clipboard DIB and BMP save.
- Calculator, natural-language quick add, usage rings, minimal settings panel, staged update download with SHA-256.
- Limits: real Windows 11 keyboard hooks/DWM thumbnails and the updater apply/rollback flow were not verifiable under
  Wine; settings UI/i18n are completed in Milestone 4.

### Milestone 4 - settings, languages, updates, benchmarks (done, with limits)
- Settings panel from the bar menu, tray menu and launcher: keyboard navigation, scrolling, live apply and
  persistence; all settings rows and values localized.
- i18n for Chinese, English and Polish for panels, settings, clipboard categories, updater messages, old menus and
  the tray menu; system-language detection.
- Self-updater: `--check-update` checks GitHub releases, downloads `smooth.exe` and `SHA256SUMS.txt`, rejects
  missing or mismatched checksums, stages state; on next start `apply_staged_update` re-verifies, swaps with a
  backup and spawns the new build; `--update-watch` rolls back and relaunches the old build if the new one never
  confirms its first frame.
- Benchmarks: `scripts/benchmark.ps1` measures binary size, CLI/try startup, idle private memory and idle CPU
  against Smooth; frame pacing needs PresentMon. Real Windows 11 numbers were not available in this environment.
- Per-monitor bars: additional bar windows are created for each monitor when `all_screens` is enabled, rebuilt on
  monitor count changes and destroyed on exit; panels still anchor to the primary bar.
- Drag reordering of app buttons persists `order` in `config.toml`; reordering is covered by model tests.
- Accessibility: bar window text carries a localized accessible name; child-control UIA names are not implemented.
- 0.5.0 P0 rewrite: worker-thread window enumeration/icons and launches, bounded cross-process messages, off-UI keyboard
  hook thread, async activation, safe event queue, accent/host-backdrop glass with rounded region, and normalized app
  keys with real pin icon lookup. See `docs/P0_AUDIT.md`.
- Limits: partial island set and real Windows 11 DWM screenshot verification still pending.

## 5. Build notes

- `workspace.blood` pins `toolchain: "0.0.26"`.
- Windows link libraries: kernel32, user32, gdi32, shell32, advapi32, ole32, dwmapi, dcomp, d2d1, dwrite, dxgi.
- Linux host: `blood check`, `blood test` and `blood lint` work; a native Linux `blood build` cannot link Win32.
  Cross-compile with `blood build --release --target windows-x64` and `LIB` pointing at the MSVC CRT, UCRT and UM import libraries.
- Blood cannot take a buffer address; use the `smooth_next_wide_addr` helper, and keep the buffer alive with `defer keep(buf)`
  because a buffer can be freed after its last use.
- `let mut` is rejected in 0.0.26; locals are mutable until borrowed. Integer literals need a type suffix when nothing fixes their type.
