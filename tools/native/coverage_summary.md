# native 覆盖汇总（task-11，round30 后；由 `RE/out/native_work/build_tracker.py` 生成）

数据：`functions_pdata.tsv` / `src_pdata` = **306465** 个 .pdata 分片反编译（每行一个 chunk）。
`tracker.tsv` 行数 = **8257** 个「有语义候选」函数（去重 RVA）。

## 语义候选集口径
- A) `ghidra_names.tsv` 带 `Class__Method` 名的函数：20598 个；其中 18714 个是 UFUNCTION exec thunk / TLS 类 getter（调用适配层，非语义体），剩 **1884** 个语义函数（18433 个有 src_named 独立反编译文件 = docs 的 18,433）。
- B) exec thunk 的真实 callee（`symbols_verified.tsv` 的 18714 个 distinct thunk → capstone 去参数 helper/内部跳转/通用库 helper 后）：**6993** 个不同 target，其中 **5126** 个不在 ghidra_names → 以 `Class::Method#body` 加入。
- C) thunk-only（thunk 自身即 native 体，字段 getter）：新增 **1254** 个。
- 排除：exec thunk 本体（18714 distinct；18,433 个 src_named 里含部分 thunk）、参数/TLS helper（ninfo.HELPERS）、高频通用 helper（0x87B510, 0x18E5490, 0x1904410, 0x1A94F20, 0x1BADAB0, 0x1BADC10, 0x1BADED0, 0x1BAE7C0, 0x1CB37F0, 0x2F0D4A0, 0x40D3530, 0x40D9889）、其余未命名函数（无 Class__Method 且不是 thunk callee，多为 CRT/STL/模板/编译器生成/引擎匿名内部函数——未逐条人工分类，**不在**语义候选集）。

## 状态分布（语义候选 8257）
- implemented      119
- boundary         21
- pending          1628
- engine-provided  6489

## 模块分布
- engine/plugin    6502
- ProjectBoundary  1755

## ProjectBoundary（游戏自有 native，必须还原）1755 个语义候选
- implemented      115
- boundary         12
- pending          1628
- 优先级：P0（被 recompiled BP 调用 / 已处理）174，P1（真实 callee/thunk-only）953，P2（仅 named）628
- 已 implemented/boundary 合计 127 / 1755（7.2%）；剩余 pending 1628。

## 下一步优先队列（ProjectBoundary pending）

- P0 pending（47）：被 recompiled BP 调用的函数名 token 命中但尚未还原：见 `tracker.tsv` 前部。
- P1 pending（953）：真实 callee，按 `tracker.tsv` 顺序逐批切。

## 说明 / 边界
- `engine-provided`：gh idra 名不在 PB* 前缀（KismetMathLibrary/Actor/...）——UE4.27 引擎/插件已有实现，链接引擎即可，不在重编译还原范围。
- `boundary`：真实 callee 已定位、调用/数据面已还原，但后端/数据资产在 port 缺失（audio / input settings / option defaults / GES / viewport layer / Slate focus）；对应行为注释与 smoke 记录在 `PBRecompNativeExt2.cpp` 的 round30 段。
- `implemented`：见 `implemented_natives.tsv`（140 条；其中 28 个 round1-27 历史 + round30 新增）。
- 已归并的 thunk-only native：`UPBDamageNormalComponent::GetAirTightness`=0x17D7040（ICF 与 `PBFlippingBook::GetItemCount` 同体）、`GetMaxAirTightness`=0x17D7470、`APBGameState::GetRemainingTime`=0x166C460（见 implemented_natives.tsv）。
- 未在 tracker 行内的：round30 的 `UBlueprintFunctions::SetLayerVisibility` 与 `UPBGameViewportClient::SetLayerVisibility` 共用 native 0x1584730（boundary 行）；`UPBMainMenuWidget::ToShow` 无 native 体（BP event 派发，已实现）。

## 构建/验证
- UBT：`build_native_r30b.log` exit 0（ProjectBoundaryEditor Win64 Development）。
- smoke `-world -lp`：`RESULT: 0 fail(s)`（`smoke_native_r30b.log`；`PBRecompSmoke.txt` 含 `WORLD native-round30 option-chains=1 setgamedata=1 audio-records=1 boundary-dispatch=1 damagenormal=1` 与 `checkneedsave=1`）。

