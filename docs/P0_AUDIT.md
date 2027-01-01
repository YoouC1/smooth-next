# Smooth Next 0.5.0 P0 audit

This table maps each P0 root cause from the v0.7.1 rewrite brief to the change that fixes it. Line references are
to the current tree at the commit that introduced this file.

| P0 root cause | Fix | Where |
| --- | --- | --- |
| Keyboard hook ran on the UI thread and could stall all typing | `WH_KEYBOARD_LL` now lives on a dedicated `CreateThread` message-pump thread; the callback only posts events; bare Win key is no longer swallowed | `native/smooth_win.c` `key_thread_proc`, `sn_hook_keys`, `key_proc`; `src/win32.blood` `hook_keys` calls |
| Unbounded `SendMessageW` / `SendMessageTimeoutW` gap and `GetWindowTextW` on foreign windows | Enumeration/title/icon work moved to a worker thread; titles use `SendMessageTimeoutW` (200 ms, abort-if-hung) | `native/smooth_win.c` `win_title`, `win_icon_for`, `enum_win_cb`, `wins_worker` |
| Synchronous `ShowWindow` focus/restore | `ShowWindowAsync` + `SwitchToThisWindow` fallback, `GetLastActivePopup` targeting | `native/smooth_win.c` `sn_window_focus_hwnd`, `sn_window_activate`, `sn_activate` |
| Pin launches blocked UI and failed for bare names/`.lnk`/UWP | Launches run on a worker through `ShellExecuteW` (COM initialised on that worker); `SearchPathW` / known folders / WindowsApps aliases resolve pins; no `CREATE_NO_WINDOW` for GUI apps | `native/smooth_win.c` `launch_worker`, `launch_async`, `sn_spawn_detached`, `resolve_pin_path` |
| Event queue was not thread-safe and silently dropped events | The UI window-procedure ring is single-threaded and lock-free; the low-level keyboard hook writes to a dedicated atomic SPSC ring. Worker completion posts `WM_APP+10`; shell events coalesce through the request flag | `native/smooth_win.c` `sn_event_push`, `sn_hook_push`, `sn_event_pop`, `sn_windows_request`; `src/win32.blood` `0x800A` handler |
| Flat opaque gray glass, no backdrop, harsh island outlines | **Composition glass implemented.** A WinRT `Windows.UI.Composition.Compositor` with a dispatcher queue attaches a desktop window target, inserts a `CreateHostBackdropBrush` sprite under the content, raises background saturation through a custom `IGraphicsEffect` (`CLSID_D2D1Saturation`, 1.55 dark / 1.35 light) and `CompositionEffectBrush`, draws the D2D gradient tint and islands onto a `CompositionDrawingSurface`, and adds a rounded-rectangle gradient rim `ShapeVisual`. The bar/flyout window is padded for the soft shadow; the host backdrop is clipped to the capsule, the D2D shadow draws unclipped in the padded region, and `WM_NCHITTEST` passes clicks in the shadow margin through. Host backdrop or effect failures fall back to a solid color brush and the GDI path. | `native/smooth_win.c` `winrt_init`, `sn_gfx_start`, `comp_make_surface`, `effect_make_saturation`, `comp_make_saturation_brush`, `comp_make_clip`, `comp_attach_target`, `comp_add_rim`, `sn_scene_region`, `sn_scene_hit`, `sn_gfx_present`; `src/render.blood` `draw_island`; `src/win32.blood` `win_glass`/`scene_geom`/`scene_region` |
| Pins and running windows used different keys, so pins got no icon and fell back to letters | `app_key` normalizes every executable to lowercase basename for pins, hidden lists, ordering and window grouping; pin icons come from the resolved file via `SHGetFileInfoW`, then `IShellItemImageFactory::GetImage` (`.exe`, `.lnk`, `shell:AppsFolder\<AUMID>`), then `PrivateExtractIconsW`, then the generic extension/application icon. A failed lookup no longer borrows Explorer's icon | `src/winmodel.blood` `app_key`, `group_windows`; `src/win32.blood` `build_apps`; `native/smooth_win.c` `sn_pin_icon`, `shell_item_icon`, `resolve_pin_path` |

## Verification notes

- Local: `blood check`, `blood lint` (0 findings), `blood test` (89 passing), `blood build --release --target windows-x64`, `llvm-rc` + `scripts/embed_resources.py` resource check all pass on this Linux box.
- Wine smoke: not re-run in this worktree because the `wine` binary is absent from this box session; prior worktree baseline had Wine smoke only (--version/help/--try).
- Not verified on real Windows 11 from this Linux box: actual DWM host-backdrop/saturation appearance, unclipped shadow rendering and hit-test pass-through on real displays, real keyboard-hook timing against a hung app, and Windows Store/AUMID icon rendering. Use the manual checklist in the handoff.

## Follow-up audit before 0.5.0

- Freeze fix: present. `WH_KEYBOARD_LL` runs on a dedicated thread raised to `THREAD_PRIORITY_TIME_CRITICAL` with its own `GetMessageW` loop; its callback uses only an atomic SPSC push (no spin lock or OS wait). Titles and window icons use `SendMessageTimeoutW` with a 200 ms limit on a worker; activation uses `ShowWindowAsync`; launches run on a worker. `SetForegroundWindow` remains on the UI thread.
- Glass: `CreateHostBackdropBrush` composition tree, D2D content surface, saturation `CompositionEffectBrush`, clipped backdrop, padded window region with unclipped soft shadow and gradient rim are implemented. The effect has a raw-backdrop fallback when any WinRT call fails. Actual Windows 11 visuals remain unverified from this Linux box.
- Icons: real sources are wired, including `IShellItemImageFactory` and off-worker AUMID/package lookup for `ApplicationFrameHost.exe` windows. Not verified on real Windows 11.

## Rendering review of the composition branch

- Each bar window now retains its own composition tree (up to 32 windows), with explicit cleanup when a window is detached or destroyed.
- The surface resize call passes a single `SIZE` value, as required by the Windows SDK. Resizing also updates the gradient rim.
- Direct2D clears the surface inside the drawing session and applies the offset returned by the composition surface.
- Verified on Linux: Blood 0.0.26 check, lint, 89 tests, and Windows x64 build with embedded resources. A host test exercised the window-state switching code. Not verified on real Windows 11.

## Saturation fix before 0.5.0

- Loaded `RoGetActivationFactory` and `WindowsDeleteString` from `combase.dll`; both were previously declared but never loaded.
- The saturation effect now uses a named `CompositionEffectSourceParameter`, and `SetSourceParameter` binds the host backdrop as an `ICompositionBrush`, matching the original Smooth implementation.
- Verified on Linux with Blood 0.0.26: check, lint (0 findings), 89 tests, Windows x64 release build, and embedded 0.5.0 resources. The rendered saturation effect still needs verification on Windows 11.
