@echo off
set "RE_ROOT=%~dp0.."
set JAVA_HOME=%RE_ROOT%\thirdparty\jdk-25.0.5.1+2
set GHIDRA_MAXMEM=20G
set GHIDRA_HEADLESS_MAXMEM=20G
set TEMP=%RE_ROOT%\work\tmp
set TMP=%TEMP%
set APPDATA=%RE_ROOT%\work\appdata
set LOCALAPPDATA=%RE_ROOT%\work\appdata\Local
"%RE_ROOT%\thirdparty\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "%RE_ROOT%\work\ghidra" Boundary -import "%RE_ROOT%\_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe" -noanalysis > "%RE_ROOT%\work\ghidra\import.log" 2>&1
