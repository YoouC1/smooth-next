# Smooth Next

A shell for Windows 11: a floating bar of glass islands, written from scratch in [Blood](https://github.com/anomalyco/blood) 0.0.26.

Smooth Next is a clean-slate reimplementation inspired by [Smooth](https://github.com/fursonek/smooth) by fursonek.
It aims to match everything Smooth does and to go further in startup time, memory, idle CPU, animation smoothness and languages.
It is one native program: no browser engine, no background service, no account.

> **State: 0.5.0.** The Windows program is a real taskbar replacement: a glass bar painted with
> DirectComposition + Direct2D + DirectWrite on a WARP device (GDI fallback when the GPU path is unavailable),
> closed-form interruptible spring motion, single-instance channel, crash-safe `--guard` and restore record,
> tray icon and menu, running-app buttons with icons, and clock, audio, network and power pills.
> Milestone 3b adds the Start/search launcher, Alt+Tab switcher, Win+V clipboard history, screenshot capture,
> calculator/quick-add commands. Milestone 4 adds the settings panel with live apply and scrolling, EN/ZH/PL
> translations for the new surfaces and tray menu, per-monitor bar windows when enabled, drag reordering, the
> verified self-updater with staged apply and automatic rollback, and a reproducible benchmark script.

## What is in this build

- **Glass bar** — DirectComposition swap chain attached to a frameless topmost bar window, DWM rounded corners and acrylic backdrop on Windows 11, Direct2D/DirectWrite painting (Segoe UI, HiDPI aware) and a full GDI fallback (used automatically under Wine or when D2D fails). WARP by default to keep GPU driver memory at zero.
- **Motion** — closed-form springs (under-, critically- and over-damped), interruptible without jumps, with motion tokens and a reduced-motion switch.
- **Desktop bar content** — running apps enumerated with `EnumWindows` (icons from the windows, click to focus/restore/minimize), pinned apps (Explorer, Notepad, Terminal), and live pills: locale-aware clock/date (EN/ZH/PL), CoreAudio master volume (click mute, scroll to change), network status and battery/power status.
- **Taskbar replacement** — hides `Shell_TrayWnd`/`Shell_SecondaryTrayWnd` outside `--try`, saves a restore record before hiding (`%LOCALAPPDATA%\Smooth Next\taskbar.txt`), re-hides after Explorer restarts (`TaskbarCreated`), handles display/DPI/top-or-bottom changes, and restores the taskbar on every exit. `--restore` does the same by hand.
- **Single instance and guard** — `Local\SmoothNextSingleInstance` mutex: a second launch signals the running bar and exits. The shell starts `smooth.exe --guard <pid>` detached; the guard waits on the process handle and restores the taskbar if the shell dies unexpectedly (unless a newer copy is already running).
- **Tray** — notification-area icon with a context menu (show bar, restore taskbar, quit).
- **Install / uninstall** — per-user copy in `%LOCALAPPDATA%\Programs\Smooth Next\smooth.exe`, Start Menu shortcut via `IShellLinkW`, `HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\SmoothNext` entry, Run-key autostart, clean removal and delayed self-deletion of the installed exe.

Milestone 3 adds: corrected 12-field DirectComposition swap chain with `WS_EX_NOREDIRECTIONBITMAP` and per-pixel layered GDI fallback, gradient glass with shadow rings, rim and specular highlight, real app icons and window grouping, Taskband pin import, Start button and installed-apps list, glass flyouts (volume, calendar, network, power, Start), glass right-click menus, EN/ZH/PL strings, `config.toml`, fullscreen/auto-hide policies, work-area reservation, detached `--watch` guard with crash restart, event-driven idle loop and installer fixes. Known limits: the live bar is still one window on the primary monitor, and real Windows 11 DWM visuals have not been screenshot-verified (the verified screenshot is the Wine GDI fallback).

Milestone 3b adds: Start/search launcher on the Windows key (installed apps, Steam games, calculator, quick timer,
web/YouTube/Channel shortcuts, ranked filtering), Alt+Tab switcher with DWM thumbnails and type-to-filter, Win+V
clipboard history with categories, pin/delete/paste and local-only opt-out, Win+Shift+S screenshot capture with
BMP save and clipboard, and staged self-update download/SHA-256 verification.

Milestone 4 adds: settings panel reachable from the bar menu, tray menu and launcher, with keyboard navigation,
scrolling and live config apply; EN/ZH/PL translations for panels, settings, clipboard, updater messages and the
tray menu; per-monitor bar windows when `all_screens` is enabled; drag reordering persisted in `order`; updater
confirmation flow (stage only after `--check-update` or the settings row), transactional apply on next start with
SHA-256 re-check, `--update-watch` rollback if the new build does not confirm its first frame, and a benchmark
script (`scripts/benchmark.ps1`). Known limits: multi-monitor panels still anchor to the primary bar; the full
reference island set, real Windows 11 DWM acrylic screenshots and UIA child-control names are not complete.
Blood is pinned to `0.0.26`.

0.5.0 fixes the three P0 issues found on real Windows 11:

- **Clicking an icon no longer freezes the PC.** Window enumeration, title reads, icons, launching and focus
  changes are asynchronous; cross-process messages use bounded `SendMessageTimeoutW`; the global keyboard hook
  runs on its own thread; the event queue is lock-protected. Clicking a bar icon returns to the UI thread at once.
- **Liquid glass through Windows.UI.Composition.** The bar windows now host a real WinRT `Compositor` desktop
  target: a `CreateHostBackdropBrush` sprite supplies the live desktop blur behind the D2D gradient tint and islands,
  a rounded-rectangle gradient rim `ShapeVisual` runs along the top edge, and the window uses rounded DWM corners
  plus a matching window region. When Windows transparency is off or composition is unavailable, the bar falls back
  to a solid palette/GDI path. The reference's saturation effect and unclipped NineGrid shadow are follow-up items.
- **Real app icons, never letters.** Running windows are keyed by app executable name so pinned apps merge with
  running windows, window icons are extracted on the worker with timeouts, and pins resolve through `SearchPathW`,
  known folders, `SHGetFileInfoW`, `IShellItemImageFactory` (including `shell:AppsFolder` Store apps) and `PrivateExtractIconsW`. The three default pins now find real icons.

Release size at 0.5.0: **955392 bytes** (`dist/smooth.exe`, GUI subsystem, Windows x64, icon and version resources included).

## Install (Windows 11, one line)

Open PowerShell and paste:

```powershell
irm https://raw.githubusercontent.com/YoouC1/smooth-next/main/scripts/install.ps1 | iex
```

To try it beside the normal taskbar without installing:

```powershell
& ([scriptblock]::Create((irm https://raw.githubusercontent.com/YoouC1/smooth-next/main/scripts/install.ps1))) -Try
```

The script downloads `smooth.exe` from the latest GitHub Release, checks it against `SHA256SUMS.txt`, and runs
`smooth.exe --install` (or `smooth.exe --try` with `-Try`). It installs for the current user only and needs no administrator rights.

Or download `smooth.exe` from the [Releases](https://github.com/YoouC1/smooth-next/releases) page and run it yourself.

## Use

```text
smooth [option]
  (nothing)     start, taking the place of the Windows taskbar
                env: SMOOTH_NEXT_EDGE=top|bottom, SMOOTH_NEXT_ACCENT=#rrggbb
  --try         start beside the Windows taskbar: nothing is hidden, no keys are taken
  --install     copy to your programs, with a shortcut
  --uninstall   remove that copy and bring the Windows taskbar back
  --quit        end the running copy
  --restore     bring the Windows taskbar back
  --version     print the version
  --help        show this help
```

Installed copy: `%LOCALAPPDATA%\Programs\Smooth Next\smooth.exe`.

## Build from source

Needs Blood 0.0.26 (pinned in `workspace.blood`).

```powershell
blood check
blood lint
blood test
rc /nologo /fo native\smooth.res native\smooth.rc
blood build --release -o dist/smooth.exe
python scripts/embed_resources.py dist/smooth.exe native/smooth.res
.\dist\smooth.exe --version
```

From Linux, cross-compile with the Windows SDK import libraries on `LIB`:

```sh
export LIB="/workspace/smooth-win-probe/xwin/sdk/sdk/lib/um/x86_64;/workspace/smooth-win-probe/xwin/sdk/sdk/lib/ucrt/x86_64;/workspace/smooth-win-probe/xwin/sdk/crt/lib/x86_64"
llvm-rc /fo native/smooth.res native/smooth.rc
blood build --release --target windows-x64 -o dist/smooth.exe
python3 scripts/embed_resources.py dist/smooth.exe native/smooth.res
```

The single C file, `native/smooth_win.c`, holds only thin Win32/COM boilerplate (DirectComposition/Direct2D/DirectWrite, CoreAudio, shell link, registry, tray, window enumeration). All layout, motion, colour, text, policy and tests are Blood.

## Security and antivirus

See [docs/SECURITY.md](docs/SECURITY.md) for why each sensitive Windows API is used, what 0.4.1 changed to
reduce heuristic false positives, and how to verify `smooth.exe` with `SHA256SUMS.txt` and GitHub artifact
attestations (`gh attestation verify smooth.exe --repo YoouC1/smooth-next`).

## Licence

GNU GPL, version 3 only (`GPL-3.0-only`). See [LICENSE](LICENSE).
Smooth Next is an independent project, not affiliated with or endorsed by Microsoft. Windows is a trademark of Microsoft.
