# D→E 桥：K2 草稿的 SDK 类型映射编译（2026-12-17 深夜）

> 接 docs/k2/rewrite-summary.md。这一阶段的事：把「结构等价 C++ 草稿」按 Dumper-7 SDK 头文件
> 改成**能对着真 SDK 头编译**的 C++（MSVC cl 编译通过 .obj；还不是 UE 工程内编译）。

## 结果

**8 个有 SDK 类定义的 BP 类 · 59 个函数 · 全部函数 SDK 编译通过（exit 0）**

| 类 | 函数数 |
|---|---|
| PBGameState_Range_BP | 3 |
| PBPlayerController_Range_BP | 4 |
| KillerInfoShowDemo | 3 |
| PBGameMode_Menu_BP | 3 |
| PB_GameInstance | 3 |
| PBLocalPlayer_BP | 11 |
| PBGameState_Tutorials_BP | 29 |
| WaitingToRestartProgress | 3 |

这些是 31 个 bp_extract 类里**仅有**的 8 个在 Dumper-7 SDK 里有类定义的类（其余 23 个 SDK 没有）。
产物：`RE/out/k2cpp/sdk_compile_test_*.cpp` + `.obj`（19 个 .cpp / 19 个 .obj，`sdk_compile_test*` 共 38 个文件）。

编译命令（每个文件）：
```
call C:\BuildTools\VC\Auxiliary\Build\vcvars64.bat
cl /nologo /c /std:c++latest /EHsc /bigobj /Fo:<x>.obj <x>.cpp
```
必须 `/std:c++latest`（c++17 下 SDK Basic.hpp 用 std::invocable 会报不是 std 成员）。

## 映射规则（从 8 个类的手工映射归纳）

### 1) 局部变量类型 → 来自 `*_parameters.hpp` 的同名 `..._ExecuteUbergraph_...` / 函数参数结构体
例：`CallFunc_Create_ReturnValue` 是 `UUMG_WaterMark_C*`、`K2Node_CreateDelegate_OutputDelegate`
是 `TDelegate<void()>` 或 `TDelegate<void(FName)>`（按签名）、`FFormatArgumentData`、
`FPBModeRuleSetting`、`FTimerHandle`、`FPBCharacterDefinitionRow` …
注意：Dumper-7 的字段名/编号常与 k2disasm 的草稿名不同（`_2` vs `_1` 等）→ 以草稿名为准，
只借类型。函数签名参数名也可能不同（`bYES` vs `bYes`、`PossessedCharacterId` vs `PossessedCharacterID`）。

### 2) 持久帧变量（EX_LetValueOnPersistentFrame / letpersistent）
`*_parameters.hpp` 里对应 `..._ExecuteUbergraph_...` 结构体字段（`K2Node_Event_*` / `K2Node_CustomEvent_*`），
是 BP 的 persistent frame locals。
SDK 编译测试里用 **TU 级 static 全局变量**做替身（跨函数共享，单实例近似）：
e.g. `static float K2Node_Event_DeltaSeconds;`、`static FName K2Node_CustomEvent_InChangeToState_2;` …
真实语义应是 UberGraphFrame 指向的持久帧内存（E 阶段再还原）。

### 3) 函数调用 → SDK 类 (通过 `k2sdklookup.py` 按名字+签名查)
- `UKismetMathLibrary`：EqualEqual_IntInt, Subtract_IntInt, Percent_IntInt, SafeDivide,
  FMax, LessEqual_IntInt, Subtract_FloatFloat, Conv_IntToFloat, FInterpTo, EqualEqual_FloatFloat,
  NotEqual_ByteByte（`(uint8)` cast）, …
- `UKismetSystemLibrary`：IsValid, IsDedicatedServer, K2_SetTimerDelegate, …
- `UKismetTextLibrary`：Conv_StringToText, Format
- `UGameplayStatics`：GetPlayerController, GetPlayerControllerFromID, GetGameMode, GetGameState,
  GetAllActorsWithTag(…, &TArray<AActor*> OutActors)
- `UKismetArrayLibrary`：Array_Length / Array_IsValidIndex / Array_Get
- `USubsystemBlueprintLibrary`：GetLocalPlayerSubsystem → cast 到具体 subsystem 类
- `UKismetMaterialLibrary`：GetScalarParameterValue / SetScalarParameterValue（4 参版，需 collection）
  vs `UMaterialInstanceDynamic` 的 2 参实例方法 `SetScalarParameterValue(FName, float)`
- `UPBGameplayStatics`：GetModeRuleSetting
- `UWidgetBlueprintLibrary`：Create → `UWidgetBlueprintLibrary::Create(this, UXxx_C::StaticClass(), nullptr/owner)`
  返回值强转成具体 widget 类型
- `UFL_PlaySoundFunction_C`（static）：TriggerEventUISound / TriggerEvent_GameMusic /
  ClearAllSoundsAndVoices / StopCurrentBGMusic
- `UDataTableFunctionLibrary`：GetDataTableRowFromName(table, FName, (FTableRowBase*)&OutRow)
- `APBGameState` / `APlayerState` 上的成员：GetPlayerName(), GetRemainingTime(), GetCampID(),
  UpdateGameServerJoinability(), …（继承成员可直接 call）
- 成员函数：`PBAddWidgetToViewport((EWidgetContainerType)N, Z)`（枚举参数要显式 cast）,
  `SetVisibility`, `RemoveFromParent`, `AddToViewport`, `SetText`, `Fade`, `Set_Info`, `ClickButton`,
  `OnlyCloseConfirmPage`, `Get_Fader_Widget`, `StartShow`, `Init`, `UpdateMemberIcons`, …

### 4) 对象常量 `obj(XXX)`
- `obj(SomeClass)` → `USomeClass::StaticClass()`（放在 TSubclassOf 参数位置）
- `obj(DT_CharacterDefinition)` / `SkyColorMPC` / 其它 DataTable / 资源对象 → **SDK 头没有符号**
  → 用占位全局（`static UDataTable* DT_CharacterDefinition = nullptr;`）；
  E 阶段需按资产路径/运行时加载。
- `Default__WidgetBlueprintLibrary->Create(...)` / `Default__FL_PlaySoundFunction_C->…` 的
  CDO 调用 → SDK 静态方法直接调 `UWidgetBlueprintLibrary::Create` / `UFL_PlaySoundFunction_C::…`

### 5) 委托 / multicast（SDK 的 Dumper-7 精简类型没有方法）
- `d.BindUFunction(this, "Name")` → 自由模板 `BindUFunction(d, this, "Name")`（填 `BoundFunction.Object/*FunctionName` 字段的占位 proxy）
  （SDK 的 TDelegate<Sig> 只有 `FScriptDelegate BoundFunction`；FScriptDelegate = {FWeakObjectPtr Object{ObjectIndex,ObjectSerialNumber}; FName FunctionName}）
- `multicast.Add(x)` / `.Remove(x)` → `McAdd(mc, x)`（`mc.InvocationList.Add(x.BoundFunction)`）/ `McRemove(...)`（占位 no-op; 语义未还原）
- `dyncast<T>(x)` → 模板 `T* dyncast(U*)`（`(T*)p`）；`cast<47>(p)` → 模板 `bool cast<N>(T*){return p!=nullptr;}`

### 6) 其它转换
- `FName("…")` → SDK FName 无 string 构造 → `SDK_FName("…")` 占位（E 阶段用真 UE FName）
- FString 也无 const char* 赋值 → `FString()` 占位（ArgumentName 等）
- 文本字面量 `text localised " {Time}s" key <GUID> ns` → `FText()` 占位
- `K2Node_MakeArray_Array.Reset()` → `= TArray<FFormatArgumentData>()`（UC::TArray 无 Reset）
- `UKismetArrayLibrary::Array_Length/Array_IsValidIndex/Array_Get` 的 SDK 声明只有 TArray<int32>& 版 →
  参数 `(const TArray<int32>&)` 强转
- `K2Node_DynamicCast_AsPBGame_State` 类型：draft `PBGameState` → SDK `APBGameState`
  （`PBGameMode`→`APBGameMode`）
- switch(EntryPoint) + L_N labels：entry 值来自 stub 函数 `local final ExecuteUbergraph(int N)`
  （k2mem 坐标），需要给这些位置补 label。

### 7) SDK 头里缺的（占位）
- `K2_SetRoundEventTimerDelegate`（Tutorials ubergraph 用）→ 自写同名占位 stub 函数
- `PushExecutionFlow / PopExecutionFlow` → 空函数占位（动态执行流栈的 C++ 语义未建模）
- `McRemove` no-op；delegate proxy 只填字段不改行为（真正绑定需要引擎 FScriptDelegate 的语义）

## 工具
- `RE/out/k2sdklookup.py` — 给函数名，扫 SDK 头找所属类 + 声明（例如 EqualEqual_IntInt→UKismetMathLibrary，
  IsValid 有多个候选按签名挑 UKismetSystemLibrary）。半自动化的第一步。
- 手工映射脚本不是逐函数自动的：每个类都是按上述规则手写 + 编译器报错迭代。
- 编译产物见 `out/k2cpp/sdk_compile_test_*`。

## 诚实边界
- 这是**对着 Dumper-7 SDK 头的语法/类型编译通过**（.obj 出来了），不是「UE4.27 工程编译」
  （没有 UE 引擎源码树/工程，E 阶段尚未开始）。
- 若干占位（SDK_FName、FString()、FText()、delegate proxy、McRemove、Push/Pop、缺失 UFunction）
  语义未还原 → 不能当「运行行为一致」。
- 8 类之外（23 个 bp_extract 类）SDK 没类定义：得自己按字节码字段重建类声明。

## 下一步
1. 剩下 23 类：没有 SDK 类 → 自建最小类声明 / 或从 uasset 字段表生成。
2. 把上面的映射规则固化进 `k2sdkmap.py`（名字→SDK 类自动配 + 规则文本替换），减少手工。
3. E 阶段：真 UE4.27 工程/引擎源码里的编译器 + UHT 宏（UCLASS/UPROPERTY/UFUNCTION）。
