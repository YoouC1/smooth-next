<#
.SYNOPSIS
  Reproducible benchmark: Smooth Next vs Smooth (fursonek/smooth).

.DESCRIPTION
  Measures binary size, executable startup, private working set after idle and
  idle CPU. Run on Windows 11 in a normal desktop session. Cold-start numbers
  use starting the executable with --version (no desktop) and --try (bar window
  ready). Private memory and CPU are sampled after 30 seconds of idling.
  Frame pacing is not measured here; use PresentMon or GPUView for that metric.

.EXAMPLE
  pwsh -File scripts/benchmark.ps1 -SmoothNext .\dist\smooth.exe -Smooth C:\Path\Smooth.exe
#>
[CmdletBinding()]
param(
    [string]$SmoothNext = (Join-Path $PSScriptRoot '..\dist\smooth.exe'),
    [string]$Smooth = '',
    [int]$StartupRuns = 5,
    [int]$IdleSeconds = 10
)

$ErrorActionPreference = 'Stop'

function Measure-Startup([string]$Path, [string]$Args, [int]$Runs) {
    $times = @()
    for ($i = 0; $i -lt $Runs; $i++) {
        $sw = [Diagnostics.Stopwatch]::StartNew()
        $p = Start-Process -FilePath $Path -ArgumentList $Args -PassThru
        try { $p.WaitForInputIdle(10000) | Out-Null } catch { }
        $sw.Stop()
        $times += $sw.Elapsed.TotalMilliseconds
        if (-not $p.HasExited) { $p.Kill() }
    }
    ($times | Sort-Object)[[int]($times.Count / 2)]
}

function Measure-Idle([string]$Path, [int]$Seconds) {
    $p = Start-Process -FilePath $Path -ArgumentList '--try' -PassThru
    try {
        try { $p.WaitForInputIdle(10000) | Out-Null } catch { }
        Start-Sleep -Seconds $Seconds
        $p.Refresh()
        $mem = $p.PrivateMemorySize64
        $cpu0 = $p.TotalProcessorTime.TotalMilliseconds
        Start-Sleep -Seconds $Seconds
        $p.Refresh()
        $cpu1 = $p.TotalProcessorTime.TotalMilliseconds
        $cores = [Environment]::ProcessorCount
        $pct = (($cpu1 - $cpu0) / ($Seconds * 1000.0 * $cores)) * 100.0
        [pscustomobject]@{ PrivateMB = [math]::Round($mem / 1MB, 2); IdleCpuPct = [math]::Round($pct, 3) }
    } finally {
        if (-not $p.HasExited) { $p.Kill() }
    }
}

function Measure-One([string]$Name, [string]$Path) {
    if (-not (Test-Path -LiteralPath $Path)) { return $null }
    $full = (Resolve-Path -LiteralPath $Path).Path
    $size = (Get-Item -LiteralPath $full).Length
    $cliMs = Measure-Startup $full '--version' $StartupRuns
    $winMs = Measure-Startup $full '--try' $StartupRuns
    $idle = Measure-Idle $full $IdleSeconds
    [pscustomobject]@{
        Name = $Name
        ExeBytes = $size
        CliStartupMs = [math]::Round($cliMs, 1)
        TryWindowReadyMs = [math]::Round($winMs, 1)
        IdlePrivateMB = $idle.PrivateMB
        IdleCpuPct = $idle.IdleCpuPct
    }
}

$rows = @()
$next = Measure-One 'Smooth Next' $SmoothNext
if ($next) { $rows += $next }
if ($Smooth) {
    $ref = Measure-One 'Smooth' $Smooth
    if ($ref) { $rows += $ref }
} else {
    Write-Host 'Pass -Smooth <path> to compare against fursonek/smooth.'
}
$rows | Format-Table -AutoSize
