# 暂停点 — 2026-12-16 17:05（高峰期停工）

## 今天最终状态

✅ **里程碑达成**：原版客户端 → 困难 → lobby(beacon) → travel 7777 → 进局（PlayerCount=2, match_started）。
（细节见 docs/side-lines/metaserver/first-vanilla-match.md）

❌ **"无法正常对局"根因定位**（DS 每局必崩）：
- **DS 在 match_started 后精确 10 秒崩溃，3/3 复现**（崩溃报告 14:09:23 / 14:26:43 / 14:35:22）
- 崩溃读取 null+0x118；调用栈穿过我们的 ProcessEvent 钩子（payload+0x14dea，BP 事件记录器 detour）
- 崩溃函数链（游戏 native）：
  `UObject::ProcessEvent(0x1BCBE40)` → invoke helper 0x1a68e50 → **PBPlayerController native `FUN_15a86d0`**
  → `CallFunctionByName(PC, FName@0x145c86310)`（`FUN_141bc43e0`）**返回 null** → `vtable+0x220(ProcessEvent)`
  → **PC::ProcessEvent override `FUN_15c8d00` 读 `[null+0x118]` → AV**
- `FUN_15a86d0` 逻辑概要：`HasSelectedRole(PlayerState,0x143)`；未选→强制状态；**最后无条件**做
  `CallFunctionByName(FName@0x145c86310)` + ProcessEvent。⇒ 崩溃与选人分支无关（实测选人 UI 正常）。
- FName 槽实测**已初始化**：idx=154041 num=0（不是 None）→ 是"PC 类上找不到该函数"而 null。
- 反馈：**选人 UI 正常；两把枪弹药相同是正常的**（没改枪没开枪）——"枪械 UI 问题"尚未具象化（待截图/描述）。

## 已就绪/未部署

- 部署中的 DLL = ROOM-DIAG 版（可读 GameState 阶段 + FName 槽原始值）。
  实测首帧：`PBGameState_Rush_BP_C ... MatchSubState=WaitingToJoin RoundState=InvalidState round=0/1
  roleRemain=0 assignedMatchID=`
- **源码已加 SEH 保护（已编译未部署）**：`ServerEventHooks.cpp` 中 `ProcessEventHook` 末尾的
  `ProcessEvent.call(...)` 换成 `SafeProcessEventCallSEH`（__try/__except），捕获 AV 后写
  `[PE-SEH] caught exception 0x... during ProcessEvent of '<UFunction全名>' on '<对象>'` 并 return
  （DS 不再死）。17:04 编译通过（x64\Release\Payload.dll），**尚未部署**。

## 恢复后第一件事

1. 部署新 DLL：杀 client(37556)+DS(25012) 释放锁 → 拷贝 dll → 守护自动拉新 DS → 重启客户端
   （前台 pid 记录：`RE/out/ds_clean_pid.txt` / 守护 `pwsh-4622cd0c81714a6d`、两条 tail 任务）。
2. 点困难打到 10 秒崩点 → 读 `[PE-SEH] ... during ProcessEvent of 'XXX' on 'YYY'` → 拿到那个"找不到的
   UFunction 全名" → 决定修法（补函数/绕分支/让 PC 类正确）。
3. 备选：ROOM-DIAG 里加 `SDK::FName{154041,0}.ToString()` 直接解析 idx（SDK FName::ToString 走
   `AppendString` 0x19D82B0，安全）。DS 侧 `FNameSlot@5c86310` 槽地址 = imagebase+0x5C86310。
4. 待补"枪械 UI 问题"截图——那个"小问题"尚未描述清楚。

## 今天新增的坑/教训（重要）

- **守护 v1 曾在对局中再拉一台 DS**（WMI 全进程扫描瞬时失灵 → 端口 7777/7778 冲突）→ 已换
  `ds_autorestart_v2.ps1`（只认亲儿子 pid；4s 轮询；pid 存 ds_clean_pid.txt）。
- **DS 是一次性进程**：`WaitingPlayersToRejoinBeforeShutdownServer=0` → 玩家全走/局终即自毁；
  守护负责补位。上次"第二把超时"= DS 已自毁，无服可连。
- 端口：游戏 7777、beacon 必须 `-BeaconPort=7778`（客户端 ConnectToLobby 用 gamePort+1）、
  lobby UDP 47584/47585。
- 客户端探针/guard 都在 Entry.cpp（FUN_172fe00 / 165dca0 / 165d8a0 / 165e5b0，后者 null-this 跳过）。
- 构建：`MSBuild Payload.vcxproj /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143`
  （工程写 v145，机器只有 v143）。
- 部署时先杀 client+DS（dll 被占用），否则 Copy-Item 失败但脚本会误报成功。
- git push 走 gh-proxy 可能卡死 → 用 `git push https://github.com/feimao000/boundary-re.git main`。
- 文档提交：`docs/side-lines/metaserver/first-vanilla-match.md`（含时间线/三必要条件/崩溃根因）、`docs/side-lines/metaserver/lobby-beacon-path.md`。

## 当前环境（停工时刻）

- 进程：DS pid 25012（守护拉起，ROOM-DIAG DLL）、客户端 37556；守护/时间线 tail 后台任务等
  （停工已停掉——见下）。
- 守护脚本：`RE/out/ds_autorestart_v2.ps1`；历史日志 `RE/out/ds_clean_history_*.log`；
  本次崩溃报告 `%LOCALAPPDATA%\ProjectBoundary\Saved\Crashes\UE4CC-Windows-AA0B...0000`（38300）。
