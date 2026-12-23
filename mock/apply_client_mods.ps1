# apply_client_mods.ps1 -- apply the "mock mode" client modifications to a ProjectBoundary UE project.
#
# What it does (idempotent, from the repo's ue\Source -- the source of truth):
#   1) sync ue\Source (PBDataTable + ProjectBoundary + *.Target.cs + *.Build.cs) into
#      <Project>\Source  -- only changed/added files are written
#   2) verify the online-stack (mock mode) markers are present in the target source
#   3) build the editor target with UBT (ProjectBoundaryEditor Win64 Development)
#
# The mock-mode client changes are the online-stack wiring: PBOnlineStack.h/.cpp, the online
# shell-class declarations in PBGenerated.h, PB_GameInstance Init hook (-LogicServerURL),
# the -online smoke block in PBRecompSmokeCommandlet.cpp and the Sockets module in Build.cs.
# Everything is already committed in this repo (commits 46e846c + 1baec94) and this tool
# copies it from ue\Source into your project and rebuilds, so you never edit files by hand.
#
# Prerequisites: UE 4.27.2 installed (UE427_ROOT or default location); a ProjectBoundary
# UE project with Content (default C:\UEProjects\ProjectBoundary, or -Project / PB_UE_PROJECT).
#
# Usage:
#   powershell -NoProfile -ExecutionPolicy Bypass -File mock\apply_client_mods.ps1
#   powershell -NoProfile -ExecutionPolicy Bypass -File mock\apply_client_mods.ps1 -Project C:\UEProjects\ProjectBoundary -SkipBuild
param(
  [string]$Project = '',
  [string]$EngineRoot = '',
  [switch]$SkipBuild,
  [switch]$DryRun
)

$ErrorActionPreference = 'Stop'
$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$srcRoot  = Join-Path $RepoRoot 'ue\Source'

if (-not $Project) {
  if ($env:PB_UE_PROJECT) { $Project = $env:PB_UE_PROJECT }
  else { $Project = 'C:\UEProjects\ProjectBoundary' }
}
if (-not $EngineRoot) {
  if ($env:UE427_ROOT) { $EngineRoot = $env:UE427_ROOT }
  elseif (Test-Path (Join-Path $env:ProgramFiles 'Epic Games\UE_4.27')) { $EngineRoot = Join-Path $env:ProgramFiles 'Epic Games\UE_4.27' }
  else { $EngineRoot = Join-Path $env:USERPROFILE 'Epic Games\UE_4.27' }
}

$dstRoot  = Join-Path $Project 'Source'
$uproject = Join-Path $Project 'ProjectBoundary.uproject'

if (-not (Test-Path $srcRoot)) { Write-Host ('[FAIL] repo source not found: ' + $srcRoot); exit 2 }
if (-not (Test-Path $uproject)) { Write-Host ('[FAIL] uproject not found: ' + $uproject + ' (pass -Project <UE project dir>)'); exit 2 }

Write-Host ('[repo]   ' + $srcRoot)
Write-Host ('[target] ' + $dstRoot)

# --- 1) sync changed/added files only --------------------------------------
$updated = 0; $added = 0; $same = 0
Get-ChildItem -Path $srcRoot -Recurse -File | ForEach-Object {
  $rel = $_.FullName.Substring($srcRoot.Length).TrimStart('\')
  $dst = Join-Path $dstRoot $rel
  $existed = Test-Path $dst
  $sameContent = $false
  if ($existed) {
    try {
      # compare normalized text (ignore CRLF/LF differences between git checkout and the project copy)
      $srcText = [System.Text.Encoding]::UTF8.GetString([System.IO.File]::ReadAllBytes($_.FullName)).Replace("`r`n", "`n")
      $dstText = [System.Text.Encoding]::UTF8.GetString([System.IO.File]::ReadAllBytes($dst)).Replace("`r`n", "`n")
      $sameContent = ($srcText -ceq $dstText)
    } catch { $sameContent = $false }
  }
  if ($sameContent) { $same++; return }
  if ($DryRun) {
    if ($existed) { $updated++ } else { $added++ }
    Write-Host ('[dry] ' + $(if ($existed) { 'update ' } else { 'add    ' }) + $rel)
    return
  }
  $dir = Split-Path $dst -Parent
  if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Force -Path $dir | Out-Null }
  Copy-Item -Path $_.FullName -Destination $dst -Force
  if ($existed) { $updated++ } else { $added++ }
}
Write-Host ('[sync] files: added=' + $added + ' updated=' + $updated + ' unchanged=' + $same + $(if ($DryRun) { ' (DRY RUN)' } else { '' }))

# --- 2) verify the online-stack (mock mode) markers ------------------------
$markers = @(
  @{ name = 'PBOnlineStack.h';            path = Join-Path $dstRoot 'ProjectBoundary\PBOnlineStack.h';            needle = 'FPBOnlineGateWorker' },
  @{ name = 'PBOnlineStack.cpp';          path = Join-Path $dstRoot 'ProjectBoundary\PBOnlineStack.cpp';          needle = 'connectServer' },
  @{ name = 'PBGenerated.h (online decls)'; path = Join-Path $dstRoot 'ProjectBoundary\PBGenerated.h';           needle = 'PBOnlineStartChain' },
  @{ name = 'PB_GameInstance wiring';     path = Join-Path $dstRoot 'ProjectBoundary\PBRecompPBGameInstance.cpp'; needle = 'LogicServerURL' },
  @{ name = 'smoke -online block';        path = Join-Path $dstRoot 'ProjectBoundary\PBRecompSmokeCommandlet.cpp'; needle = '-online' },
  @{ name = 'Build.cs Sockets module';    path = Join-Path $dstRoot 'ProjectBoundary\ProjectBoundary.Build.cs';    needle = '"Sockets"' }
)
$missing = 0
foreach ($m in $markers) {
  $ok = $false
  if (Test-Path $m.path) {
    $raw = [System.IO.File]::ReadAllText($m.path)
    $ok = $raw.Contains($m.needle)
  }
  if ($ok) { Write-Host ('[ok]   ' + $m.name) }
  else { Write-Host ('[MISS] ' + $m.name + ' (' + $m.path + ' needle=' + $m.needle + ')'); $missing++ }
}
if ($missing -gt 0) { Write-Host ('[FAIL] ' + $missing + ' mock-mode marker(s) missing after sync'); exit 1 }

# --- 3) build the editor target --------------------------------------------
if ($DryRun) { Write-Host '[dry] would run UBT: ProjectBoundaryEditor Win64 Development'; exit 0 }
if ($SkipBuild) { Write-Host '[skip] build (per -SkipBuild)'; Write-Host '=== CLIENT MODS APPLIED (not rebuilt) ==='; exit 0 }

$buildBat = Join-Path $EngineRoot 'Engine\Build\BatchFiles\Build.bat'
if (-not (Test-Path $buildBat)) { Write-Host ('[FAIL] Build.bat not found: ' + $buildBat + ' (set UE427_ROOT)'); exit 2 }
Write-Host '[build] UBT ProjectBoundaryEditor Win64 Development ...'
& $buildBat 'ProjectBoundaryEditor' 'Win64' 'Development' ('-Project=' + $uproject) '-WaitMutex' '-FromMsBuild'
$code = $LASTEXITCODE
if ($code -ne 0) { Write-Host ('[FAIL] UBT exit=' + $code); exit 1 }
Write-Host '=== CLIENT MODS APPLIED + BUILT (UBT exit 0) ==='
exit 0
