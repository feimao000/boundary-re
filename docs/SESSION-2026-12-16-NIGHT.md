# 2026-12-16 晚 — 续战记录（DS 10 秒崩溃修复 → 客户端低氧崩溃）

## 已解决（DS 侧）

1. **原版客户端完整进局**（早先里程碑）→ 进局后 DS 在 match_started+10s 崩。
2. 崩溃链静态确认：ProcessEvent(ClientRoundHasStarted) → 远程 RPC 分支仍调 UFunction thunk
   (`0x1841C80`: `jmp [Object->vtable+0x1000]`) → `FUN_15a86d0`（client 写法：读 PC->InputComponent
   `AActor+0xF8`，DS 上为 null）→ AV 读 null+0x118。
3. 已排除的伪原因（都实测过）：
   - 选人超时（用户确认选人 UI 正常）
   - LateJoin 误触发（`LATEJOIN-DIAG window=0`；且改 strict RoundState 判定）
   - FunctionFlags 异常（读到的 0x01020CC0 是原值左移 2 位的假象，>>2 是正常 NetClient 标志）
   - NetMode 错误（实测局内 PC GetNetMode=1 DedicatedServer）
   - GetFunctionCallspace（实测 callspace=2 Remote，正常）
4. **修法**：在 DS 的 InitServerHooks 里 hook `0x15A86D0`（`FUN_15a86d0` = ClientRoundHasStarted 的实现体，
   vtable+0x1000 目标）→ 直接 return（打 `[PATCH] skipped PBPlayerController::ClientRoundHasStarted impl on dedicated server`）。
   → DS 不再崩，状态走到 InProgress，bots 进场（PlayerCount 2→6），游戏线程健康。
   （另有 SEH 兜底 `SafeProcessEventCallSEH`，但 SEH 后线程 ~1s 内会楔死，不能当修复。）

## 当前拦路石：客户端低氧/濒死崩溃

- 进局正常、HUD/武器/倒计时都出来了；**低氧（或濒死）时客户端崩**（用户确认）。
- 崩溃报告（多个）：GameThread AV（0x4400000328 / 0x0 / 0x30），栈 61 帧全是引擎；
  **无 Payload 帧**（不是我们 DLL 直接调崩）。
- 栈顶帧在 0x1c49182 / 0x1ccd93a / 0x1ccd96f 等（UMG/tick 相关），共同深栈：
  0x16a4897(PB native) ← 0x1cccc720 递归帧 ← … ← 0x1d2183e ← 0x86c4f6(main loop)。
- 18:59 崩溃点指令：`call [rax+0x30]`，rax=[rdx]=0 → 疑似“遍历容器（对象+0x1b8 的 TArray）里
  一个元素 vtable 已为 0/对象已失效”。

### 已做的客户端诊断设施（当前 DLL 里）

- `ProcessEventHookClient` 里 **事件环形缓冲**：最近 600 条 ProcessEvent 全名，每 200ms 整份写
  `RE/out/client_event_trace.log`（可看死前最后一瞬）。BrushBinding 事件另带 Object 全名。
- **免重建 skip 列表**：`RE/out/client_skip_events.txt` 每行一个子串，命中则跳过该 ProcessEvent 的
  原始调用并在 trace 记 `[SKIP] ...`。（改文件+重启客户端即生效）
- 客户端探针/日志：client_probe.log 之前被句柄锁（已解除，hooks installed 恢复）。

### 二分结论（都**没**拦住低氧崩溃）

| 跳过的东西 | 结果 |
|---|---|
| 低氧/濒死相机链：LowAirPerrsure、DyingCameraOutLine、OverAirPressure、K2_RefreshAirPressureInfo、UpdateAirPressure、UpdateAirTightness | 仍崩（18:51:26） |
| `UMG.BrushBinding.GetValue`（落点是 UMG_Indicator_Character_C…Image_TeamProgressBar.BrushBinding） | 仍崩（18:59:29） |

### 其它事件

- 18:53:39 一次 **DS** 崩：`TickFlushHook → LibReplicate::CallFromTickFlushHook → UActorChannel::ReplicateActor`
  （0x31F0070+0x2D，`mov rcx,[rcx+0x68]` 垃圾指针）→ 客户端显示 HostHasLeftTheGame。
  PDB 验证映射：PDB 地址 + 0x1000 = RVA。工具 `llvm-pdbutil`（C:\Program Files\LLVM\bin）。
  之后未再复现。
- 关键工具：RE/out/payload_symbols.txt 等（PDB dump）。

## 恢复后下一步候选

1. 继续 skip 二分：`UMG_InGameHUD_WarningWidget`、`GameEffect_TimeBar*`、`UMG_HelmetHUD_*` 等低氧 UI。
2. 从崩溃函数 0x1ccd96f（反汇编已看：`call [rax+0x10]` 取对象 → `[obj+0x1b8]` TArray → 调 `[vt+0x30]`）
   反查它遍历的容器/对象类型。
3. 检查我们客户端补丁（UIShake 每帧改 APBPlayerCameraManager 的 CameraModifiers cache 字段；
   LoadoutFix/SideMountFix 等）是否干扰低氧状态 → 可加开关关掉验证。
4. 注意：**CrashReportClient 进程会占住 Payload.dll**（拷贝 DLL 失败时先杀它）。
   mspdbsrv/PDB 锁 → LNK1201 时 先杀 mspdbsrv + rename Payload.pdb 再 build。
   deploy 流程：kill guardian(job)→kill 游戏进程(+CrashReportClient)→copy→起 guardian→等 22s→起 client→重启 ds tail。
   守护 job 与 tail job 的 id 每轮会变，需 job_list 查最新。

## 19:20 更新（消息级追踪 + death 链 skip 验证）

- 客户端 msg trace（`client_msg_trace.log`）：名字含 Client/OnRep/Multicast/Damage/Death/Dying/AirPressure/AirTightness/Killed/Respawn/Revive 的 ProcessEvent 全部追加记录。
- DS `[SRV-RPC]` 日志：服务器 ProcessEvent 名字含 Client/OnRep/Multicast 的打日志。
- 关键发现：19:13:04 DS 发 `PBPlayerController.ClientBeKilled` → 客户端进死亡/QuickRespawn 流程
  （BroadcastDeathOfTheWholeCamp / OnRep_PlayerLifeStatus / OnRep_ZeroHealthInfo / K2_StartQuickRespawn /
   HUD_QuickRespawnTips.Construct / NotifyBeKilled / OnRep_NumDeaths…）→ 崩。
- 持久 [SKIP] 记录（追加到 client_msg_trace.log）确认 skip 生效：
  跳过 ClientBeKilled / K2_StartQuickRespawn / OnRep_ZeroHealthInfo / OnRep_PlayerLifeStatus / NotifyBeKilled
  （共 11 次）后 **19:19:08 仍崩**（pid 7076，AV 0x3f800000，栈顶 0x1ccd9cf）。
  0x1ccd9cf 指令 = `mov rax,[rdx]`，rdx=0x3f800000（float 1.0 位模式）——TArray 元素指针是 1.0f 的位模式。
  之前各次崩溃地址：0x4400000328 / 0x0 / 0x30 / 0x3f800000。
- 结论：跳过所有死亡链 BP 事件并不能阻止崩溃 → 问题更可能在**复制的数据/结构字段被错误消费**（类型错位），
  不是这些事件处理本身。FPBZeroHealthInfo: ActorInstigator(weak ptr@0) DamageEvent@8 HitZone@0x18
  BeKilledImpulseFromAmmo(float@0x1C) ChangedCharacterLifeStatus@0x20。
- 崩溃点所在函数 0x1ccd96f（281B）内：`call [rax+0x10]`→对象 rcx；rcx+0x1b8 = TArray（+8 数据指针，+0x10 Num）；
  取元素 rdx → `mov rax,[rdx]` → `call [rax+0x30]`。19:19 崩在 `mov rax,[rdx]`（元素=0x3f800000）。

## 19:30 minidump 寄存器分析（19:19 崩）

- 解析 `UE4Minidump.dmp`（python minidump 包；需 monkeypatch 掉 PEB 解析：MinidumpFile._MinidumpFile__parse_peb = lambda self: None）
  只有栈区内存（303 段），无堆内存 → 读不到对象。
- exception stream: ThreadId 23628, ExceptionAddress 0x7ff7bcabd9cf (RVA 0x1ccd9cf),
  ExceptionInformation 0x0;0x3f800000。
- 崩溃寄存器：Rax=0xb9a579c70 Rcx=0x1432f01ab10 Rdx=0x3f800000 Rbx=0x1432f01acc8(=Rcx+0x1b8)
  Rsi=0x143328ad4e8 Rdi=0x143328ad290 R8=0 R9=0xb999af000 R10=0x438 R12=0xb9a579ec0
  R13=0x142129fd2c0 R14=0x143328ad418 R15=0xb9a57a4b8 Rsp=0xb9a579c50 Rbp=0
- 0x1ccd9cf = `mov rax,[rdx]`；rdx = [rbx+8] = [Rcx+0x1c0] = 0x3f800000（不是 TArray 元素，是“数据指针”）。
  代码: [rcx+0x1c8]!=0 && [rcx+0x1c0]!=0 → vtable[0x30] 调用（`call [rax+0x30]`）。
- 字段对照：UCharacterMovementComponent 0x1B8 BrakingDecelerationFalling / 0x1BC Swimming /
  0x1C0 **BrakingDecelerationFlying** / 0x1C4 AirControl / 0x1C8 AirControlBoostMultiplier。
  → 该对象很可能是 UCharacterMovementComponent；读取方把 [obj+0x1c0] 当指针、[obj+0x1c8] 当计数 → 类型错位。
  （只是强嫌疑，值 1.0f 可能巧合。）
- 读取函数 0x1ccd96f(281B，decompile 碎片化)：`unaff_RDI` 有 flags@0x39 & 0x10 → 虚调 0x178；
  `unaff_RSI` 虚调 +0x10 取回 lStackX_20（对象）→ 检查 +0x1c8/+0x1c0 → 调其 vtable+0x30；
  还有 [obj+0x1b8] byte、[obj+0x188] float、[obj+0x18c] bool、[obj+0x39] flags。
  调用链上层: 0x1ccda1a(同函数) ← 0x2db340e → 0x2db3a89 → 0x2db393f → 0x2db3b5f → 0x16a493a → 0x1ccccfa ...
- SDK 里字段在 0x1B8 的类只有 UGameInstance(ApplicationHasReactivatedDelegate) / UCharacterMovementComponent /
  UCanvasRenderTarget2D。

## 20:20 ROOT CAUSE FIX（待验证）— 双复制系统打架

用户观察到：名牌不随实体移动、钉在出生点（倒计时结束可移动起）；F 救援无效；低氧崩。
统一解释成立：**两套复制系统同时跑在同一批连接上**。

- 原版 TickFlush(0x33E05F0) 反编译 L189：`ReplicationDriver->vtable+0x2d8`（= ServerReplicateActors）
  → 官方 actor 复制本来就在跑（NetDriver 经 libReplicate Listen 包装器走 vtable+0x280=InitBind，
  UE4.27 在 InitBind 里创建 ReplicationDriver）。
- 我们的 TickFlushHook 里还有 BRT 时代的手动批处理
  （CollectTickReplicationBatch + LibReplicate::CallFromTickFlushHook：
   对每连接×每 actor 手动 CreateChannel/SetChannelActor/ReplicateActor）。
  → 两套系统抢同一张 connection channel 表。

症状对应：
- 名牌钉出生点：客户端 pawn/indicator 引用因 channel 竞争而错乱（绑到旧实体）
- 低氧崩：ClientBeHit(PawnInstigator*/DamageCauser*)、ClientBeKilled(VictimPlayerState*) 的
  对象引用参数解析成失效指针 → call [rax] AV（VEH 抓到的全是垃圾 vtable 对象）
- DS 18:53:39 崩：批处理 ActorInfos 握着的 channel 同帧被官方关闭 → ReplicateActor AV at +0x68

修复（已编译 20:20、已部署）：TickFlushHook 里禁用手动批处理整块（注释掉），保留 TickFlush 钩子
（心跳/lifecycle/房间状态机）。由官方 ServerReplicateActors 接管全部复制。
SDK 全文搜索确认：没有任何类的 0x1A8/0x1C0 同时是 TArray（之前 UCharacterMovementComponent
类型错位假设不成立——那个对象内存整体是坏的，是引用失效不是字段错位）。

验证预期（用户方便时开一把）：
- 名牌跟随实体；低氧死亡不崩；F 救援生效
- 若反而全坏（不出角色/大量东西缺失）→ 说明官方复制没跑（ReplicationDriver 空）→
  保留批处理但修竞态（本帧销毁的 actor 跳过；不与官方抢 channel）
