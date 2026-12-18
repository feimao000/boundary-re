@echo off
set "RE_ROOT=%~dp0.."
set JAVA_HOME=%RE_ROOT%\thirdparty\jdk-25.0.5.1+2
set GHIDRA_MAXMEM=20G
set GHIDRA_HEADLESS_MAXMEM=20G
set GHIDRA_HEADLESS_JAVA_OPTIONS=-Djava.io.tmpdir=%RE_ROOT%\work\tmp -Dapplication.settingsdir=%RE_ROOT%\work\ghidra_user
set TEMP=%RE_ROOT%\work\tmp
set TMP=%TEMP%
set APPDATA=%RE_ROOT%\work\appdata
set LOCALAPPDATA=%RE_ROOT%\work\appdata\Local
set USERPROFILE=%RE_ROOT%\work\profile
"%RE_ROOT%\thirdparty\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "%RE_ROOT%\work\ghidra" Boundary -process ProjectBoundarySteam-Win64-Shipping.exe -noanalysis -scriptPath "%RE_ROOT%\ghidra" -postScript ApplyNames.java "%RE_ROOT%\out\ghidra_names.tsv" -postScript PdataExport.java "%RE_ROOT%\out\functions_named.tsv" "%RE_ROOT%\out\src_named" 0 0 400000 > "%RE_ROOT%\work\pdata_named.log" 2>&1
