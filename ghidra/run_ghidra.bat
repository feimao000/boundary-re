@echo off
set JAVA_HOME=C:\Users\USER\Desktop\Daily\RE\thirdparty\jdk-25.0.5.1+2
set GHIDRA_MAXMEM=20G
set GHIDRA_HEADLESS_MAXMEM=20G
set TEMP=C:\Users\USER\Desktop\Daily\RE\work\tmp
set TMP=%TEMP%
set APPDATA=C:\Users\USER\Desktop\Daily\RE\work\appdata
set LOCALAPPDATA=C:\Users\USER\Desktop\Daily\RE\work\appdata\Local
"C:\Users\USER\Desktop\Daily\RE\thirdparty\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "C:\Users\USER\Desktop\Daily\RE\work\ghidra" Boundary -import "C:\Users\USER\Desktop\Daily\RE\_handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe" -max-cpu 28 -analysisTimeoutPerFile 21600 -scriptPath "C:\Users\USER\Desktop\Daily\RE\scripts" -postScript DumpFunctions.java "C:\Users\USER\Desktop\Daily\RE\out\functions.tsv" > "C:\Users\USER\Desktop\Daily\RE\work\ghidra\out.log" 2>&1
