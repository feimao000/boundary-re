# Boundary Lobby Protocol (reverse-engineered 2026-12-15)

## 架构结论（实机验证）

1. **引擎 beacon（AOnlineBeaconHost::InitHost 等）在本 Shipping build 中未链接**——beacon 相关字符串簇
   （BeaconDriverHost/BeaconPort=/Encryption failure/BeaconSpawnFailureError）在 exe 中零引用
   （rip-rel lea/mov/SSE 全扫 + 绝对指针全扫 = 0）。UPBLobbyManager 的 beacon 指针字段
   （+0x110/0x118/0x120）从不被赋值（诊断 DLL 实测 listener=null host=null client=null）。
2. **官方大厅是 Boundary 自研 UDP 协议**，与 UE beacon/LobbyNetDriver 无关：
   - 每进程一个 UDP socket（DS=47584、client=47585，临时端口）。
   - 帧格式：**4 字节 LE 长度前缀 + protobuf**（与 metaserver 线协议相同风格）。
   - 广播通告 40B：`{1: 会话id(varint 0x1300...族), 3: {2: id, 3: 端口, 5: SteamAppId}}`
     发往 255.255.255.255/<对端端口> 与子网广播，周期 ~2s。
   - join 20B：`{1: 发起方id}` 单播到对端通告端口。
   - 应答 14B：`{1: 应答方id}`（DS 原生代码在客户端进入搜索态后自动应答；18:56 实测）。
   - roster 升级 67/92/117B：field4 重复条目 = 已知成员 {1: 成员id, 2: ?, 3: 端口, 4: appid}。
   - 成员同步 135478B：帧长 0x00021132；含 {1: steamid64, 2: 会话id}, field12 = 玩家昵称（"feimao"）。
   - keepalive 6B：`02000000 2200`（{4: ""}）双向周期。
   - TCP 对（47584↔47585）建立但空闲，备用通道。
3. **DS 原生 lobby 应答链在客户端搜索态下全程工作**（join→ack→roster→成员同步，实机抓包）。
   卡点：成员同步后 DS 不发"开局/分配"消息 → 客户端静默超时回搜索页。
4. **连接超时的根因（修正版）**：不是 beacon 缺失，而是 lobby 分配消息缺失。
   （早期 beacon 缺失结论仍对 PBLobbyManager 字段成立，但那些字段与实际协议无关。）

## 已验证可用的基础

- DS 7777 裸 UDP join：原版客户端用 mmtest 旁路 `open 127.0.0.1:7777` 成功进局
  （PlayerCount=2、match_started、机器人出生）——服务端游戏层完全就绪。
- Origin 模式匹配链：客户端 SSS.LogicServer.Service=Origin 时，
  登录后全部 RPC 打到我们的 metaserver（connectServer/party/profile/QueryPresence…）。
  点 QUICK MATCH 应触发 StartUnityMatchmaking → QueryTicketServerCall(gameServerIP=127.0.0.1:7777)。
  （2026-12-15 晚因合成输入失效未能点击验证，待真实输入。）

## 工具与状态

- 诊断 DLL（diag15）：NET-CAP(ws2_32 send/recv/sendto/recvfrom/WSASend/WSARecv 六钩 +
  local/peer 端口) + JOIN/RESPOND 应答器(reply_mode.flag: 1=回dsid, 2=回显joinid) +
  LobbyNetDriver:15000 实验(listen_15000.flag) + UClass 探针 + ISteamNetworking vtable 钩子
  （实测 lobby 不走 steam P2P，vtable 无触发）。
- 栈回溯捕获已就绪：原生应答(len=14 send)触发时自动 dump 栈上 .text 候选 RVA
  → Ghidra 反编译 → 定位 lobby 消息派发器。
- 守护脚本 ds_autorestart.ps1 已改为写入 SSS.LogicServer.Service=Origin。

## 下一步（一键清单）

1. 用户开一下"自动电脑操作-系统输入"（或在客户端点一下 QUICK MATCH）。
2. 客户端搜索 → join#2 → DS 原生应答 → 栈候选自动打印到 ds_clean_stdout.log。
3. 用 func_starts.tsv 定位候选所属函数，Ghidra 反编译 → 找"分配/开局"消息构造。
4. 在诊断 DLL 实现 assignment 注入（或发现 DS 原生就发，只差某个状态位）。
5. 客户端 travel 7777 → PlayerCount=1 → 目标达成。

## 追加（2026-12-15 晚 / 自动化轮）

5. **lobby 传输层最终确认：游戏自有 BSD socket（47584），与 steam API 无关**。
   实测挂钩 ISteamNetworking v006（客户端+GameServer 实例）、ISteamNetworkingMessages v002
   （flat 导出 + vtable）、ISteamNetworkingSockets v009/012/013 全部零触发；
   同期 NET-CAP 可见完整 join/roster/同步流量在裸 UDP 上。
6. **栈回溯捕获已打通**：join 到达时（NET-CAP RecvHook 内）dump 4096 qword 栈，
   需按 2KB 去重（相邻重复返回地址会吃掉名额）。已捕获样本：
   0x19f0c30 簇 = SetThreadName 桩（陈旧残留，非真实调用者）；
   0x8b5a80 = SteamAPI_RunCallbacks 泵；0x8f5010 = Steam 回调分发器。
   lobby socket 的 recv 由独立线程发起，真实 Boundary 处理器 RVA 仍待更深的样本。
7. **Origin 匹配链补全**：客户端 Service=Origin 后登录/大厅/好友全部 RPC 打到我们的
   metaserver；20:29 实测 QueryUnityMatchmakingRegion + QueryPlayList + Record
   (MatchMakingSucceedDuration=0) 自动上报。唯一缺触发：
   StartUnityMatchmaking 只响应**真实硬件点击**（游戏过滤 injected/Synthetic 输入——
   SendInput/mouse_event/postmessage 全部无效）。
8. **UI 输入结论**：按空格登录页可用合成输入（登录成功多次验证）；
   主菜单页只认真实输入。若用户开启 DSH Computer Use 的系统输入（systemInput）
   或亲手点击 QUICK MATCH，链路立即闭合。

## 2026-12-16 上午会话

9. **UpdateGameServerJoinability(true) 反射调用成功**：通过 SDK APBGameMode 封装在
   DS 真实 GameMode（BP_PBGameMode_Rush_PVE_Hard_C）上调用，UDS 通告接受加入。
   随后真实点击触发 join → **DS 原生应答（len=14 on 47584）再次出现**。
10. **盲 fuzz 7 种候选分配消息（echo/{2}/{5}/{6}/{2嵌套}/{9嵌套}/{11嵌套}）全部无效**——
   客户端 lobby 层忽略未知 protobuf，确认需要真实 schema。
11. **lobby 状态机为 BP 驱动**（栈上 BP thunk 40d9883 簇 = ProcessEvent 蓝图桩；
   DS 侧 BP 事件窗口机制建立）。BP 事件记录器（diag25+）验证：DS 侧窗口期
   只有游戏 tick 函数（ReadyToStartMatch/IsRoundInProgress），lobby host 逻辑为原生。
12. **DS Service=Mock 是原生应答/成员同步的前提**（2026-12-15 晚的成功链与 12-16 的
   失败链唯一环境差异）；守护脚本必须写 Mock（已改回，注意不要再次覆盖为 Origin）。
13. 蓝图字节码路线：需要 FModel/UAssetGUI（未安装）；PB_GameInstance_C 的 lobby
   事件图在 pak 内，含 assignment 处理逻辑——下一会话首选工具链。

## 下次会话首选路径

1. DS 起来后等客户端 idle join 预热（JOIN+echo 出现）。
2. 客户端点困难 → join#2 → 原生应答 → 若成员同步仍未发生：
   检查 UpdateGameServerJoinability 时机（应在 idle join 之前调用）。
3. 若同步发生但无 assignment：下载 UE-Explorer/FModel 解析
   ProjectBoundary/Content/Paks 的 PB_GameInstance_C 蓝图字节码，逆向 assignment 消息。
4. 备选：QueryPlayList 的 PLAYLISTS_JSON（metaserver index.js:1300）对比官方格式，
   完善 Origin 模式使 QUICK MATCH 可用（Origin 模式无需 lobby assignment，
   走 RPC 直连路径）。
