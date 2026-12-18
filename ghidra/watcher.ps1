$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
Set-Location $root
$log="$root\work\watcher.log"; $stateF="$root\work\state.txt"
function Say($m){ Add-Content $log "[$(Get-Date -Format HH:mm:ss)] $m" }
$st = if (Test-Path $stateF) { (Get-Content $stateF -Raw).Trim() } else { "PDATA_EXPORT" }
$java = @(Get-Process java -EA SilentlyContinue)
$cpp  = @(Get-ChildItem "$root\out\src_pdata" -Filter *.cpp -EA SilentlyContinue).Count
$target = 51859
switch ($st) {
 "PDATA_EXPORT" {
   if ($java.Count -gt 0) { Say "反编译中 cpp=$cpp/$target RAM=$([math]::Round(($java|Measure-Object WorkingSet64 -Sum).Sum/1MB,0))MB" }
   elseif ($cpp -ge $target) { Set-Content $stateF "DONE" -Encoding ascii; Say "B 阶段完成 cpp=$cpp" }
   else {
     Say "启动下一批 (已有 $cpp)"
     Start-Process cmd.exe -ArgumentList "/c","`"$root\ghidra\run_pdata.bat`"" -WindowStyle Hidden
   }
 }
 default { Say "空闲 state=$st cpp=$cpp" }
}