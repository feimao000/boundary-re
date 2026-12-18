# D 阶段 · K2 字节码 → C++ 重写 · 阶段总结（2026-12-17 深夜）

> 交接用。所有数字来自实测（脚本/日志均在工作区）。
> 本段工作 = 解决「ExecuteUbergraph offset 对不上」+ 把「字节码 → C++ 重写」推起来。

## 1. 核心结论：offset 为什么对不上

**字节码里的 entry / jump / pushexec 数值是「加载后内存版 Script」的字节偏移，不是磁盘上 SerializedScript 的偏移。**

磁盘流（我们一直解析的那个）→ 加载时 `FStructScriptLoader::LoadStructWithScript` 用
`while (BytecodeIndex < BytecodeBufferSize) SerializeExpr(BytecodeIndex, Ar)` 逐表达式重写进内存 Script；
`iCode` 按「内存版操作数大小」推进，所以长度变了：

| 操作数 | 序列化流 | 内存版 |
|---|---|---|
| FFieldPath（变量/上下文属性引用）| 变长（n×FName + owner；16B 或 8B）| **8 字节** 指针 |
| 4 字节 package-index 操作数：`0x20 ObjectConst` `0x68 CallMath` `0x1C FinalFunction` `0x63 CallMulticastDelegate` `0x2E DynamicCast` `0x13 MetaCast` `0x46 LocalFinalFunction` | 4B | **8 字节** 指针（+4）|
| FName 操作数（NameConst / VirtualFunction / LocalVirtualFunction / BindDelegate …）| 8B | **12 字节**（+4）|

而且 delta 的「附着位置」有两类（关键细节）：

- fieldpath 的 −(len−8) 附着在**结束位置 e** → 边界 x==e 要计入（`<=`）
- token 增长的 +4 附着在**token 起点 p** → 边界 x==p 不能计入（`<`）

`k2mem.tomem(x) = x + Σ_{e<=x}(−savings) + Σ_{p<x}(+4)`（ends 用 bisect_right，starts 用 bisect_left）。

### 验证（实测）
- 运行时 hook `execComputedJump`（RVA 0x1bd98d0，经 exe 里 "execComputedJump" 名串 → xref 0x7112E3 → 注册点 0x7112d0 找的）。
  `computedjump.log`：200 条真实记录 / 6 个 ubergraph → **off 与 off0−1 200/200 落在内存版边界**。
- `cjump_scripts.log`：6 个类的内存版 Script 原始 dump。用修正版解析器（8B 指针 + FName 12B）**6/6 解析到 ENDOFSCRIPT**。
- 长度公式 == BytecodeBufferSize：PBGameState 3111−928+4×38+4×40=**2495** ✓；
  PBGameMode_Rush_BP 664→**480** ✓；PBGameMode_Menu_BP 756→**568** ✓；Warehouse_Sequence 246→**198** ✓。
- **PBGameState_BP ExecuteUbergraph：entry 15/15、jump 19/19 落在内存版语句起点**（之前 1/15、0/21）。
- stub entry 常量（各事件函数 `local final ExecuteUbergraph(int N)` 的 N）：**135/135 落在对应类的内存版语句起点**（31 类）。
- 运行时 hook 时还发现：`Stack.Code` 在 handler 入口已经 +1（`*Stack.Code++` 读过 opcode）→ off0=1 ⇔ token 在 0。

## 2. 工具链（RE/out/）

| 文件 | 作用 |
|---|---|
| `k2disasm.py` | UE4.27 Kismet 反汇编（CUE4Parse 风格，fieldpath 变长）；输入 PBGameState 时用其自身 NAMES |
| `k2ctx.py` | per-asset 名字上下文：从 `.uasset`/`.umap` 读 names/imports/exports 设进 k2disasm（其他 BP 才不是错名）|
| `k2mem.py` | **内存版坐标**：parse 时记 fieldpath 范围 / idx token 位置 / FName 位置，`tomem(x)` 混合 delta 映射，返回 `(memstmts, tomem, total)` |
| `k2struct.py` | 语句文本 → label/CFG：`jump -> N` / `... goto N` / `pushexec N` 目标打 `L_N:` 标签；`targets_of(text)` |
| `k2cpp.py` | 语句文本 → C++ 草稿行（let→赋值、ifnot→if(!)、pushexec/popexec、binddelegate、add/removemulticast、callmulticast、math/context 降级、final、str、letpersistent、local final、带空格函数名→下划线…）|
| `k2scan.py` | 扫目录找 ubergraph：uasset 导出表 → export 段 → 找 (BytecodeBufferSize, SerializedScriptSize) → k2mem 验证 total==buf → **取 buf 最大的合法候选**（避免被 1 字节 return 抢占）|
| `k2gen_all.py` / `k2gen_funcs.py` / `k2gen_funcs_all.py` | 批量：31 类 ubergraph 草稿 / 10 类全函数 / **31 类全函数**（含重名后缀）|
| `k2disasm_mem.py` `k2disasm_mem2.py` `k2disasm_mem3.py` | 内存版解析器变体（mem3 = 正确版：i64 指针 + FName 12B）|
| `k2struct_pbstate.txt` | PBGameState ubergraph 的 label 化结构表（125 语句 / 21 label）|

payload hook：`HookCore.cpp` 里 `ComputedJumpDetour`（日志 `computedjump.log` / `cjump_scripts.log`）——
hooked RVA 0x1bd98d0；日志字段 fn/num/cap/node/off0/off/head + 一次性 Script hex dump。

## 3. 产出规模（实测 recount）

- **ubergraph C++ 草稿 33 个**（`out/k2cpp/*.ubergraph.cpp`）：31 个 bp_extract 类 + Warehouse_Sequence + UI_DispChar_Map。
- **31 类全部 UFunction 草稿：215 个函数 / 2197 条语句**（`out/k2cpp/funcs/<类>/<函数>.cpp`）。
  加 Warehouse_Sequence 的 3 个 = **218 个 .cpp**（32 个类目录）；**TODO 0**；goto/PushExecutionFlow 目标都在文件内有 label。
- **行为对拍 harness：14 个 .cpp 已用 MSVC cl 编译成 exe 并运行**（`out/k2cpp/*.harness.cpp`）：
  - 10 类 ubergraph harness：
    `PBPlayerController_Range_BP`、`PBGameState_Range_BP`、`PBGameState_Rush_BP`、`PBGameMode_High-Noon_BP`、
    `PBGameMode_Jousting_BP`、`PBGameMode_SpecOps_BP`、`PBGameMode_Capture_BP`、`PB_GameInstance`、
    `Warehouse_Sequence`、`StartSpotButton`
  - 4 个非 ubergraph 函数 harness：
    `StartSpotButton.RefreshStatus`、`PBGameState_Rush_BP.TryToProhibitPlayersFromJoiningTheMatch`、
    `PBPlayerController_Range_BP_AutoGenFunc`、`PBGameMode_Capture_BP.ActiveAllCapturableZonesInTheWorld`
      （最后这个用 pc-switch 状态机模拟 PushExecutionFlow/PopExecutionFlow 的栈语义）
- 验证：CFG 回验 31/31（每语句 target 集合一致）；entry 常量 135/135；大 draft 的 label 全覆盖。

## 4. harness 做法（可复制）

1. 取该函数的 k2mem 语句表（带 mem offset）→ k2cpp 行。
2. `ComputedJump(EntryPoint)` → `switch(EntryPoint){case <stub entry>: goto L_...}`；给 entry 值补 label
   （entry 常量的来源：该类的 stub UFunction 的 script `local final ExecuteUbergraph_X(int N)`）。
3. 手写 stub 类型/函数：记录调用 trace（`g_trace`），让 **真实分支条件**（int/bool/FName/指针）成立。
4. `cl /nologo /std:c++17 /EHsc` 编译；运行；逐场景比对 trace 与字节码语义。
5. 例（High-Noon）：CampID==0 → `ScoreRoundPointsToCampDirectly(1,1)`；==2 → `(0,1)`；
   108 → GetWorldSubsystem→Bind→Add；207 → Bind→GetWorldSubsystem→Remove。
   Capture：K2_OnSetRoundState 三值分支（InProgress / WaitingPostRound / 其他）。
   StartSpotButton：6 entries + dyncast<…>/cast<47> 的 nullptr 分支。
   PB_GameInstance：dedicated 两分支 + timer delegate。
   Warehouse_Sequence：GetSequencePlayer→Play / AddSpecificStateHasChangedEvent(2, delegate)。
   Switch 场景全过。

## 5. 局限（诚实边界）

- **行为对拍是 stub 级**：手写假类型/假函数记录 trace；**没有在 UE4.27 引擎里跑**，也没有接 SDK 真类型。
- C++ 草稿是「结构等价草稿」：未编译进 UE 工程；调用名（EPB 函数名等）还没映射到 UE C++ 的类/命名空间。
- 每类只到本类 UFunction（ubergraph + 其它函数）；未覆盖类静态构造/默认属性等。
- 只覆盖 31 个从 bp_extract 里扫到的类（+2 个零散类）；游戏 BP 远多于此。
- 还有 3 个 bp_extract 类（High-Noon 修好正则前的问题已解决；Voxel、ShowRoom 无 stub entries 未查）。
- 其它文件：`out/k2cpp/funcs/` 里同名的 CustomEvent 已用 `_2/_3` 后缀区分。

## 6. 建议下一步

1. 剩余 31 类 harness（挑同构的：PBGameMode_CapFlag_BP / Purge / NavalBoardingRush / Barrage …）→ 把 10 类的余量做大。
2. 把草稿往可编译方向推：SDK 类型映射（math 调用 → UKismetMathLibrary::… 等），先在 SDK 头文件环境里过编译。
3. 更长的路：更多 BP 类；E/F 阶段（UE4.27 工程组装、启动对局）。
