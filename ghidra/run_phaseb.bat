@echo off
set "RE_ROOT=%~dp0.."
set JAVA_HOME=%RE_ROOT%\thirdparty\jdk-25.0.5.1+2
set GHIDRA_MAXMEM=20G
set GHIDRA_HEADLESS_MAXMEM=20G
set TEMP=%RE_ROOT%\work\tmp
set TMP=%TEMP%
set APPDATA=%RE_ROOT%\work\appdata
set LOCALAPPDATA=%RE_ROOT%\work\appdata\Local
"%RE_ROOT%\thirdparty\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "%RE_ROOT%\work\ghidra" Boundary -process ProjectBoundarySteam-Win64-Shipping.exe -noanalysis -scriptPath "%RE_ROOT%\ghidra" -postScript PhaseB.java "%RE_ROOT%\out\symbols_verified.tsv" "%RE_ROOT%\out\src" %1 %2 > "%RE_ROOT%\work\phaseb.log" 2>&1
