$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$alive = Get-CimInstance Win32_Process -Filter "Name='powershell.exe'" -EA SilentlyContinue |
         Where-Object { $_.CommandLine -like "*watcher_loop.ps1*" }
if (-not $alive) {
  Start-Process powershell.exe -ArgumentList "-NoProfile","-ExecutionPolicy","Bypass","-File","$root\ghidra\watcher_loop.ps1" -WindowStyle Hidden
  Add-Content "$root\work\watcher.log" "[$(Get-Date -Format HH:mm:ss)] guard: 循环不在，已重启"
}
