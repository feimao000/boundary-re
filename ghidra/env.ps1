# env.ps1 - load RE toolchain:  . .\scripts\env.ps1
$R = "C:\Users\33735\Desktop\Daily\RE"
$env:JAVA_HOME  = "$R\thirdparty\jdk-25.0.5.1+2"
$env:GHIDRA_HOME= "$R\thirdparty\ghidra_12.2_PUBLIC"
$env:RZ_BIN     = "$R\thirdparty\rizin\rizin-win-installer-clang_cl-64\bin"
$env:X64DBG     = "$R\thirdparty\x64dbg\release\x64"
$env:PATH = "$env:RZ_BIN;$env:X64DBG;$env:JAVA_HOME\bin;$R\thirdparty;$env:PATH"
Write-Host "RE toolchain loaded: rizin / x64dbg / ghidra / jdk25 / objdiff"