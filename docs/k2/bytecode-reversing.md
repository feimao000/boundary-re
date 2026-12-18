# UE4.27 Blueprint K2 字节码提取 — 打通记录

> 状态：**已能提取并确认 K2 字节码**（2026-12-16）。
> 目标：反汇编 PBGameState_BP 的 `ExecuteUbergraph_PBGameState_BP` 字节码，钉死状态机时序。

## 1. 结构结论（实测，经字节码自验证）

### pak → uasset/uexp
- AES key 等见 `docs/side-lines/pak-signing/pak-decryption.md`；repak 解包得 `.uasset`（头+表）+ `.uexp`（导出数据）。
- 导出表里的 `SerialOffset` 是 **uasset 文件长度 + uexp 内偏移**（拼接口径）：
  `uexpOff = SerialOffset − Summary.TotalHeaderSize(=uasset文件大小)`，
  例：PBGameState_BP 的 TotalHeaderSize=13435，Export #8 `K2_StartWaitingToJoin`
  SerialOffset=18649 → uexpOff=5214 ✓。

### 这个游戏的 uasset 是 “UnversionedProperties” cook
- 头部：`9E2A83C1 | -7 | LegacyUE3Version=0 | UE4Version=0 | UE4LicenseeVersion=0 | customVerCount=0 | TotalHeaderSize | FolderName "None" | PackageFlags=0x80000000(FilterEditorOnly) | NameCount=202 | NameOffset=193 … | Exports=33@8987 | Imports=93@6383 | GUID…`
- PackageFlags 含 `0x2000 UnversionedProperties`。
- **UELib（UE-Explorer 的库）读不了这个格式**：`SetupBranch()` 用 `Summary.UE4Version>0` 选 UE4 分支 → 0 → DefaultEngineBranch；
  改 522 又会走到 4.27 错位的字段假设；改 518 能过 summary+export 表（对象名/函数名全对），
  但 `UObject.DeserializeProperties → UDefaultProperty.DeserializeTagUE3 → Enum.Parse` 抛
  `ArgumentException 未找到请求的值 "/Game/.../FL_PlaySoundFunction"` ——
  UELib 用 **UE3 的 FPropertyTag** 去读 UE4 的 unversioned property，必炸。
- UE-Explorer GUI 也走同一库（且提权窗口被 UIPI 挡死：只能截图，连 SendInput 系统输入也被拒）。
- **验证过程用过的补丁**（仅内存/副本，原 asset 不动）：
  - `0x08` 处 LegacyUE3Version=864
  - `0x0C` 处 UE4Version=518（关键！522 会触发 `>=520 && !ContainsEditorData()` 多读一个
    import 的 ObjectPackageName FName → ReadName 越界崩；518 绕开）
  - 结果：UELib 能解析 summary/import/export/对象名（可靠），但 UFunction 反序列化仍炸 → 只用于列表/偏移。

### UFunction 导出数据布局（4.27 unversioned，实测）
```
+0    int32 ???            = 129 (0x81)  常量，33个UFunction全是 (129,0,0) —— 待查
+4    int32 ???            = 0
+8    int32 ???            = 0
+12   int32 SuperStruct    = 0 (新函数) / 负=import 索引+1（K2_* override → 同名 native import，如 -59 → import#58 K2_StartWaitingToJoin）
+16   int32 Children count = 0
+20   int32 ChildProperties count = 0 (无参函数) 或 N（有参：FField 结构，变长）
...
      int32 BytecodeBufferSize      (无参 stub 时=18)
      int32 SerializedScriptSize    (stub=14)
      byte[SerializedScriptSize] Script 字节码
      uint32 FunctionFlags          例 = 0x08080800 (0x08000000|0x00080000|0x800 → Public|BlueprintEvent|…)
      int32 EventGraphFunction (=0)
      int32 EventGraphCallOffset (=0)
```
- 无参 K2 stub（18/14）：
  `46 02 00 00 00 1D FD 06 00 00 16 04 0B 53`
  = `EX_LocalFinalFunction(FPackageIndex=2 → export#2 ExecuteUbergraph_PBGameState_BP)
     EX_IntConst(0x6FD=1789) EX_EndFunctionParms EX_Return EX_Nothing EX_EndOfScript`
  → **stub 调用 ubergraph 的入口偏移 1789**。
- `ClientInit`(17/13)：
  `45 2f 00 00 00 00 00 00 00 16 04 0b 53` → `EX_LocalVirtualFunction FName(47="CreateWidgets") EX_EndFunctionParms EX_Return EX_Nothing EX_EndOfScript`
- 3 个 139 字节的 `Remove*WhenStateChanged` / CreateWidgets 等是 (128,0)/(132,0) 等——
  `SerializedScriptSize=0` 的那些导出**脚本为空**？（有 ChildProperties 占用变长段；待解）
- 有 29 个 child property 的是 ExecuteUbergraph（[20]=29, 之后 (100,0) 只是别处字段，需要解析 FField 才能定位真 script？）
  *→ 未解决：ChildProperties 非 0 时，脚本定位需按 FField 结构跳过；下一步。*

### Kismet 操作码（UE4.27，来自 CUE4Parse EExprToken.cs）
`EX_Return=0x04, EX_Jump=0x06, EX_JumpIfNot=0x07, EX_Nothing=0x0B, EX_Let=0x0F,
EX_EndFunctionParms=0x16, EX_Self=0x17, EX_Skip=0x18, EX_Context=0x19, EX_VirtualFunction=0x1B,
EX_FinalFunction=0x1C, EX_IntConst=0x1D, EX_StringConst=0x1F, EX_NameConst=0x21, EX_True/False=0x27/0x28,
EX_IntConstByte=0x2C, EX_StructConst=0x2F, EX_EndStructConst=0x30, EX_SetArray=0x31, EX_EndArray=0x32,
EX_Int64Const=0x35, EX_DoubleConst=0x37, EX_StructMemberContext=0x42, EX_LocalVirtualFunction=0x45,
EX_LocalFinalFunction=0x46, EX_LocalOutVariable=0x48, EX_PushExecutionFlow=0x4C, EX_PopExecutionFlow=0x4D,
EX_ComputedJump=0x4E, EX_EndOfScript=0x53, EX_SwitchValue=0x69, EX_ArrayGetByRef=0x6B, EX_FieldPathConst=0x6D`
（全枚举见 `RE/out/cue4/EExprToken.cs`）

## 2. 工具（全部自制，可重复）

- `RE/out/UELibDump*.cs` + `.exe`（在 `RE/thirdparty/UE-Explorer/` 里跑，需要同名 .config 带
  `loadFromRemoteSources enabled=true` + binding redirect）：
  - UELibDump：对象表 + UClass.Decompile（对 UE4 空壳）
  - UELibDump6：列 UFunction export 的 SerialOffset/SerialSize
- 补丁后的 uasset：`RE/out/PBGameState_BP_v518.uasset`（+原 .uexp）
- `RE/out/PBGameState_BP.v518.exportsizes.txt`：name | offset | size
- 参考源码（已下载）：
  - `RE/out/uelsrc/`：UELib master 的 UnrealPackage.cs / PackageSerializer.UE4.cs / UStruct.cs / UFunction.cs
  - `RE/out/cue4/`：CUE4Parse 的 UFunction.cs / UStruct.cs / UField.cs / EExprToken.cs / KismetExpression.cs
  - `RE/out/ue427src/`：UE Class.cpp / StructScriptLoader.cpp / ObjectMacros.h（folgerwang/UnrealEngine fork，接近 4.27）

## 3. 下一步
1. 解析 ChildProperties（FField）定位真实 `SerializedScriptSize` 位置 → 拿到 ExecuteUbergraph 的 4634B 脚本
2. 写 K2 反汇编器（移植 CUE4Parse 的 KismetExpression 读取，Python）
3. 找 InChangeToState 的 enum switch 映射 + UpdateGameServerJoinability 调用点 → 状态机时序

---

## 4. FField ChildProperties 解析（2026-12-16 续）

从 UStruct 数据 offset 12 起（前 12 字节 = 3 个未知 int，恒为 129,0,0；对 33 个 UFunction 都是）：
```
+12 SuperStruct (int32, 负=import)
+16 Children count (int32) + count*4
+20 ChildProperties count (int32)
    每个 FField：typeName FName(8) → Name FName(8) → Flags i32 → ArrayDim i32 → ElementSize i32
      → PropertyFlags i32 → RepIndex u16 → [4 字节未知(0)] → RepNotifyFunc FName(8) → bpc u8
      → 子类额外: BoolProperty +6字节; Array/Set/EnumProperty: 子 FField(SerializeSingleField: FName type→可能None)；
        MapProperty:2个; StructProperty/ObjectProperty/...: i32; ClassProperty: 2*i32; ByteProperty/Delegate: i32;
        FieldPathProperty: FName
然后 int32 BytecodeBufferSize, int32 SerializedScriptSize, byte[] Script
```
- ExecuteUbergraph: 29 个 ChildProperties (EntryPoint=IntProperty, CallFunc_* 临时量, K2Node_* 等) 解完 pos=1503
  → buf=2495, script=3111 → script = d[1511:1511+3111] (= d = uexp[47:47+4634]) ✓
  3111 字节恰好 decribed到 ENDOFSCRIPT@3111。
- 全部 **28 个 UFunction 导出** 均完整反汇编成功（每个都消费到 ENDOFSCRIPT）。
- 反汇编输出：`RE/out/disasm/NN_<name>.dis.txt`；汇总 `PBGameState_BP.all.dis.summary.txt`；
  全 28 函数反汇编脚本 `RE/out/k2disasm.py` + `k2disasm_all.py`。

### 已读到的关键逻辑
- `K2_StartWaitingToJoin` stub: `EX_LocalFinalFunction(export#2=ExecuteUbergraph) EX_IntConst(1789) ...` →
  **进入 ubergraph @1789**。其他入口：Countdown 1708 / MatchIntro 1606 / RoleSelection 1541 /
  UpdateTeamMemberInfo 1453 / RoundHasEnded 1401 / RoundHasStarted 1296 / BeginPlay 1217 /
  MatchEnding 1788 / ShowingMatchResult 1854 / Event_PlayGameStateLastMusic 2392 /
  Remove* 2477/2482/2487 / RemoveCurrentGameStateWidget 1012。
- **`Prohibit Players from Joining the Match`**（script 180B）:
  `GetGameMode → dyncast<PBGameMode> → 成功 → context(...).UpdateGameServerJoinability(false)`
  → 这是「禁止加入」的 BP 侧开关点（false = prohibit）。
- ubergraph 主体 = UI 生命周期 + 音效 + 倒计时：
  CommonInit → IsDedicatedServer? ServerInit/ClientInit →
  ShowCurrentGameStateWidget/ShowCountDownWidget/ToggleGameEffectWidget/TopScoreBoardWidget/...
  含 `OnCountDownStart` 多播调用、`StateHasChangedEvent` 订阅/退订、SelectRole_General/MatchIntroMusic/WaitingRoomBG 等。
- InChangeToState 是自定义事件：4 个 Remove* 函数 = `letpersistent K2Node_CustomEvent_InChangeToState := <state>; ExecuteUbergraph(entry)`；
  它们不是直接的 enum switch。

### 未解（下一步）
- jump/entry 的 offset 语义：`EX_Jump` 后的 CodeOffset 及 stub 传入的 entry 数（1789 等）**不落在**
  我解析出的顶层语句边界上（如 1789 落在 [1781..1803] ifnot 语句内部）；
  说明 ① 我的语句边界口径与 VM 的 instruction 口径不同，或 ② 偏移是相对某基址/有转换。
  → 需要用 UE 的 Kismet VM 实际执行语义核对（或对照 ubergraph 语义按入口找）。
- 真正的「状态机枚举 switch」（K2Node_SwitchEnum_CmpSuccess 出现的那段 2401-2553）读的是 SoundConfig 枚举
  (FightEnd30/60/90)，不是 match 状态。
- 找 `UpdateGameServerJoinability(true)` 的 BP 调用点：目前仅发现 false 的（Prohibit...）。
  另一处可能是 native 调用（diag 反射验证过 true 能开 joinability）。

## 5. 2026-12-16 下午：offset 语义未解，转 native

### 查证记录（避免重走）
- UE4.27 源码：`EX_Jump` → `CodeSkipSizeType Offset = Stack.ReadCodeSkipCount()` → `Stack.Code = &Stack.Node->Script[Offset]`
  （ScriptCore.cpp execJump）；`ReadCodeSkipCount` 就是 `ReadUnaligned<uint32>`（Stack.h:278）；
  `ScriptSerialization.h` 里 EX_Jump 直接 `XFER(CodeSkipSizeType)`，无归一化。
- 我们的 offset（jump target、stub 传入的 entry、pushexec 地址）不命中：34 个里只有 3 个能对上语句起点
  （1401、1525、2081），且无固定平移 delta（-100..3111 全试过）。
- 试过相对语义（目标-指令后位置 235+15=250 → 解析出坏表达式 owner=?export#402653183），否掉。
- 试过把 targets 当“语句索引 / 子表达式索引”，否掉。
- 结论：**先搁置，不阻塞主线**。需要 VM 级对照（Kismet VM 的执行口径）才能解。

### native 侧线索
- SDK: `APBGameMode::UpdateGameServerJoinability(bool bJoinable)`（ProjectBoundary_classes.hpp:1100）。
  native 实现只有 2 个 RVA：0x17F2860（47B）、0x17F7500（135B）——都是 UFunction 入口/thunk 风，
  反编译质量差（符号名是启发式套的）。xrefs.tsv 对这两个 RVA **零命中** → 没有 native 直接调用者，
  调用来自 BP（已证：Prohibit... 里 false）或 ProcessEvent 动态调用。
- `UPBLobbyManager`（UGameInstanceSubsystem，size 0x148）：一堆 OnLobby* 多播委托
  （OnLobbyInfoUpdate/OnPlayerJoined/OnLobbyStarted/OnLobbyTimeUpdate/OnLobbyStateUpdate/
   OnLobbyPlayersUpdate/OnStartWaitingPlayer/OnPrepareToEngageTimeOut/OnDeployingTimeOut/OnOutdatedClient），
  beacon 指针 0x110/0x118/0x120（已证永远 null）。UPBLobbyManager 的 UFUNCTION 只暴露
  GetLobbyInfo/GetArea/GetLobbyTimeRemainingText/GetPlayerNum/... 没有网络发送函数（说明发送逻辑在非反射的实现里）。
- SDK 在 `RE/_handoff/01-sdk/ProjectBoundary_classes.hpp` / `_functions.cpp`。

## 6. 2026-12-16 晚：native 侧两条新线索（未解）
- sendto 调用点 7 个全是 TFTP 状态机（字符串 Connected for receive / TFTP file name too long）——lobby 的发送是间接调用，Ghidra 没标成 sendto。
- exe 内嵌 libprotobuf（路径 D:\git\ProjectYin\Utility\proto\src\google\protobuf\...）；可枚举 432 个 message 名 / 913 个字段全名（account/chat/matchmaking/party/store/...），但**没有 lobby 模块** → lobby UDP 协议不是这套 proto 生成（可能手写序列化）。全量名单在 RE/out/proto_schema_strings.txt。



## 2026-12-17 晚 — offset 语义排查（未解，系统性）

- 修了 k2disasm.py / k2disasm_gm.py 的 label bug：`[%04d]` 用的是 `dis.expr(0)` 之后的 `dis.r.pos`（END），改为解析前的 `p0`（START）。dis.txt 要重跑才变。
- 确认 `EExprToken`: 0x4E = EX_ComputedJump（ue427src/Script.h）；`execComputedJump` 用 uint32 字节偏移
  `Stack.Code = &Stack.Node->Script[ComputedOffset]`。stub 反汇编 `local final ExecuteUbergraph_PBGameState_BP(int 1789)` 无误。
- 修标签后重新核对：**不止 entry**——
  - 21 个 `goto N` / `jump -> N`（19 个不同值）：in allpos 仅 2/21，in 顶层 starts 0/21；
  - `pushexec` 的目标 2492、1352 也不在边界上；
  - 15 个 entry 仅 1401 命中（allpos 345 个位置里也一样）。
- 试过并排除：全局位移 Δ（-300..300，最好 7/19）；相对（end+N/end-N/start+N/start-N，0~2/21）；
  缩放 ×2/×3/×4/×8/×16；从末尾倒算 3111-e（2/15）；直接从目标地址解析（135→unknown token ff，
  242/449/1789→out of data，265 恰好是边界）；script 里没有 entry 常量的字面量。
- 观察：target 距最近 boundary 0~28 字节（多 1~3）——"几乎对上"，但不是固定位移。
- 只有一个 ExecuteUbergraph 导出（没有父类/第二个 ubergraph 搞混）。
- 下一步：运行时 hook execComputedJump（符号表无此名，要 pattern scan）看真实 ComputedOffset；
  或找第二个 ubergraph 对照（gm_disasm 的 PBGameMode_Rush_BP 结构几乎同构，待验）。


## 2026-12-17 晚 (2) — execComputedJump 地址已定位

- exe 里 ASCII "execComputedJump" 在 RVA 0x4bb0fb0（opcode 名串表：execBreakpoint…execJump…execComputedJump…）。
- xrefs: 0x7112E3 lea → 注册点函数 0x7112d0: `lea r8,[0x1bd98d0]; lea rdx,["execComputedJump"]; jmp 0x1a6c2a0`。
- **execComputedJump RVA = 0x1bd98d0**。反汇编确认：读 Stack.Code 的 opcode → `call [GNatives+rax*8]` 求 Expression → 取 int32 结果
  `movsxd rcx,[rsp+0x38]` → `add rcx,[Stack.Node+0x60]`（+Script 数据指针）→ `Stack.Code = rcx`。无任何变换/检查。
- GNatives 表 = 0x5d64bb0（在 .data 的 BSS 段：VirtualSize 0x5c8084 > raw 0x2e1200，文件里读不到，运行时才填）。
- 4.27 源码核对：ScriptPointerType=uint64（ObjectMacros.h），XFERPTR 8 字节。本地 ue427src 的 ScriptSerialization.h 是
  UProperty* 版本（无 FFieldPath）；而数据实测是 FFieldPath 格式（n + n*FName + owner，name 解析都对）→ 本地这份源是 4.27.0 前的口径，别当准绳。


## 2026-12-17 晚 (3) — **已解决**：偏移对不上的根因 = 序列化版 vs 内存版 Script

**结论**：Bytecode 里的 entry / jump / pushexec 数值是**加载后的内存版 Script 的字节偏移**，
不是磁盘上 SerializedScript 的偏移。我们一直在拿「序列化解析的边界」比，所以全对不上。

### 证据链
1. `FStructScriptLoader::LoadStructWithScript`（StructScriptLoader.cpp）：加载时
   `Script.Empty(BytecodeBufferSize); AddUninitialized(BytecodeBufferSize); BytecodeIndex=0;
    while(BytecodeIndex<BytecodeBufferSize) SerializeExpr(BytecodeIndex,Ar);`
   → 内存版长度 = **BytecodeBufferSize**，≠ SerializedScriptSize。
   实例：PBGameState 3111→**2495**；gm 664→480；Menu_BP 756→568；WhSeq 246→198。
2. 运行时实测（hook execComputedJump RVA 0x1bd98d0，日志 RE/out/computedjump.log）：
   dump 到的内存版 Script 长度 == BytecodeBufferSize；200 条 CJUMP 记录的 off/off0-1
   全部 200/200 落在内存版语句边界上（6 个 ubergraph）。
3. VM 侧：`FFrame::ReadProperty()`→`ReadObject()` 读 8 字节 ScriptPointerType；
   游戏二进制 execLocalVariable 0x1bdb030：`mov rcx,[rax]; add rax,8` → 操作数 8 字节指针。

### 内存版布局变换（实测反推，已验尺寸）
- **FFieldPath**（序列化变长，n 个 FName + owner；16B/8B）→ **8 字节**解析后指针；
- **4 字节 package-index 操作数** → **8 字节指针**（+4）：
  `0x20 ObjectConst`, `0x68 CallMath`, `0x1C FinalFunction`, `0x63 CallMulticastDelegate`,
  `0x2E DynamicCast`, `0x13 MetaCast`；
- **FName 操作数** → **12 字节**（8B FName + 4B 附加，+4）：NameConst/VirtualFunction/
  LocalVirtualFunction/BindDelegate 等的 fname；
- 变换后总长必须 == BytecodeBufferSize：PBGameState 3111−928+4×38+4×40=**2495 ✓**；
  gm 664−232+4×8+4×4=**480 ✓**；Menu 756−256+4×13+4×4=**568 ✓**；WhSeq 246−72+4×5+4×1=**198 ✓**。
- 映射：对每个 delta（fieldpath 结束处 −(len−8)、idx token 起点 +4、fname 起点 +4），
  `tomem(x) = x + Σ_{pos <= x} delta`（注意是 **<=**：边界恰好位于 fieldpath 结束处也要计入）。

### 验证结果（k2mem.py，RE/out/k2mem.py）
- PBGameState ExecuteUbergraph：125 条语句，mem 总长 2495；
  entry 15/15 命中（1789,1708,...,1012 全部 ∈ mem starts）、jump 19/19 命中。
- 6 个运行时 dump 的内存版脚本用 k2disasm_mem3（8 字节指针 + FName 12B）全部解析到 ENDOFSCRIPT。
- 内存版语句例：`[5] computedjump EntryPoint` → mem 5+10=15 = 第一个实际语句起点（jump 15 命中）。

### 工具
- `RE/out/k2mem.py`：`analyze(sc) -> [(mem_off, text)], tomem, total`（上面规则）。
- `RE/out/k2disasm_mem.py` / `k2disasm_mem3.py`：内存版解析器变体（mem3 = 正确版：i64 指针、FName 12B）。
- payload hook：HookCore.cpp 的 `ComputedJumpDetour`（日志 computedjump.log / cjump_scripts.log）。


## 2026-12-17 夜 — delta 附着规则修正 + 31 类批量重写验证

- 修正：delta 有两种 — fieldpath 的 −(len−8) 附着在**结束位置 e**（边界 x==e 要算，`<=`）；
  token 增长 +4（idx 类 / FName）附着在**token 起点 p**（x==p 时不能算，`<`）。
  之前一刀切用 `<=` 会把 token 自己的 +4 算到自己头上（PBGameState_Rush: tomem(18)=14 应为 10）。
  k2mem.analyze 现用混合规则：ends 用 bisect_right，starts 用 bisect_left。
- IDX 补 0x46 LocalFinalFunction（stub 脚本用）→ bp_extract 可解析 ubergraph 23→31 个类。
- k2scan 选候选要取所有合法候选里 buf 最大者（否则 KillerInfoShowDemo 会被 1 字节 "return" 候选抢占）。
- 验证：**31 个类的 stub entry 常量 132/132 全部落在该类的内存版语句起点上**；CFG 回验 31/31；TODO 0。
- stub entry 验证脚本：verify_entry_constants.py（临时）。k2cpp 补 local final / 带空格函数名(→下划线)。
