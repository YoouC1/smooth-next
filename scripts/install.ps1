<#
.SYNOPSIS
  One-line installer for Smooth Next.

.EXAMPLE
  irm https://raw.githubusercontent.com/YoouC1/smooth-next/main/scripts/install.ps1 | iex

.EXAMPLE
  & ([scriptblock]::Create((irm https://raw.githubusercontent.com/YoouC1/smooth-next/main/scripts/install.ps1))) -Try

.NOTES
  Downloads the latest GitHub Release smooth.exe, checks it against SHA256SUMS.txt,
  then runs "smooth.exe --install" (or "smooth.exe --try" with -Try).
  Per-user only: nothing is written outside your profile and no administrator rights are needed.
#>
[CmdletBinding()]
param(
    # Start a trial beside the Windows taskbar instead of installing.
    [switch]$Try,
    # GitHub repository that publishes the releases.
    [string]$Repo = $(if ($env:SMOOTH_NEXT_REPO) { $env:SMOOTH_NEXT_REPO } else { 'YoouC1/smooth-next' }),
    # Install a specific release tag such as v0.1.0 instead of the latest.
    [string]$Tag = ''
)

$ErrorActionPreference = 'Stop'
[Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12

if (-not [Environment]::Is64BitOperatingSystem) {
    throw 'Smooth Next needs 64-bit Windows 11.'
}

$base = if ($Tag) {
    "https://github.com/$Repo/releases/download/$Tag"
} else {
    "https://github.com/$Repo/releases/latest/download"
}

$dir = Join-Path $env:TEMP ("smooth-next-" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $dir | Out-Null
try {
    $exe = Join-Path $dir 'smooth.exe'
    $sums = Join-Path $dir 'SHA256SUMS.txt'
    Write-Host "Downloading Smooth Next from $base ..."
    Invoke-WebRequest -UseBasicParsing -Uri "$base/smooth.exe" -OutFile $exe
    Invoke-WebRequest -UseBasicParsing -Uri "$base/SHA256SUMS.txt" -OutFile $sums

    $line = Get-Content -LiteralPath $sums | Where-Object { $_ -match '\s\*?smooth\.exe\s*$' } | Select-Object -First 1
    if (-not $line) { throw 'SHA256SUMS.txt does not list smooth.exe.' }
    $expected = ($line -split '\s+')[0].ToLowerInvariant()
    $actual = (Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($expected -ne $actual) {
        throw "SHA-256 mismatch for smooth.exe: expected $expected, got $actual. Nothing was installed."
    }
    Write-Host "SHA-256 verified: $actual"

    # The download carries the mark of the web; clear it so SmartScreen does not block the copy.
    Unblock-File -LiteralPath $exe

    if ($Try) {
        Write-Host 'Starting Smooth Next in trial mode beside the Windows taskbar ...'
        Start-Process -FilePath $exe -ArgumentList '--try'
    } else {
        Write-Host 'Installing Smooth Next for this user ...'
        $p = Start-Process -FilePath $exe -ArgumentList '--install' -Wait -PassThru
        if ($p.ExitCode -ne 0) { throw "smooth.exe --install failed with exit code $($p.ExitCode)." }
        Write-Host 'Done. Remove it later with: "%LOCALAPPDATA%\Programs\Smooth Next\smooth.exe" --uninstall'
    }
} finally {
    if ($Try) {
        # The trial runs from the download folder, so keep it.
    } else {
        Remove-Item -LiteralPath $dir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
