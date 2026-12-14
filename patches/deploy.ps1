# deploy.ps1 v2 -- 事务式部署: 预检 -> 暂存 -> 备份 -> 替换 -> 校验 -> 失败回滚
param(
  [Parameter(Mandatory=$true)][string]$BinDir,
  [Parameter(Mandatory=$true)][string]$PaksDir,
  [Parameter(Mandatory=$true)][string]$PatchedExe,
  [string]$Pak = "",
  [string]$Sig = "",
  [switch]$DryRun
)
$ErrorActionPreference = 'Stop'
$PATCHED_SHA = '021CF462D980659F7A50C9E2DE7F01BE012571FE198671C9B5EEBFD13B5219EA'

function Fail($msg) { Write-Host "ABORT: $msg"; exit 1 }

# ---------- 1) 预检（任何一项失败都不改动目标） ----------
if (-not (Test-Path $BinDir))  { Fail "BinDir not found: $BinDir" }
if (-not (Test-Path $PaksDir)) { Fail "PaksDir not found: $PaksDir" }
if (-not (Test-Path $PatchedExe)) { Fail "PatchedExe not found: $PatchedExe" }
$h = (Get-FileHash $PatchedExe -Algorithm SHA256).Hash
if ($h -ne $PATCHED_SHA) { Fail "PatchedExe hash mismatch: $h" }
if ($Pak -ne "") {
  if (-not (Test-Path $Pak)) { Fail "Pak not found: $Pak" }
  if ($Sig -eq "") { $Sig = [IO.Path]::ChangeExtension($Pak, ".sig") }
  if (-not (Test-Path $Sig)) { Fail "Sig not found: $Sig (run sign_pak.py first)" }
  $sigLen = (Get-Item $Sig).Length
  if ($sigLen -lt 528) { Fail "Sig too small: $sigLen bytes" }
}
Write-Host "preflight OK"

$exe = Join-Path $BinDir "ProjectBoundarySteam-Win64-Shipping.exe"
$ts = Get-Date -Format yyyyMMdd-HHmmss
$stage = Join-Path $PaksDir ".deploy_tmp_$ts"
$backup = Join-Path $PaksDir ".deploy_backup_$ts"
$moved = @()   # 已替换的目标文件列表(用于回滚)

try {
  if ($DryRun) { Write-Host "DRY-RUN: would stage to $stage and replace exe"; exit 0 }

  # ---------- 2) 暂存到目标卷并校验 ----------
  New-Item $stage -ItemType Directory -Force | Out-Null
  Copy-Item $PatchedExe (Join-Path $stage "game.exe") -Force
  if ((Get-FileHash (Join-Path $stage "game.exe") -Algorithm SHA256).Hash -ne $PATCHED_SHA) {
    throw "staged exe hash mismatch"
  }
  if ($Pak -ne "") {
    Copy-Item $Pak (Join-Path $stage (Split-Path $Pak -Leaf)) -Force
    Copy-Item $Sig (Join-Path $stage (Split-Path $Sig -Leaf)) -Force
  }
  Write-Host "staged OK"

  # ---------- 3) 备份 ----------
  New-Item $backup -ItemType Directory -Force | Out-Null
  Get-Process -Name "ProjectBoundarySteam-Win64-Shipping" -EA SilentlyContinue | Stop-Process -Force
  Start-Sleep -Seconds 3
  if (Test-Path $exe) { Copy-Item $exe (Join-Path $backup "game.exe.bak") -Force }
  if ($Pak -ne "") {
    $tp = Join-Path $PaksDir (Split-Path $Pak -Leaf)
    $tsig = Join-Path $PaksDir (Split-Path $Sig -Leaf)
    if (Test-Path $tp)   { Copy-Item $tp   (Join-Path $backup (Split-Path $Pak -Leaf + ".bak")) -Force }
    if (Test-Path $tsig) { Copy-Item $tsig (Join-Path $backup (Split-Path $Sig -Leaf + ".bak")) -Force }
  }
  Write-Host "backup OK -> $backup"

  # ---------- 4) 替换并逐个校验 ----------
  Copy-Item (Join-Path $stage "game.exe") $exe -Force; $moved += $exe
  if ($Pak -ne "") {
    $tp = Join-Path $PaksDir (Split-Path $Pak -Leaf)
    $tsig = Join-Path $PaksDir (Split-Path $Sig -Leaf)
    Copy-Item (Join-Path $stage (Split-Path $Pak -Leaf)) $tp -Force; $moved += $tp
    Copy-Item (Join-Path $stage (Split-Path $Sig -Leaf)) $tsig -Force; $moved += $tsig
  }
  if ((Get-FileHash $exe -Algorithm SHA256).Hash -ne $PATCHED_SHA) { throw "target exe hash mismatch after copy" }
  Write-Host "replace OK"

  Remove-Item $stage -Recurse -Force -EA SilentlyContinue
  Write-Host "DONE. backup kept at: $backup"
  exit 0
}
catch {
  Write-Host "FAILED: $($_.Exception.Message)"
  Write-Host "rolling back..."
  try {
    if (Test-Path (Join-Path $backup "game.exe.bak")) {
      Copy-Item (Join-Path $backup "game.exe.bak") $exe -Force
      Write-Host "  restored exe"
    }
    if ($Pak -ne "") {
      $bk = Join-Path $backup (Split-Path $Pak -Leaf + ".bak")
      if (Test-Path $bk) {
        Copy-Item $bk (Join-Path $PaksDir (Split-Path $Pak -Leaf)) -Force
        Write-Host "  restored pak"
      }
      $bks = Join-Path $backup (Split-Path $Sig -Leaf + ".bak")
      if (Test-Path $bks) {
        Copy-Item $bks (Join-Path $PaksDir (Split-Path $Sig -Leaf)) -Force
        Write-Host "  restored sig"
      }
    }
    Remove-Item $stage -Recurse -Force -EA SilentlyContinue
    Write-Host "ROLLBACK DONE"
  } catch {
    Write-Host "ROLLBACK FAILED: $($_.Exception.Message) -- backup dir: $backup"
  }
  exit 2
}
