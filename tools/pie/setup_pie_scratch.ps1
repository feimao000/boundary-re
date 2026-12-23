# setup_pie_scratch.ps1 -- (re)build the isolated PIE scratch project + injection config.
# Why a scratch copy: shared project is actively built by other agents (HotReload pollutes
# PIE runs); scratch keeps PIE read-only vs the shared project.
# Why EditorScriptingUtilities: UE4.27 ships it disabled (EnabledByDefault=false) and the
# project doesn't enable it -> UEditorLevelLibrary (EditorPlaySimulate/EditorEndPlay) is
# missing from the `unreal` module. Enabling it restores editor scripting APIs.
# Idempotent. Never touches C:\UEProjects\* content (read-only source).

$ErrorActionPreference = 'Stop'

$Src = 'C:\UEProjects\ProjectBoundary'
$Dst = 'C:\PiePIE\ProjectBoundary'
$BootPy = 'C:\Users\33735\Desktop\Daily\boundary-re\tools\pie\pie_boot.py'

# 1) fresh copy (skip Intermediate/Saved/DDC; ~5GB, seconds on local disk)
robocopy $Src $Dst /E /MIR /XD Intermediate Saved DerivedDataCache /R:2 /W:2 /NFL /NDL /NP | Out-Null
if ($LASTEXITCODE -ge 8) { throw "robocopy failed with $LASTEXITCODE" }

# 2) python injection: StartupScripts (UE 4.27 has NO -ExecutePythonScript; DeveloperSettings
#    ini section is the class path, NOT [Python])
$cfg = Join-Path $Dst 'Config\DefaultEngine.ini'
$ini = Get-Content $cfg -Raw
$section = '[/Script/PythonScriptPlugin.PythonScriptPluginSettings]'
$line1 = 'bRemoteExecution=True'
$line2 = "+StartupScripts=exec(open('$($BootPy -replace '\\','/')').read())"
$block = "$section`r`n$line1`r`n$line2"
# remove previous section then append fresh
$ini = ($ini -replace '(?ms)' + [regex]::Escape($section) + '\r?\n.*?(?=\r?\n\[|\z)', '').TrimEnd()
Set-Content -Path $cfg -Value ($ini + "`r`n`r`n$block`r`n") -Encoding ASCII

# 3) enable EditorScriptingUtilities in the scratch uproject (EditorLevelLibrary etc.)
$uproject = Join-Path $Dst 'ProjectBoundary.uproject'
$json = Get-Content $uproject -Raw | ConvertFrom-Json
$has = $json.Plugins | Where-Object { $_.Name -eq 'EditorScriptingUtilities' }
if (-not $has) {
  $entry = New-Object PSObject -Property @{ Name = 'EditorScriptingUtilities'; Enabled = $true }
  $json.Plugins += $entry
  ($json | ConvertTo-Json -Depth 6) | Set-Content -Path $uproject -Encoding UTF8
}

Write-Output "scratch ready: $Dst"
Write-Output ("plugins: " + (($json.Plugins | ForEach-Object { $_.Name + '=' + $_.Enabled }) -join ', '))
