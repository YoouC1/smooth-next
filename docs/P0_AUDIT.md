# Smooth Next 0.5.0 P0 audit

This table maps each P0 root cause from the v0.7.1 rewrite brief to the change that fixes it. Line references are
to the current tree at the commit that introduced this file.

| P0 root cause | Fix | Where |
| --- | --- | --- |
| Keyboard hook ran on the UI thread and could stall all typing | `WH_KEYBOARD_LL` now lives on a dedicated `CreateThread` message-pump thread; the callback only posts events; bare Win key is no longer swallowed | `native/smooth_win.c` `key_thread_proc`, `sn_hook_keys`, `key_proc`; `src/win32.blood` `hook_keys` calls |
| Unbounded `SendMessageW` / `SendMessageTimeoutW` gap and `GetWindowTextW` on foreign windows | Enumeration/title/icon work moved to a worker thread; titles use `SendMessageTimeoutW` (200 ms, abort-if-hung) | `native/smooth_win.c` `win_title`, `win_icon_for`, `enum_win_cb`, `wins_worker` |
| Synchronous `ShowWindow` focus/restore | `ShowWindowAsync` + `SwitchToThisWindow` fallback, `GetLastActivePopup` targeting | `native/smooth_win.c` `sn_window_focus_hwnd`, `sn_window_activate`, `sn_activate` |
| Pin launches blocked UI and failed for bare names/`.lnk`/UWP | Launches run on a worker through `ShellExecuteW`; `SearchPathW` / known folders / WindowsApps aliases resolve pins; no `CREATE_NO_WINDOW` for GUI apps | `native/smooth_win.c` `launch_worker`, `launch_async`, `sn_spawn_detached`, `resolve_pin_path` |
| Event queue was not thread-safe and silently dropped events | Spin-locked ring buffer around push/pop; worker posts `WM_APP+10` completion; shell events coalesce through the request flag | `native/smooth_win.c` `ev_lock`, `sn_event_push`, `sn_event_pop`, `sn_windows_request`; `src/win32.blood` `0x800A` handler |
| Flat opaque gray glass, no backdrop, harsh island outlines | Accent acrylic/host-backdrop enabled on the bar window with rounded DWM corners and a rounded window region; D2D tint is drawn over the live backdrop; island stroke removed | `native/smooth_win.c` `sn_win_glass`, `sn_round_region`; `src/render.blood` `draw_island`; `src/win32.blood` `win_glass`/`round_region` calls |
| Pins and running windows used different keys, so pins got no icon and fell back to letters | `app_key` normalizes every executable to lowercase basename for pins, hidden lists, ordering and window grouping; fallback pin icon lookup uses resolved files and `SHGetFileInfoW`; generic icon if all fail | `src/winmodel.blood` `app_key`, `group_windows`; `src/win32.blood` `build_apps`; `native/smooth_win.c` `sn_pin_icon`, `resolve_pin_path` |

## Verification notes

- Local: `blood check`, `blood lint` (0 findings), `blood test` (87 passing), `blood build --release --target windows-x64`, `llvm-rc` + `scripts/embed_resources.py` resource check all pass on this Linux box.
- Wine smoke: `--version`, `--help`, invalid-arg exit 2, `--try` bar creation and `--quit`.
- Not verified on real Windows 11 from this Linux box: actual DWM host-backdrop appearance, real keyboard-hook timing against a hung app, and Windows Store/AUMID icon rendering. Use the manual checklist in the handoff.
