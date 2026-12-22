# run_ue_python.ps1 -- run a Python script inside the full UE4.27 editor (needs EditorLevelLibrary)
# Usage: powershell -File tools/levels/run_ue_python.ps1 -Script C:\path\script.py -Log C:\path\ue.log [-TimeoutSec 300]
# Notes: passes -EnablePlugins=EditorScriptingUtilities (EditorLevelLibrary/EditorAssetLibrary live there) and
#        -ExecCmds="py <script>"; the Python script must call unreal.SystemLibrary.quit_editor() when done.
param(
  [Parameter(Mandatory=$true)][string]$Script,
  [Parameter(Mandatory=$true)][string]$Log,
  [ValidateRange(1, 2147483647)][int]$TimeoutSec = 300,
  [string]$Config = "",
  [string]$Project = "",
  [string]$EditorExe = "",
  [string]$ExtraPlugins = "EditorScriptingUtilities",
  [string]$WatchLog = ""
)
$ErrorActionPreference = "Stop"
# --- paths: env-driven (no hardcoded personal paths) ---
# UE427_ROOT : UE 4.27 install dir            (default %ProgramFiles%\Epic Games\UE_4.27)
# PB_UE_PROJECT : project dir or .uproject (sibling UEProjects first, then in-repo ue/)
$repoRoot = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..\..')).Path
$ueRoot = $env:UE427_ROOT
if (-not $ueRoot) { $ueRoot = Join-Path $env:ProgramFiles 'Epic Games\UE_4.27' }
if (-not $EditorExe) { $EditorExe = Join-Path $ueRoot 'Engine\Binaries\Win64\UE4Editor.exe' }
if (-not $Project) { $Project = $env:PB_UE_PROJECT }
if (-not $Project) {
  $Project = Join-Path (Split-Path -Parent $repoRoot) 'UEProjects\ProjectBoundary\ProjectBoundary.uproject'
  if (-not (Test-Path -LiteralPath $Project -PathType Leaf)) { $Project = Join-Path $repoRoot 'ue' }
}
if (Test-Path -LiteralPath $Project -PathType Container) { $Project = Join-Path $Project 'ProjectBoundary.uproject' }
if ($Project -notlike '*.uproject' -or -not (Test-Path -LiteralPath $Project -PathType Leaf)) {
  throw "Missing .uproject file: $Project"
}
$Project = (Resolve-Path -LiteralPath $Project).Path
$scriptFwd = (Resolve-Path -LiteralPath $Script).Path -replace '\\','/'
$Log = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Log)
[IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($Log)) | Out-Null

# Task scripts append UTF-8 log lines. Do not match a previous run's completion
# marker, even when a new progress line is appended after it.
$watchStart = 0L
if ($WatchLog) {
  $WatchLog = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($WatchLog)
  if (Test-Path -LiteralPath $WatchLog -PathType Leaf) { $watchStart = (Get-Item -LiteralPath $WatchLog).Length }
}
function Test-NewDoneMarker {
  try {
    $stream = [IO.File]::Open($WatchLog, 'Open', 'Read', 'ReadWrite')
    try {
      $length = [Math]::Min(4096L, $stream.Length - $watchStart)
      if ($length -le 0) { return $false }
      $null = $stream.Seek(-$length, 'End')
      $bytes = [byte[]]::new($length)
      $count = $stream.Read($bytes, 0, $length)
      return [Text.Encoding]::UTF8.GetString($bytes, 0, $count) -match '=== (rebuild|import|entities|nav) done\b'
    } finally { $stream.Dispose() }
  } catch [IO.IOException] { return $false } # Not created yet, or held by the writer.
}

# Start-Process joins arguments with spaces. Quote both the project and the
# nested Python filename, and keep each switch together with its value.
$argList = @(
  ('"{0}"' -f $Project), '-unattended', '-nosplash', '-log', '-stdout',
  ('-EnablePlugins={0}' -f $ExtraPlugins), ('-ExecCmds="py \"{0}\""' -f $scriptFwd)
)
$previousConfig = $env:DSH_LEVELS_REBUILD_CONFIG
try {
  if ($Config) { $env:DSH_LEVELS_REBUILD_CONFIG = (Resolve-Path -LiteralPath $Config).Path }
  $p = Start-Process -FilePath $EditorExe -ArgumentList $argList -RedirectStandardOutput $Log -RedirectStandardError ($Log + '.err') -PassThru -WindowStyle Hidden
} finally { $env:DSH_LEVELS_REBUILD_CONFIG = $previousConfig }

try {
  # Keep the process handle open: Windows PowerShell 5.1 can otherwise lose ExitCode.
  $null = $p.Handle
  $clock = [Diagnostics.Stopwatch]::StartNew()
  $limit = [double]$TimeoutSec
  $reason = "TIMEOUT after $TimeoutSec seconds"
  while (-not $p.WaitForExit(250)) {
    if ($clock.Elapsed.TotalSeconds -ge $limit) {
      if ($p.HasExited) { break }
      try { $p.Kill() } catch [InvalidOperationException] {
        if ($p.HasExited) { break }
        throw
      }
      $p.WaitForExit()
      Write-Host "$reason -- terminated editor PID $($p.Id)"
      exit 124
    }
    if ($WatchLog -and (Test-NewDoneMarker)) {
      # Allow a clean exit after quit_editor(), but never call a forced stop a pass.
      $limit = [Math]::Min($limit, $clock.Elapsed.TotalSeconds + 2.5)
      $reason = "WatchLog marked done but editor did not exit ($WatchLog)"
      $WatchLog = ""
    }
  }
  $p.WaitForExit()
  if ($null -eq $p.ExitCode) { throw "Editor exit code unavailable" }
  Write-Host "UE editor exited code=$($p.ExitCode)"
  exit $p.ExitCode
} finally { $p.Dispose() }

