# scan.ps1 - one-shot pipeline: triage -> function inventory -> summary
param([Parameter(Mandatory=$true)][string]$File)
$ErrorActionPreference='Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$name = [IO.Path]::GetFileNameWithoutExtension($File)
$rep  = Join-Path $root "reports"
New-Item -ItemType Directory -Force -Path $rep | Out-Null
Write-Host "== 1/2 triage ==" -ForegroundColor Cyan
python (Join-Path $root "tools\triage.py") $File --json (Join-Path $rep "$name.triage.json")
Write-Host "== 2/2 function inventory ==" -ForegroundColor Cyan
python (Join-Path $root "tools\funcs.py") $File --db (Join-Path $root "db\$name.sqlite")
Write-Host "== done ==" -ForegroundColor Green
Write-Host "report: $rep\$name.triage.json"
Write-Host "db    : $root\db\$name.sqlite"
