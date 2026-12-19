# run_resave.ps1 -- 驱动 UE4.27 Python commandlet 批量 resave (可断点续跑/崩溃自动续).
# 用法: pwsh tools/assets/run_resave.ps1 [-MaxRuns 60] [-Limit 100000]
param(
    [string]$Work = 'C:\Users\33735\Desktop\Daily\RE\out\assets_work',
    [string]$Project = 'C:\UEProjects\PBAssets\PBAssets.uproject',
    [int]$MaxRuns = 60,
    [int]$Limit = 100000
)
$ue = 'C:\Users\33735\Epic Games\UE_4.27\Engine\Binaries\Win64\UE4Editor-Cmd.exe'
$script = Join-Path $PSScriptRoot 'ue_resave.py'
$env:PBASSETS_WORK = $Work
$env:PBASSETS_LIST = Join-Path $Work 'resave_list.tsv'
$env:PBASSETS_OUT = Join-Path $Work 'manifests\ue_resave.tsv'
$env:PBASSETS_LIMIT = "$Limit"
if (-not (Test-Path $env:PBASSETS_LIST)) {
    python (Join-Path $PSScriptRoot 'make_resave_list.py') $Work
}
for ($i = 1; $i -le $MaxRuns; $i++) {
    $log = Join-Path $Work ("resave_run_$i.log")
    & $ue $Project -run=PythonScript "-Script=$script" -stdout -unattended -nosplash -log *> $log
    $code = $LASTEXITCODE
    # unreal.log 的输出在工程 Saved/Logs/PBAssets.log (不在 stdout 重定向里)
    $savedLog = Join-Path (Split-Path $Project -Parent) 'Saved\Logs\PBAssets.log'
    $doneLine = Select-String -Path $savedLog -Pattern 'UE_RESAVE done' -ErrorAction SilentlyContinue | Select-Object -Last 1
    $out = $env:PBASSETS_OUT
    $n = 0
    if (Test-Path $out) { $n = (Get-Content $out | Measure-Object -Line).Lines }
    Write-Output "run $i exit=$code rows=$n done=$([bool]$doneLine)"
    if ($doneLine) { break }
    Start-Sleep -Seconds 2
}
