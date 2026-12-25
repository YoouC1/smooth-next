# Smooth Next

A shell for Windows 11: a floating bar of glass islands, written from scratch in [Blood](https://github.com/anomalyco/blood) 0.0.23.

Smooth Next is a clean-slate reimplementation inspired by [Smooth](https://github.com/fursonek/smooth) by fursonek.
It aims to match everything Smooth does and to go further in startup time, memory, idle CPU, animation smoothness and languages.
It is one native program: no browser engine, no background service, no account.

> **State: 0.1.0, Milestone 1.** The Windows program starts, parses every option, opens the frameless bar window
> at the bottom centre of the screen, and can be installed and removed per user. The glass look, taskbar
> replacement, tray and pills arrive in Milestones 2 to 4 (see [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)).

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

Needs Blood 0.0.23 (pinned in `workspace.blood`).

```powershell
blood check
blood test
blood build --release -o dist/smooth.exe
.\dist\smooth.exe --version
```

From Linux, cross-compile with the Windows SDK import libraries on `LIB`:

```sh
blood build --release --target windows-x64 -o dist/smooth.exe
```

## Licence

GNU GPL, version 3 only (`GPL-3.0-only`). See [LICENSE](LICENSE).
Smooth Next is an independent project, not affiliated with or endorsed by Microsoft. Windows is a trademark of Microsoft.
