# run_ue_python.ps1 -- run a Python script inside the full UE4.27 editor (needs EditorLevelLibrary)
# Usage: powershell -File tools/levels/run_ue_python.ps1 -Script C:\path\script.py -Log C:\path\ue.log [-TimeoutSec 300]
# Notes: passes -EnablePlugins=EditorScriptingUtilities (EditorLevelLibrary/EditorAssetLibrary live there) and
#        -ExecCmds="py <script>"; the Python script must call unreal.SystemLibrary.quit_editor() when done.
param(
  [Parameter(Mandatory=$true)][string]$Script,
  [Parameter(Mandatory=$true)][string]$Log,
  [int]$TimeoutSec = 300,
  [string]$Config = "",
  [string]$Project = "",
  [string]$EditorExe = "",
  [string]$ExtraPlugins = "EditorScriptingUtilities",
  [string]$WatchLog = ""
)
$ErrorActionPreference = "Stop"
# --- paths: env-driven (no hardcoded personal paths) ---
# UE427_ROOT : UE 4.27 install dir            (default %ProgramFiles%\Epic Games\UE_4.27)
# PB_UE_PROJECT : UE project dir              (default <repo>/../UEProjects/ProjectBoundary)
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$ueRoot = $env:UE427_ROOT
if (-not $ueRoot) { $ueRoot = Join-Path $env:ProgramFiles 'Epic Games\UE_4.27' }
if (-not $EditorExe) { $EditorExe = Join-Path $ueRoot 'Engine\Binaries\Win64\UE4Editor.exe' }
if (-not $Project) {
  $ueProj = $env:PB_UE_PROJECT
  if (-not $ueProj) { $ueProj = Join-Path (Split-Path -Parent $repoRoot) 'UEProjects\ProjectBoundary' }
  $Project = Join-Path $ueProj 'ProjectBoundary.uproject'
}
$scriptWin = (Resolve-Path $Script).Path
$scriptFwd = $scriptWin -replace '\\','/'
$logDir = Split-Path -Parent $Log
if ($logDir -and -not (Test-Path $logDir)) { New-Item -ItemType Directory -Force -Path $logDir | Out-Null }
if ($Config) { $env:DSH_LEVELS_REBUILD_CONFIG = (Resolve-Path $Config).Path }
$argList = @($Project, '-unattended', '-nosplash', '-log', '-stdout', '-EnablePlugins=' + $ExtraPlugins, '-ExecCmds="py ' + $scriptFwd + '"')
$p = Start-Process -FilePath $EditorExe -ArgumentList $argList -RedirectStandardOutput $Log -RedirectStandardError ($Log + '.err') -PassThru -WindowStyle Hidden
$deadline = (Get-Date).AddSeconds($TimeoutSec)
$killedByWatch = $false
while ((Get-Date) -lt $deadline -and -not $p.HasExited) {
  Start-Sleep -Milliseconds 1500
  # quit_editor() can hang in shutdown; if the task log already says "=== rebuild/import done ===" the results are on disk -> kill the editor.
  if ($WatchLog -and (Test-Path $WatchLog)) {
    $wtail = Get-Content $WatchLog -Tail 3 -ErrorAction SilentlyContinue
    if ($wtail -match '=== (rebuild|import|entities|nav) done') {
      Start-Sleep -Milliseconds 2500
      & taskkill /PID $p.Id /T /F | Out-Null
      $killedByWatch = $true
      break
    }
  }
}
if ($killedByWatch) {
  Write-Host "watch-marked done in $WatchLog -- killed PID $($p.Id) tree"
  exit 0
}
if (-not $p.HasExited) {
  Write-Host "TIMEOUT after ${TimeoutSec}s -- killing PID $($p.Id) tree"
  & taskkill /PID $p.Id /T /F | Out-Null
  exit 124
}
Write-Host "UE editor exited code=$($p.ExitCode)"
exit 0

