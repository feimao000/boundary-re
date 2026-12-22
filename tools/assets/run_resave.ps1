# run_resave.ps1 -- drive UE4.27 Python commandlet to batch-resave assets (crash-resumable).
# Path conventions (REPRODUCE.md §0, no hardcoded personal paths):
#   UE427_ROOT     UE 4.27 install dir (default ProgramFiles\Epic Games\UE_4.27, then %USERPROFILE%\Epic Games\UE_4.27)
#   PB_UE_PROJECT  assets UE project dir (default: <repo>/../UEProjects/PBAssets, then <SystemDrive>\UEProjects\PBAssets)
#   PBASSETS_WORK  work dir (default <RE_ROOT>/out/assets_work; RE_ROOT default <repo>/../RE if it has out/, else repo root)
#   PBASSETS_RETRY_CRASH=1 -> treat crash rows as pending (retry false crashes caused by memory pressure)
# Usage: powershell -NoProfile -ExecutionPolicy Bypass -File tools/assets/run_resave.ps1 [-MaxRuns 60] [-Limit 100000]
param(
    [string]$Work = '',
    [string]$Project = '',
    [string]$List = '',
    [int]$MaxRuns = 60,
    [int]$Limit = 100000
)
$ErrorActionPreference = 'Stop'
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
if (-not $Work) {
    if ($env:PBASSETS_WORK) { $Work = $env:PBASSETS_WORK }
    else {
        $reRoot = $env:RE_ROOT
        if (-not $reRoot) {
            $sib = Join-Path (Split-Path -Parent $repoRoot) 'RE'
            if (Test-Path (Join-Path $sib 'out')) { $reRoot = $sib } else { $reRoot = $repoRoot }
        }
        $Work = Join-Path $reRoot 'out\assets_work'
    }
}
if (-not $Project) {
    if ($env:PB_UE_PROJECT) { $projDir = $env:PB_UE_PROJECT }
    else {
        $cands = @((Join-Path (Split-Path -Parent $repoRoot) 'UEProjects\PBAssets'),
                   (Join-Path $env:SystemDrive 'UEProjects\PBAssets'))
        $projDir = $cands | Where-Object { Test-Path $_ } | Select-Object -First 1
        if (-not $projDir) { $projDir = $cands[0] }
    }
    $Project = Join-Path $projDir 'PBAssets.uproject'
}
$ueRoot = $env:UE427_ROOT
if (-not $ueRoot) {
    $cands = @((Join-Path $env:ProgramFiles 'Epic Games\UE_4.27'),
               (Join-Path $env:USERPROFILE 'Epic Games\UE_4.27'))
    $ueRoot = $cands | Where-Object { Test-Path $_ } | Select-Object -First 1
    if (-not $ueRoot) { $ueRoot = $cands[0] }
}
$ue = Join-Path $ueRoot 'Engine\Binaries\Win64\UE4Editor-Cmd.exe'
$script = Join-Path $PSScriptRoot 'ue_resave.py'
$env:PBASSETS_WORK = $Work
if (-not $List) { $List = Join-Path $Work 'resave_list.tsv' }
$env:PBASSETS_LIST = $List
if (-not $env:PBASSETS_OUT) { $env:PBASSETS_OUT = Join-Path $Work 'manifests\ue_resave.tsv' }
$env:PBASSETS_LIMIT = "$Limit"
if (-not (Test-Path $env:PBASSETS_LIST)) {
    python (Join-Path $PSScriptRoot 'make_resave_list.py') $Work
}
$savedLog = Join-Path (Split-Path $Project -Parent) ('Saved\Logs\' + [IO.Path]::GetFileNameWithoutExtension($Project) + '.log')
for ($i = 1; $i -le $MaxRuns; $i++) {
    $log = Join-Path $Work ("resave_run_$i.log")
    & $ue $Project -run=PythonScript "-Script=$script" -stdout -unattended -nosplash -log *> $log
    $code = $LASTEXITCODE
    # unreal.log goes to <project>/Saved/Logs/<Project>.log (not the stdout redirect)
    $doneLine = Select-String -Path $savedLog -Pattern 'UE_RESAVE done' -ErrorAction SilentlyContinue | Select-Object -Last 1
    $out = $env:PBASSETS_OUT
    $n = 0
    if (Test-Path $out) { $n = (Get-Content $out | Measure-Object -Line).Lines }
    Write-Output "run $i exit=$code rows=$n done=$([bool]$doneLine)"
    if ($doneLine) { break }
    Start-Sleep -Seconds 2
}
