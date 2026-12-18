# SESSION CHECKPOINT — 2026-12-16（静态逆向阶段）

## 主线与约束
目标：完整逆向《边境》(Boundary, Steam Build 14530908, UE 4.27.2) 联机架构 → 自部署 community server + mod 工具包 → **纯原版客户端**直连自建服进对局。
- 路线 B（Origin RPC）**永久放弃**；不再做"反复开游戏抓协议"的实验循环 → 静态逆向（pak BP 字节码 + native）。
- 捷径（`open 127.0.0.1:7777` 直连）**不采纳**。
- BRT 只作有限参考。

## 既有架构结论（实机验证过，勿再质疑）
- beacon 未链接；官方大厅 = **自研 UDP 协议**（4 字节 LE 长度前缀 + protobuf 风格）：
  广播40B / join20B / ack14B / roster 67/92/117B / 成员同步 135478B / keepalive 6B。
- join→ack→roster→成员同步**全链已打通**；**唯一卡点 = 同步后 DS 不发"开局分配(assignment)"消息**。
- DS 游戏层完全就绪：裸 join 7777 → PlayerCount=2 → 对局正常。
- Service=Mock 是 native 应答/成员同步前提；`UpdateGameServerJoinability(true)` 反射调用成功（joinability 是真门槛）。
- UI 输入：主菜单只认真实硬件点击（合成输入被过滤）；登录页可 Space。

## 这次成果（都已进仓库）

### 1. AES key + pak 解密（docs/side-lines/pak-signing/pak-decryption.md）
- 正式版 key `3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E`（旧版 `2AD908A6BE1F5BFAF35B1CAE0FB49D9AC53E971B4C280CC0948E5A1A716EB603`）
- repak v0.2.3 13/13 pak 全解；清单 `RE/out/paklists/*.txt`。

### 2. 资产提取（RE/out/bp_extract/…）
- `PB_GameInstance` 是空壳（只有 BGM/加载屏/水印）。
- 核心 = `PBGameState_BP`（`Content/Online/GameState/`，pakchunk0）。
- `Online/` 全树已提取（pakchunk0+2）；菜单 GameMode/PlayerController 全是薄壳；lobby 逻辑在 native。

### 3. 打通 UE4.27 "UnversionedProperties" cook 的 uasset 解析
- 头：`9E2A83C1| -7 | LegacyUE3Version=0 | UE4Version=0 | UE4LicenseeVersion=0 | customVerCount=0 | TotalHeaderSize | FolderName "None" | PackageFlags=0x80000000(FilterEditorOnly, 含 0x2000 UnversionedProperties) | NameCount=202 | NameOffset=193 | Exports=33@8987 | Imports=93@6383 | …`
- UELib(UE-Explorer 同库) 读不了它；**补丁副本** `PBGameState_BP_v518.uasset`：
  - `0x08` LegacyUE3Version=864
  - `0x0C` UE4Version=518（522 会触发 UELib 假设的额外 import 字段并崩）
- 产物：`RE/out/PBGameState_BP.v518.exportsizes.txt`（UELibDump6 生成：name|offset|size；**导出表 1-based 顺序**）
- UELib dump 工具：`RE/thirdparty/UE-Explorer/UELibDump*.exe` + 同名 `.config`（需 loadFromRemoteSources）。UE-Explorer GUI 因 UIPI 只读；**用它的 Eliot.UELib.dll 写 C# 程序**（`RE/out/UELibDump*.cs`，csc 编译）。
- 导出数据：`SerialOffset` 是相对 "uasset+uexp 拼接" 的口径 → `uexpOff = SerialOffset − 13435`。

### 4. UFunction 导出布局（实测）
```
+0..12  3 个 int：129,0,0（未知，恒 129）
+12     SuperStruct (int32; 负=import；K2_* override → 同名 native)
+16     Children count
+20     ChildProperties count → FField 链
        FField: typeName FName(8) → Name FName(8) → Flags i32 → ArrayDim i32 → ElementSize i32 →
                PropertyFlags i32 → RepIndex u16 → 4字节未知 → RepNotifyFunc FName → bpc u8 → 子类额外
        (Bool +6; Array/Set/Enum: 子field; Map:2; Struct/Object/Byte/Delegate/Interface: i32; Class:2*i32; FieldPath: FName)
        then int32 BytecodeBufferSize, int32 SerializedScriptSize, byte[] Script,
        uint32 FunctionFlags, (Net? u16 RepOffset), int32 EventGraphFunction, int32 EventGraphCallOffset
```
### 5. K2 字节码反汇编（tools/k2disasm.py + k2disasm_all.py；docs/k2/disasm/）
- **28 个 UFunction 全部反汇编成功**（都恰好吃到 ENDOFSCRIPT）。
- ExecuteUbergraph：export#2 / off 13482 / size 4634；ChildProperties=29 → pos 1503 → buf=2495, script=3111 →
  **script = d[1511:1511+3111]**（d=uexp[47:47+4634]）。
- **关键发现**：
  - stub: `K2_StartWaitingToJoin` = `EX_LocalFinalFunction(export#2=ExecuteUbergraph) EX_IntConst(1789) …` → 入口 1789。
  - **`Prohibit Players from Joining the Match`** → GetGameMode → dyncast<PBGameMode> → **UpdateGameServerJoinability(false)**。
  - 入口表：BeginPlay 1217 / RoundHasStarted 1296 / RoundHasEnded 1401 / UpdateTeamMemberInfo 1453 /
    StartRoleSelection 1541 / StartMatchIntro 1606 / StartCountdownToStart 1708 / StartMatchEnding 1788 /
    StartWaitingToJoin 1789 / StartShowingMatchResult 1854 / Event_PlayGameStateLastMusic 2392 /
    RemoveRoundResult 2477 / RemoveCountDown 2482 / RemoveMatchResult 2487 / RemoveCurrentGameStateWidget 1012。
  - ubergraph 主体 = UI 生命周期 + 音效 + 倒计时（CommonInit→ServerInit/ClientInit→
    ShowCurrentGameStateWidget/ShowCountDownWidget/ToggleGameEffectWidget/OnCountDownStart 多播/StateHasChangedEvent…）。
  - InChangeToState = 自定义事件（4 个 Remove* 存值后调 ubergraph）；**不是** enum switch。
  - **未解：CodeOffset 语义** —— jump target / entry / pushexec 的数值**不落在**任何语句/子表达式起点
    （34 个里只有 3 个命中），无固定平移 delta，非相对语义。UE4.27 源码已核：execJump = `Stack.Code=&Script[Offset]`、
    ReadCodeSkipCount=uint32、ScriptSerialization 无归一化。→ 已搁置，需 VM 级对照。

## native 侧（线索）
- SDK：`APBGameMode::UpdateGameServerJoinability(bool)`（ProjectBoundary_classes.hpp:1100）；native 实现 RVA 0x17F2860 / 0x17F7500；
  **无 native 调用者**（xrefs.tsv 只有数据引用、无 call 目标）→ 调用来自 BP（false 那条）或 ProcessEvent。
- `UPBLobbyManager`(UGameInstanceSubsystem, 0x148)：OnLobby* 多播、beacon 指针 0x110/0x118/0x120 恒 null；公开 UFUNCTION 无发送函数。
- sendto 调用点 7 个 → 追进去是 **TFTP**（"Connected for receive"/"TFTP file name too long"）→ 死路。lobby 发送是间接调用。
- socket 簇 0x1e2xxxx–0x1e3xxxx（recvfrom=0x1e33e10，sendto=0x1e342e0，setsockopt/ioctlsocket…）→ 疑似 socket 抽象层。
- exe 内嵌 **libprotobuf**（`D:\git\ProjectYin\Utility\proto\…`）；枚举出 **432 message / 913 字段**（account/chat/matchmaking/party/…），
  **没有 lobby 模块** → lobby UDP 不是这套 proto 生成。名单 `RE/out/proto_schema_strings.txt`。
- 常量锚（47585/1364020）在反编译源码里查不到；`MockGameServerURL`/`LogicServerURL` 不在 exe 字符串里。
- 新线索：构造函数 `FUN_1416530e0` 给 `param_1[0x49]` 赋 FName **"LobbyNetDriver"**，其类 vtable=0x14499c400
  （25+ 项，NetDriver 风格，0x3002c40 像 TickDispatch）；vtable 只被构造函数引用；SDK 里无此类。
  另有 UTF-16 "LobbySession" → 被 `FUN_141670eb0` / `FUN_141670ecf` 引用（创建/初始化 lobby 会话的形态）。
- **Mock 下改枪配件生效**（BRT 下不生效）→ docs/side-lines/metaserver/mock-vs-brt-loadout.md：服务端 RPC 下发比 BRT profile hook 靠谱。

## 关键文件/路径
- 仓库：`C:\Users\33735\Desktop\Daily\boundary-re`（main，818913b 已推）
  - `docs/side-lines/pak-signing/pak-decryption.md`、`docs/k2/bytecode-reversing.md`、`docs/side-lines/metaserver/mock-vs-brt-loadout.md`、`docs/k2/disasm/`
  - `tools/k2disasm.py`、`tools/k2disasm_all.py`
- 大产物（不在仓库）：`RE/out/` — `bp_extract/`、`disasm/`、`uelsrc/`、`cue4/`、`ue427src/`、`paklists/`、`proto_schema_strings.txt`
- SDK：`RE/_handoff/01-sdk/ProjectBoundary_classes.hpp` / `_functions.cpp`
- 反编译源码：`RE/out/src_pdata`（306465 个，FUN_<rva>.cpp，函数名是 VA 含 0x140000000：FUN_14<rva>）、`RE/out/src_named`
- xrefs：`RE/out/xrefs.tsv`（只有 RIP 数据引用，**没有 call 目标**）
- 反编译源码里字符串是 `&UNK_<VA>` 形式（不是字面量）→ 找字符串引用：先 exe 里找 VA，再搜 hex 地址
- DS 日志：`RE/out/ds_log_20261216_091424.log` 等；diag DLL 在游戏目录
- 环境：DS/客户端当前不在跑；metaserver node 状态未知；本次全是静态工作。

## 下一步
1. 细读 `FUN_141670eb0` / `FUN_141670ecf`（LobbySession 相关），以及 LobbyNetDriver 的 TickDispatch 虚函数（0x143002c40 等）→ 找 lobby 消息收发 / assignment 构造点。
2. 或从 socket 簇（0x1e2-0x1e3）上层调用者继续。
3. （可选）CodeOffset 语义（VM 级对照）——搁置，不阻塞。

## 续 13:00 — 已做（详见 docs/side-lines/metaserver/lobby-beacon-path.md）
- `FUN_141670eb0` 已读通：**UPBLobbyManager 启动 UE LobbyBeacon 大厅**——
  Spawn `PBLobbyBeaconListener`(0x308, AOnlineBeaconHost) → 设 `ListenPort`(0x250) → 虚调用 InitHost →
  Spawn `PBLobbyBeaconHost`(0x330, ALobbyBeaconHost) → `FName("LobbySession")` 初始化 → 注册 host →
  给 `APBLobbyState`(+0x408 MapName / +0x420 ModeName) 写 FText。类名靠 StaticClass 字符串确认。
- 调用者 `FUN_167de00`（无直接 call；唯一数据引用在指针表 0x14499e728）：建 `FOnlineSessionSettings`
  （GameSession / TEAMDEATHMATCH / MATCHHOPPER / MATCHTIMEOUT 120 / MAPNAME / GAMEMODE）→ CreateSession → 调上面的启动函数。
  它的 this 不是 UPBLobbyManager（偏移到 0x330，manager 只有 0x148），待定类。
- **修正**：beacon 不是死代码（有真实创建/初始化路径）；但 Mock 匹配抓包流程里 listener/host 仍为 null → 该路径没被触发。
  与自研 UDP 大厅（47584）是两套。`LobbyNetDriver` 两个构造函数(vtable 0x14499bc88 / 0x14499c400)无任何静态引用 → 走反射/工厂。
- 新工具：RE/out/va_read.py（VA→串）、vtable_scan.py（数据指针引用）、annotate_vtable.py、rtti_scan.py（UE 无 RTTI）。
