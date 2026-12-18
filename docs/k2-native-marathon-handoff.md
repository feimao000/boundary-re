# K2 native 占位真实化 · 手接文档（goal-53f6060a，rounds 1–17）

## 工具（RE/out/ 下，repo 有 native_lookup.py 一份）
- `native_lookup.py <regex on class.method>` — 查 symbols_verified.tsv 的 thunk/native 行，打印对应反编译文件头与 call 列表。
- `disasm_rva.py <addr> [len]` — capstone 反汇编（地址是 0x140000000 基准的 VA）。用于 src_index 里没有的 mid-code callee。
- 数据：`symbols_verified.tsv`（class, method, name, thunk_rva, native_rva, hop, confidence, source）、`src_index.tsv`（start_rva → size, FUN_xxx.cpp）、`src_pdata/`、`sdk_schema.json`（props: name/type/off/size）、`functions_pdata.tsv`。

## 方法（下一步照这个走）
1. 在 symbols_verified 里按 `class.method` 找行（类名不带 A/U 前缀，如 `ProjectBoundary.PBPlayerController`）。
2. **陷阱**：`native_rva` 常常不是本体 —— 常见假目标：
   - 0x1BC15D0（122B 共享 dispatcher）、0x1BAE500、0x1BADA00 / 0x1BADD70 / 0x1BAE710（164B TLS 静态初始化 guard）、0x1B6A4D0、0x1BD5980、0x1BAD950。
3. 正路：打开 `thunk_rva` 的 `src_pdata/FUN_xxx.cpp`，看它尾部 call 的 callee（常就是真本体）；或 capstone 直接反汇编 thunk。
4. **thunk-only 行**（symbols_verified 的 native 为空，如 0x17BA810）→ 该 thunk 自身就是 exec thunk：看它写 `[r8]`/返回寄存器的简单位，多为字段 getter。已挖尽（剩下无）。
5. 字段命名：`sdk_schema.json` 的 props（off 对得上就用）。字段缺失时往 **UE 工程侧** `PBGenerated.h` 补（repo 副本是旧骨架、缺 patch 16–46；构建用 UE 侧！必要时两份都改，注释写 offset 与命名猜测）。
6. 每个实现加 smoke 断言（`WORLD native-roundN ...=1`）→ UBT exit 0 → `-world` smoke RESULT 0 fail → docs → commit+push。
7. 更多：`-world -lp` 模式可造真 LocalPlayer（round22/23 的成果）。

## 已完成的 native 真实化（17 个函数）
| 函数 | native |
|---|---|
| UnBindGameInputComponetKey | 0x15C9C30 |
| GetCurrentActivateInputDevice | 0x16971D0（capstone） |
| SaveGameData | 0x86AFF0 = ret |
| GetOnDeathWidget | 0x15B0EA0 |
| PushInGameMenu | 0x172CDF0 |
| UpdateGameServerJoinability | 0x164CB50 |
| GetAimingRatio | 0x1562D50 |
| GetCurrentWeapon | 0x17BA810 |
| GetAirTightness | 0x17BA400 |
| GetMaxAirTightness | 0x17BAD50 |
| GetAirTightnessPercentage | 0x17BA440 |
| GetWeaponPartMgr | 0x1887B20 |
| GetPartMesh1P | 0x1797910 |
| GetPBCharacter | 0xCA5070 |
| ContinueToPlayCurrentBGMusic | 0x1751040 |
| PauseCurrentBGMusic | 0x1771F60 |
| HandleLeaveOptionList | 0x16CDAB0 = jmp 0x16F88E0 (TrySave) → TrySave() |
| IsInCharacterLifeStatus | 0x156B8F0 |
（17 个函数 / 16 处实现；IsInCharacterLifeStatus 是 round16。）

## 剩余候选（附已定位的 callee，接手可直接切）
> ⚠ round 24–27（Agent Teams 整合）已做掉下面若干候选（Try* 家族、UpdateMemberIcons、GetWeaponSlotPartMap、GetFloatOption、
> StartKillCamera、SetNormalNavigationConfig、OnConfirm、ExitTutorialPopUp/PopUp Phase 1）——见文末「round 24–27 更新」。
- ExitTutorialPopUp 0x1712280（1368B，大）；PopUp 0x172A560（1100B，大）。
- OnConfirm → FUN_1415B7250（100 行反编译）：`this+0x7f8` 的 0x78 字节 confirm-queue（count 0x800）pop → `HasSelectedRole(FName?)`
  → GetActiveCameraComponent → FindFunction(FName) → vtable[0x220](ProcessEvent, &bConfirm)；尾部 FUN_14183F980。
- StartKillCamera 0x15C55E0（大，timer/delegate 重）；SetNormalNavigationConfig 0x15C2570（785B）；ResetInputKey 0x16B1330（676B）；
  ResetGameUserSettings 0x16B0EE0；GetKeysOfInput 的 thunk 0x1834620 里逻辑内联（大）。
- GetWeaponSlotPartMap 0x15F4260（293B 反编译）；GetScreenPositionFromWorldLocation 0x175FB30；GetPayload → 0x1BB7FA0 是 TLS guard，真实
  逻辑内联在 thunk 0x11B80E0 里（大）。
- SetGameData → 0x1792BB0 → jmp 0x1418CC4D0（内部字符串/查表）。
- ExitRange 0x16C9DE0：读 this+0x20 → IsA 检查 → FUN_14166E250(lVar1, float, 0)。
- ReturnPrevious / InGameReturnPrevious → MainMenuLayout(0x190) 的 stacks：MenuStack 0x288 / InGameMenuStack 0x290 / PromptStack 0x298；
  active-widget 比较 0x140D9DB00 → 0x140D95C30（InGame）或 0x140DC6DF0（Return，对 MenuStack/PromptStack）。helper 语义待定。
- SaveOptions 0x16B1EB0：this+0x270（PBGameUserSettings）非空 → 虚表+0x270(0)（槽位未识别）。
- CheckNeedToSave 0x16C26C0：UPBOptions::HasAnyChanged 门控 → HoldEvent(0x260) = InHoldEvent → FUN_1418618D0 尾（同 FName 阻塞）。
- TrySave/TryBack/TryReset/UpdateMemberIcons：FindFunction(FName 全局) → vtable[0x220] ProcessEvent；FName 读不出（无 name pool dump）。
- BackLastFocus 0x16C1560：虚函数 + 焦点回调，复杂。
- UPBSoundManager 其余 TriggerEvent_* ：走共享 dispatcher 无独立本体，audio backend absent → record-only。
- UPBDamageNormalComponent 自己的 GetAirTightness/GetMaxAirTightness 占位（无 symbol 行，无 native 依据）。
- PCDeps 的 BP 占位（ChangeToSeeMesh 等）与 BP 子类 override（如 APBCharacter_BP_C::IsInCharacterLifeStatus）—— BP asset 缺失。

## round 24–27 更新（Agent Teams 整合后，2026-12-18 22:2x）

详见 `k2-estage-progress.md` 的 round 24–27 各节与 `RE/out/team/*.md` 报告。新增 **11 个**占位真实化（17 → 28）：

| 函数 | native / 要点 |
|---|---|
| TrySave / TryBack / TryReset / UpdateMemberIcons | FName 全局解出（`fname_global_map.tsv` 3071 条）：`K2_ShowSaveConfirmPage`/`K2_TryBack`/`K2_ShowResetConfirmPage`/`K2_UpdateMemberIcons`；`FindFunction`+null 安全 → `ProcessEvent`；新增 `UPBOptions::HasAnyChanged`；TrySave 有 dirty gate。UpdateMemberIcons 接收者 `GameEffect_BP_C` 未 recompile → 安全 no-op（smoke-only 子类验证 dispatch） |
| GetWeaponSlotPartMap | 0x15F4260：`WeaponSlotMap.Find(weapon)` → `TypePartMap` 拷贝；miss 空 map（0x1BAE710 是 TLS 假目标） |
| GetFloatOption | 0x1697650 → 0x175C640：`PBGameUserSettings` 的 39 字段 FName 链（`MouseSpeed` 等不在表内，原版也返 0） |
| StartKillCamera | 0x15C55E0（真体 500B，5 分片；`FUN_15c55e0.cpp` 0x15C57E0 起是别的函数）；flag 0x6B8/FTimerHandle 0x6C0（`bKillCameraStarted`/`KillCameraTimerHandle` 猜名）；回调 0x15A0050；`NotifyStartKillCamera`/`NotifyStopKillCamera` 加 UFUNCTION |
| SetNormalNavigationConfig | 0x15C2570：FNavigationConfig 8 条默认导航规则；`PBRecompApplyNormalNavRules` helper；`!FSlateApplication::IsInitialized()` guard |
| OnConfirm | 0x1415B7250：LIFO `TArray<FConfirmInfo>`（`ConfirmInfoQueue`@0x7F8）；`FConfirmInfo::Callback` = FScriptDelegate（不能 UPROPERTY）；尾 `NotifyOnConfirmMessageShowUp`（FindFunction+null）；PC/HUD 队列无 native producer |
| ExitTutorialPopUp / PopUp | Phase 1 数据面（`PromptEntries`/`InPromptOptionClick`/`bPromptShown`，manager=LP->GetSubsystem<PBMainMenuManager>()，option index 派发）；Phase 2 widget 侧 + Phase 3 回调动作未做（headless/Slate 边界） |

剩余 TODO(F)：`PBRecompNativeExt2.cpp` 26 个（截至 round 27）。未做的主要：CheckNeedToSave、ExitRange、ReturnPrevious/InGameReturnPrevious、
GetKeysOfInput、ResetInputKey、ResetGameUserSettings、SetFloatOption、SaveOptions、GetScreenPositionFromWorldLocation、GetPayload、
SetGameData、BackLastFocus、audio backend 一组、`UPBPromptManager` Phase 2/3、`UPBDamageNormalComponent` 两个、`GetBoolOption`/`GetEnumOption`（未声明）。
