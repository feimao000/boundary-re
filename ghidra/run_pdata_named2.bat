@echo off
set JAVA_HOME=C:\Users\33735\Desktop\Daily\RE\thirdparty\jdk-25.0.5.1+2
set GHIDRA_MAXMEM=20G
set GHIDRA_HEADLESS_MAXMEM=20G
set GHIDRA_HEADLESS_JAVA_OPTIONS=-Djava.io.tmpdir=C:\Users\33735\Desktop\Daily\RE\work\tmp -Dapplication.settingsdir=C:\Users\33735\Desktop\Daily\RE\work\ghidra_user
set TEMP=C:\Users\33735\Desktop\Daily\RE\work\tmp
set TMP=%TEMP%
set APPDATA=C:\Users\33735\Desktop\Daily\RE\work\appdata
set LOCALAPPDATA=C:\Users\33735\Desktop\Daily\RE\work\appdata\Local
set USERPROFILE=C:\Users\33735\Desktop\Daily\RE\work\profile
"C:\Users\33735\Desktop\Daily\RE\thirdparty\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "C:\Users\33735\Desktop\Daily\RE\work\ghidra" Boundary -process ProjectBoundarySteam-Win64-Shipping.exe -noanalysis -scriptPath "C:\Users\33735\Desktop\Daily\RE\scripts" -postScript ApplyNames.java "C:\Users\33735\Desktop\Daily\RE\out\ghidra_names.tsv" -postScript PdataExport.java "C:\Users\33735\Desktop\Daily\RE\out\functions_named.tsv" "C:\Users\33735\Desktop\Daily\RE\out\src_named" 0 0 400000 > "C:\Users\33735\Desktop\Daily\RE\work\pdata_named.log" 2>&1
