$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$pidFile = "$root\work\watcher.pid"
Set-Content $pidFile $PID -Encoding ascii
while ($true) {
  try { & "$root\ghidra\watcher.ps1" } catch { Add-Content "$root\work\watcher.log" "[$(Get-Date -Format HH:mm:ss)] watcher error: $_" }
  Start-Sleep -Seconds 30
}
