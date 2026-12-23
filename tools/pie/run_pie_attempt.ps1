# run_pie_attempt.ps1 -- PIE harness: launch FULL editor with target map, run in-editor
# python timeline script, monitor -abslog, graceful backstop kill, collect screenshots.
# Derived from predecessor run_ue.ps1 (same output-dir conventions, UTF-16 meta.json kept).
param(
  [Parameter(Mandatory=$true)][string]$AttemptName,      # e.g. pie_attempt1
  [Parameter(Mandatory=$true)][string]$PythonScript,     # -ExecutePythonScript target
  [string]$MapObjectPath = '/Game/Maps/LevelsRebuilt/EA/Tutorial/Tutorial_Radar',
  [string]$OutDir = 'C:\Users\33735\Desktop\Daily\RE\out\pie',
  [int]$MaxSeconds = 420,
  [string[]]$StopPatterns = @('Assertion failed', 'Fatal error', 'Fatal handled', 'RESULT:')
)
$ErrorActionPreference = 'Stop'

# --- safety: never launch while a teammate's UBT is holding the binaries ---
$ubt = @(Get-Process | Where-Object { $_.ProcessName -match 'UnrealBuildTool|MSBuild' })
if ($ubt.Count -gt 0) { throw "UBT/MSBuild still running (pids: $($ubt.Id -join ',')) -- wait for build to finish before PIE." }

$exe    = 'C:\Users\33735\Epic Games\UE_4.27\Engine\Binaries\Win64\UE4Editor.exe'
$uproj  = 'C:\UEProjects\ProjectBoundary\ProjectBoundary.uproject'
$OutLog = Join-Path $OutDir "$AttemptName.log"
$errLog = [System.IO.Path]::ChangeExtension($OutLog, '.err.log')
$stdoutLog = Join-Path $OutDir "$AttemptName.stdout.log"
$metaPath  = Join-Path $OutDir "$AttemptName.meta.json"
$shotsDir  = Join-Path $OutDir "$AttemptName`_shots"
if (-not (Test-Path $shotsDir)) { New-Item -ItemType Directory -Path $shotsDir | Out-Null }
foreach ($f in @($OutLog, $errLog, $stdoutLog, $metaPath)) { if (Test-Path $f) { Remove-Item $f -Force } }

$UeArgs = @(
  $uproj,
  $MapObjectPath,
  "-abslog=$OutLog",
  "-ExecutePythonScript=$PythonScript",
  '-unattended', '-nosplash', '-nosound'
)
$beforeCrash = @(Get-Process | Where-Object { $_.ProcessName -match 'CrashReport' } | ForEach-Object { $_.Id })
$started = Get-Date
$sw = [System.Diagnostics.Stopwatch]::StartNew()
# visible window: PIE needs a real Slate surface (hidden window risks no viewport render)
$p = Start-Process -FilePath $exe -ArgumentList $UeArgs -PassThru `
       -RedirectStandardOutput $stdoutLog -RedirectStandardError $errLog -WorkingDirectory (Split-Path $uproj)

$reason = ''
while (-not $p.HasExited) {
  Start-Sleep -Milliseconds 2000
  if ($sw.Elapsed.TotalSeconds -ge $MaxSeconds) { $reason = 'timeout'; break }
  if (Test-Path $OutLog) {
    try {
      $fs = [System.IO.File]::Open($OutLog, 'Open', 'Read', 'ReadWrite')
      try {
        $sr = New-Object System.IO.StreamReader($fs)
        $txt = $sr.ReadToEnd(); $sr.Close()
      } finally { $fs.Close() }
      foreach ($pat in $StopPatterns) {
        if ($txt.Contains($pat)) { $reason = "matched:$pat"; break }
      }
      if ($reason) { break }
    } catch { }
  }
}
if (-not $p.HasExited -and $reason -like 'matched:*') {
  if ($p.WaitForExit(10 * 1000)) { $reason = "$reason (exited after match)" }
}
$exitCode = $null
if ($p.HasExited) { $exitCode = $p.ExitCode }
if (-not $p.HasExited) {
  # graceful-ish: plain close first, then force
  try { & taskkill.exe /PID $p.Id 2>&1 | Out-Null } catch {}
  if (-not $p.WaitForExit(8 * 1000)) {
    try { & taskkill.exe /PID $p.Id /T /F 2>&1 | Out-Null } catch {}
    Start-Sleep -Milliseconds 1500
  }
}
# sweep crash reporter spawned by this run
$afterCrash = @(Get-Process | Where-Object { $_.ProcessName -match 'CrashReport' } | ForEach-Object { $_.Id })
$newCrash = @($afterCrash | Where-Object { $beforeCrash -notcontains $_ })
foreach ($cid in $newCrash) { try { Stop-Process -Id $cid -Force -ErrorAction SilentlyContinue } catch {} }
$sw.Stop()

# --- collect: engine screenshots (HighResShot lands under project Saved/Screenshots) ---
$shotRoot = 'C:\UEProjects\ProjectBoundary\Saved\Screenshots'
if (Test-Path $shotRoot) {
  Get-ChildItem $shotRoot -Recurse -Filter *.png -ErrorAction SilentlyContinue |
    Where-Object { $_.LastWriteTime -ge $started.AddSeconds(-5) } |
    ForEach-Object { Copy-Item $_.FullName (Join-Path $shotsDir ("{0}_{1}" -f ($_.BaseName -replace '[^\w.-]','_'), $_.Extension)) -Force }
}

$pieMarkers = $null
if (Test-Path $OutLog) {
  $pieMarkers = @(Select-String -Path $OutLog -Pattern 'PIEH:' -SimpleMatch | ForEach-Object { $_.Line })
}
$res = [ordered]@{
  exe = $exe; uproject = $uproj; map = $MapObjectPath; python = $PythonScript
  log = $OutLog; exited_naturally = [bool]$p.HasExited; exit_code = $exitCode
  elapsed_sec = [Math]::Round($sw.Elapsed.TotalSeconds,1); stop_reason = $reason
  started = $started.ToString('HH:mm:ss'); finished = (Get-Date).ToString('HH:mm:ss')
  crash_reporter_pids_killed = ($newCrash -join ',')
  pieh_marker_count = if ($pieMarkers) { $pieMarkers.Count } else { 0 }
  shots_copied = (@(Get-ChildItem $shotsDir -ErrorAction SilentlyContinue).Count)
  leftover_ue = (@(Get-Process | Where-Object { $_.ProcessName -match 'UE4Editor' } | ForEach-Object { "$($_.Id):$($_.ProcessName)" }) -join ',')
}
$res | ConvertTo-Json -Compress | Tee-Object -FilePath $metaPath
if ($pieMarkers) { "--- PIEH markers ---"; $pieMarkers | ForEach-Object { $_ } }
