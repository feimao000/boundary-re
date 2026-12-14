@echo off
set JAVA_HOME=C:\Users\33735\Desktop\Daily\RE\thirdparty\jdk-25.0.5.1+2
set GHIDRA_MAXMEM=20G
set GHIDRA_HEADLESS_MAXMEM=20G
set TEMP=C:\Users\33735\Desktop\Daily\RE\work\tmp
set TMP=%TEMP%
set APPDATA=C:\Users\33735\Desktop\Daily\RE\work\appdata
set LOCALAPPDATA=C:\Users\33735\Desktop\Daily\RE\work\appdata\Local
"C:\Users\33735\Desktop\Daily\RE\thirdparty\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "C:\Users\33735\Desktop\Daily\RE\work\ghidra" Boundary -import "C:\Users\33735\Desktop\Daily\RE\_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe" -max-cpu 28 -analysisTimeoutPerFile 21600 -scriptPath "C:\Users\33735\Desktop\Daily\RE\scripts" -postScript DumpFunctions.java "C:\Users\33735\Desktop\Daily\RE\out\functions.tsv" > "C:\Users\33735\Desktop\Daily\RE\work\ghidra\out.log" 2>&1
