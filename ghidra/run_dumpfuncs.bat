@echo off
set "RE_ROOT=%~dp0.."
set JAVA_HOME=%RE_ROOT%\thirdparty\jdk-25.0.5.1+2
set GHIDRA_MAXMEM=20G
set GHIDRA_HEADLESS_MAXMEM=20G
set TEMP=%RE_ROOT%\work\tmp
set APPDATA=%RE_ROOT%\work\appdata
"%RE_ROOT%\thirdparty\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "%RE_ROOT%\work\ghidra" Boundary -process ProjectBoundarySteam-Win64-Shipping.exe -noanalysis -scriptPath "%RE_ROOT%\ghidra" -postScript DumpFunctions.java "%RE_ROOT%\out\functions.tsv" > "%RE_ROOT%\work\dump.log" 2>&1
