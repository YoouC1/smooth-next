# Smooth Next — Milestone 2 Implementation Brief (for Capy / Particle-1)

## Mission
Turn `/workspace/smooth-next` (clean-slate pure **Blood 0.0.23** Windows 11 desktop shell) from Milestone 1's flat-bar skeleton into a **world-class, real Windows 11 glass taskbar replacement & system-pill shell** that matches and surpasses `/workspace/smooth-ref` (`fursonek/smooth`).

**Reference repository:** `/workspace/smooth-ref` (read its `crates/compose`, `crates/platform`, `crates/shell`, `crates/motion`, `crates/shapes` for exact Windows 11 APIs, visual proportions, spring physics, and edge-case handling).
**DO NOT touch `/workspace/smooth-blood`** — that old headless-only repo is abandoned.

## Hard Toolchain & Build Constraints
- Compiler: `/home/box/.blood/bin/blood` (**Blood 0.0.23**, `#304e45c1`, already default in PATH).
- Windows SDK import libs on this box:
  `LIB="/workspace/smooth-win-probe/xwin/sdk/sdk/lib/um/x86_64;/workspace/smooth-win-probe/xwin/sdk/sdk/lib/ucrt/x86_64;/workspace/smooth-win-probe/xwin/sdk/crt/lib/x86_64"`
- Cross-compile verification command on Linux:
  ```bash
  export PATH="/home/box/.blood/bin:$PATH"
  export LIB="/workspace/smooth-win-probe/xwin/sdk/sdk/lib/um/x86_64;/workspace/smooth-win-probe/xwin/sdk/sdk/lib/ucrt/x86_64;/workspace/smooth-win-probe/xwin/sdk/crt/lib/x86_64"
  blood check && blood lint && blood test && blood build --release --target windows-x64 -o dist/smooth.exe
  ```
- Blood 0.0.23 language rules to respect:
  - `let mut` is rejected (locals are mutable until borrowed).
  - Layers declare `needs` on header and cannot `provide { std.sys.Host }`.
  - `@c_fn` callbacks can call Win32 if they `provide` extern services themselves.
  - Use `Ffi.windows.c_sources` (`native/smooth_win.c` or small dedicated `.c` files under `native/`) ONLY for thin Win32/COM/DirectComposition/Direct2D/DirectWrite/CoreAudio/Shell32/IShellLink boilerplate where C COM vtables are cleaner than raw Blood `@indirect` — keep all state machines, springs, layout, formatting, policies, installer logic, and tests in pure Blood!

## Milestone 2 Deliverables (ALL required, 0 errors, 0 lint warnings)
1. **Real Single-Instance & Crash-Safe Taskbar Replacement + `--guard <pid>`**:
   - Named Windows mutex (`Local\SmoothNextSingleInstance`) so launching twice focuses/signals the existing bar instead of opening two bars.
   - Real Windows taskbar hiding (`Shell_TrayWnd`, `Shell_SecondaryTrayWnd`, `SW_HIDE` / `ABM_SETSTATE` or appbar work-area reservation matching `/workspace/smooth-ref/crates/platform`) ONLY in normal mode (never in `--try` mode).
   - Real `--guard <pid>` child process: waits on parent process handle (`OpenProcess` + `WaitForSingleObject`), and if the parent dies unexpectedly, immediately restores `Shell_TrayWnd` + `Shell_SecondaryTrayWnd` and work area before exiting!
   - Effect-based unit tests (`blood test`) proving every taskbar hide/restore, `--try` safety, and `--guard` crash-recovery state transition.
2. **Real DirectComposition / Direct2D / DirectWrite Glass Bar + WARP Default + Spring Motion**:
   - Port closed-form interruptible spring physics (`src/motion.blood`) and wallpaper/accent color extraction (`src/shapes.blood`) cleanly in Blood with unit tests.
   - Real Windows 11 frosted/acrylic glass pill bar via DirectComposition + DWM (`DwmSetWindowAttribute` rounded corners/backdrop) + Direct2D/DirectWrite painted on WARP CPU device first (avoiding ~80 MB GPU driver memory, matching `/workspace/smooth-ref/crates/compose`), with crisp DPI-aware typography, hover/press spring animations, and smooth show/hide transitions.
   - Graceful GDI fallback only if DirectComposition/Direct2D fails (e.g., under Wine), so both real Windows 11 (full glass) and Wine smoke tests work cleanly without crashing!
3. **Real Windows Installer / Uninstaller (`--install`, `--uninstall`, `--quit`, `--restore`)**:
   - `--install`: copies `smooth.exe` to `%LOCALAPPDATA%\Programs\Smooth Next\smooth.exe`, creates real Start Menu shortcut (`%APPDATA%\Microsoft\Windows\Start Menu\Programs\Smooth Next.lnk` via COM `IShellLinkW`), registers Windows *Installed apps* uninstall key (`HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\SmoothNext`), optionally registers Run-key autostart, and launches the installed copy cleanly.
   - `--uninstall`: cleanly stops any running instance (`--quit`), restores the taskbar, removes Start Menu shortcut + Uninstall registry entry + Run key, and if executed from the installed exe itself, schedules clean self-deletion (`cmd /c ping -n 2 127.0.0.1 >nul & del /f /q ...` or MoveFileEx).
4. **Live Desktop Bar Content & System Pills (Milestone 2 core bar)**:
   - Live running-app taskbar buttons (enumerate top-level user windows via `EnumWindows` + icons + click-to-focus/minimize, pinned apps).
   - Live System Pills on the right:
     - Clock & Date pill (locale-aware ZH/EN/PL).
     - Audio volume pill (Windows CoreAudio `IAudioEndpointVolume` read + scroll/click mute).
     - Network/Wi-Fi & Battery/Power pill (`GetSystemPowerStatus`, network status).
   - Clean architecture ready for Milestone 3 (Start/Launcher, Alt+Tab, Win+V Clipboard, Screenshot, Calculator/QuickAdd/AI quota pills).

## Verification Gate before committing
1. `blood check` -> `ok: check`
2. `blood lint` -> `0 lint findings`
3. `blood test` -> all tests pass (add comprehensive tests for springs, shapes/color, layout, guard/taskbar state machine, install/uninstall paths & registry logic)
4. `blood build --release --target windows-x64 -o dist/smooth.exe` -> exits 0, `file dist/smooth.exe` is `PE32+ executable (GUI) x86-64`
5. Wine smoke test: `wine dist/smooth.exe --version`, `--help`, `--try` + `--quit`, `--install` + `--uninstall` all pass cleanly.
6. Update `README.md` honestly to reflect exact Milestone 2 capabilities and measured `dist/smooth.exe` size, then commit all Milestone 2 changes cleanly to `main` in `/workspace/smooth-next`.
