2026-12-16 首次原版客户端完整进局的两处 DLL 改动快照（完整文件拷贝，非 diff）：

- RoundManager.cpp  — StartServer() 末尾新增：Listen 后手动调 APBGameSession::RegisterServer()
  （getObjectsOfClass(APBGameSession) → vtable[218]），补上 InitGame 在 Standalone 期间被跳过的注册。
- Entry.cpp — 客户端侧：FUN_172fe00 / FUN_14165dca0 / FUN_165d8a0 / FUN_165e5b0 四个探针 +
  FUN_165e5b0 的 null-this 防崩 guard（this==0 时跳过）。日志路径用环境变量 PB_PROBE_LOG（默认 client_probe.log，相对进程工作目录）。

构建：MSBuild Payload.vcxproj /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143
产物 x64/Release/Payload.dll（dxgi 代理注入；DS 与客户端同一 DLL，按 -server 分流）。
