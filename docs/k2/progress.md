# E 阶段：K2 rewrite 进 UE4.27 工程（第一次真工程编译通过）

2026-12-17 22:46。接 `docs/k2/sdkcompile-summary.md`（8 类 / 59 函数对 Dumper SDK 头编译通过）。

## 环境（本轮实测）
- UE 4.27：`%UE427_ROOT%`（默认 `%ProgramFiles%\Epic Games\UE_4.27`；`Engine/Build/BatchFiles/Build.bat` 存在）
- 工程：`ue/ProjectBoundary.uproject`
  模块：`ProjectBoundary`（Engine, UMG, Slate, SlateCore, CommonUI, GameplayAbilities, Niagara, Json …）
  + `PBDataTable`。`PBGenerated.h`（412 KB，mod 工具自动生成）把 Dumper SDK 的原生类型
  转成 UCLASS：有 `APBPlayerState`、`APBGameState`、`UPBUserWidget`、`APBGameMode_Menu` …
  **只有 UPROPERTY 字段，没有方法 / UFUNCTION**（`GetRemainingTime` 等 = 0 命中）。
  APBPlayerState 在 PBGenerated 里基类是 AActor（SDK 里是 APlayerState）→ 生成器的简化，E 阶段要用时得补。
- 改动前先跑了一次 UBT：exit 0，`Target is up to date`（1.04 s）→ 管线本身可用。

## 第一个 E 移植：PBGameMode_Menu_BP
新增（在工程模块 `Source\ProjectBoundary\`）：
- `PBRecompGameModeMenuBP.h`
- `PBRecompGameModeMenuBP.cpp`

内容（来自 `out/k2cpp/sdk_compile_test_PBGameMode_Menu_BP_ubergraph.cpp` 的 SDK 类型版）：
```cpp
UCLASS()
class APBGameMode_Menu_BP_C : public APBGameMode_Menu
{
    GENERATED_BODY()
public:
    APBGameMode_Menu_BP_C();
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float SkyColor = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float SkyColorCache = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) UMaterialParameterCollection* SkyColorMPC = nullptr;
    UPROPERTY(Transient) float K2Node_Event_DeltaSeconds = 0;   // BP 持久帧变量 → 成员
    virtual void BeginPlay() override;     // BP ReceiveBeginPlay → BeginPlay 虚钩子
    virtual void Tick(float DeltaSeconds) override;  // BP ReceiveTick → Tick 虚钩子
    void ExecuteUbergraph_PBGameMode_Menu_BP(int32 EntryPoint);
};
```
- `BeginPlay()` → `Super::BeginPlay(); ExecuteUbergraph_PBGameMode_Menu_BP(312);`
- `Tick(DeltaSeconds)` → `Super::Tick(...); K2Node_Event_DeltaSeconds = DeltaSeconds; ExecuteUbergraph(...255);`
- 构造函数 `PrimaryActorTick.bCanEverTick = true;`
- ubergraph 身区：switch(EntryPoint) + labels（从 SDK 版直接搬）。

### E 阶段的改动点（和 SDK 版的差异）
1. **BP 事件不能用同名 C++ 函数重定义**：UE4.27 AActor 的 `ReceiveBeginPlay()/ReceiveTick(float)`
   是 `UFUNCTION(BlueprintImplementableEvent)`，protected 且**非 virtual** → 改用原生虚钩子
   `BeginPlay()` / `Tick(DeltaSeconds)`（UWidget 类同理用 `NativeConstruct/NativeTick`）。
2. 持久帧变量 `K2Node_Event_DeltaSeconds` → `UPROPERTY(Transient)` 成员。
3. `SDK_FName("…")` → `FName(TEXT("…"))`（真 UE FName 有 TCHAR* 构造）。
4. SDK 里 `UGameplayStatics::GetAllActorsWithTag(..., TArray<AActor*>* OutActors)` 的指针参数
   → 真 UE 是 `TArray<AActor*>& OutActors`（**传引用**，不取地址）。
5. `UKismetArrayLibrary::Array_IsValidIndex/Array_Get` 在真 UE 里同样是 `TArray<int32>&` 通配声明
   （custom thunk）→ C++ 里直接换成 `TArray` 自己的 `IsValidIndex(0)` / `operator[0]`（语义等价）。
6. `(EViewTargetBlendFunction)0` → `EViewTargetBlendFunction::VTBlend_Linear`。
7. `SkyColorMPC` 对象常量 → `UPROPERTY UMaterialParameterCollection* = nullptr`（资产未接）。
8. 加了一个 `if (PC != nullptr)` 守卫再调 `SetViewTargetWithBlend`（BP 原版没有；行为边界，要记）。

## 实测证据
```
Build.bat ProjectBoundaryEditor Win64 Development -Project=... -WaitMutex -FromMsBuild
exit=0
Parsing headers for ProjectBoundaryEditor
  Running UnrealHeaderTool ... (installed)
Reflection code generated for ProjectBoundaryEditor in 5.6643859 seconds
Building ProjectBoundaryEditor...
 [1/6] ProjectBoundary.init.gen.cpp
 [2/6] PBRecompGameModeMenuBP.gen.cpp
 [3/6] PBRecompGameModeMenuBP.cpp
 [4/6] UE4Editor-ProjectBoundary.lib
 [5/6] UE4Editor-ProjectBoundary.dll
 [6/6] ProjectBoundaryEditor.target
Total execution time: 42.56 seconds
```
产物：
- `Intermediate/Build/Win64/UE4Editor/Inc/ProjectBoundary/PBRecompGameModeMenuBP.gen.cpp` (8991 B)
  + `PBRecompGameModeMenuBP.generated.h` (4780 B) — UHT 生成了反射代码
- `Intermediate/Build/Win64/UE4Editor/Development/ProjectBoundary/PBRecompGameModeMenuBP.cpp.obj`
  （13.7 MB）+ `.gen.cpp.obj`
- `Binaries/Win64/UE4Editor-ProjectBoundary.dll` 重链接（6,345,728 B，22:46:52）

## 诚实边界
- 只是**编译通过**（UHT + MSVC + 链接）。**没有**在编辑器里加载/实例化这个类，没有运行时行为验证。
- `SkyColorMPC = nullptr`，资产没接 → 运行时 GetScalarParameterValue(nullptr, …) 没验证（可能不工作）。
- `BeginPlay/Tick` 是否真被引擎调用、入口值是否一致，都还没测。
- 只有 1 个类（3 个函数：ExecuteUbergraph + BeginPlay + Tick）。8 个 SDK 类中其余 7 个还没进 UE 工程。
- PBGenerated.h 的基类简化（APBPlayerState : AActor）等与 SDK 有差。

## 下一步
1. 继续把其余 7 个 SDK 类（KillerInfoShowDemo、WaitingToRestartProgress、PBGameState_Range_BP…）
   按同样方式进 `Source\ProjectBoundary\PBRecomp*.h/.cpp` 编译。
2. 补 PBGenerated 的缺口（方法/UFUNCTION、APBPlayerState 基类）或在自己的类里补。
3. F 阶段：进编辑器 / PIE 里实例化、验证事件是否触发、入口值、资源（SkyColorMPC 等资产引用）。


## 第二轮 E 移植：WaitingToRestartProgress（2026-12-17 23:0x）
新增 `Source\ProjectBoundary\PBRecompWaitingToRestartProgress.h/.cpp`：
`UCLASS() class UWaitingToRestartProgress_C : public UPBUserWidget`
- UPROPERTY: CountDownText(UTextBlock*), ProgressBar(UImage*), TheTimeOfWaitToRestart, InitTheTimeOfWaitToRestart, DestTime, RemainingTime
- 持久帧变量：`FGeometry K2Node_Event_MyGeometry; float K2Node_Event_InDeltaTime;`（普通成员）
- BP Construct → `NativeConstruct()` → ExecuteUbergraph(189)；BP Tick → `NativeTick(MyGeometry, InDeltaTime)` → 存变量 → 699
- 占位/近似：
  - native `UPBGameplayStatics::GetModeRuleSetting` 没重建 → `PBGetModeRuleSettingPlaceholder()`（返回默认 FPBModeRuleSetting）
  - `APBGameState::GetRemainingTime()`（未生成）→ 直接读 `APBGameState::RemainingTime` 字段
  - 本地化文本 → `FText::FromString(TEXT(" {Time}s"))`；ArgumentName `FString(TEXT("Time"))`；
    `EFormatArgumentType::Float`、`ETextGender::Masculine`；`TArray.Reset()` 用真 TArray 的 Reset()
- **构建中发现**：PBGenerated.h 里 `GENERATED_BODY()` 之后的字段是 class 默认 private → 编译报
  “APBGameState::RemainingTime 无法访问 private 成员”。
  修复：给 PBGenerated.h 每个 `GENERATED_BODY()` 后加 `public:`（1263 处），仅改访问权限、不改布局。
- 重建结果：exit 0，10 actions，Total 101.91 s（PBGenerated.gen.cpp 等因头文件改动重编）。
  产物：PBRecompWaitingToRestartProgress.gen.cpp + obj + DLL 重链接。


## 第三轮 E 移植：KillerInfoShowDemo（2026-12-17 23:0x）
新增：
- `PBRecompKillerInfoShowDemo.h/.cpp` — `UCLASS() UKillerInfoShowDemo_C : UPBUserWidget`
  UPROPERTY: MemberBGImage(UImage*), Num(UTextBlock*), RoleIcon(UImage*), UMG_STD_Text(UUMG_STD_Text_C*)
  `NativeConstruct()` → ExecuteUbergraph_KillerInfoShowDemo(10)；UpdateContent(APBPlayerState*)
- `PBRecompUMGSTDText.h/.cpp` — 最小 stub `UUMG_STD_Text_C : UPBUserWidget`，只声明
  `UpdateText(const FText&, bool)`（空实现占位；该 BP 类不在 31 类 rewrite 集里）
- UpdateContent 的 UE 版：`IsValid(KillerPlayerState)`（UE 全局）、`KillerPlayerState->GetPlayerName()`、
  `UKismetTextLibrary::Conv_StringToText`、`UMG_STD_Text->UpdateText(Text, false)`、
  `UDataTableFunctionLibrary::GetDataTableRowFromName(Table, RowName, OutRow)`（真 UE 是**引用**）、
  `RoleIcon->SetBrushFromSoftTexture(OutRow.Description.SmallTexture, false)`
- 对象常量 `DT_CharacterDefinition` → `static UDataTable* = nullptr` 占位

### PBGenerated.h 的两个修复（E 移植发现生成器缺口）
1. `class APBPlayerState : public AActor` → `: public APlayerState`（SDK 里是 APlayerState；改后才有
   `APlayerState::GetPlayerName()`）。编译通过（APlayerState 派生自 AActor，不影响其它引用）。
2. APBPlayerState 补了 `UPROPERTY FName PossessedCharacterId;`（SDK 有、生成器漏了）。

构建：exit 0，14 actions，106.77 s（PBGenerated.gen.cpp 等重编）。现在 UE 工程里有 3 个 BP 类：
PBGameMode_Menu_BP、WaitingToRestartProgress、KillerInfoShowDemo + 1 个 stub widget UMG_STD_Text_C。

### 诚实边界
- KillerInfoShowDemo：DT_CharacterDefinition=nullptr、UMG_STD_Text::UpdateText 是空占位 → 运行时行为未验证/不完整
- 仍只是编译级；没有实例化/运行时测试。


## 第四轮 E 移植：PBGameState_Range_BP（2026-12-17 23:0x）
新增：
- `PBRecompPBGameStateRangeBP.h/.cpp` — `UCLASS() APBGameState_Range_BP_C : APBGameState_Range`
  - UPROPERTY `UUMG_ShootingRangeWidget_C* ShootingRangeWidget`; 持久帧变量 `EEndPlayReason::Type K2Node_Event_EndPlayReason`
  - `BeginPlay()` → ExecuteUbergraph(99)；`EndPlay(EndPlayReason)` → 存变量 → ExecuteUbergraph(176)
  - ubergraph 身区：99 → UWidgetBlueprintLibrary::Create(this, UUMG_ShootingRangeWidget_C::StaticClass(), nullptr)
    → cast → 51 → PBAddWidgetToViewport(EWidgetContainerType::HUD, 0) → 181；176 → 10 → RemoveFromParent
- `PBRecompUMGShootingRangeWidget.h` — stub `UUMG_ShootingRangeWidget_C : UPBUserWidget`（空类）
- `PBRecompUserWidgetExt.cpp` — 补 native 方法实现 `UPBUserWidget::PBAddWidgetToViewport(ContainerType, ZOrder)`
  （占位：近似成 AddToViewport(ZOrder)，忽略 ContainerType）
- **PBGenerated.h patch**：给 UPBUserWidget 加回 `void PBAddWidgetToViewport(EWidgetContainerType, int32);` 声明
  （SDK 有、生成器漏方法）；EWidgetContainerType 枚举在 PBGenerated 里本来就有（HUD=0…）

构建：exit 0，18 actions，107.04 s。E 阶段已有 4 个 BP 类进 UE 工程：
PBGameMode_Menu_BP、WaitingToRestartProgress、KillerInfoShowDemo、PBGameState_Range_BP
(+ UMG_STD_Text_C、UMG_ShootingRangeWidget_C 两个 stub widget 类)。


## 第五轮 E 移植：PB_GameInstance（2026-12-17 23:03）
新增：
- `PBRecompPBGameInstance.h/.cpp` — `UCLASS() UPB_GameInstance_C : UPBGameInstance`
  - UPROPERTY `UUMG_WaterMark_C* WaterMarkWidget`
  - 函数：ExecuteUbergraph_PB_GameInstance、ReceiveInit()(→295)、WaterMarkValidityCheck()(→300)
  - ubergraph: 295→245: ReceiveInit() → IsDedicatedServer → 否→164: BindUFunction("WaterMarkValidityCheck")
    + K2_SetTimerDelegate(delegate,0.25f,true,0,0) → 10: GetPlayerController(0) →
    UWidgetBlueprintLibrary::Create(this, UUMG_WaterMark_C::StaticClass(), PC) → WaterMarkWidget →
    PBAddWidgetToViewport(EWidgetContainerType::Menu, 500) → 300
- `PBRecompUMGWaterMark.h` — stub `UUMG_WaterMark_C : UPBUserWidget`
- **真 UE delegate**：SDK 版的 TDelegate<void()> + BindUFunctionProxy 占位 → UE 版 `FTimerDynamicDelegate`
  + 真 `BindUFunction(this, FName(TEXT("WaterMarkValidityCheck")))`；
  `UKismetSystemLibrary::K2_SetTimerDelegate(FTimerDynamicDelegate, float, bool, float, float)` 真签名一致
- `(EWidgetContainerType)1` → `EWidgetContainerType::Menu`

构建：exit 0，7 actions，38.46 s。E 阶段 5 个 BP 类进 UE 工程（PBGameMode_Menu_BP、WaitingToRestartProgress、
KillerInfoShowDemo、PBGameState_Range_BP、PB_GameInstance）+ 3 个 stub widget 类（UMG_STD_Text_C、
UMG_ShootingRangeWidget_C、UMG_WaterMark_C）。
剩 3 个 SDK 类：PBPlayerController_Range_BP（基类 APlayerController_BP_C 不在 PBGenerated）、
PBLocalPlayer_BP、PBGameState_Tutorials_BP。


## 第六轮 E 移植：PBPlayerController_Range_BP（2026-12-17 23:1x）
新增：
- `PBRecompPBPlayerControllerRangeBP.h/.cpp` — `UCLASS() APBPlayerController_Range_BP_C : APlayerController_BP_C`
  UPROPERTY: FaderWidget(UBlackFader_C*), ShootingRangePanel(UUMG_ShootingRangeWidget_C*),
  SettingPanel(UUMG_CommonSetting_C*), HitTargetFeedbackForkWidget(UUMG_InGameUI_HitTargetFeedbackFork_C*), IsExitingRange
  函数：ExecuteUbergraph(entries 208/213), K2_InputKeyToExitRange(→213), K2_ToggleSettingPanel(→208),
  PBPlayerController_Range_BP_AutoGenFunc → SettingPanel->SetVisibility(ESlateVisibility::Collapsed)（=1）,
  UWidgetBlueprintLibrary::SetInputMode_GameOnly(this), bShowMouseCursor=false
  ubergraph: 10 → USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(this, UPBCustomizeUIManager_BP_C::StaticClass())
    → Cast → ExitRange(1.0f) → 248；82 → UFL_PlaySoundFunction_C::TriggerEventUISound(FName("UI_Switch_ToSetting"), this)
    → GetLocalPlayerSubsystem(..., UPBMainMenuManager_BP_C::StaticClass()) → Cast → PushInGameMenu(UUMG_CommonSetting_InRange_C::StaticClass())
    → 248；208 → 82；213 → if(!IsExitingRange) → 232: IsExitingRange=true → 10
- `PBRecompStubs.h/.cpp`（**8 个 stub 类**，PBPlayerController 依赖、不在 31 类集里）：
  APlayerController_BP_C : APBPlayerController；
  UBlackFader_C : UPBUserWidget (Fade)；
  UUMG_CommonSetting_C : UPBCommonSettingWidget；
  UUMG_CommonSetting_InRange_C : UPBCommonSettingWidget；
  UUMG_InGameUI_HitTargetFeedbackFork_C : UPBUserWidget；
  UPBCustomizeUIManager_BP_C : ULocalPlayerSubsystem (ExitRange)；
  UPBMainMenuManager_BP_C : ULocalPlayerSubsystem (PushInGameMenu(TSubclassOf<UCommonActivatableWidget>))；
  UFL_PlaySoundFunction_C : UBlueprintFunctionLibrary (static TriggerEventUISound)
  方法都是空实现占位。
### 修复（PBGenerated 生成器简化）
- `class APBPlayerController : public AActor` → `: public APlayerController`（SDK 里是 APlayerController）。
  否则 `SetInputMode_GameOnly(this)`/`GetLocalPlayerSubsystem(this,…)`（要 UObject*）都编不过，bShowMouseCursor 也没有。
- 首次编译错：PBRecompPBPlayerControllerRangeBP.h 忘了 include "PBRecompStubs.h"（基类 APlayerController_BP_C 的定义）。
### 构建
- 中途 tool call 被中断（无结果）→ 重跑 UBT，exit 0，4 actions，91.42 s（PBGenerated.gen.cpp 因基类改动重编），DLL 重链接。
### 诚实边界
- 8 个 stub 的方法全是空实现；USubsystemBlueprintLibrary::GetLocalPlayerSubsystem 可能返回 null，
  `->ExitRange`/`->PushInGameMenu` 没做 null 检查（BP 原样）→ 运行时未验证。
- `APBPlayerController` 基类一改，PBGenerated 里所有引用该类的其它生成代码也一起重编通过（编译级）。


## 第七轮 E 移植：PBLocalPlayer_BP（2026-12-17 23:1x）
新增 `PBRecompPBLocalPlayerBP.h/.cpp` — `UCLASS() UPBLocalPlayer_BP_C : UPBLocalPlayer`（PBGenerated 里基类是 UObject，
SDK 是 ULocalPlayer，暂未改），11 个函数全部：
- 9 个 stub：CustomEvent_0()(→1115)、K2_UpdateChatUIVisibility(ESlateVisibility)(→1065)、
  K2_GoToShowRoom/Range/MainMenu(float)(→991/917/843)、K2_MatchHasEnded(838)、K2_MatchHasStarted(833)、
  OnConfirmFromUI(bool bYES)(→809)、K2_SetConfirmPage(684)
- Get_Fader_Widget()：UWidgetBlueprintLibrary::Create(this, UBlackFader_C::StaticClass(), nullptr) →
  FaderWidget->PBAddWidgetToViewport(EWidgetContainerType::Loading, 0) → return FaderWidget
- ExecuteUbergraph（9 entries 684/809/833/838/843/917/991/1065/1115）
- 持久帧变量 4 个 float + bool bYes + ESlateVisibility → 成员
- **delegate**：SDK 的 TDelegate<void()/void(bool)> + proxy 占位 → UE 的 `FScriptDelegate` +
  真 `BindUFunction(this, FName(TEXT("OnConfirmFromUI")))`；`ConfirmPage->JustClose.Add(delegate)`

### 新增 stub/补丁
- `PBRecompStubs.h/.cpp`：`UCard_ConfirmPage_C : UPBCommonActivatableWidget`（Set_Info 8 参 + `TArray<FScriptDelegate> JustClose` 占位）、
  `UUMG_Chat_InMatching_C : UPBUserWidget`
- PBGenerated 的 UPBLocalPlayer 补：`UPROPERTY FConfirmInfo CurrentConfirmInfo;` + 方法声明
  `void OnlyCloseConfirmPage();` `void ClickButton(bool bClickConfirm);`
- `PBRecompLocalPlayerExt.cpp`：这两个 native 方法空实现占位
- EWidgetContainerType::InGameMenu(2) / Loading(5)

构建：exit 0，28 actions，116.76 s（PBGenerated 改动 → 大规模重编）。
E 阶段现 **7/8 个 SDK 类**进 UE 工程；只剩 `PBGameState_Tutorials_BP`（29 函数，最大）。
### 诚实边界
- UCard_ConfirmPage_C / UUMG_Chat_InMatching_C / UBlackFader_C 的 BP 逻辑都没重建（方法空占位）
- JustClose 用 TArray<FScriptDelegate> 近似（SDK 是 multicast delegate）；真实绑定/触发未验证
- UPBLocalPlayer 基类仍是 UObject（SDK=ULocalPlayer），运行时 GetWorld 相关可能不对


## 第八轮 E 移植：PBGameState_Tutorials_BP — 8/8 SDK 类全部进 UE4.27 工程（2026-12-17 23:23）
新增 `PBRecompPBGameStateTutorialsBP.h/.cpp` — `UCLASS() APBGameState_Tutorials_BP_C : APBGameState`
- 本地 UENUM `Enum_GameStateLastMusicTime` (0,1,2,3)（SDK 的 BP 用户枚举）
- UPROPERTY 成员：TopScoreBoardWidgetClass(UClass*), TopScoreBoardWidget(UPBTopScoreBoardWidget*),
  RoundResultWidget(UEffect_SubWinBoard_C*), CountDownWidget(UCountDown_C*), CurrentGameStateWidget(UPBUserWidget*),
  SelectStartSpotsViewWidget(UUserWidget*), FinishAnimationNameInRoundResultWidget(FName),
  SoundConfig(Enum_GameStateLastMusicTime), MatchResultWidget(UEffect_WinBoard_C*)
- 29 个函数全：ubergraph (18 entries, 135 条语句)，9 个 K2_* stubs，PlaySoundAtLast30s/60s/90s，
  ClientInit/CommonInit/CreateWidgets/ServerInit，IsLastRound(bool*) const，
  RemoveMatchState/ShowCurrentGameStateWidget/ShowCountDownWidget/ToggleGameEffectWidget，
  Prohibit_Players_from_Joining_the_Match，4 个 Remove*WhenStateChanged(FName)
  （ReceiveBeginPlay → BeginPlay override；ReceiveDestroyed → Destroyed override）
- delegate: ubergraph 的 8 个 delegate 变量 → FScriptDelegate（BindUFunction 真 UE），
  其中 K2Node_CreateDelegate_OutputDelegate_8 用于 K2_SetTimerDelegate → **FTimerDynamicDelegate**
- `StateHasChangedEvent` → PBGenerated 的 UPBGameplayEventManager 补字段 `TArray<FScriptDelegate> StateHasChangedEvent`
  （Add/Remove → TArray 方法；SDK 是 multicast delegate）
- PBGenerated 补：UPBWidget::UpdateMemberIcons() 声明、APBGameMode::UpdateGameServerJoinability(bool) 声明
  → `PBRecompNativeExt2.cpp` 空实现
- 新 stub 类：UCountDown_C, UEffect_SubWinBoard_C(Init(FName), StartShow()), UEffect_WinBoard_C
  （含 UFL_PlaySoundFunction_C 加 StopCurrentBGMusic/ClearAllSoundsAndVoices/TriggerEvent_GameMusic 静态方法）
- 占位 helper：PBGetModeRuleSettingTutorials（FPBModeRuleSetting 默认）、PushExecutionFlow/PopExecutionFlow、
  K2_SetRoundEventTimerDelegate(FScriptDelegate,...)
- 编译修：未用 label L_1412/L_2602（flow-stack 目标）删掉；删 SDK stubs 里 ReceiveBeginPlay/ReceiveDestroyed 旧定义；
  logic 里 delegate 声明 `TDelegate<void(FName)>` 漏替换 → FScriptDelegate

构建：首轮 exit 6（4 类错误），修后 exit 0，4 actions，27.60 s。
**E 阶段达成：8/8 个 SDK 覆盖类（59 函数）都在 `ue/` 的 UE4.27 Editor target 里编译通过。**

### 诚实边界（E 完成 = 编译级）
- 全部是编译通过；没有任何运行时/编辑器实例化验证（F 阶段尚未开始）。
- 大量 stub 空实现：UFL_PlaySoundFunction_C, UCard_ConfirmPage_C, UCountDown_C, UEffect_* 等；PBAddWidgetToViewport→AddToViewport 近似；
  PBGetModeRuleSetting 返回默认；Push/Pop/PBGetModeRuleSetting/K2_SetRoundEventTimerDelegate 都是占位；
  StateHasChangedEvent 是 TArray<FScriptDelegate> 近似（Add 添加，Remove 按相等移除）。
- PBGenerated.h 被我们改过：public:（1263 处）、APBPlayerState 基类+PossessedCharacterId、APBPlayerController 基类、
  APBPlayerState→APlayerState、UPBUserWidget::PBAddWidgetToViewport 声明、UPBLocalPlayer CurrentConfirmInfo/OnlyCloseConfirmPage/ClickButton、
  UPBGameplayEventManager::StateHasChangedEvent、UPBWidget::UpdateMemberIcons、APBGameMode::UpdateGameServerJoinability。
  这些是生成器的缺口，我们自己补回（不一定与真实引擎一致）。
- UPBLocalPlayer 基类仍是 UObject（SDK=ULocalPlayer），未修。


## F 起步：UE4Editor-Cmd 真跑 reflection smoke test（2026-12-17 23:25）
新增 `PBRecompSmokeCommandlet.h/.cpp`（`UPBRecompSmokeCommandlet : UCommandlet`）：
对 8 个移植类各做 `XXX::StaticClass()` → `GetDefaultObject()` → `NewObject<UObject>(GetTransientPackage(), C)`
→ `IsA(C)`，结果写 `ue/Saved/PBRecompSmoke.txt`。

执行：
```
UE4Editor-Cmd.exe ue\ProjectBoundary.uproject -run=PBRecompSmoke -stdout -unattended -nosplash -log
```
结果（Saved/PBRecompSmoke.txt，实测）：
```
OK   PBGameMode_Menu_BP : class=PBGameMode_Menu_BP_C cdo=Default__PBGameMode_Menu_BP_C instance=... isA=1 super=PBGameMode_Menu
OK   WaitingToRestartProgress : class=WaitingToRestartProgress_C ... super=PBUserWidget
OK   KillerInfoShowDemo : ... super=PBUserWidget
OK   PBGameState_Range_BP : ... super=PBGameState_Range
OK   PB_GameInstance : ... super=PBGameInstance
OK   PBPlayerController_Range_BP : ... super=PlayerController_BP_C
OK   PBLocalPlayer_BP : ... super=PBLocalPlayer
OK   PBGameState_Tutorials_BP : ... super=PBGameState
RESULT: 0 fail(s)
```
→ 8/8 UClass 反射注册成功、CDO 创建成功、NewObject 实例创建成功、IsA 为真。

注意：进程 exit code=1，不是 smoke 失败（RESULT 0 fail）；日志显示 `Failure - 1053 error(s)`
来自引擎启动时扫描 Content 的 `LogAssetRegistry: Error: ... has malformed tag`（既有的 mod 工程内容问题，与本次改动无关）。

### 诚实边界
- 只做了类加载/实例化 smoke：没有调用任何移植后的函数（NativeConstruct/Tick/事件/委托/资产绑定全未跑）。
- 这些类没有在世界里被 spawn，没有 GameMode/PlayerController 挂钩 → 「可启动、可进对局」(F) 还远。
- Content 里 1053 个 malformed tag 原因是既有的（资产来自 mod 实验），不是这轮引入。


## F 第二步：函数级调用 smoke（2026-12-17 23:3x）
扩展 `PBRecompSmokeCommandlet`：在新建实例上调用「无世界上下文也安全早退」的 ubergraph 入口：
- APBGameMode_Menu_BP_C::ExecuteUbergraph_PBGameMode_Menu_BP(255)
- UKillerInfoShowDemo_C::ExecuteUbergraph_KillerInfoShowDemo(10)；UpdateContent(nullptr)
- UPBLocalPlayer_BP_C::ExecuteUbergraph_PBLocalPlayer_BP(1115)；(838)
- UWaitingToRestartProgress_C::ExecuteUbergraph_WaitingToRestartProgress(189)；(699)
（这些路径走 EqualEqual_FloatFloat(0,0)→return / IsValid(null)→return / GetGameState→Cast(null)→return）
实测 Saved/PBRecompSmoke.txt 追加：
```
CALL OK PBGameMode_Menu_BP::ExecuteUbergraph(255)
CALL OK KillerInfoShowDemo::ExecuteUbergraph(10), UpdateContent(nullptr)
CALL OK PBLocalPlayer_BP::ExecuteUbergraph(1115), (838)
CALL OK WaitingToRestartProgress::ExecuteUbergraph(189), (699)
RESULT: 0 fail(s)
```
→ commandlet 进程没崩（cmd exit 1 仍是既有 Content malformed tag 的启动错误）。

### 未敢调用的入口（会崩/语义不对，原因）
- PBGameState_Range_BP 99/176：Create/RemoveFromParent 要世界/控件为空；会 nullptr 解引用
- PBPlayerController_Range_BP 208/213：GetLocalPlayerSubsystem 返回空后 `->ExitRange`/`->PushInGameMenu` 直接解引用
- PBGameState_Tutorials_BP 各入口：`PopExecutionFlow` 占位是空函数 → IsValid 失败后不会跳出，继续 null 解引用
- PB_GameInstance 295/300：ubergraph 245 行调用 ReceiveInit() → 会被我们 stub 的 ReceiveInit 再次 ExecuteUbergraph(295) → 递归
- 这些说明 PushExecutionFlow/PopExecutionFlow 的语义在 E 阶段是被占位掉的（真实的 BP flow 栈跳转没有还原）


## F 第三步：还原 PushExecutionFlow / PopExecutionFlow 的语义（2026-12-17 23:4x）
UE4.27 的 `UObject::execPushExecutionFlow` / `execPopExecutionFlow`（ScriptCore.cpp 2445-2469）：
- FlowStack 就是 `TArray<int32>` 偏移栈：Push 把 code offset 压栈继续执行；Pop 弹栈并 `Code = &Script[Offset]` 跳过去；
  空栈 → Error 日志后继续。
- BP ubergraph 入口先 `PushExecutionFlow(2602)` 再 ComputedJump(EntryPoint)；早退时 PopExecutionFlow 回到 2602。
  中间还有 `PushExecutionFlow(1412)`。

我们在 C++ 里建模（改 PBRecompPBGameStateTutorialsBP.cpp 的 ExecuteUbergraph）：
- `TArray<int32> FlowStack; int32 FlowPC = EntryPoint; FlowStack.Push(2602); goto Dispatch;`
  `Dispatch: switch (FlowPC) { …entries + case 1412: goto L_1412; case 2602: goto L_2602; default: return; }`
- `PushExecutionFlow(N)` → `FlowStack.Push(N);`
- `PopExecutionFlow();` → `if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }`
- 补回之前因「unused label」删掉的 `L_1412:`（Before EqualEqual_IntInt(CurrentRoundCount,0)）和 `L_2602:`（final return）
- 删掉原先空的 Push/Pop 占位函数
- 修正顺序：原 SDK 生成时把 switch 放在 Push(2602) 之前（错），现在先 Push 再 Dispatch。

**实测**（同轮）：在 PBRecompSmokeCommandlet 里加 Tutorials 的 6 个安全 entry 调用：
1140(ReceiveBeginPlay 路径), 2163(ReceiveDestroyed), 2164(K2_UpdateTeamMemberInfo), 2398/2449/2500(PlaySoundAtLast30s/60s/90s)
→ Saved/PBRecompSmoke.txt 追加 `CALL OK PBGameState_Tutorials_BP::ExecuteUbergraph(1140),(2163),(2164),(2398),(2449),(2500)`，
   commandlet 没崩，RESULT 0 fail；build exit 0。
（这些 path 里 IsValid(null)→Pop→回到 2602→return，正是 flow 语义修复才不崩。）


## F 第四步：Tutorials 更多 entry 的 trial（-trials opt-in）→ 撞到占位数据缺口（2026-12-17 23:35）
把 commandlet 的剩余 Tutorials entry trial 加成一个 opt-in 开关（`-trials` 才额外跑）：
entries 1000, 1256, 2112, 2236, 2251, 2353, 2368, 2383, 2551, 2587, 2592, 2597（每次 NewObject 新对象，逐条 Save 结果）。
- 实测：`1000` 通过（`TRIAL OK ... (1000)` 落盘），**1256 崩**。
- 崩溃日志：`Assertion failed: (Index >= 0) & (Index < ArrayNum)` → `Array index out of bounds: 0 from an array of size 0`
  callsite PBRecompSmokeCommandlet.cpp:104（TT->ExecuteUbergraph(E)）。原因：entry 1256 走到
  `CallFunc_GetModeRuleSetting_ReturnValue.RoundsRuleSetting[CurrentRoundCount]`，
  而我们的占位 `PBGetModeRuleSettingTutorials()` 返回默认 FPBModeRuleSetting（RoundsRuleSetting 是空数组）。
  → 不是 flow-stack 的问题，是 **native GetModeRuleSetting 未重建** 的占位数据缺口。
- 处置：trial 改成 `-trials` opt-in；**默认 smoke 重跑 RESULT 0 fail（恢复全绿）**。
- 下一步线索：要跑 Tutorials 的 1256+ 路径，得先有真正的 GetModeRuleSetting 数据（RoundsRuleSetting 非空）。


## F 第五步：Tutorials 每个 entry 逐进程 trial → 通过/崩 地图（2026-12-17 23:44）
新增 `-trialentry=N`（只跑一个新对象的一个 Tutorials entry，单独进程，崩了只丢那一条）。
逐条跑 12 个剩余 entry（UE4Editor-Cmd -run=PBRecompSmoke -trialentry=N）：
- **通过（TRIAL OK 落盘）**：1000, 2251, 2353, 2368, 2383, 2592 （exit=1，仍是既有 Content malformed 头的错）
- **崩（exit=3，空指针/越界，ubergraph 内）**：1256, 2112, 2236, 2551, 2587, 2597
原因归类（对照代码）：
- 1256：`RoundsRuleSetting[CurrentRoundCount]` → 占位 GetModeRuleSetting 返回空数组 → Array index out of bounds
- 2587：→ L_325 → `RoundResultWidget->RemoveFromParent()`（null）→ 0x0 AV
- 2597：→ L_888 → `MatchResultWidget->RemoveFromParent()`（null）→ 0x0 AV（日志确认 EXCEPTION_ACCESS_VIOLATION）
- 2112：ToggleGameEffectWidget(false) 后 IsDedicatedServer→L_586 → 创建/操作 widget 的链，null
- 2236：ShowCountDownWidget() → Create CountDown → PBAddWidgetToViewport（无世界）崩
- 2551：→ L_708 → Create WinBoard/操作，空指针
→ 结论：flow-stack 语义已 OK（之前崩溃的 1140/2163/2164 等已能过）；剩下崩的都是「无世界/空 widget / 占位数据」
  的 F 阶段运行时缺口，不是 ubergraph 逻辑本身。


## F 第六步：-world 模式 — 造真 UWorld + spawn GameState，之前崩的 widget 链现在过了（2026-12-17 23:47）
给 smoke 加 `-world` opt-in：按 AudioMixerCommandlet 的范例
`UWorld::CreateWorld(EWorldType::Game,true)` → `GEngine->CreateNewWorldContext(Game)` → `SetCurrentWorld(W)`
→ `FURL URL; W->InitializeActorsForPlay(URL)` → `W->SpawnActor<APBGameState_Tutorials_BP_C>()` → `W->BeginPlay()`
→ 调用 ubergraph 入口 → `GEngine->DestroyWorldContext(W); W->DestroyWorld(true);`

进展：
- 初次 -world：`WORLD spawned PBGameState_Tutorials_BP_C_0 world=Untitled` → BeginPlay 跑完（1140 路径）→ 2164 OK。
- 随后试 2236（ShowCountDownWidget → Create widget → PBAddWidgetToViewport → 绑定 delegate）→ 崩，callstack 落在
  `ShowCountDownWidget()`；异常地址 **0x30**，即 `PBGameplayEventManager == nullptr` 时访问 `StateHasChangedEvent` 字段。
  → 说明 widget Create / AddToViewport 在真 world 下已经能过。
- 修：world 模式里 spawn 后 `GS->PBGameplayEventManager = NewObject<UPBGameplayEventManager>(GS);` → 2236 OK。
- 再试原先无 world 时崩的 2112 / 2551 / 2587 / 2597 → **全部 OK**（在 world+eventmanager 之后）。
  最终的 world 模式输出：`WORLD ubergraph(2164) OK / (2236) OK / (2112) OK / (2551) OK / (2587) OK / (2597) OK`，
  `RESULT: 0 fail(s)`，cmd exit=1（仍是既有 Content malformed tag 的启动错）。

结论：F 阶段「无世界」的 widget 空指针缺口已经被一个真 UWorld + PBGameplayEventManager 填掉了。
剩：**1256** 仍会崩（`RoundsRuleSetting[CurrentRoundCount]`，占位 GetModeRuleSetting 返回空数组）。
检查：SDK 里 `APBGameMode::ModeRuleSetting`（protected,0x380）/ `UPBModeRule::ModeRuleSetting`（0x30）是真实数据源，
但 PBGenerated.h 只有 `struct FPBModeRuleSetting` 定义，**APBGameMode/UPBModeRule 的 ModeRuleSetting 字段没被生成**。
→ 下一步：补字段 + 让占位 GetModeRuleSetting 读 GameMode 的 ModeRuleSetting；再去跑 1256。


## F 第七步：恢复 APBGameMode::ModeRuleSetting 字段 + 占位 GetModeRuleSetting 读 GameMode/测试 fixture → 1256 过（2026-12-17 23:54）
- PBGenerated APBGameMode 补 `UPROPERTY FPBModeRuleSetting ModeRuleSetting;`（SDK: APBGameMode::ModeRuleSetting 0x380；生成器漏了字段）。
  同步更新 `ue/apply_pbgenerated_patches.py`（第 9 处）
- Tutorials.cpp 的 `PBGetModeRuleSettingTutorials` 改成：先从 `UGameplayStatics::GetGameMode(Context)` 的
  `APBGameMode::ModeRuleSetting` 读；没有 GameMode 时用一个**synthetic test fixture**
  `GPBRecompModeRuleSettingFixture`（只有 smoke commandlet 设置；明确不是游戏数据）。
- world 模式下在 2597 之后：设 fixture（RoundsRuleSetting.SetNum(1)；[0].RoundTime=120）→
  `ExecuteUbergraph_PBGameState_Tutorials_BP(1256)` → **OK**（`WORLD ubergraph(1256) OK (synthetic rule fixture)`）。
  → 之前 1256 的越界崩，现在在 fixture 下能过；真实数据仍未接线。
- 构建小波折：PBGenerated 改动触发的全量重编时 MSVC 报 C3859/C1076（PCH 内存不足）→ 用
  `Build.bat ... -MaxParallelActions=2` 重试 → exit 0（57.71 s）。以后大重编可用这个参数。
- 现在 `-world` 模式（world + spawn Tutorials GameState + PBGameplayEventManager + rule fixture）下：
  2164/2236/2112/2551/2587/2597/1256 全 OK，RESULT 0 fail。
- 仍 synthetic：fixture 的 RoundsRuleSetting 是我们造的（RoundTime=120）；真实 ModeRuleSetting 数据（ModeRule 资产/配置）尚未接。


## F 第八步：world 模式再验其它类：Range GameState 99/176、GameInstance 300 通过（2026-12-17 23:57）
- `-world` 模式里加：
  - `W->SpawnActor<APBGameState_Range_BP_C>()` → `ExecuteUbergraph_PBGameState_Range_BP(99)` → OK
    （走 UWidgetBlueprintLibrary::Create(this, UUMG_ShootingRangeWidget_C::StaticClass(), nullptr) →
      ShootingRangeWidget 赋值 → PBAddWidgetToViewport(HUD,0) → 181 return）
    → 再 `ExecuteUbergraph(176)` → L_10 `ShootingRangeWidget->RemoveFromParent()` → OK（此时非空，world 下 99 创建的）
  - `NewObject<UPB_GameInstance_C>()` → `ExecuteUbergraph_PB_GameInstance(300)` → OK（L_300 直接 return）
- 输出：`WORLD Range(99) OK / Range(176) OK / GameInstance(300) OK`，`RESULT: 0 fail(s)`。
- 未试：
  - PB_GameInstance 295：ubergraph L_245 的 `local final ReceiveInit()` 很可能调回本类 ReceiveInit 的 UFunction
    （UGameInstance::ReceiveInit 是 BlueprintImplementableEvent）→ 递归风险；没敢试。
  - PBPlayerController_Range_BP 213：world 里 PC->Player 为空 → `GetLocalPlayerSubsystem` 返回 null →
    下一步 `->ExitRange(1.0f)` 会 null 解引用（看 UE 的 USubsystemBlueprintLibrary::GetLocalPlayerSubsystem 实现确认）。
    需要给世界挂一个 LocalPlayer/GameInstance 才能试。


## F 第九步：UPBGameInstance 基类修正（UObject→UGameInstance）+ gi295 证实 ReceiveInit 递归（2026-12-18 00:06）
- SDK: `class UPBGameInstance : public UGameInstance`；PBGenerated 里被生成成 `: public UObject` → 改成 UGameInstance
  （PBGenerated 已 include Engine/GameInstance.h，无编译问题）。同步更新 `apply_pbgenerated_patches.py`（第 10 处）。
- commandlet：`W->SetGameInstance(GI)`（GI = NewObject<UPB_GameInstance_C>），`-world` 回归跑 → RESULT 0 fail。
- 新增 `-gi295` opt-in：`GI->ExecuteUbergraph_PB_GameInstance(295)` → **EXCEPTION_STACK_OVERFLOW**，
  callstack 反复 `UPB_GameInstance_C::ExecuteUbergraph_PB_GameInstance()` @ PBRecompPBGameInstance.cpp:51 / :29。
  → 证实 `local final ReceiveInit()` 在我们的直译里递归：我们的 `ReceiveInit()` 又 ExecuteUbergraph(295) →
  L_245 → ReceiveInit() → ... 无限。
  真实 BP 语义（UGameInstance::ReceiveInit 是 BlueprintImplementableEvent；BP override 与 parent 调用的区别）
  还没搞清 —— 疑似这里应当走 parent/基类事件而不是本类 stub。**保持未修**，295 仍然是唯一走不通的 GameInstance entry。
  (300 已通过。)


## F 第十步（试后回退）：UPBLocalPlayer 基类 UObject→ULocalPlayer 引起 smoke 回归 → 回退（2026-12-18 00:1x）
- 想把 PBGenerated 的 `UPBLocalPlayer : UObject` 改成 SDK 的 `ULocalPlayer`（并加 -lp 试 Get_Fader_Widget）。
- 构建 OK，但 `-world` 回归跑 → **崩**：callstack 在 smoke 的 Check lambda 第 51 行
  （`NewObject<UObject>(TransientPackage, PBLocalPlayer_BP_C)`）→ ULocalPlayer 子类需要 player/ViewportClient 上下文，
  在 TransientPackage 下 NewObject 直接崩。UDemoPlayer 的 GetWorld() 也只能经 ViewportClient（null→null）。
- 处置：**回退**（UPBLocalPlayer 基类改回 UObject；删掉 -lp 试验块）→ 重建 → `-world` 回到 RESULT 0 fail。
- 结论：ULocalPlayer 这条路要先有 GameViewportClient/LocalPlayer 上下文才行；今天先不动。


## F 第十一步：开始填 stub —— BlackFader 完整还原并替换 stub（2026-12-18 12:0x）
- 从 pakchunk0 用 repak（`get` + AES key）解出 9 个 widget BP 资产（Card_ConfirmPage, UMG_WaterMark,
  UMG_STD_Text, UMG_Chat_InMatching, UMG_CommonSetting_InRange, Effect_SubWinBoard, Effect_WinBoard,
  BlackFader, UMG_CommonSetting）到 bp_extract。
  （注意：pakindex.py 的 entries() 对部分文件 entry 索引漂移（12B 记录错位），改用 repak 稳定。）
- BlackFader（ Maps/TrainingStage/BlackFader ）字节码全部还原（8 函数 + ubergraph 13 语句）：
  - Fade(speed)：SetVisibility(Visible) + PlayAnimation(FadeOut, 0, 1, Forward, speed, false)
  - Fade_In：PlayAnimationTimeRange(FadeIn, 0→1)；Fade_Out：PlayAnimation(FadeOut, 1.0)
  - ubergraph：Construct(102)→BindToAnimationFinished(FadeOut→CustomEvent_1)；
    CustomEvent_1(163)→SetVisibility(Hidden)+PrintString("close fader")（映射为 UE_LOG Verbose）；
    PreConstruct(97)/Tick(158) 空分支。entry→label 恰好 +4 偏移（97/102/158/163 → 93/98/154/159）。
- 新增 `PBRecompBlackFader.h/.cpp`（真实现，替换 PBRecompStubs 里的空壳）；FadeIn/FadeOut 动画为
  UPROPERTY（BP 里是 widget 的子对象动画，C++ 移植后为 null，调用处加了 null 保护并注明）；
  CustomEvent_1 标 UFUNCTION（BindUFunction 需要）。
- smoke：`-world` 里 `UWidgetBlueprintLibrary::Create(W, UBlackFader_C::StaticClass(), nullptr)` 创建成功，
  调 Fade(1.0f)/Fade_In/Fade_Out/CustomEvent_0 → 全 OK（动画 null 走保护），RESULT 0 fail。
  （Create 用 GI 做 context 会返回 null，用 UWorld 做 context 正常。）
- 这是第一个从「空壳 stub」变成「真实现」的被调用类；同法可继续：UMG_STD_Text（6KB，最小）、
  CountDown、Card_ConfirmPage、Effect_*、UMG_WaterMark、UMG_CommonSetting(_InRange)、UMG_Chat_InMatching。


## F 第十二步：UMG_STD_Text 完整还原并替换 stub（2026-12-18 12:2x）
- 字节码全还原（5 函数 + ubergraph 9 语句）：
  - UpdateText(InText, ForceUpperCase)：`TextContent = ForceUpperCase ? TextToUpper(InText) : InText; TextMain->SetText(TextContent)`（switch-select 两分支）
  - UpdateFont(InFontInfo, Justification)：TextMain->SetFont + SetJustification
  - UpdateShadow(InShadowOffset, InShadowColorAndOpacity)：TextMain->SetShadowOffset + SetShadowColorAndOpacity
  - ubergraph(10, PreConstruct 进)：按序 UpdateFont → UpdateText → RetainerText->SetRetainRendering(FX_RenderAsLabelWithHollowText) + SetEffectMaterial(HollowLableMat) → UpdateShadow
  - 成员（SDK 布局）：TextMain(UTextBlock*), RetainerText(URetainerBox*), TextContent(FText), FX_ForceUpperCase, InFontInfo(FSlateFontInfo), FX_RenderAsLabelWithHollowText, HollowLableMat(UMaterialInterface*), TextJustify(ETextJustify), ShadowOffset(FVector2D), ShadowColor(FLinearColor)
- `PBRecompUMGSTDText.h/.cpp` 从最小 stub 扩成真实现（NativePreConstruct→ubergraph(10)）；
  UHT 坑：ETextJustify::Type 不能直接做 UPROPERTY → TEnumAsByte；
  引擎差异：UTextBlock::SetText 按值、SetShadowColorAndOpacity 直接吃 FLinearColor。
- 连带修正：KillerInfoShowDemo::UpdateContent 里的 `UMG_STD_Text->UpdateText(...)` 加 null 保护
  （BP 保证它是编译好的子控件；C++ 移植后为 null —— 空壳时代 this=null 也不崩，真实现必须保护）。
- smoke 实测：
  - UpdateContent(nullptr) → IsValid 早退（content-has-value=0，符合字节码语义）
  - 直接 `UpdateText(NSLOCTEXT(...,"killer name"), true)` → **has-value=1 upper-ok=1**（TextToUpper 真跑）
  - build exit 0，RESULT 0 fail


## F 第十三步：UMG_Chat_InMatching 完整还原并替换 stub（2026-12-18 12:1x）
- 字节码全还原（3 函数 + ubergraph 18 语句）：
  - Construct(188)：GetPlayerController(0) → Cast<APBPlayerController> → BindUFunction("OnStateNameChange")
    → 加进 PC 的 OnStateNameChange multicast
  - OnStateNameChange(StateName)：存持久帧变量 → ubergraph(10)
  - ubergraph(10)：StateName == "InGameMenu" || "RoleSelection" → SetVisibility(Collapsed=1)；
    否则 → SetVisibility(SelfHitTestInvisible=4)
- PBGenerated 补丁第 11 处：APBPlayerController 加 `TArray<FScriptDelegate> OnStateNameChange`
  （SDK: TMulticastInlineDelegate<void(FName)> 0x760，生成器漏字段；Add/Remove 用 TArray 近似）；
  apply_pbgenerated_patches.py 同步更新。
- `PBRecompUMGChatInMatching.h/.cpp` 替换 PBRecompStubs 空壳；OnStateNameChange 标 UFUNCTION（BindUFunction 需要）。
- **行为级 smoke 实测**（world 内真实创建 + 调用）：
  `OnStateNameChange("InGameMenu") → GetVisibility()==1 (Collapsed)`；
  `OnStateNameChange("Other") → ==4 (SelfHitTestInvisible)` —— 与字节码语义一致；RESULT 0 fail。
- 这是第一个有「行为级」断言的移植类（不只是不崩，而是验证可见性真的按语义切换）。
- Card_ConfirmPage 已扫描（214 语句/20 函数/ubergraph 105 条 + 11 处 k2cpp conv-err + 依赖未解的
  ConfirmPageButton_C），是下一个中型块，记录后按先小后大继续。


## F 第十四步：k2cpp 嵌套 context 修复 + ConfirmPage 全家桶侦察（2026-12-18 12:2x）
- **k2cpp.conv_stmt 修复**：Card_ConfirmPage 暴露的 11 处嵌套 context 转换失败，根因是
  `context(context(A,+9,M1) → M1, +19, <nopath>) → final Call(...)` 双层（甚至 obj 是 switch 的三层）结构。
  新增 `flatten_nested_ctx`（从右往左找最内层、原位替换）：
  - `context(A,+N,M) → final Call(...)` ⇒ `A->M->Call(...)`
  - `context(A,+N,M) → M`（注解尾巴）⇒ `A->M`
  - `context(OBJ) → final Call(...)`（单参/member 已消解）⇒ `OBJ->Call(...)`
  - 中间注解段（bare member + owner 注释）丢弃；最后一个含 `(` 的段才算调用
  实测：`context(context(ConfirmPageButton_Yes,+9,SubButton) → SubButton, +19, <nopath>) → final SetUserFocus(PC)`
  ⇒ `ConfirmPageButton_Yes->SubButton->SetUserFocus(PC);` ✓
  修复后 ConfirmPage 草稿 236 行仅剩 4 处非自动转换（1 处 switch-as-obj 三层嵌套 → C++ 手写 if/else；
  3 处 `/*TODO*/ ReturnValue;` → EX_Return 表达式合并，移植时人工处理）。`tools/k2cpp.py` 已同步仓库。
- **ConfirmPage 全家桶侦察**（下一个移植单元）：
  - ConfirmPageButton_C 已解出（14.5KB/17KB）：97 语句 ubergraph（OnRegistedButtonClicked.Broadcast、
    子控件 SetColorAndOpacity/SetRenderOpacity、IsFocus、FInterpTo(BracketsDivideSize…)）+ SetBottonText/
    SetText/SetColor/Designer_* 等函数；子控件 BackgroundImage/BracketsBox/TextBox/BracketsDivide/SubButton/Botton…
  - Card_ConfirmPage_C：214 语句（ubergraph 105：HasMadeDesicision/LastFocusToYes/FocusToYes、
    PlayAnimation(Focus_True/Focus_False)、Set_Info 14 语句、Confirm(8)、GamepadBackKey(8)、
    BndEvt_* 按钮事件、Delay(latent)、FL_PlaySoundFunction 调用）
  - 依赖动画/颜色成员较多 → 移植时要 UPROPERTY + null 保护（同 BlackFader 模式）
- 这轮（round 2）产出：工具链修复 + 侦察 + 草稿落库（docs/archive/confirm-draft.txt）；下一轮开始 ConfirmPage 全家桶移植。


## F 第十五步：ConfirmPage 全家桶移植 —— Card_ConfirmPage + ConfirmPageButton 真实现（2026-12-18 12:3x）
- 解出 ConfirmPageButton_C（Button 目录），字节码全还原：Card ubergraph 105 语句 / Button ubergraph 97 语句
  （flow-stack：Button Push(2692)/Card Push(2673) 锚点 + 卡片 Push(66)/Push(1412 类似) 与 Button 三连 Push(2167/1716/966) 样式级联）。
- 新增真类：
  - `PBRecompConfirmPageButton.h/.cpp`：97 语句 ubergraph（entries 94/288/484/909/2209/2295/2368/2392/2412/2432/2529/2549/2584/2619
    + 流目标 966/1716/2167/2692）、7 个 BP dispatcher（DECLARE_DYNAMIC_MULTICAST_DELEGATE，Broadcast 原生支持）、
    SetColor/SetText/SetBottonText/Designer_OnFocus|Unfocus、Tick FInterpTo 插值（BracketsDivideSize/ActiveShadowOpacity）、
    PreConstruct 样式级联（括号/文字字体与颜色）、子控件 null 保护
  - `PBRecompCardConfirmPage.h/.cpp`：105 语句 ubergraph（flow-stack + 26 个 label，按「entry 落入哪条语句区间」定位）、
    Set_Info（14 语句：标题/描述/按钮文字/Ret(bool) 重绑/Designer_OnlyYes/FocusToYes/bShouldHandleFocus）、
    Confirm（HasMadeDesicision→ShowOut→Ret(bool).Broadcast(bYes)）、GamepadBackKey（JustClose.Broadcast+音效+Handled）、
    Yes/No 点击与焦点事件（BndEvt 等价：NativeConstruct 里 AddDynamic 订阅按钮 dispatcher）、
    ShowIn/ShowOut/SetCustomFocus、OnRemovedFromFocusPath（Delay latent 近似为立即继续）、
    Ret(bool)/JustClose 用 TArray<FScriptDelegate> 近似 + ProcessDelegate 广播
  - 新 stub：UUI_MenuTitle_Small_C(SetTitle)
- 连带：PBLocalPlayer::OnConfirmFromUI 标 UFUNCTION（BindUFunction 需要）；PBRecompStubs 里 UCard_ConfirmPage_C 空壳删除。
- **端到端行为 smoke 实测**（world 内）：
  `Set_Info(..., delegate→PBLocalPlayer::OnConfirmFromUI) → Confirm(true)`
  ⇒ 回调真到达：`callback-bYes=1 (want 1)`（Card→FScriptDelegate→PBLocalPlayer UFUNCTION 全链路）；
  窗体隐藏：`visibility=1 (Collapsed)` ✓。RESULT 0 fail。
- **过程中抓到并修正一个枚举映射错误**：SDK 的 ESlateVisibility 是 0=Visible/1=Collapsed/2=Hidden，
  ubergraph 里 SetVisibility(0)/(1) 最初被错写成 SelfHitTestInvisible/Hidden，行为 smoke 抓出后修正。
- 卡片 ubergraph 尾部（2653 之后）因 k2mem 分析器 +4 越界截断 —— 尾部 flow 目标 2663/2668/2673 按 +20 偏移
  对到 2643(goto L_2339=refocus)/2648(goto L_1143=hide)/2653(return)（经验证语义自洽）。
- Delay(0.0) latent 近似为立即继续（真实挂起-恢复跨帧语义未还原，记录在案）。


## F 第十六步：UMG_CommonSetting_InRange 真实现（PCR PushInGameMenu 的目标页）（2026-12-18 12:5x）
- 字节码全还原（19 函数，ubergraph 23 语句无 flow-stack）：
  - BP_OnActivated(205)→L_15：UMG_SettingBase→SetVisibility(1) + UMG_SettingBase_3→InitializeSwitcher + RestoreFocus
    + SetGameData(this, GetDisplayName, GetDisplayName)
  - K2_HandleSave(361)/ResetThisPage(320)/HandleExit(251：BindUFunction("ReturnPrevious") + CheckNeedToSave)/
    K2_RestoreFocus(210：UMG_SettingBase_3→RestoreFocus)；PreConstruct(10)/Construct(195) 空分支
  - ReturnPrevious(9)：GetLocalPlayerSubsystem(this, PBMainMenuManager)→InGameReturnPrevious(this)
    → SetInputMode_GameOnly → bShowMouseCursor=false（conv-err 那条 = PC 成员写入，已按语义还原）
  - ShowWidget/RestoreFocus(13)/IsMainMenu(10)/OnShowControllerButtonSetting/BP_GetDesiredFocusTarget 等
- PBGenerated 补丁（patch 脚本 #0/#12/#13/#14/#15）：
  - CommonActivatableWidgetSwitcher.h include；UPBAdvancedSwitcher 基类 UObject→UCommonActivatableWidgetSwitcher
  - UPBMainMenuManager 基类 UObject→ULocalPlayerSubsystem + InGameReturnPrevious(UCommonActivatableWidget*) 声明
  - UPBSystemLibrary::SetGameData(UObject*, FString Key, FString Value) 声明
  - 占位实现：SetGameData 无操作（数据不落盘）、InGameReturnPrevious 无操作（导航返回未还原）、
    CheckNeedToSave 丢弃保存回调 —— 都注明 TODO(E)
- 新 stub：UUMG_SettingBase_C(MainSwitcher UPBAdvancedSwitcher* + 5 方法占位)、UUMG_SettingPageBase_C(FocusOptionWidget)
- `PBRecompUMGCommonSettingInRange.h/.cpp` 替换 PBRecompStubs 空壳；PCR 的 PushInGameMenu 引用改到真类。
- **行为 smoke 实测**：`OnShowControllerButtonSetting(true)→visibility 1 (Collapsed)、(false)→0 (Visible)` ✓；
  `BP_OnActivated()` 全链（含 stub SettingBase）不崩 ✓。RESULT 0 fail。
- UMG_WaterMark 扫描：无逻辑字节码（纯布局 widget）→ 现有空壳即忠实，无需移植（记录在案）。
- CountDown_C 侦察：148 语句 ubergraph（比赛状态/计分板/VS 动画，依赖 GetAllActorsOfClass/MatchState/IsInPlayerLifeStatus），
  是下一个大块，留待后续轮次。


## F 第十七步：UMG_CommonSetting 真实现（主菜单设置页，37 语句 ubergraph）（2026-12-18 13:1x）
- 字节码全还原（19 函数）：Construct(10) 解绑/重绑 UMG_SettingBase_3 的 OnShowControllerButtonSettingEvent /
  OnTryBackEvent 两个 multicast（绑 OnShowControllerButtonSetting / BackToPreviousPage）；
  BP_OnActivated(356)→InitializeSwitcher→RestoreFocus(327)；HandleSave(663→271 TrySave)；
  HandleResetThisPage(622 CallNotifyShowReset)；HandleExit(553 CheckNeedToSave(ReturnPrevious))；
  K2_RestoreFocus(397/351 两份 override，C++ 合为一个→397，351 空壳版丢失如实记录)；
  OnRemovedFromFocusPath(438)：FocusEvent.Cause≠0 → RestoreFocus；
  ReturnPrevious(5)：BindUFunction("ReturnToPreviousEvent") + K2_SetTimerDelegate(0.2s)（真 UE 定时器）；
  ReturnToPreviousEvent(7)：MainMenuManager.ReturnPrevious + InGameReturnPrevious（stub）；
  OnKeyDown(8)：PBOptions "Back" 键检查但从不置 Handled → C++ 直接 return Unhandled（BP 语义如此）；
  InitButtonTips：非主菜单 → SetVisibility(1)
- **commonsetting 的 removemulticast/addmulticast（context 包装）在 C++ 里用 stub 的
  `TArray<FScriptDelegate>` multicast Remove/Add 还原**（Card 同款近似）
- PBGenerated 补丁 #15 扩展：UPBMainMenuManager 加 ReturnPrevious(UCommonActivatableWidget*) 声明（占位实现）
- stub 扩展：UUMG_SettingBase_C 加 SettingSwitcher + OnShowControllerButtonSettingEvent/OnTryBackEvent
  （TArray<FScriptDelegate> 近似）+ TrySave；UUMG_SettingPageBase_C 加 InitializeFocus()
- **行为 smoke 实测**：`BP_OnActivated / K2_HandleSave / K2_HandleExit / ReturnPrevious(定时器挂接)` 全链不崩，
  RESULT 0 fail。


## F 第十八步：Effect_WinBoard 真实现（Tutorials 结算面板，111 语句 ubergraph）（2026-12-18 13:2x）
- 字节码全还原（111 语句，手写转写自完整 dump）：
  - Construct(1307) 级联：Push(15)→SetGameData(显示名)、Push(2499)→队徽选择(GetTeamID)+结算音乐、
    Push(1282)→默认 IsSelfWin=0 → 比分/队名文本
  - Push(2067)→按 GetTeamNum 选 Ally/Enemy 比分（GetTeamMatchScores[0]/[1] 或反）
  - L_74：PlayAnimationForward(Summary) → GetOwningPlayer→PlayerState → GetMatchResult → Push(537)/Push(318)
  - 318：按 IsSelfWin(0/1/2) 绑 MatchWon/MatchLost/MatchDraw 音效到 Win/Lose/Draw 动画 started
  - 537：Summary finished → WinOrLost；755：反向播对应动画
  - 2906：TriggerEvent_GameMusic(ResultSoundName)
- 新增 `PBRecompNativeGetters.h`：占位 native getter（PBGetMatchResult/GetTeamEnum/GetTeamNum/GetTeamID/
  GetTeamMatchScores——真实 native 逻辑未重建，TeamNum/TeamID 用 MyCampID 字段近似，MatchResult 恒 0(胜)，注明 TODO(E)）
- `PBRecompEffectWinBoard.h/.cpp` 替换 stubs 空壳；全部子控件/动画调用加 null 保护（C++ 无控件树）
- StringTable 文案 → FText::FromStringTable(FName("/Game/...Match.Match"), "System_Match_ForceX.Title") 真引擎 API
- 过程工具产物：gen_winboard_v2.py 生成器（语句表→C++），后因多层转义问题改为手写转写（生成器保留在 out/ 备查）
- 构建 exit 0；world smoke RESULT 0 fail（Tutorials 2164 路径会 Create 本类并 AddToViewport → NativeConstruct
  → Construct 级联全走通不崩）。


## F 第十九步：Effect_SubWinBoard 真实现（回合结算面板，144+92 语句）（2026-12-18 13:3x）
- 字节码全还原（ ubergraph 144 语句 + StartShow 92 语句，手写转写）：
  - ubergraph 主体（Init 链后）：GetLastRoundResult(0/1/2)→RoundWon/Lost/Draw 三分支
    （各自：音效 + Result_AllyWin/EnemyWin/Draw 动画 + RoundsRuleSetting.Num()==1 单轮无编号文案 /
    多轮 RoundNum+1 编号文案，Format(text table InRace…) 真引擎调用）→ Finish_WIthScore reverse +
    UnbindAll + IsExchangeTeam 时绑 ChangeTeam → Finish_Normal 播放 + 绑 PlayResult_OP_SKM →
    Delay(0.5s) latent 近似立即继续 → ShowBlackBG → Stop 全动画级联
  - StartShow(92)：GS/PS 校验 → GetTeamEnum 队名（StringTable）→ RoundNum=CurrentRoundCount →
    Ally/Enemy_Score SetText → GetLastRoundResult().bFinalRound → IsExchangeTeam →
    Finish 动画名 switch（非 WithScore/Normal → 打印 + PlayFinish_OP_SKM + RoundNum + PlayFinish_FC_TDM）→
    GetTeamID → 队徽 → GetTeamNum → GetCurrentTeamRoundScores 比分 → 队名 SetText
- 占位 native getter（NativeGetters.h / cpp 内 static，均注明 TODO(E)）：
  - PBGetLastRoundResultSub(PS) → FPBRecompRoundResult{Result=0(胜), bFinalRound=false}
    （真实 APBPlayerState::GetLastRoundResult 未重建；Dumper 的 FPBRoundResult 是 Pad-only 结构）
  - PBGetCurrentTeamRoundScores(GS) → GS TeamRoundScores 字段近似
  - PBGetModeRuleSettingSub → 默认 FPBModeRuleSetting
- ubergraph 尾区（4105..4348）在字节码分析中被截断：相关 entry（SequenceEvent/PlayResult_OP_SKM/
  PlayFinish_OP_SKM/ResultPause/PlayFinish_FC_TDM/Pause_Exchange/AnimEvent/ChangeTeam）
  路由到空分支 L_4316_empty 并注明；Init(3944) 尾部按 BP 语义显式链接到结果序列（L_15），已注明推断。
- 连带：PBRecompStubs 里 UEffect_SubWinBoard_C 空壳与占位实现删除；Tutorials cpp 引用真类头。
- 构建 exit 0；world smoke RESULT 0 fail（Tutorials 2164 路径 Create + Init(FinishAnimationName) 全链不崩）。


## F 第二十步：CountDown_C 真实现（倒计时/VS/指挥官语音，148+40+28 语句）（2026-12-18 13:4x）
- 字节码全还原（ ubergraph 148 语句 + ShowVS 28 + CommanderSoundEvent ~40 + EventVSUpdate/Tick stubs→3951/3956）：
  - 主循环区：NewAnimation 播放 + TimeLine 重置 + 游戏 mode 音效分支（skirmish+SelectRole / domination+WaitingToStart
    → WaitTime≤5 用 Final 音效；GS DisplayName/MatchState 判定——MatchState 用 AGameState::GetMatchState()（引擎
    MatchState 成员是 protected，PBGenerated 补丁 #-1：APBGameState 基类 AActor→AGameState + GameState.h include））
  - PBCharacter 遍历循环（GetAllActorsOfClass(PBCharacter) → PlayerState → IsInPlayerLifeStatus(2) 占位 false →
    队伍计数 Temp/My/Other）→ 计数变更提交 → ShowVS()/VS 隐藏 → TimeLine 累加 → 倒计时文本更新
    （WaitTime≠GetRemainingTime 时刷新；GetRemainingTime 占位读 RemainingTime 字段）→ IsTimerPaused（bTimerPaused 字段近似）
    → FINAL_ROUND / Round N 文案（StringTable）
  - ShowVS：Format(" {MyTeam} {VS} {OtherTeam}", [VS, OtherTeam, MyTeam]) → CommanderSoundEvent → Anim_VS 播放
  - CommanderSoundEvent：指挥官语音 do-once 阈值逻辑（Flag 消费保留；TriggerOtherSoundEvent 经 FL stub 静音，注明）
- PBGenerated 补丁 #-1（APBGameState 基类 AActor→AGameState + include）已并入 patch 脚本。
- **行为 smoke 实测**：`ShowVS() 后 ubergraph(2034) + CommanderSoundEvent 不崩`，RESULT 0 fail；
  ShowVS 的 Format 命名替换未生效（text-has-3=0，返回了模式串）——**待查项**（FFormatArgumentData 命名匹配），
  如实记录。
- 连带：PBRecompStubs 里 UCountDown_C 空壳删除；Tutorials cpp 引用真类头。


## F 第二十一步：PCR（PBPlayerController_Range_BP）收尾 —— 子系统调用保护 + 行为 smoke（2026-12-18 13:5x）
- PCR ubergraph 213/208 的 `GetLocalPlayerSubsystem(...)->ExitRange/PushInGameMenu` 加 null 保护
  （BP 保证 LocalPlayer 子系统必然存在；world smoke 无 LocalPlayer 上下文时跳过，注明）；
  AutoGenFunc 的 `SettingPanel->SetVisibility` 同样加保护（smoke 崩点抓出：SettingPanel null）。
- smoke（`-pcr`）：world spawn PCR → K2_InputKeyToExitRange(213)→232→IsExitingRange=true→L_10→
  子系统保护跳过→248；K2_ToggleSettingPanel(208)；AutoGenFunc。
  **实测**：`WORLD PCR 213/208/AutoGenFunc OK isExitingRange=1`（213 的 232 分支语义验证：IsExitingRange 置位 ✓），
  RESULT 0 fail。
- 曾尝试完整 GameInstance 生命周期（GI->SetWorldContext/Init/CreateLocalPlayer → LP->Player=PCR）：
  引擎 GI WorldContext 无公开 setter、ULocalPlayer::Player 成员名不符 → 路线放弃（记录），
  真实 LocalPlayer 上下文留待 F 后期（配 GameViewportClient 的完整 PIE 链路）。
- 至此目标清单里的全部被调用类收尾：**10 个类 stub→真实现 + UMG_WaterMark（无逻辑忠实空壳）**。


## F 阶段小结：目标清单内的 stub 全部收尾（2026-12-18 13:5x，全量回归通过）

### 完成清单（10 类 stub→真实现）
BlackFader · UMG_STD_Text · UMG_Chat_InMatching · ConfirmPageButton · Card_ConfirmPage ·
UMG_CommonSetting_InRange · UMG_CommonSetting · Effect_WinBoard · Effect_SubWinBoard · CountDown_C
（UMG_WaterMark 确认无逻辑字节码——空壳即忠实）

### 全量回归（实测）
| 模式 | 结果 |
|---|---|
| 默认 smoke | RESULT: 0 fail |
| -world（真 UWorld + GameState + 子系统链） | RESULT: 0 fail |
| -world -pcr（PCR 213/208/AutoGenFunc，isExitingRange 置位验证） | RESULT: 0 fail |
| -trials（诊断模式，撞已知占位数据缺口） | 预期崩溃（1256 等入口），默认不开 |

### 剩余 stub 盘点（被引用但未在还原清单内）
- `APlayerController_BP_C`：空基类（忠实，BP 无字段）
- `UUMG_InGameUI_HitTargetFeedbackFork_C`：PCR 成员类型，未调用方法
- `UPBCustomizeUIManager_BP_C` / `UPBMainMenuManager_BP_C`：native 管理器占位（ExitRange/PushInGameMenu/ReturnPrevious 等空实现）
- `UFL_PlaySoundFunction_C`：音效占位（无音频资产/后端，全部静音，do-once 语义保留）
- `UUI_MenuTitle_Small_C` / `UUMG_SettingBase_C` / `UUMG_SettingPageBase_C`：设置页依赖 BP（SetTitle/InitializeSwitcher/CheckNeedToSave 等占位）

### 诚实边界汇总（详见上文各节）
- 子控件/动画 UPROPERTY 为 null（无 widget 树），全部调用点 null 保护；真实控件树需要重建 BP 资产或 UMG 编辑器资产
- native 占位 getter：GetRemainingTime/GetTeamNum/GetTeamID/GetTeamMatchScores（字段近似）、GetMatchResult（恒 0）、
  GetLastRoundResult（恒 Win）、IsInPlayerLifeStatus（恒 false）、GetModeRuleSetting（默认 + Tutorials synthetic fixture）
- MatchState 经引擎 GetMatchState()；CountDown ShowVS 的 Format 命名替换未生效（待查）
- Effect_SubWinBoard ubergraph 尾区（4105..4348）字节码截断，相关 entry 路由空分支
- PB_GameInstance 295 直译递归（ReceiveInit 语义未还原）；Push/PopExecutionFlow 已在 Tutorials/ConfirmPageButton
  用真语义建模，其它类未统一

### 下一步候选
1. 剩余 8 个 stub 的还原（需先解它们的 BP 资产：UMG_SettingBase/SettingPageBase/MenuTitle/InGameUI_HitTargetFeedbackFork、
   ConfirmPageButton 已解、FL_PlaySoundFunction 是函数库需音频表、两个 Manager 是 native 需反编译）
2. CountDown ShowVS Format 待查；Effect_SubWinBoard 尾区跳转表提取
3. F 深水区：PIE 实例化、真 LocalPlayer 链路、PB_GameInstance 295 递归修复

## F 深水区 round 1：8 个剩余 stub 类的资产解包 + 字节码草稿（2026-12-18，work 中，未编译）

### 解包（pakchunk0，repak get，16 文件 0 失败）
- `FL_PlaySoundFunction.uasset/uexp`（Blueprints/FunctionLibrary）
- `PBCustomizeUIManager_BP`（Systems/CustomizeSystem）、`PBMainMenuManager_BP`（Systems/MenuSystem）
- `UI_MenuTitle_Small`（UI/Menu_V2/Widgets/1_Currency_Board）
- `UMG_SettingPageBase`、`UMG_SettingBase`（UI/Menu_V2/Widgets/Setting）
- `UMG_InGameUI_HitTargetFeedbackFork`（UI/Styles）
- `PlayerController_BP`（Blueprints/Pawns）→ **存在 50KB/66KB 资产，带 90 个函数 / 619 条语句**

### 重要更正：APlayerController_BP_C 不是空壳
旧小结写“空基类（忠实，BP 无字段）”。实测 pak 里 `Blueprints/Pawns/PlayerController_BP.uasset` 有
90 个有字节码函数（含 ExecuteUbergraph 16925B）+ 输入绑定等。**该行结论作废**，列入本轮还原范围。

### k2cpp 修复：flatten_nested_ctx 吞掉非调用尾区
- 症状：`conv_stmt_core` 的 `addmulticast ... split(' += ',1)` ValueError（UMG_SettingBase.BindSubPageBtnClick、
  UMG_SettingPageBase.InitializeSubPageCard）。
- 根因：`context(...) → Member += RHS` 的 flatten 分支把整个 tail（含 `+= RHS`）替换成了 `A->Member`。
- 修复：无调用尾区只消费首个标识符 token（bend=匹配到首 token 为止），保留后续运算符。
- 已同步 `out\k2cpp.py` → `boundary-re\tools\k2cpp.py`（未提交前即本 commit）。

### 草稿产出（`out\k2cpp\stub8\<类>\*.cpp`；PC 标注 disasm 在 `stub8_disasm\<类>\*.dis.txt`）
| 类 | 有字节码函数 | 语句数 | 备注 |
|---|---|---|---|
| FL_PlaySoundFunction | 13 | 104 | 全是「GetGameInstanceSubsystem(PBSoundManager)→IsValid→转发同名方法」薄封装 |
| PBCustomizeUIManager_BP | 0 | 0 | uexp 仅 92B，BP 无逻辑；stub 的 ExitRange 是 native 侧，空壳即忠实 |
| PBMainMenuManager_BP | 3 | 15 | GetTopPromptWidget/GetTopInGameWidget/GetTopMenuWidget =
  MainMenuLayout 的 3 个栈 GetActiveWidget() |
| UI_MenuTitle_Small | 12 | 118 | SetTitle/SetInfo/SetCountBox/SetKeyTipBox/ShowInPanel/ShowOutPanel/FlashOn/Construct/PreConstruct |
| UMG_SettingPageBase | 13 | 179 | 焦点与子页卡片：InitializeFocus/InitializeFocusOption/InitializeSubPageCard/SelectedSubPageCard/
  Set_Focus_Option_Widget/ResetOption/ResetOptionBySwitcher |
| UMG_SettingBase | 23 | 167 | MainSwitcher 翻页/焦点（RestoreFocus）/BindSubPageBtnClick/ResetOption/HandleResetConfirm |
| UMG_InGameUI_HitTargetFeedbackFork | 20 | 215 | ubergraph 未扫到（见下） |
| PlayerController_BP | 90 | 619 | ubergraph + 3 大函数未扫到（见下） |

### 扫描未命中的大函数（noscript，待重新提取字节码）
- UMG_SettingBase: ShowSaveConfirmPage(1022B)、ShowResetConfirmPage(800B)（SDK 也把它们声明在 UUMG_SettingBase_C 上）
- HitTargetFeedbackFork: ExecuteUbergraph(3748B)
- PlayerController_BP: ExecuteUbergraph(16925B)、BackMainWidget(422)、BP_NotifyStartKillCamera(3445)、
  BP_NotifyStartThreePersonCamera(7252)、SetInputValue(1136)
→ 原因疑似 k2scan.find_script 的启发式（buf/ser≤20000、尾部≤64B）覆盖不到，下一步用
k2disasm_all.script_of 的导出头解析直接取 script。

### 语义笔记（草稿已核，待转写）
- MenuTitle: SetTitle→Title_Text=Title; L31: Title->SetText(TextToUpper(Title_Text));
  SetInfo 顺序 = SizeBox SetMinDesiredWidth → L971 底边两材质参数 Color1/Color2 + Title 色 → L653 KeyTip（可见性/
  TextToUpper/颜色/图标）→ L114 CountBox 可见性 + Count1/Count2 (Conv_IntToText) + 颜色；SetCountBox/SetKeyTipBox 只跑各自段。
  FlashOn(On): On→PlayAnimation(Flash,0,loops=0,…)；else→PlayAnimation(Flash,0,1 次,restore=true)。ShowInPanel=SetVisibility(0)/
  ShowOutPanel=2。
- SettingBase: 15 OnInitialized→BindSubPageBtnClick；30 K2_TryBack→OnTryBackEvent.Broadcast()；
  50/65→ShowSaveConfirmPage/ShowResetConfirmPage；80 K2_SwitchPageTab→bToLeft?ActivatePreviousWidget(false):ActivateNextWidget(false)；
  162 switcher 切页事件：HandleLeaveOptionList → active 转 Card→InitializeFocus → 若 index 变了 SetGameData(self,
  GetDisplayName(this), GetDisplayName(active))（UPBSystemLibrary::SetGameData WorldContext,Key,Value）+ OnGraphicsSettingsActivatedChanged(true/false)。
  RestoreFocus: index 0/1/2 → UMG_SettingMouseKeyboard/Graphics/AudioLanguage->InitializeFocus()。
  ResetOption: IsValid(MainSwitcher)→GetActiveWidget→Cast SettingPageBase→Reset()。
  IsContainsKey: GetEngineSubsystem(PBOptions)->GetCurrentActivateInputDevice(false)->GetKeysOfInput(...)->Array_Contains(InKey)。
- SettingPageBase: Construct→InitializeSubPageCard（子卡片 Clicked 绑 SelectedSubPageCard）；BP_OnActivated→FocusOptionWidget?SetFocus():SetFocus()；
  InitializeFocus→SubPagePanel GetChildAt(SubPageIndex) cast Card_MainOption→Selected()+InitializeFocusOption；
  InitializeFocusOption→OptionListSwitcher GetChildAt(SubPageIndex) cast PanelWidget→GetAllChildren→Set_Focus_Option_Widget（首个 bIsFocusable UserWidget）
  →FocusOptionWidget->SetFocus()。ResetOption(Option)：OptionType 1..4→PBOptions->ResetGameUserSettings(Name,Type)；5→ResetInputKey(0,Name)→RefreshItemValue()。
- FL_PlaySoundFunction: 13 个静态函数全是 `GetGameInstanceSubsystem<UPBSoundManager>(WorldContext)` 判空后调对应方法
  （TriggerEvent_UISound/TriggerRoleSoundEvent/TriggerOtherSoundEvent/…），还原需给 UPBSoundManager 补方法。
- MainMenuManager: 3 getter = MainMenuLayout->{PromptStack|MenuStack|InGameMenuStack}->GetActiveWidget()。
- SDK 归属（k2sdklookup 实测）：SetGameData=UPBSystemLibrary::SetGameData(UObject*,const FString&,const FString&)；
  GetDisplayName=UKismetSystemLibrary::GetDisplayName；HandleLeaveOptionList/TrySave/TryBack/TryReset/CheckNeedToSave 在
  UPBSettingWidget（SDK 有声明，我们的 PBGenerated 只有字段）；UPBOptions 有 GetCurrentActivateInputDevice/GetKeysOfInput/
  ResetGameUserSettings/ResetInputKey；UPBAdvancedSwitcher: UCommonActivatableWidgetSwitcher→GetActiveWidget/ActivateNextWidget 引擎自带。

### 下一步（续做）
1. 用导出头解析直取上面 noscript 大函数的 script 并 disasm。
2. 按 F 既有模式写 PBRecomp 新类（8 个），缺的 native 方法按 PBGenerated 补丁机制加（apply_pbgenerated_patches.py）。
3. UBT 构建 + smoke 回归 + 更新 docs + push。

## F 深水区 round 2：6/8 类还原完成，全量回归通过（2026-12-18 17:4x）

### 构建 / 回归（实测）
- UBT ProjectBoundaryEditor 构建 **exit 0**。
- 默认 smoke：**RESULT: 0 fail**。
- -world：**RESULT: 0 fail**（新增 F-round2 行为断言全绿，见下）。
- -world -pcr：**RESULT: 0 fail**（PCR 213/208/AutoGenFunc isExitingRange=1 保持）。
- cmd exit=1 仍为既有 Content malformed-tag 启动错，与改动无关。

### 本轮还原（6 类 stub → 真实现，新文件均在 ue/Source/ProjectBoundary/）
| 类 | 内容 |
|---|---|
| PBRecompUIMenuTitleSmall | 12 BP 函数；SetTitle/SetInfo/SetCountBox/SetKeyTipBox/FlashOn/ShowInPanel/ShowOutPanel +
  5 段刷新语义（标题大写、CountBox、KeyTip、底边材质 Color1/Color2、MinWidth）；KeyTipButton 绑定 + dispatcher。
  SDK 类型对齐：颜色 FSlateColor、CoundBox UHorizontalBox、KeyTipBox UOverlay、父类 UPBMainMenuWidget。 |
| PBRecompUMGSettingBase | ubergraph entry 15/30/50/65/80/162/517/538 全语义：BindSubPageBtnClick（三页绑 HandleLeaveOptionList）、
  K2_TryBack 广播、Show{Save,Reset}ConfirmPage（StringTable PopUp 选项 + UPBPromptManager::PopUp）、K2_SwitchPageTab、
  162 切页事件（HandleLeaveOptionList + 页面 InitializeFocus + index 变化时 SetGameData）、RestoreFocus（0/1/2 →
  MouseKeyboard/Graphics/AudioLanguage→InitializeFocus）、HandleResetConfirm(0)→ResetOption、IsContainsKey（PBOptions 引擎子系统）。
  保留 E-stage 兼容面（MainSwitcher/SettingSwitcher/两个 multicast TArray<FScriptDelegate> 等），CallNotify*→native Try*。 |
| PBRecompUMGSettingPageBase | 父类改 UPBSettingPageBaseWidget（SDK）；InitializeSubPageCard（Clicked 绑 SelectedSubPageCard）、
  InitializeFocus/InitializeFocusOption（OptionListSwitcher→PanelWidget→GetAllChildren→首个 bIsFocusable 焦点件）、
  SelectedSubPageCard（换页三段）、ResetOption（OptionType 1..4→ResetGameUserSettings；5→ResetInputKey+RefreshItemValue）、
  ResetOptionBySwitcher（ScrollBox 子项遍历）、BP_OnActivated 焦点恢复。 |
| PBRecompFLPlaySoundFunction | 13 个 BP 静态函数全是「GetGameInstanceSubsystem(PBSoundManager)→IsValid→转发」；逐函数对齐 SDK 签名
  （TriggerRoleSoundEvent(FName,EPBRole,APBCharacter*)、TriggerEventInGameSoundAttached(…,TEnumAsByte<EAttachLocation::Type>,…) 等）。 |
| PBRecompPBMainMenuManagerBP | GetTop{Prompt,InGame,Menu}Widget = MainMenuLayout（native UPBMainMenuLayout*，栈字段 UObject* 判空后
  Cast CommonActivatableWidgetContainerBase）→GetActiveWidget()。 |
| PBRecompPBMainMenuManagerBP 内 UPBCustomizeUIManager_BP_C | cooked BP 0 字段 0 函数——空壳即忠实；ExitRange 下放 native。 |
| PBRecompSettingDeps | Card_MainOption_C / UMG_Option_C 最小桩（各自 BP 资产未解，Selected/Unselected/RefreshItemValue 为占位，已注明）。 |

### PBGenerated 补丁 16–21（apply_pbgenerated_patches.py，幂等）
- 16 UPBSettingWidget：TrySave/TryBack/TryReset/HandleLeaveOptionList + CheckNeedToSave（SDK TDelegate<void()> → FScriptDelegate 近似，注明）。
- 17 UPBPromptManager::PopUp（TDelegate<void(int32)> → FScriptDelegate 近似，注明；实现 record-only：GPBRecompPopUpCalls/GPBRecompLastPopUpTitle）。
- 18 UPBOptions 基类 UObject→UEngineSubsystem（BP GetEngineSubsystem 节点为证）+ GetCurrentActivateInputDevice/GetKeysOfInput/
  ResetGameUserSettings/ResetInputKey（前两个部分真实现：返回 CurrentInputDevice 字段/空键表；后两个 record-only 计数）。
- 19 UPBSoundManager 13 个方法（record-only：GPBRecompSoundUISoundCalls/GPBRecompLastUISoundID/GPBRecompGameMusicCalls 等；
  音频后端缺失，诚实注明）。
- 20 UPBCustomizeUIManager::ExitRange（占位）。21 UPBMainMenuManager::PushInGameMenu（占位）。
- 新增 include：Subsystems/EngineSubsystem.h、**UObject/WeakObjectPtr.h**（FScriptDelegate 的 typedef 所在——Script.h/ScriptDelegates.h 都没有）。

### 行为级 smoke 断言（-world，全绿）
- MenuTitle：SetTitle("abc")→Title 文本=="ABC"；SetCountBox 后三成员核对；ShowOutPanel→GetVisibility()==2。
- SettingBase：TryBack/两个 ConfirmPage/HandleResetConfirm(0)/SwitchPageTab/IsContainsKey(false)/RestoreFocus（真 switcher+真页面驱动 case 0）全链 OK；
  无 LocalPlayer 时 popup-calls 保持 0（判空路径）。
- FL→SM 契约：无子系统时 13 个封装函数静默跳过；直接 NewObject<UPBSoundManager> 调 TriggerEvent_UISound 后计数+1 且 LastID 命中。
- 旧断言零回归：Chat 1/4、ConfirmPage 回调链、CSIR 1/0、PCR isExitingRange=1。

### 本轮踩坑（已修，工具/补丁脚本同步仓库）
- k2cpp `flatten_nested_ctx` 吞非调用尾区（round 1 已修，随 96fbc11 提交）。
- **elaborated-type-specifier 遮蔽 typedef**：PBGenerated 补丁里 `const class FScriptDelegate&` 会在作用域内前向声明新类、
  藏掉 WeakObjectPtr.h 的 typedef，导致所有 TArray<FScriptDelegate> 实例化报"未定义类型"——去掉 class 关键字。
- unity build 同名 static 冲突：两个 Effect 板块的 PBTeamTitleText 被合并进同一 TU → 改名 Win/Sub 后缀。
- 4.27 API 差异：UWidgetSwitcher 是 GetNumWidgets()（非 NumWidgets）；EAttachLocation 是 namespace 枚举（EAttachLocation::Type）；
  容器基类头文件是 Widgets/CommonActivatableWidgetContainer.h（无 CommonActivatableWidgetContainerBase.h）。
- ULocalPlayerSubsystem 子类 NewObject 在 transient package 下 assert（"created in Package instead of LocalPlayer"）——
  smoke 对 MainMenuManager 改用 CDO 调无状态方法。
- native MainMenuLayout 字段与 BP 子类重名（UHT 禁止 shadowing）→ BP 类直接复用继承字段（UPBMainMenuLayout*，栈字段 UObject* Cast）。
- BP_OnActivated 是 UCommonActivatableWidget 的 UFUNCTION 虚函数，覆写不可再标 UFUNCTION。
- UUMG_SettingBase_C 的 BP "On Initialized" 事件对应 NativeOnInitialized()（UUserWidget::OnInitialized 非 virtual）。

### 诚实边界（新增部分）
- Card_MainOption_C / UMG_Option_C / UMG_SettingAudioLanguage 等子 BP 资产未解：Selected/Unselected/RefreshItemValue 等为占位，
  类型以共同基类近似（注释注明 SDK 真名）。
- SettingBase.SettingSwitcher 不在 SDK 字段表（E-stage 近似），为既有调用方保留，注明。
- ConfirmOptionArray 的 CONFIRM/CANCEL 用 NSLOCTEXT 近似（reset 页原本是 generic LOCTEXT key），save 页 StringTable key 忠实。
- PopUp/TrySave/TryReset/ExitRange/PushInGameMenu 等仍为 native 占位（record-only 或 log）——native 反编译不在本轮范围。
- PlayerController_BP_C（90 函数/619 语句）与 UUMG_InGameUI_HitTargetFeedbackFork_C（20 函数/215 语句）未还原，留 round 3；
  5 个大函数（两 ubergraph 等）已用放宽判据（ENDOFSCRIPT 收尾）恢复字节码（out\k2cpp\stub8_fix）。

### 下一步（round 3）
1. HitTargetFeedbackFork 全 20 函数还原 + PCR 成员接线。
2. PlayerController_BP 90 函数还原（PCR 父类，含恢复的 ubergraph 411 语句/三相机/击杀镜头/输入绑定）。
3. CountDown ShowVS Format 命名替换失效排查（text-has-3=0 仍复现）。

## F 深水区 round 3：HitTargetFeedbackFork_C 还原完成（7/8，2026-12-18 18:0x）

### 构建 / 回归（实测）
- UBT 构建 **exit 0**；默认 / -world / -world -pcr smoke 全部 **RESULT: 0 fail**。

### 还原内容（PBRecompUMGHitTargetFeedbackFork.h/.cpp，20 函数）
- 伤害入口：HitTargetHandle(Damage,KillShot,HeadShot,ArmorShot)（KillShot→KillEnemy+zone1+0.3s ClientKillSound 计时；
  HeadShot→zone2；ArmorShot→HitArmot；否则 zone0）；OnClientInstigatedAnyDamage_Event(AttachInfo: FPBEventAttackDetailInfo)
  →Hit_Target_Handle（victim 三段 cast：APBCharacter→HitEnemy+伤害+音效+气密超限 SpawnKillLock 动画；APBVehicle/APBShieldHover→HitArmot）。
- 视觉链：HitEnemy(anim)/HitArmot(AnimHitFeedback_Armor+zone13)/KillEnemy(FOCKMID texture[2]+StopFeedBackAnimation+AnimKillColorTrans)/
  StopFeedBackAnimation/PlayHitEnemyAnim；材质链 UpdateHitDamageTemp(×0.01)→UpdateHitForkMaterialSize(动态材质懒创建+SetBrushFromMaterial)→
  SetTexByDamage(三段贴图)。
- 瞄具跟踪：FindSightMesh（owning pawn→GetCurrentWeapon→WP_GSW_LP/MSP 类相等→Sight1PMesh=null；否则 part-slot map slot6→GetPartMesh1P）+
  UpdateLocation（FrontSight socket→屏幕投影→widget local→按 GetAimingRatio lerp→SetRenderTranslation；无瞄具归零）。
- OnInitialized：owning PBPlayerController 的 OnClientInstigatedAnyDamage multicast 绑定 + gameplay-event 监听注册。
- gameplay-event 路径（KillEnemy/ArmorDestroy 消息）：后端缺失，ListenForGameplayEvent 返回 null 走判空守卫，消息处理器为死路径（注明）。

### PBGenerated 补丁 22–30
- 22 APBCharacter::GetCurrentWeapon/GetAimingRatio/GetAirTightness/GetMaxAirTightness（前两占位；气密路由到 DamageNormalComponent 字段）。
- 23 UPBDamageNormalComponent 气密对（占位 0.0）。24 APBWeapon::GetWeaponPartMgr（null）。
- 25 UPBWeaponPartManager::GetWeaponSlotPartMap（空 map→瞄具链降级为 null 瞄具+归零平移，行为等价 fallback）。
- 26 UPartDataHolderComponent::GetPartMesh1P（null）。27 APBPlayerController::OnClientInstigatedAnyDamage multicast（FScriptDelegate 近似）。
- 28 UBlueprintFunctions::GetScreenPositionFromWorldLocation（false→投影走 fallback）。
- 29 生成器缺类补齐：APBShieldHover(:APBProjectile)、UGESAsyncAction_ListenForGameplayEvent（record-only；插入位置必须在
  PBGenerated.generated.h include 之后，之前锚在 include 区里 UHT 会拒）。
- 30 FPBEventAttackDetailInfo → USTRUCT(BlueprintType)（成员全 BP 安全；否则 HitFork 的 UFUNCTION 签名被 UHT 拒）。

### 行为级 smoke 断言（-world，全绿）
- HitTargetHandle 普通命中 zone0=1、击杀 zone1=1、护甲 zone13=1；UpdateHitDamageTemp(25)→CurrentDamage==0.25；
  Hit_Target_Handle(空 VictimObject) 三段 cast 全跳过无异常。

### 诚实边界（新增）
- UNormalFunctionLibrary_C（NormalFunctionLibrary 资产未解）：PlaySoundFXOnHitEnemy record-only（计数+末值可断言）。
- 武器部件系统（GetWeaponPartMgr/GetWeaponSlotPartMap/GetPartMesh1P）占位：FindSightMesh 恒降级 null 瞄具，UpdateLocation 恒归零平移
  ——与真实 fallback 分支（Sight1PMesh 无效时归零）行为一致。
- 游戏事件后端（GESAsyncAction）占位：两个 OnMessageReceived 死路径；载荷结构 FGameplayEvent 未建模。
- 投影占位：GetScreenPositionFromWorldLocation 恒 false→ScreenPosition 归零（fallback 分支行为）。
- PBCharacter_BP_C dyncast 以 APBCharacter 近似（BP 子类未解；所调 GetCurrentWeapon/GetAimingRatio 均为 native 成员）。

### 下一步（round 4）
1. PlayerController_BP 90 函数还原（最后一个 stub 类；含恢复的 ubergraph 411 语句、三相机、击杀镜头、SetInputValue、输入绑定）。
2. CountDown ShowVS Format 命名替换失效排查。

## F 深水区 round 4：CountDown ShowVS 误诊修复 + PlayerController_BP 首轮（40/90 函数真体，2026-12-18 18:2x）

### ShowVS「Format 不生效」真相（已修，commit 5fa862c）
- 误诊根因：smoke 里 `CD->TextBlock_VS` 为 null（无控件树），断言读空文本 → text-has-3=0。
- 逐字节码核对 ShowVS：格式串 `{MyTeam}    {VS}    {OtherTeam}`（4 空格）+ 参数序 [MyTeam, VS, OtherTeam]。
- 修 smoke：给 CD 赋一个真 UTextBlock 再 ShowVS；断言改查两队伍数字。结果 `3    <MISSING STRING TABLE ENTRY>    1` → **text-has-3=1**。
- 结论：UKismetTextLibrary::Format 命名替换一直正常；VS 字符串表条目在本环境缺本地化数据（引擎 MISSING 占位）。

### PlayerController_BP_C 首轮（PBRecompPlayerControllerBP.h/.cpp，替换 PBRecompStubs 最后一个空壳）
- 全部 SDK 字段（~60 个 UPROPERTY + 8 个 multicast）落地；SDK 父类 APBPlayerController。
- **40 个真体函数转写**：BP_NotifyStopKillCamera/StopThreePersonCamera/UpdateKillCamera、CanShowFader、ClearScreenFX、
  Enable/DisableOutline、GetBattleMatchBoardClass、GetKillCameraTargetPoint、GetVoxelBallBuildSpec、IsGamePlaying、
  IsShowGameOption、ReadyLeaveTestWeapon、Reset_View_Target_on_Close_Option、4 个灵敏度增减、Show_Scoreboard、
  ShowDisplayMap、Start/Stop/UpdateControlledPawnThirdPersonCamera 等（相机 aim 数学用 PBForwardToRotator 精确复刻
  BreakVector/NearlyEqual/DegAtan2/MakeRotator 语义）。
- **46 个 ubergraph 路由函数 + 3 个恢复的大函数（BP_NotifyStartKillCamera/ThreePersonCamera/SetInputValue/BackMainWidget）
  留 round 5**：声明齐全、TODO(F-r5) 空体；执行时安全 no-op。恢复的字节码在盘（stub8_fix）。
- 依赖桩 PBRecompPCDeps.h/.cpp：PBCharacter_BP_C、PBGameState_Menu_BP_C、PlayerCameraMgr_BP_C、SetMouseInput_C、
  InGameOption_V2_C、FreeCamChar_C、BP_CameraActorDeath_C、ChatComponent_C、两个 battle board 类（FFA 类名加 U 前缀因 UHT 要求）。
- 行为断言（-world，全绿）：IsGamePlaying=1、IsShowGameOption=1、KillCamTarget-zero=1、outline-toggle=1/1、
  sensitivity-record=1（SetCameraSensitivityUp → PBOptions::SetFloatOption → GPBRecompPBOptionsFloatSetCalls+1）。

### PBGenerated 补丁 31–39
- 31 APBPlayerController::GetPBCharacter（占位 null）；APBCharacter::IsInCharacterLifeStatus（占位 false）。
- 32 UPBOptions Get/SetFloatOption（占位：0 / record-only）。33 UPBSoundManager::StopFlushingKeysWhenLostFocus（no-op）。
- 34 UBlueprintFunctions::SetLayerVisibility（**加错类**，保留），39 补到 SDK 真归属 UPBGameViewportClient。
- 35 APBPlayerController::KillCamFocusLocation 字段 + AllyCameraComponent 类型 UObject*→UCameraComponent*。
- 36 APBCharacter 基类 AActor→ACharacter（GetMesh 等需要，include Character.h）。
- 37 APBGameState::ModeInfo 字段（FPBModeInfo，生成器漏）+ FirstPersonCameraComponent 类型→UCameraComponent*。
- 38 UPBOptions::SaveOptions（占位）。
- 坑：**幂等检查串必须与实际插入行逐字一致**（`GetCurrentWeapon();` ≠ `GetCurrentWeapon() const;` → 重复插入 → C2535，
  已改字符串并删重复块）；类名必须 U/A 前缀（BattleMatchBoard_FFA_V2_C→UBattleMatchBoard_FFA_V2_C）；
  PBCharacter_BP_C 的 FirstPersonCameraComponent 是 native 继承字段（BP 子类不能再声明 → UHT shadowing 错）；
  PBRecompStubs.h 已无 UCLASS → UHT 不再生成 .generated.h（删除该 include）；
  4.27 API：FMath::IsNearlyEqual、UKismetMathLibrary::RLerp、EViewTargetBlendFunction 枚举、ETeleportType::None、
  ESlateVisibility::SelfHitTestInvisible、FMath::Clamp、K2_SetTimer 要 FString。

### 诚实边界（round 4 新增）
- PlayerController_BP 仍为部分还原：46 路由函数 + ubergraph 411 语句 + 4 个恢复大函数待 round 5（TODO(F-r5) 空体）；
  这些路径在 smoke 里只验证「不崩 + 不误触」。
- 依赖桩的占位方法（ChangeToSeeMesh/IsInCharacterLifeStatus/FocusActor/sensitivity widget 等）均在文档注明。
- GetVoxelBallBuildSpec 的 HowFarInfront/HowBig 参数、Stop/StopKillCamera 的固定相机 transform 字面量为近似
  （原始 disasm 未精确取值，TODO(F-r5)）。

## F 深水区 round 5：PlayerController_BP ubergraph 全量读解 + entry 对位分析（2026-12-18 18:4x）

### 本轮产出（分析，已落盘 docs/k2/pc-uppergraph-notes.md）
- 读完全部 411 语句 ubergraph（7632 bytes）——块摘要逐段记录。
- 46 个路由函数 → entry PC 映射表（例：ReceiveBeginPlay 4830 / ReceiveTick 6235 / OnConfirmFromUI 7075 /
  K2_NotifyBeKilled 7095 / NotifyStartKillCamera 7340 …）。
- **关键发现：entry PC 与 k2mem 语句偏移存在 0~20 字节不规则漂移**
  （例：ShowCursor 7423 落到 [7420] ClearScreenFX()；InpActEvt_ReduceCameraSensitivity 922 落到 [906] 块内；
  InpActEvt_AddAimSensitivity 7638 落到 [7632] ENDOFSCRIPT；多个 entry 共落到同一语句）。
  → ExecuteUbergraph 的 switch **不能按 PC 相等**建；需「语义块归属」对齐（或修 k2mem 的偏移换算）。
- 语义块识别（部分）：CloseScoreBoardForKeyboard 块 = [7300] EnableOutline→BP_NotifyStopKillCamera→DisableOutline；
  InpActEvt_ReduceCameraSensitivity 块 = [906] 清定时器→IsGamePlaying→SetCameraSensitivityDown→Delay 0.5；
  ReceiveBeginPlay 块 = [4802] OnMatchEnd.Add(EventOnMatchEnd) + 生成 DeathCameraActor + ShowGameBoardWidget.Broadcast；
  OnConfirmFromUI / ConfirmPage 块 = [6594] IsValid(ConfirmPage)→Create→Set Info→AddToViewport→OnConfirm；
  FreeCam 块 = [2819]+[3429] Possess(FreeCamChar)/Possess(OriginalPlayerCharacter)+Entering/LeavingFreeCam。
- 4 个恢复的大函数（BP_NotifyStartKillCamera 37 / BP_NotifyStartThreePersonCamera 84 / SetInputValue 16 /
  BackMainWidget 18 行）仍在 stub8_fix 待读（round 6）。

### 下一步（round 6）
1. 用「语义块归属」重写 ExecuteUbergraph 的 switch（或写 entry→chunk 对齐脚本：按 entry 常量/字符串邻域匹配）。
2. 转写 4 个恢复的大函数 + 46 个路由真体，然后 UBT + 三模式 smoke + docs + push。
3. 完成后 8/8 类还原闭环，可标 goal complete。

## F 深水区 round 6：SetInputValue/BackMainWidget 真体 + ubergraph 首批 entry 接线（2026-12-18 18:3x）

### 本轮完成（UBT exit 0，-world smoke RESULT 0 fail）
- **SetInputValue(float F,U,R)** 从字节码转写：GetInputAxisValue(MoveUp/MoveForward/MoveRight) →
  LocalInputVector = MakeVector(MoveForward, MoveUp, MoveRight)；MouseX/MouseY = GetInputAxisKeyValue(FKey("MouseX"/"MouseY"))；
  LookUpRate/TurnRate = GetInputAxisValue(...)。（F/U/R 形参 BP 未用）
- **BackMainWidget**：SetInputMode_GameAndUIEx(this, null, DoNotLock, true) → IsValid(CSTMWidget) → BackLastFocus /
  SetVisibility(0) / ToShow / bShowMouseCursor=true / CSTMWidget=null → PrintString("BackMainWidget")。
- **ubergraph 首批 2 个 entry 接线**（有强语义证据）：
  - 922 InpActEvt_ReduceCameraSensitivity（松键）：K2_ClearTimer("SetCameraSensitivityDown") → IsGamePlaying →
    SetCameraSensitivityDown()（BP 后半的 Delay 0.5 latent 以立即继续近似）。
  - 3595 InpActEvt_AddCameraSensitivity（松键）：K2_ClearTimer("SetCameraSensitivityUp")。
- 补齐 round-4 头文件中遗漏的 12 个路由函数声明+定义：CloseOptionMenu、4 个 InpActEvt（Add/Reduce Aim/Camera）、
  InpActEvt_U/Y、ServerHasInput/ServerHaveNoInput/ServerVoxelReady、BeginPlay/EndPlay/Tick（BP ReceiveBeginPlay/
  ReceiveEndPlay/ReceiveTick 对应 UE4.27 AActor 的 BeginPlay/EndPlay/Tick 虚函数 → 转发 ExecuteUbergraph(4830/4725/6235)，
  当前 switch default 为 no-op）。
- PBGenerated 补丁 40：UPBMainMenuWidget::BackLastFocus / ToShow（占位）。

### 待续（round 7）
- 剩余 44 个 ubergraph entry（按语义块归属继续逐个对齐接线）+ BP_NotifyStartKillCamera / BP_NotifyStartThreePersonCamera
  两个相机大函数（disasm 已读，控制流为 pushexec 链，待写）。
- SetInputValue 等接了新断言吗？—— smoke 本轮未新增（行为断言沿用 round 4 的 PC_BP 块）。

## F 深水区 round 7：BP_NotifyStartKillCamera 真体（2026-12-18 18:4x）

- **BP_NotifyStartKillCamera** 从字节码转写（push 链顺序）：
  FOV 105 → StopControlledPawnThirdPersonCamera → GetKillCameraTargetPoint →
  Dir = StartKillCamLocation − TargetPoint → EndPoint = StartKillCamLocation + Normal(Dir,0.0001)*500 + UpVector*120 →
  LineTraceSingle(self, Start, End, ETraceTypeQuery(1), false, [Pawn], None, OutHit, true) → hit? EndPoint=OutHit.Location →
  K2_AttachToComponent(AllyCameraComponent, None, KeepRelative×3, true) → SetWorldLocation(EndPoint)。
- PBGenerated 补丁 41：APBPlayerController 补 StartKillCamLocation / StartTPCameraLocation 两个 FVector 字段（生成器漏）。
- UBT exit 0；-world smoke RESULT 0 fail。
- 待续（round 8）：BP_NotifyStartThreePersonCamera（84 语句，结构已读：pushexec 链 FOV105→SetRelativeRotation→SetViewTarget(self,0.3)→
  ChangeToSeeMesh(true)→K2_AttachToComponent→SetWorldLocation(StartTPCameraLocation)→KillCamFocusActor socket / actor location 分支→
  同样的 aim 数学→LineTrace→SetWorldLocation）；剩余 44 个 ubergraph entry。

## F 深水区 round 8：BP_NotifyStartThreePersonCamera 真体（2026-12-18 19:0x）

- **BP_NotifyStartThreePersonCamera** 从字节码转写：
  IsLocalPlayerController 门 → KillCamFocusActor 有效时：FOV105 → SetRelativeRotation（rot 字面量被 draft 省略 → 用零旋转 TODO）→
  IsShowGameOption 否 → SetViewTargetWithBlend(self, 0.3, Cubic) → GetPBCharacter cast PBCharacter_BP_C → ChangeToSeeMesh(true) →
  K2_AttachToComponent(SpringArmHitDownCamera, KeepRelative×3, true) → SetWorldLocation(StartTPCameraLocation) →
  TargetPoint = spine_03 socket（char）或 KillCamFocusActor 位置 → aim 数学（PBForwardToRotator）→
  EndPoint = StartTP + Normal(dir,0.0001)*500 + Up*120 → LineTraceSingle(ch 0, ignore Pawn) → hit 取 Location → SetWorldLocation(EndPoint)。
- PBRecompPCDeps.h：APBCharacter_BP_C 补 SpringArmHitDownCamera 成员（USceneComponent*）。
- UBT exit 0；-world smoke RESULT 0 fail。
- 剩余：44 个 ubergraph entry 待接线。

## F 深水区 round 9：ShowCursor entry 接线（2026-12-18 19:1x）
- ubergraph entry 7423 ShowCursor → 块 [7383] bShowMouseCursor := true（按语义对齐，非 PC 相等）。
- ShowCursor() 路由函数改为 ExecuteUbergraph_PlayerController_BP(7423)。
- UBT exit 0；-world smoke RESULT 0 fail。
- 剩余：43 个 ubergraph entry 待接线（notes 有映射与块摘要）。

## F 深水区 round 10：killcam / 第三人称 / 光标 cluster 的 5 个 entry 接线（2026-12-18 18:4x）

- 读路由 stub 的 disasm 得到「参数 → ubergraph 持久局部变量」的复制链（例如
  `NotifyUpdateKillCamera(DeltaTime)` 先把 DeltaTime 写 `K2Node_Event_DeltaTime` 再 `ExecuteUbergraph(7384)`）。
  给 APlayerController_BP_C 补 `K2Node_Event_DeltaTime` 成员（对齐 HitTargetFeedbackFork 的 K2Node_Event_* 风格）。
- 用「statement 语义 + 路由 stub 的变量名」对齐（不是 PC 相等），本 round 新增 5 个 ubergraph entry：
  - 7340 NotifyStartKillCamera → [7300] EnableOutlineWithFocuesCharacter()
  - 7355 NotifyStopKillCamera → [7315] BP_NotifyStopKillCamera(); [7329] DisableOutlineWithFocuseCharacter()
  - 7384 NotifyUpdateKillCamera(DeltaTime) → [7344] BP_UpdateKillCamera(K2Node_Event_DeltaTime)
  - 7368 K2_StopThirdPersonCamera → [7368] BP_NotifyStopThreePersonCamera()
  - 7395 K2_StartThirdPersonCamera → [7395] StartControlledPawnThridPersonCamera()
  （block 是连续的一段段 popexec 结尾的小块：7300/7315/7329/7344/7368/7383/7395，语义逐一自洽）
- 路由函数改为 ExecuteUbergraph(entry)；NotifyUpdateKillCamera 先写 K2Node_Event_DeltaTime。
- smoke 断言加：killcam-cluster=1/1（NotifyStartKillCamera 后 bIsInDyingCameraState=true，
  NotifyStopKillCamera 后=false；中间调 NotifyUpdateKillCamera(0.016) 空安全）startTP=1
  （K2_StartThirdPersonCamera 后 bFocusingControlledCharacter=true；K2_StopThirdPersonCamera 已安全调用）。
- UBT exit 0；-world smoke RESULT 0 fail（killcam-cluster=1/1 startTP=1）。
- 已接线 8/46 entry（922, 3595, 7340, 7355, 7368, 7384, 7395, 7423）；剩余 38。

### 本轮的对位笔记（重要，后续可复用）
- 路由 stub disasm（stub8_disasm/PlayerController_BP）里 `letpersistent K2Node_Event_*/K2Node_InputActionEvent_Key_N := 参数`
  说明 entry 参数先落到持久局部变量；ubergraph 里读这些名字即可反推 entry：
  - InpActEvt_ReduceAimSensitivity → Key_4 → ubergraph [7441] → jump 6081 (SetADSSensitivityUp)
  - InpActEvt_AddAimSensitivity → Key_6 → [7598] → jump 5993 (Delay 0.5 ADS 定时器块)
  - InpActEvt_ReduceCameraSensitivity → Key_2 → [906]（已接 922）
  - InpActEvt_AddCameraSensitivity → Key_8 → [3567]（已接 3595）
  - NotifyUpdateKillCamera → K2Node_Event_DeltaTime → [7344]（已接 7384）
  - NotifyOnConfirmMessageShowUp → K2Node_Event_info → [6594..] 块（entry 6624，待接）
  - K2_NotifyBeKilled → 6 个 K2Node_Event_* → [7055..7258]（entry 7095，待接）
  - SwitchPossessMultiCast → K2Node_CustomEvent_ToFreeCam → [3401..3566]（entry 3429，待接）
  - OnConfirmFromUI → K2Node_CustomEvent_bYes → [7035]（entry 7075，待接）
  - ReceiveTick/ReceiveEndPlay 的参数在 ubergraph 里不需要（未被读）。
- 剩下 ubergraph 里的 input action key 局部变量 Key / Key_3 / Key_5 / Key_7 没有对应 46 个路由函数之一
  （可能是 ubergraph 内部的 input 节点 / latent resume），不要强行指派给它。
- 未对位（待续）的候选块：[7263 Key_3→jump 6192]、[7290 jump 6192]、[7295 jump 1921]、[7368..7395 cluster 的残块]、
  [7410 jump 7435]、[7415 jump 7408]、[7420 ClearScreenFX]、[7436 jump 2119 (→ PushInGameMenu(UMG_FeedbackWidget_C) 很可能是 K2_OpenFeedback)]、
  [7473 jump 2191 (→ ExitTutorialPopUp，可能是 K2_OpenExitTutorial)]、[7478 bShowScoreboard=false]、
  [7495 StopInGameSoundByEventGroup("Observe")+ClearScreenFX]、[7566 Key_5→jump 6154]、[7598 Key_6]、[7625 jump 5993]。

## F 深水区 round 11：feedback / observer / scoreboard cluster 5 entry（2026-12-18 18:5x）

- 把 ubergraph 按「popexec / 无条件 jump / return 为终止符」切成 159 个基本块（`pc_blocks2.py`），
  再按「语义 + 紧邻 jump 目标 + 路由 stub 变量名」对齐。本轮接线 5 个 entry（13/46，剩 33）：
  - 7476 K2_OpenFeedback → [7436] jump 2119 → [2099..2170] GetLocalPlayerSubsystem(PBMainMenuManager_BP_C)
    → PushInGameMenu(UMG_FeedbackWidget_C)。
  - 7513 K2_OpenExitTutorial → [7473] jump 2191 → [2171..2233] GetLocalPlayerSubsystem(PBPromptManager)
    → ExitTutorialPopUp()。
  - 7518 OnScoreBoardDestruct → [7478] bShowScoreboard := false。
  - 7530 K2_EnterObserverState → [7490] jump 2254 → [2234..2342]
    FL::TriggerEventInGameSoundAttached("ObserveNoise","Observe", GetRootComponent(), 0, this); ClearScreenFX()。
  - 7535 K2_ExitObserverState → [7495..7559] FL::StopInGameSoundByEventGroup("Observe", this); ClearScreenFX()。
- 新发现的类型缺口：
  - PBGenerated 补丁 42：SDK schema 里 `UPBPromptManager` 的 base 是 `ULocalPlayerSubsystem`（生成器写成 UObject）→ 改正
    + 补 `void ExitTutorialPopUp();`（ubergraph [2201] 用，SDK 方法表缺失）。
  - 新最小类型 `UUMG_FeedbackWidget_C : UPBFeedbackWidget`（SDK base=UPBFeedbackWidget；只有类对象被
    PushInGameMenu 用到，无 widget 树），放 PBRecompPCDeps.h。
  - PBRecompNativeExt2.cpp：`UPBPromptManager::ExitTutorialPopUp` 占位（record-only，计数
    GPBRecompExitTutorialPopUpCalls）。
- smoke 断言加：`scoreboard-destruct=1`（bShowScoreboard true→false）、`prompt-exit-record=1`（CDO 直调占位计数）；
  K2_OpenFeedback / K2_OpenExitTutorial / K2_EnterObserverState / K2_ExitObserverState 在无 LocalPlayer 的
  smoke world 里子系统为 null → 各分支 guarded、不崩（与 SettingBase 的 popup-calls=0 同一情况）。
- UBT exit 0；-world smoke RESULT 0 fail（新断言 1/1）。
- 已接 13/46（922,3595,7340,7355,7368,7384,7395,7423,7476,7513,7518,7530,7535）；剩 33。

### 剩余 33 个 entry 的候选对位（待后续 round 证实）
- 有强变量证据：
  - 7481 InpActEvt_ReduceAimSensitivity → Key_4 → [7441] → jump 6081 → [6076] SetADSSensitivityUp →
    [6090] jump 5938（→ [5957] ClearTimer SetADSSensitivityUp?）。
  - 7638 InpActEvt_AddAimSensitivity → Key_6 → [7598] → jump 5993 → [5990] Delay 0.5（ADS 定时器块）。
  - 6624 NotifyOnConfirmMessageShowUp → K2Node_Event_info → [6584..6637→6678?] ConfirmPage 块。
  - 7095 K2_NotifyBeKilled → 6 个参数 → [7055..7258]。
  - 3429 SwitchPossessMultiCast → ToFreeCam → [3401..3566]。
  - 7075 OnConfirmFromUI → bYes → [7035] OnConfirm(bYes)（[7035..7054]）。
  - 4830 ReceiveBeginPlay → [4802..5162]（Bind OnMatchEnd / spawn DeathCameraActor / ShowGameBoardWidget.Broadcast）。
  - 6235 ReceiveTick → [6195..6271]（IsLocalController → SetInputValue → Event_CheckInput →
    UpdateControlledPawnThirdPersonCamera）。
  - 4725 ReceiveEndPlay → [4707?..]（未定；[4697] pushexec 3821 / [4702] pushexec 4811 之后再判）。
  - 5894 NotifyStartWarmUp / 5895 NotifyEndWarmUp → [5890] SetNormalNavigationConfig? 或 [5863] bWarmupEnd=true；
  - 5907 K2_OnMVPShowStop_Experiment / 5912 ShowSelectWeaponWidget / 5933 InpActEvt_U → [5906..6190] ADS 敏感性定时器块
    （Delay/ClearTimer/SetADSSensitivityUp/Down/IsGamePlaying）；需逐条对位。
- 未定（按名字+邻近 guess）：2819 LaunchFreeCam、4626/4627 RoleSelection begin/end、4720 MVPShowStart、
  5190 EventOnMatchEnd、5534 NotifyClearInterface、5602 NotifyFirstTimeInGame、5741 CloseOptionMenu、
  6230 InpActEvt_Y、6312/6324/6336 ServerHasInput/ServerHaveNoInput/Event_CheckInput、
  7293 K2_PressedScoreBoard、7298 K2_CloseScoreBoardForKeyboard、7335 K2_OpenInGameSelectRole、
  7450/7455/7460 三人称 start/stop/unpossess、7475 ServerVoxelReady、7600 PawnReplicatedPossess、7601 ControllerClientRestart。
- 已用但不属于 46 个 entry 的块：B135 [7263] Key_3→jump 6192、B144 [7415] jump 7408、B143 [7410] jump 7435、
  B155 [7566] Key_5→jump 6154、B153 [7560] popexec、B146 [7435] popexec。

## F 深水区 round 12：confirm-page / free-cam multicast 3 entry（2026-12-18 19:0x）

- 本轮接线 3 个 entry（16/46，剩 30）：
  - 3429 SwitchPossessMultiCast(ToFreeCam)（路由 stub 先把 ToFreeCam 写 K2Node_CustomEvent_ToFreeCam）：
    [3401] if ToFreeCam → [3415..3454] IsValid(FreeCamChar)? FreeCamChar->EnteringFreeCam()：
    else [3491..3530] IsValid(FreeCamChar)? FreeCamChar->LeavingFreeCam()。
    PCDeps 给 AFreeCamChar_C 补 EnteringFreeCam/LeavingFreeCam 占位 + 计数器
    GPBRecompFreeCamEnterCalls/LeaveCalls。
  - 7075 OnConfirmFromUI(bYes) → [7035] OnConfirm(bYes) = 原生 APBPlayerController::OnConfirm。
    PBGenerated 补丁 43：SDK 头文件有 `void OnConfirm(bool bConfirm);`（生成器漏方法）→ 补声明 +
    NativeExt2 占位实现（record-only：GPBRecompOnConfirmCalls / GPBRecompLastOnConfirm）。
    同时把 OnConfirmFromUI 加上 UFUNCTION（FScriptDelegate.BindUFunction 需要反射）。
  - 6624 NotifyOnConfirmMessageShowUp(const FConfirmInfo& info) → [6584..7034] 的 pushexec 栈流程：
    等价于「IsValid(ConfirmPage) 否则 Create(Card_ConfirmPage_C, GetPlayerController(0)) → 若 !IsInViewport
    则 AddToViewport(0) → bind OnConfirmFromUI → ConfirmPage->Set_Info(info 7 字段 + delegate)」。
    （pushexec 6785/6980 是实现「若干步后继续」的顺序控制；按语义重排成上面的 if/else 顺序。）
    成员：FConfirmInfo K2Node_Event_info；签名改成带 const FConfirmInfo&。
- 附带修一个 smoke 既有隐患：`FPBEventAttackDetailInfo Info;` 未初始化，本轮重新编译后栈垃圾让
  Hit_Target_Handle 的 Cast<APBCharacter>(VictimObject) 崩（0x28）；改成 `Info = {}` 零初始化。
- 实测：UBT exit 0；-world smoke RESULT 0 fail；新断言 `freecam-multicast=1`（Entering/Leaving 各 1）、
  `onconfirm-route=1`（OnConfirmFromUI(true) → 占位计数 +1 且值 true）。
- 边界：6624 的完整流程在 smoke 里无法安全跑：Create 的 ConfirmPage 调 AddToViewport 会触发
  UCard_ConfirmPage 的 Construct/ShowIn 路径 → ExecuteUbergraph_Card_ConfirmPage L_15 的
  HasFocusedDescendants() 在无真实 Slate widget 树的 smoke 里访问违例（崩溃）。所以 6624 只做了编译级
  与流程语义复原，没在 smoke 里实际调用；这是「无 widget 生命周期」的已知边界，不是接线缺失。

### 补充：本轮之前的两个 patch 脚本坑
- patch 42 把 UPBPromptManager 的 base 改成 ULocalPlayerSubsystem 后，重跑脚本时 patch 17 的锚点字符串
  （class UPBPromptManager : public UObject）匹配不到 → 给 patch 17 加 base 兼容（先试 ULocalPlayerSubsystem
  再试 UObject）。脚本已幂等复跑通过。

## F 深水区 round 13：entry 编号纠错 + ReceiveTick / NotifyClearInterface（2026-12-18 19:1x）

- **纠错（round 10 的两处 entry 编号写错）**：K2_StartThirdPersonCamera 的路由 stub 是
  `ExecuteUbergraph(int 7450)`、K2_StopThirdPersonCamera 是 7455；round 10 误把「块语句偏移」7395/7368
  当成 entry 写进 switch case 和路由函数。本轮改回 `case 7450 / case 7455`，
  `K2_StartThirdPersonCamera() -> ExecuteUbergraph(7450)`、`K2_StopThirdPersonCamera() -> ExecuteUbergraph(7455)`。
  新增审计脚本 `out/pc_entry_audit.py`：从 stub disasm 抓 46 个 entry 字面量，核对 switch case 与
  路由函数里的 ExecuteUbergraph 实参（当前 0 个不在真实 entry 集合的 case、0 个路由实参错误）。
- **SetInputValue 签名纠错**：stub disasm 无 `letpersistent … := 参数`（没有入参）→ 把
  `SetInputValue(float F,float U,float R)` 改成 `SetInputValue()`，去掉未用参数。
- 本轮新接 2 个 entry：
  - 6235 ReceiveTick → [6195..6271]：`if (IsLocalController()) { SetInputValue(); Event_CheckInput();
    UpdateControlledPawnThirdPersonCamera(); }`（Tick() override 本来就 ExecuteUbergraph(6235)，只是没有 case）。
  - 5534 NotifyClearInterface → [5502..5569]：`GetPlayerController(this,0)->SetCinematicMode(false,false,false,true,true)`（判空守卫）。
- 实测：UBT exit 0；-world smoke RESULT 0 fail；新增输出 `round13 tick-local=1 tick/clearinterface calls OK`
  （smoke world 里 IsLocalController()==true，Tick 的整条 gate 通过；NotifyClearInterface 也安全执行）。
- 现状：**18/46 已接**（922, 3429, 3595, 5534, 6235, 6624, 7075, 7340, 7355, 7384, 7423, 7450, 7455,
  7476, 7513, 7518, 7530, 7535），剩 28。
  （round 10–12 的计数 16 有 2 个是错号，纠正后实为 14 + 本轮 4 个(含改正的 2 个)=18。）
- 注意：ReceiveTick 里调用的 Event_CheckInput 仍是空路由函数（entry 6336 未接）——本次只完成 ReceiveTick 这一层。

## F 深水区 round 14：warm-up / first-time / close-option-menu 4 entry（2026-12-18 19:2x）

- 本轮接线 4 个 entry（22/46，剩 24）：
  - 5602 NotifyFirstTimeInGame → [5570..5708]：bWaitToStart := true → IsValid(FinalBattleBoard) 否→return →
    IsInViewport 否→return → FinalBattleBoard->RemoveFromParent() → popexec。
  - 5741 CloseOptionMenu → [5729..5861]：K2_GetPawn() → Cast<APBCharacter_BP_C> → ChangeToSeeMesh(false)。
  - 5894 NotifyStartWarmUp / 5895 NotifyEndWarmUp → [5890..5900]：SetNormalNavigationConfig()（两个 entry
    相差 1，都落在同一块；语义对位为猜测，已注明）。
- PBGenerated 补丁 44：APBPlayerController::SetNormalNavigationConfig()（SDK header 8350 有，生成器漏）
  + NativeExt2 占位（record-only 计数 GPBRecompSetNormalNavCalls）。
- PBRecompPCDeps.cpp：APBCharacter_BP_C::ChangeToSeeMesh 从空占位改成 record-only 计数
  GPBRecompChangeToSeeMeshCalls / GPBRecompLastChangeToSeeMesh（smoke 断言用）。
- smoke：`round14 firsttime=1 closeoption=1 warmup-nav=1 (want 1)`：
  - firsttime：bWaitToStart false→NotifyFirstTimeInGame()→true（FinalBattleBoard null 其余跳过）；
  - closeoption：Spawn APBCharacter_BP_C → PCB->Possess(char) → CloseOptionMenu() → ChangeToSeeMesh 计数+1 且参数=false；
  - warmup-nav：NotifyStartWarmUp + NotifyEndWarmUp → SetNormalNavigationConfig 计数 +2。
- UBT exit 0；-world smoke RESULT 0 fail。审计（pc_entry_audit.py）：switch 22 个全为真实 entry。

## F 深水区 round 15：LaunchFreeCam（free-cam possess toggle）1 entry（2026-12-18 19:3x）

- 接线 2819 LaunchFreeCam → [2791..3400]：`K2_GetPawn()` 逐分支——
  - pawn 是 APBCharacter_BP_C：`OriginalPlayerCharacter = it`；若 `!IsValid(FreeCamChar)` 则
    `BeginDeferredActorSpawnFromClass(this, FreeCamChar_C, transform, 2, this)` → `FinishSpawningActor`
    → `FreeCamChar = ...`；随后 `IsValid(FreeCamChar)` 则 `Possess(FreeCamChar)`；
  - 否则 pawn 是 AFreeCamChar_C 且 `IsValid(OriginalPlayerCharacter)` 则 `Possess(OriginalPlayerCharacter)`。
- **基类纠错**：SDK schema 里 `AFreeCamChar_C` 的 base 是 `APBCharacter`（不是 round4 猜的 AActor）→
  PBRecompPCDeps.h 改成 `class AFreeCamChar_C : public APBCharacter`（Possess 需要 APawn；BP 里
  「Possess(FreeCamChar)」也证明它是 Pawn）。
- smoke 新增：`round15 launchfreecam=1 (want 1)` —— 先 `Possess(APBCharacter_BP_C)` 的 SmokeChar，
  调 `LaunchFreeCam()` → OriginalPlayerCharacter==SmokeChar、FreeCamChar 非空、GetPawn()==FreeCamChar；
  再调一次 → GetPawn() 回到 SmokeChar（toggle 双向成立）。
- UBT exit 0；-world smoke RESULT 0 fail。审计：switch 23 个 case 全为真实 entry。
- 现状 23/46，剩 23。

## F 深水区 round 16：HasInput 旗标 setter（6312/6324）+ 偏移规律新观察（2026-12-18 19:4x）

- 接线 6312 ServerHasInput → [6272..6283] `HasInput := true`；6324 ServerHaveNoInput → [6284..6295] `HasInput := false`。
  （语义完美：ServerHasInput→HasInput=true，ServerHaveNoInput→HasInput=false）
- **新观察：entry 值与块首的偏移近似 +40（6xxx/7xxx 区）**。抽查 6235→[6195]、6312→[6272]、6324→[6284]、
  6336→[6296]、6624→[6584]、7075→[7035]、7095→[7055]、7340→[7300]、7355→[7315]、7384→[7344]、
  7423→[7383]、7476→[7436]、7481→[7441]、7513→[7473]、7518→[7478]、7530→[7490]、7535→[7495]、
  7638→[7598]：全部 = 块首 + 40。早期区偏移更小（922→[906] +16；3429→[3401] +28；2819→[2791] +28），
  说明是「随地址累积」的偏移（k2mem 的 memory offset 估计误差），不是随机。
- **因此要复核**：round 10/13 的 7450/7455（K2_Start/StopThirdPersonCamera）当时按语义选了
  [7395]/[7368]（偏移 +55/+87，不符合 +40 规律）。按 +40 应为 7450→[7410]（jump 7435→popexec）、
  7455→[7415]（jump 7408）。本轮**没有改它们**，在 docs 记为待复核项：
  下一轮应判定到底哪组对（或是否 7410/7415 这两个小块才是真入口）。
  同理 5894/5895→[5890]（+4）与 5602→[5570]（+32）、5741→[5729]（+12）也需复核，
  可能真实块分别是 5907/5912→[5863] bWarmupEnd=true、5933→[5890] 等 —— 见 notes。
- smoke：`round16 hasinput=1 havenoinput=1 (want 1)`（HasInput false→ServerHasInput→true→ServerHaveNoInput→false）。
- UBT exit 0；-world smoke RESULT 0 fail。switch 25 个 case 全为真实 entry。
- 现状 25/46，剩 21。

## F 深水区 round 17：aim-sensitivity 输入事件 2 entry + 偏移规律交叉验证（2026-12-18 19:5x）

- 接线 7481 InpActEvt_ReduceAimSensitivity → [7441]（Key_4）→ jump 6081 → 按 −40 偏移换算 = [6041]
  `K2_ClearTimer(this, "SetADSSensitivityDown")`。
  7638 InpActEvt_AddAimSensitivity → [7598]（Key_6）→ jump 5993 → [5957]
  `K2_ClearTimer(this, "SetADSSensitivityUp")`。
  语义与相机灵敏度事件完全对称（922→ClearTimer Down + IsGamePlaying→SetCameraSensitivityDown；
  3595→ClearTimer Up）✓。smoke 计数 GPBRecompPCAimSensClear{Up,Down}Calls（switch case 里 ++）。
- **用 −40 偏移交叉验证了 round10/13 的 7450/7455**：按 −40，
  7450→[7410] = `jump 7435` → 7435−40=7395 = [7395] StartControlledPawnThridPersonCamera（=我们现在的 case 效果）；
  7455→[7415] = `jump 7408` → 7408−40=7368 = [7368] BP_NotifyStopThreePersonCamera。
  所以现在的 case 只是把 jump 块内联了，行为等价 ✓（不必改）。
- 仍待复核：5894/5895（现在对到 [5890]，偏移 +4 不符规律）；5602→[5570]（+32 尚可信）、
  5741→[5729]（+12 可疑，按 +32~40 可能应落在 [5709] CloseWideget.Broadcast 或 [5672] RemoveFromParent 块）。
  本轮未改，留待下一轮用 −40 规律逐条判定。
- smoke：`round17 aimsens-clear up=1 down=1 ok=1 (want 1/1/1)`。
- UBT exit 0；-world smoke RESULT 0 fail。switch 27 个 case 全为真实 entry。
- 现状 27/46，剩 19。

## F 深水区 round 18：按 −32/−40 偏移模型修正 round14 的 3 个可疑对位（2026-12-18 20:0x）

- 用「entry − 该区偏移 ≈ 块首」模型回看 round14 的对位（当时用 containment/nearest 选的，系统性地晚了一个块）：
  - **5741 CloseOptionMenu**：原 [5729]（GetPawn→Cast→ChangeToSeeMesh(false)，偏移 +12 不可信）→ 改为
    **entry−32 = [5709] 的 CloseWideget.Broadcast()**（[5709..5728] 只这一条 + popexec）。
  - **5894 NotifyStartWarmUp**：原 [5890] SetNormalNavigationConfig（+4）→ 改为 **entry−32 = [5862] popexec**（空 flow，立即返回）。
  - **5895 NotifyEndWarmUp**：原 [5890] → 改为 **entry−32 = [5863] bWarmupEnd := true**（[5863..5874]）。
- 这样改的理由：该区偏移实测 5534→[5502](+32)、5602→[5570](+32)，到 6235 为 +40；round14 的
  「entry 落在哪个块区间」是没扣偏移的包含关系，必然整体偏晚一块。改后语义也更自洽：
  EndWarmUp→bWarmupEnd=true；CloseOptionMenu→CloseWideget.Broadcast()。
- smoke 相应改写 round14 断言：`round14 firsttime=1 closeoption-bcast=1 warmup-start-noop=1 warmup-end=1 (want 1)`
  （firsttime: bWaitToStart=true；closeoption-bcast: CloseWideget 广播计数 +1；warmup-start-noop:
  bWarmupEnd 保持 false 且 SetNormalNavigationConfig 计数不变；warmup-end: bWarmupEnd==true）。
- 仍保留：5534→[5502] SetCinematicMode（+32 ✓）、5602→[5570]（+32 ✓）。
- UBT exit 0；-world smoke RESULT 0 fail。计数仍 27/46（修正 3 个，未新增）。
- 留给下一轮（按模型候选）：5907→[5875] jump 5761→(5761−32)=5729 GetPawn→ChangeToSeeMesh(false)；
  5912→[5880] pushexec 5922+jump 5602（先跑 FirstTimeInGame 块再 SetNormalNavigationConfig）；
  5933→[5901] jump 4099→[4071] GetVoxelBallBuildSpec 块；6336→[6296] Event_CheckInput 的判定流程。

## F 深水区 round 19：按偏移模型接线 4 个 entry（5907/5912/7298/7335）（2026-12-18 20:1x）

- 5907 K2_OnMVPShowStop_Experiment：entry−32=[5875] `jump 5761` → 5761−32=[5729]
  GetPawn → Cast PBCharacter_BP_C → ChangeToSeeMesh(false)。
- 5912 ShowSelectWeaponWidget：entry−32=[5880] block `pushexec 5922; jump 5602` →
  先跑 [5570] NotifyFirstTimeInGame flow（bWaitToStart=true; IsValid/IsInViewport 门; RemoveFromParent）→
  pop 回来 5922→−32=[5890] SetNormalNavigationConfig()。
- 7298 K2_CloseScoreBoardForKeyboard：entry−20=[1973..2084] 取 PBOptions::GetCurrentActivateInputDevice(false)，
  仅当 == Keyboard(0) → jump 1116→−20=[1096]：BattleMatchInfor 有效且可见 → RemoveFromParent。
  语义完美：键盘操作时关闭记分板（Mobile/gamepad 不动）。
- 7335 K2_OpenInGameSelectRole：entry−20=[1901] GetLocalPlayerSubsystem(PBMainMenuManager) →
  PushInGameMenu(InGameOption_V2_C)。
  （这里原生的 UPBMainMenuManager，不是 _BP_C；调用我们用同一 API。）
- **基类纠错**：SDK schema 里 UInGameOption_V2_C 的 base 是 UPBCommonActivatableWidget（原先写 UUserWidget）→ 改。
- smoke：`round19 mvpstop=1 showselect=1 closeboard/inroleselect-called OK`
  （5907 用 SmokeChar pawn → ChangeToSeeMesh 计数+1 且 false；5912 → SetNormalNav 计数+1 且 bWaitToStart=true；
  7298/7335 在 smoke world 里 BattleMatchInfor null / local player subsystem null → guarded 无副作用，只证明不崩）。
- UBT exit 0；-world smoke RESULT 0 fail。审计 switch 31 case 全合法。31/46，剩 15。

## F 深水区 round 20：尾区 4 entry（7460/7475/7600/7601）+ PBGenerated 补丁 45（2026-12-18 19:2x）

- 7460 K2_PawnReplicatedUnpossess → entry−40=[7420] ClearScreenFX()。
- 7475 ServerVoxelReady → entry−40=[7435] popexec → 空 flow（立即返回）。
- 7600 K2_PawnReplicatedPossess → entry−40=[7560] popexec → 空 flow（立即返回）。
- 7601 K2_ControllerClientRestart → entry−40=[7561] jump 2439 → 2439−20=[2419..2595] DeathCameraActor 拆除块：
  IsValid → K2_DestroyActor()；再 IsValid → SetActorTickEnabled(false) +
  K2_DetachFromActor(KeepWorld×3)（BP byte 1,1,1）+ K2_SetActorLocation(vec 字面量省略→零向量, false, hit, false)
  → jump 15 ClearScreenFX()。（引擎源码确认 K2_DetachFromActor 对无 RootComponent 的 actor 是空安全。）
- PBGenerated 补丁 45：APBPlayerController::StartKillCamera(float DelayTime)（SDK header 8355，生成器漏）
  + NativeExt2 占位（record-only：GPBRecompStartKillCameraCalls / GPBRecompLastStartKillCameraDelay）。
  该方法被 ubergraph 块 [0030] StartKillCamera(0) 引用（尚未归属 entry 的早期块）。
- smoke：`round20 unpossess/possess/voxelready OK clientrestart-destroy=1 (want 1)`
  （Spawn ABP_CameraActorDeath_C → K2_ControllerClientRestart() → IsValid==false，证明拆除路径真的跑了）。
- UBT exit 0；-world smoke RESULT 0 fail。switch 35 case 全为真实 entry。35/46，剩 11。

## F 深水区 round 21：最后 11 个 entry 全部接线 —— 46/46 达成（2026-12-18 19:3x）

- PBGenerated 补丁 46：APBPlayerController 补 OnMatchEnd（TArray<FScriptDelegate>，ubergraph [4835]
  addmulticast）+ GetOnDeathWidget / SaveGameData / UnBindGameInputComponetKey（SDK 8249/8322/8364，
  NativeExt2 占位：GetOnDeathWidget 返回 null、另两个 record-only）。
- 本轮接线（entry−偏移模型 + 语义双证据）：
  - 4626/4627 K2_Begin/EndRoleSelection → [4620..4631] → jump 4295 → [4281] SetMouseSensitivity =
    Create(SetMouseInput_C)（两 entry 相邻 1 字节同块，低置信已注明）。
  - 4720 K2_OnMVPShowStart_Experiment → [4702..4797] 隐藏 BattleMatchInfor + ClearScreenFX +
    DeathCamera 拆除 → pop → [4812] beginplay setup。
  - 4725 ReceiveEndPlay → [4707..4797] 隐藏 BattleMatchInfor + ClearScreenFX + jump 2363 拆除。
  - 4830 ReceiveBeginPlay → [4812..5162] bind OnMatchEnd（新 UFUNCTION EventOnMatchEnd）→
    IsLocalController → spawn BP_CameraActorDeath_C（identity transform）→ Create SetMouseInput widget。
  - 5190 EventOnMatchEnd → [5186..5569] GetOnDeathWidget RemoveFromParent（null-safe）→
    BattleMatchInfor SetVisibility(Hidden) → SaveGameData → (Delay 0.05 近似立即) → UnBindGameInputComponetKey →
    bWaitToStart=false → bWarmupEnd=false → SetCinematicMode(false,false,false,true,true)。
  - 5933 InpActEvt_U → [5901] jump 4099 → [4071] GetVoxelBallBuildSpec(VoxelSize,100) + HandleVoxel(true)。
  - 6230 InpActEvt_Y → [6190] jump 4197 → [4169] 同上 HandleVoxel(false)。（U 放块 / Y 拆块，对称自洽）
  - 6336 Event_CheckInput → [6296..6579] 状态机：!HasInput && VSize(LocalInputVector)>0.2 → HasInput=true +
    ServerHasInput()；HasInput && VSize<=0.2 → HasInput=false + ServerHaveNoInput() + 隐藏 SetMouseSensitivity。
  - 7095 K2_NotifyBeKilled（6 参数全按 stub 参数表）→ [7055..7252] killer 校验链（IsValid → GetPawn →
    cast PBCharacter_BP），恢复的字节码在这条链后无进一步动作（两条路都是 popexec）。
  - 7293 K2_PressedScoreBoard → [7253] jump 1244 → [1224..1900]：设备非键盘(1..5) → [1901]
    PushInGameMenu(InGameOption_V2_C)；键盘：board 有效且可见 → 重建+Show(true)；有效不可见 → Show(false)；
    无效 → 重建+Show(true)（CreateAndShowBattleMatchBoard：null class guard 用于 headless）。
- HandleVoxel 签名按调用点改为 (bool bAdd, FVector Location, FVector Direction, float Size)，
  体 = GetAllActorsOfClass + IsValidIndex(0) guard + 计数（恢复的字节码只到此，尾部未恢复已注明）。
- 共用 helper：TeardownDeathCameraActor()（[2419..2595]，7601/4720/4725 三处复用）、
  BeginPlaySetup()（[4812..5162]，4830/4720 复用）、CreateAndShowBattleMatchBoard()。
- **实测**：UBT exit 0；-world smoke RESULT 0 fail；新断言
  `round21 voxel=1/1 checkinput=1/1 matchend=1 beginplay=1/1 mvpstart=1 endplay=1 rolesel-nullsafe=1
  pressboard/notifykilled-called OK (want all 1)`。
- **审计（pc_entry_audit.py）：switch 46/46 case 全部为真实 entry 值，0 错号、0 路由实参错误**。
  （脚本 remaining=3 是 BeginPlay/Tick/EndPlay 三个 override 入口未由同名路由函数调用——case 都在。）
- **边界（本轮新发现并注明）**：
  1. Create(this, SetMouseInput_C, nullptr) 的 BP 形态在有 LocalPlayer 的真机上走 CreateWidget(PC)；
     headless smoke 的 PC 没有 LocalPlayer → 恒 null（引擎源码确认的路由），smoke 只断言 null-safe 不崩。
  2. 4626/4627 的块对位是低置信（两 entry 相邻 1 字节落同一块）。
  3. HandleVoxel 尾部（IsValidIndex 之后的真正放/拆块逻辑）字节码未恢复，现为 guard+计数。
  4. 5190 的 Delay 0.05 按既有惯例近似为立即继续。

## F 深水区 round 22：真 LocalPlayer 链（-lp）解锁 widget/subsystem 验证（2026-12-18 20:0x）

- PBRecompSmoke 新增 opt-in `-lp` 段（`-run=PBRecompSmoke -world -lp`）：
  - GI 的 outer 从 TransientPackage 改成 **GEngine**（UGameInstance::CreateLocalPlayer 里
    `CastChecked<UEngine>(GetOuter())`，否则 check-fail —— 真引擎里 GameInstance 的 outer 本就是 Engine）。
  - `ULocalPlayer* LP = GI->CreateLocalPlayer(0, Err, /*bSpawnPlayerController*/false)` ——
    经 AddLocalPlayer → PlayerAdded → `SubsystemCollection.Initialize(this)`，
    引擎源码确认会 `GetDerivedClasses(ULocalPlayerSubsystem)` 为**每个**子类 AddAndInitializeSubsystem。
  - `PCL->SetPlayer(LP)`（PC->Player = LP）→ `GetLocalPlayerSubsystem(PCL, ...)` 就能解析到子系统实例。
- **无 Slate 的障碍与处理**：ULocalPlayer 的子系统集合会自动实例化所有 ULocalPlayerSubsystem 子类，其中 CommonUI 的
  `UCommonInputSubsystem::Initialize` 和 `UCommonUIActionRouterBase::Initialize` 都调 `FSlateApplication::Get()`
  → 在 headless commandlet 里 assert（先崩在 CommonInput，再崩在 ActionRouter）。处理：LP 创建前把这两个
  UClass 打上 `CLASS_Abstract`（`StaticClass()->ClassFlags |= CLASS_Abstract`），collection 的
  `HasAllClassFlags(CLASS_Abstract)` 检查就会跳过它们（只跳过这两家的自动创建；我们的
  UPBPromptManager / UPBMainMenuManager_BP_C 照常自动创建）。smoke-only hack，已注明。
  另：`UE4Editor.exe -run=` 同样不建 Slate（只有 editor token/regular client 才 FSlateApplication::Create()）。
- Build.cs 加 **CommonInput** 模块依赖（CommonUIActionRouterBase 的 include 是 `Input/CommonUIActionRouterBase.h`，
  CommonInputSubsystem 是 `CommonInputSubsystem.h`）。
- **实测结果**（-world -lp，headless 无 Slate）：
  `WORLD LP slate=0 lp-create=1 setplayer=1 widget=1 subsystem=1 exitTut=1 rolesel-widget=1 warmup-start-noop=1 endwarm=1 (want all 1)`
  `RESULT: 0 fail(s)`。含义：
  - `widget=1`：`UWidgetBlueprintLibrary::Create(PCL, USetMouseInput_C::StaticClass(), PCL)`（OwningPlayer=PC）→
    `CreateWidget(PC)` 在有 LocalPlayer 时**真的成功**（此前 headless 恒 null）。
  - `subsystem=1` + `exitTut=1`：`GetLocalPlayerSubsystem(PCL, UPBPromptManager::StaticClass())` 返回真实自动创建的
    UPBPromptManager 实例 → `ExitTutorialPopUp()` 计数 +1。
  - `rolesel-widget=1`：**低置信对位 4626/4627**（K2_Begin/EndRoleSelection → [4620]→[4281] SetMouseInput widget）
    在真实链上跑通（SetMouseSensitivity 非 null）。
  - `warmup-start-noop=1 endwarm=1`：5894/5895 在真实链上仍是 no-op / bWarmupEnd=true。
- 回归：`-world`（无 -lp）、默认模式、`-world -pcr` 三模式全部 **RESULT: 0 fail**（exit=1 是既有 Content malformed-tag 基线）。
- 边界：这是「headless commandlet + 真 ULocalPlayer 链」的**实例化验证**（真 CreateWidget + 真 LP 子系统解析），
  **不是编辑器 PIE**；真机/真地图仍没跑。

## F 深水区 round 23：真 LP 链下重试 6624 ConfirmPage 流程 —— 仍被 Slate 挡住（2026-12-18 20:1x）

> ⚠ **round 28（pie）已推翻本节的 Slate 结论**：只调 `FSlateApplication::Create()`（**不带**
> `-AllowCommandletRendering`）即可让 `-lpconfirm` 跑通 6624。见文末 round 28。

- 在 `-lp` 块里加了 `-lpconfirm` opt-in（默认关，已知会崩）：对真实 LP 的 PCL 调
  `NotifyOnConfirmMessageShowUp(CI)` → 6624：`Create(this, Card_ConfirmPage_C, GetPlayerController(this,0))`
  现在 **Create 成功**（LP 存在 → GetPlayerController(this,0) 解析到 LP 的 controller → CreateWidget(PC) 可用了）。
  但接下来 `AddToViewport(0)` → `UUserWidget::AddToScreen` → `TakeWidget()` → `Construct` → BP Construct →
  `ShowIn` → `UWidget::HasFocusedDescendants()` → `SWidget::HasFocusedDescendants()` → `FSlateApplication::Get()`
  assert（shared pointer invalid）→ 崩。
  源码确认：UWidget::HasFocusedDescendants 本身 null-safe（SafeWidget 无效会 return false），崩的是
  `SafeWidget->HasFocusedDescendants()` 内部的 FSlateApplication::Get() —— **是 Slate 缺失，不是 LocalPlayer 问题**。
- 又试了 `FSlateApplication::Create()`（在 -lpconfirm 里）＋ `-AllowCommandletRendering`：
  引擎启动阶段就崩 —— `UEngine::Init → InitializeObjectReferences → LoadSpecialMaterial` →
  `FHLSLMaterialTranslator::TextureParameter` assert `TextureReferenceIndex != INDEX_NONE`，
  根本没走到 smoke。→ 此路不通，已撤回该尝试（-lpconfirm 里只留注释）。
- 结论：**6624 的 widget 生命周期断言在 headless commandlet 下仍不可跑**；要真跑只能编辑器 PIE（有 Slate+Viewport 的会话）。
- 本轮仍得到的真 LP 链新断言（-lp，不需 lpconfirm，通过）：
  `exitTut-route=1`：`PCL->K2_OpenExitTutorial()` 走 PC ubergraph(7513) → GetLocalPlayerSubsystem(PCL, PBPromptManager)
  → 真实例 → ExitTutorialPopUp（计数 +1）。
  `mgr=1`：`GetLocalPlayerSubsystem(PCL, UPBMainMenuManager_BP_C)` 返回自动创建的实例（非 null）。
  输出：`WORLD LP slate=0 lp-create=1 setplayer=1 widget=1 subsystem=1 exitTut=1 exitTut-route=1 mgr=1 rolesel-widget=1 warmup-start-noop=1 endwarm=1 (want all 1)`
- 回归：plain `-world` 仍 RESULT 0 fail（round21 等旧断言不变）。
- 边界更新：widget 创建类断言（CreateWidget 非空、真子系统）解锁；widget 生命周期/焦点（AddToViewport→Construct→ShowIn）仍需要 Slate/PIE，headless 不可达。

## F 深水区之后 · native 占位真实化 round 1：native_rva 可信度审计（2026-12-18 20:3x）

- 新目标：用 native 反编译把 PBRecomp 里的 record-only placeholder 换成真实实现。
- 方法首先撞坑：`symbols_verified.tsv` 的 (thunk_rva, native_rva) 不能直接用 —— 多个 placeholder 的 native_rva
  指向同一形状的 **164-byte TLS 延迟初始化 stub**（`if (tls...) { FUN_141a781f0(...); }` 返回静态 FName 对象）：
  0x1BADA00（OnConfirm / GetCurrentActivateInputDevice 第二行 / UpdateGameServerJoinability）、
  0x1BADD70（StartKillCamera）、0x1BAE710（PushInGameMenu / SetGameData）。它不是函数体，只是 exec thunk 里
  static-init 的调用目标。→ **真正实现要看 thunk_rva 对应的 exec thunk 反编译里 call 的 callee**。
- 抽样审计（用新工具 out/native_lookup.py，可给 class.method 正则找 thunk/native 的反编译文件）：
  - `APBPlayerController::OnConfirm`：thunk 0x1842B50 (135B) → callee `FUN_1415b7250(this, parsed_bool)` 是真实体
    （其文件 size 标 48 但 Ghidra 反编译超过百行，判断为跨函数合并，需手工切）。
  - `UPBOptions::GetCurrentActivateInputDevice`：thunk 0x1833FA0 → callee 0x16971D0 **不在 .pdata/src_index**
    （mid-code 片段，没有反编译文件）。
  - `APBPlayerController::UnBindGameInputComponetKey`：thunk 0x1844400 → native 0x15C9C30 (25B，在 index)：遍历
    `this+0xf8`（= AActor::InputComponent）的某 TArray（+0x110 data / +0x118 count，元素 16B = TSharedPtr）：
    元素→结构体 (+2 bool, +4 FName) 与一个 FName 常量比较后 `RemoveAt` —— 疑似 UInputComponent 的
    ActionBindings 清理，FName 常量名还没确认。
  - `PBPromptManager::ExitTutorialPopUp`：native 0x1712280 (1368B，在 index，大函数：创建 widget/委托)。
  - `PBSettingWidget::TrySave`：native 0x16F88E0 (135B，在 index)。
  - `SetNormalNavigationConfig`：0x15C2570 (785B，在 index)；`PushInGameMenu` 的 native 行是 0x1BAE710 (guard stub)。
  - `GetOnDeathWidget` (0x15B0EA0) / `SaveGameData` (0x86AFF0) 不在 src_index。
- 本轮没有完成替换（先把可信度问题搞清楚）；产出 `out/native_lookup.py`（repo 副本 `ue/native_lookup.py`）。
- UBT exit 0 + PBRecompSmoke RESULT 0 fail 回归；无源码改动。

## native 占位真实化 round 2：UnBindGameInputComponetKey 实装（2026-12-18 20:4x）

- native 本体 0x15C9C30（25B，`src_pdata/FUN_15c9c30.cpp`）：`this+0xf8`（= AActor::InputComponent）非空时，
  倒序遍历 InputComponent 的 action-bindings TArray（data +0x110 / count +0x118，16B 元素 = TSharedPtr<FInputActionBinding>）：
  元素结构 `+2 = bPaired bit`、`+4 = FName ActionName`（与 UE4.27 FInputActionBinding 布局吻合），
  与 FName 常量比较（rdata 0x144979ff0 处的内联 ASCII 串 = `"Scoreboard"`，后跟 RotationRate/OpenFeedback…），
  匹配则 `RemoveAt(i)`。
- 对应 UE API：`UInputComponent::GetNumActionBindings()` / `GetActionBinding(i).GetActionName()` /
  `RemoveActionBinding(i)`（ActionBindings 是 private，但公有访问器齐全）。→ 替换 PBRecompNativeExt2.cpp 里的
  record-only 占位；含 `Components/InputComponent.h`。
- smoke 断言：造 `UInputComponent`，AddActionBinding Jump(Pressed)、Scoreboard(Pressed)、Scoreboard(Released) →
  `UnBindGameInputComponetKey()` → 只剩 Jump → `WORLD PC_BP native-round2 unbind-Scoreboard=1 (want 1)`。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。
- 边界：FName 常量名由 rdata 字节判读（"Scoreboard"）；bPaired 条件按 Ghidra 简化后等价「名字匹配即删」。

## native 占位真实化 round 3：GetCurrentActivateInputDevice 实装（2026-12-18 20:5x）

- `UPBOptions::GetCurrentActivateInputDevice(bool bOnlyGamepad)`：native 行 0x1833FA0 的 exec thunk 里 callee =
  **0x16971D0**（不在 .pdata/src_index，capstone 直接对 exe 反汇编 16 字节）：
  `test dl,dl ; je ret_field ; cmp byte [rcx+0x40],0 ; mov al,2 ; je ret_2 ; ret_field: movzx eax,[rcx+0x40] ; ret`
  → **bOnlyGamepad && CurrentInputDevice == Keyboard(0) 时返回 XboxController(2)，否则返回 CurrentInputDevice**。
- 交叉验证：SDK schema 里 `UPBOptions::CurrentInputDevice` 的 offset=64(0x40)、类型 EInputDevice，与 `[rcx+0x40]` 吻合；
  EInputDevice 枚举 Keyboard=0/XboxController=2 ✓。
- 替换 PBRecompNativeExt2.cpp 占位（原来直接 return field）→ 加上 bOnlyGamepad 分支。
- smoke：`WORLD PC_BP native-round3 device-fallback=1 (want 1)`：
  CurrentInputDevice=Keyboard 时 GetCurrentActivateInputDevice(false)=Keyboard、true=XboxController；
  =DualShock4 时 true/false 都返回 DualShock4；最后恢复原值。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。
- 附带：capstone 可用（tool 里新增了 RVA→文件偏移反汇编的套路）——不在 .pdata 的 mid-code 片段也能读了，后续碰到 src_index 没有的 callee 可用同样方法。

## native 占位真实化 round 4：TryBack/TryReset/TrySave 结构解读（2026-12-18 21:0x）

- `UPBSettingWidget::TryBack` native 0x16F8880 是 `jmp 0x141861990`；TryReset 0x16F88D0 → jmp 0x141861890；
  TrySave 0x16F88E0 本体（capstone 反汇编 0x1416F88E0，135B）。三者尾巴同一形状：
  `this->vtable[0x220](this, FUN_141bc43e0(this, <FName 全局>), nullptr)` ——
  FUN_141bc43e0 = 在 widget 的 class 上按 FName 找 UFunction（内部 FUN_141a64030 是 UFunction lookup，
  找不到会走 FUN_141961f50 报警）→ 即 **按名字找 UFunction 再 ProcessEvent(this, fn, nullptr)**，
  调的是 BP 侧可实现的 event（对应三个按钮的 BP 事件）。
- TrySave 多一段 gate：`[GEngine+0xc50] map` 按 UPBOptions 的 class 查（FUN_143642550 是 TMap 查找）→
  `UPBOptions::HasAnyChanged`（symbols_verified：thunk 0x18349C0 → native 0x169A980）为真才走上面的调用。
  即 `if (Opt && Opt->HasAnyChanged()) → ProcessEvent(BP TrySave event)`。
- 阻塞点：三个 FName 全局（0x145C889D0 / 0x145C889E0 / 0x145C889A8，文件里读出来的 8 字节不像 FName 也不像指针，
  应是运行时初始化的）无法解析出 event 名字；没有 name pool dump。→ 暂不能写实现（写出来只能猜名字）。
- 无源码改动；UBT exit 0 + -world smoke RESULT 0 fail 回归。

## native 占位真实化 round 5：SaveGameData（确证空函数）+ GetOnDeathWidget 实装（2026-12-18 21:1x）

- `APBPlayerController::SaveGameData`：native 行给的 0x86AFF0，capstone 反汇编 = **单条 `ret 0`**（空函数）。
  → shipping 构建里它就是 no-op；去掉 placeholder UE_LOG，保留空实现（注释写明依据）。
- `APBPlayerController::GetOnDeathWidget`：native 0x15B0EA0 = `add rcx,0x7b4 ; jmp 0x141BE1AA0`，
  0x141BE1AA0 反汇编是 TWeakObjectPtr::Get（object index/serial 表查找）。SDK schema 里 offset 0x7b4 的字段 =
  `OptionWidget : TWeakObjectPtr<UPBUserWidget>`（恰好吻合）→ 实现 `return OptionWidget.Get();`。
- smoke：`WORLD PC_BP native-round5 getondeathwidget=1 (want 1)`：
  NewObject<UPBUserWidget> 赋给 PCB->OptionWidget → GetOnDeathWidget() 返回同一指针；置 null 后返回 null。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail（round21 matchend 断言仍 1——EventOnMatchEnd 里 GetOnDeathWidget
  现在读 OptionWidget（smoke 中为 null）→ 仍走空守卫）。

## native 占位真实化 round 6：PushInGameMenu 实装（2026-12-18 21:2x）

- `UPBMainMenuManager::PushInGameMenu(ActivatableWidgetClass)`：exec thunk 0x1823340 → 0x172CDF0 =
  `rcx=[this+0x190] ; jmp 0x1416A5040` → `rcx=[rcx+0x290] ; jmp 0x141686A60`。
  0x141686A60 是 UCommonActivatableWidgetContainerBase::AddWidget(class)（CommonUI 源码 AddWidget 模板 →
  AddWidgetInternal → GeneratedWidgetsPool.GetOrCreateInstance）。
- 字段对照（SDK schema）：UPBMainMenuManager +0x190 = `MainMenuLayout (UPBMainMenuLayout*)`；
  UPBMainMenuLayout +0x290 = `InGameMenuStack (UCommonActivatableWidgetStack*)`。
  （PBGenerated 把 InGameMenuStack 生成成 UObject* — generator 简化 → 用 Cast<UCommonActivatableWidgetStack>。）
- 实现：`if (MainMenuLayout) if (stack=Cast<…>(MainMenuLayout->InGameMenuStack)) stack->AddWidget(ActivatableWidgetClass);`
  替换 record-only 占位。
- smoke：CDO 调 PushInGameMenu（MainMenuLayout null）安全；另造 MainMenuLayout+UCommonActivatableWidgetStack 走分支：
  `WORLD native-round6 push-in-game stack-cast=1 num=0 (headless widget-pool null -> AddWidget returns null, documented boundary)`。
  num=0 的原因：NewObject 出来的 stack 的 GeneratedWidgetsPool 没有 world → GetOrCreateInstance 返回 null（headless 边界，
  与 widget 生命周期/Slate 同类）；只验证分支可达（stack-cast=1）且不崩。
- UBT exit 0；`-world` smoke RESULT 0 fail。

## native 占位真实化 round 7：UpdateGameServerJoinability 实装（2026-12-18 21:3x）

- `APBGameMode::UpdateGameServerJoinability(bool bJoinable)`：exec thunk 0x17F7500 → 0x164CB50 =
  **`mov byte ptr [rcx+0x418], dl ; ret`**（3 条指令）= 只是存 bool 到字段 0x418。
- 0x418 不在 dumper schema 里（APBGameMode props 在 0x410 RoundState 后直接跳到 0x430 → 空洞）→ 原字段名未知。
  处理：在 PBGenerated.h 的 APBGameMode 里补一个 `UPROPERTY(EditAnywhere) bool bGameServerJoinable;`
  （repo 与 UE 工程两份 PBGenerated.h 都直接改了；不是通过 patch 脚本）。注释写明来源与命名由来。
- 实现：`bGameServerJoinable = bJoinable;`
- smoke：`WORLD native-round7 update-gameserver-joinability=1 (want 1)`：SpawnActor<APBGameMode>() →
  true 后字段 true，false 后字段 false。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。
- 本轮也看了没落地的：PopUp 真实 callee 0x172A560（1100B 复杂）；ReturnPrevious / InGameReturnPrevious →
  MainMenuLayout 的 stacks（MenuStack 0x288 / PromptStack 0x298 / InGameMenuStack 0x290）active 检查后转发到
  CommonUI helper（符号缺失，语义未完全确定）。

## native 占位真实化 round 8：GetAimingRatio 实装（2026-12-18 21:4x）

- `APBCharacter::GetAimingRatio()`：exec thunk 0x17BA340 → **0x1562D50**：
  `al = CurrentHandsState(0x1881) - 5 ; if (al <= 2 && CurrentWeapon(0x18a8)) return *(float*)(CurrentWeapon+0x15d0) ; else 0`
  · 5..7 = UndeployingWeapon / DeployedWeapon / DeployingWeapon（EPBHandsState）。
- 0x15d0 在我们 PBGenerated 的 APBWeapon（精简骨架）里没有对应字段 → 在 APBWeapon 类补
  `UPROPERTY(EditAnywhere) float AimingRatio;`（repo + UE 工程两份 PBGenerated.h 都改）。
- 实现：`if (CurrentHandsState in 5..7 && CurrentWeapon) return CurrentWeapon->AimingRatio; return 0.0f;`
- smoke：`WORLD native-round8 aiming-ratio=1 (want 1)`：DeployedWeapon + weapon->AimingRatio=0.37 → 0.37；
  EmptyHand → 0；CurrentWeapon 置 null → 0。用完恢复原值、Destroy 临时 weapon。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。

## native 占位真实化 round 9：GetCurrentWeapon / GetAirTightness 实装（2026-12-18 21:5x）

- `APBCharacter::GetCurrentWeapon()`：exec thunk body **0x17BA810**：`mov rax,[rcx+0x18a8]; mov [r8],rax` → `return CurrentWeapon;`。
- `APBCharacter::GetAirTightness()`：**0x17BA400**：`if (DamageNormalComponent(0x1648)) return *(float*)(DNC+0x140)`（0x140 = UPBDamageNormalComponent::AirTightness）；
  `else return 80.0f`（rodata 0x14496ecf8 = 80.0）。注意：原生是直接读字段，**不调** UPBDamageNormalComponent::GetAirTightness。
  （原 placeholder 是 `DNC ? DNC->GetAirTightness() : 0.0f` → 两个值都错：0 → 80。）
- 同批 thunk 里读到的其它两个（未实现，缺字段）：`GetAirTightnessPercentage` 0x17BA440 = DNC ? DNC->[0x168]*DNC->[0x140] : 1.0；
  `GetMaxAirTightness` 0x17BAD50 = DNC ? max(*(float**)(DNC+0x160), 0) : 80.0（0x160 是指针、0x168 是 float，schema 里都没有）。
- smoke：`WORLD native-round9 currentweapon=1 airtightness=1 (want 1)`：
  CurrentWeapon 设/清 → GetCurrentWeapon 返回同指针/null；临时 DNC(AirTightness=42.5) → 42.5；DNC=null → 80.0；恢复原值。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。

## native 占位真实化 round 10：GetMaxAirTightness + GetAirTightnessPercentage（2026-12-18 22:0x）

- `APBCharacter::GetMaxAirTightness()` native 0x17BAD50：`if (!DamageNormalComponent(0x1648)) return 80.0f;`
  `rax=*(float**)(DNC+0x160); xmm1=*rax; return max(xmm1,0)`。
  实现加了一层 null 保护（原生对 0x160 的指针没判空）→ 空指针分支返回 0。
- `APBCharacter::GetAirTightnessPercentage()` native 0x17BA440：`if (!DNC) return 1.0f;`
  `else return *(float*)(DNC+0x168) * *(float*)(DNC+0x140)`（0x140=AirTightness）。
- 新增（**只在 UE 工程侧 PBGenerated.h 改的**；repo 的 PBGenerated.h 是旧骨架不含这些 getter 声明）：
  - APBCharacter：补 `float GetAirTightnessPercentage() const;` 声明
  - UPBDamageNormalComponent：补 `float* MaxAirTightnessPtr;`（0x160）、`float AirTightnessPercentageFactor;`（0x168）
    —— 两个 offset 都不在 dumper schema 里，名字是猜的（按语义）。
- smoke：`WORLD native-round10 max-airtightness=1 airtightness-percentage=1 (want 1)`：
  DNC->MaxAirTightnessPtr→35.5 → 35.5；→ -3 → 0；DNC=null → 80。AirTightness=40 × factor=0.5 → 20；DNC=null → 1.0。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。

## native 占位真实化 round 11：GetWeaponPartMgr + GetPartMesh1P 实装（2026-12-18 22:1x）

- `APBWeapon::GetWeaponPartMgr()` native exec thunk 0x1887B20：`mov rax,[rcx+0x1630] ; mov [r8],rax` → `return WeaponPartMgr;`。
  0x1630 不在我们生成的 APBWeapon 骨架里 → 给 APBWeapon 补 `UPROPERTY(EditAnywhere) UPBWeaponPartManager* WeaponPartMgr;`
  （repo + UE 工程两份 PBGenerated.h 都补，名字来自 getter 语义）。
- `UPartDataHolderComponent::GetPartMesh1P()` native 0x1797910：`mov rax,[rcx+0x1ed0] ; mov [r8],rax`。
  0x1ed0 = SDK schema 的 `PartMesh1P (UMeshComponent)`；PBGenerated 里该字段生成成 UObject* → `return Cast<UMeshComponent>(PartMesh1P);`
- smoke：`WORLD native-round11 getweaponpartmgr=1 getpartmesh1p=1 (want 1)`：
  临时 APBWeapon→WeaponPartMgr 设/清 → 返回同指针/null；临时 UPartDataHolderComponent→PartMesh1P=UStaticMeshComponent → 返回同指针，置 null → null。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。
- 另看但没落地：`UPBWidget::UpdateMemberIcons` native 0x16F9660 → jmp 0x141898590 —— 是 FindFunction(FName)→vtable[0x220] (ProcessEvent) 同款，FName 不可解（同 round4 阻塞）。

## native 占位真实化 round 12：GetPBCharacter 实装（2026-12-18 22:2x）

- `APBPlayerController::GetPBCharacter()`：exec thunk body **0xCA5070**：`mov rax,[rcx+0x5b0]; mov [r8],rax`
  → `return PBCharacter;`（SDK schema: offset 0x5b0 = `PBCharacter : APBCharacter*`；生成类里字段存在）。
- 说明：之前 smoke 一直观察到 GetPBCharacter 恒 null，是因为 smoke 从未给 `PCB->PBCharacter` 赋值（不是原函数返回 null）。
  这解释了 why "null keeps BP guards faithful" 的占位之前能跑通那么多路径。实现后 BP 的 `IsValid(GetPBCharacter())` 守卫
  在真实游戏里才会走"有角色"分支。
- smoke：`WORLD native-round12 getpbcharacter=1 (want 1)`：PCB->PBCharacter 设成临时 APBCharacter_BP_C → 返回同指针；
  置 null → null；恢复原值（原本 null）→ 旧断言不受影响。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。
- 备注：本轮没有其它 thunk-only 占位剩余（GetAirTightness/GetMaxAirTightness/GetCurrentWeapon/GetPartMesh1P/GetWeaponPartMgr 都已做）。

## native 占位真实化 round 13：BGM fade 状态操作（ContinueToPlayCurrentBGMusic / PauseCurrentBGMusic）（2026-12-18 22:3x）

- `UPBSoundManager::ContinueToPlayCurrentBGMusic` jmp target 0x1751040：
  `[0x104]=[0xfc](FadeInVolume); [0x108]=[0x100](FadeInSpeed); flags(0x10c) = (flags & 0xfe) | 2`
- `UPBSoundManager::PauseCurrentBGMusic` 0x1771F60：
  `flags(0x10c) |= 3; [0x104]=[0xf4](FadeOutVolume); [0x108]=[0xf8](FadeOutSpeed)`
- 0x104/0x108/0x10c 不在 dumper schema 里 → 给 UPBSoundManager 补三个字段（两份 PBGenerated.h 都补）：
  `float CurrentBGMusicFadeVolume; float CurrentBGMusicFadeSpeed; uint8 BGMusicFadeFlags;`（名字按语义猜）。
  0xf4..0x100 的四个 Fade* 字段 schema 里有（FadeOutVolume/FadeOutSpeed/FadeInVolume/FadeInSpeed）。
- 实现：照反汇编写状态机（Continue = 用 FadeIn 值去设 current + 清 bit0 置 bit1；Pause = flags|=3 + 用 FadeOut 值）。
- smoke：`WORLD native-round13 bgmusic-fade-continue-pause=1 (want 1)`：flags=1 → Continue → v=0.5/s=2/flags=2；
  Pause → v=0.25/s=4/flags=3。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。
- 其余 sound 占位（TriggerEvent_* 等）没有独立 native 体（walk 到共享 dispatcher 0x1BC15D0/0x1BAE500），仍 record-only，边界照旧（audio backend absent）。

## native 占位真实化 round 14：HandleLeaveOptionList == TrySave（尾部跳转同一本体）（2026-12-18 22:4x）

- `UPBSettingWidget::HandleLeaveOptionList` native 0x16CDAB0 = **`jmp 0x1416F88E0`** —— 和 TrySave 的本体
  （0x16F88E0）是同一个目标 → 语义就是 TrySave。
- 实现：`HandleLeaveOptionList() { TrySave(); }`（替换空 placeholder）。
- TrySave 本体依旧是 placeholder（round4 的阻塞：FindFunction(FName)→vtable[0x220] ProcessEvent 受 HasAnyChanged
  门控，但 FName 读不出）→ 只给它加了个计数 `GPBRecompSettingTrySaveCalls` 用来断言这次尾跳。
- smoke：`WORLD native-round14 handle-leave-option->TrySave=1 (want 1)`：NewObject<UPBSettingWidget> →
  调 HandleLeaveOptionList → TrySave 计数 +1。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。
- 本轮也看了没落地的：`UPBCustomizeUIManager::ExitRange` callee 0x16C9DE0（读 this+0x20 → IsA 检查 →
  FUN_14166E250(lVar1, delay, 0)；field 0x20 不在 schema，helper 未识别名）；`UPBSystemLibrary::SetGameData`
  → 0x1792BB0 → jmp 0x1418CC4D0（字符串/映射查表，复杂）；`UPBOptions::SaveOptions` → this+0x270
  (PBGameUserSettings) 虚表+0x270 调用(0)，虚表槽未识别。

## native 占位真实化 round 15：马拉松阶段盘点（2026-12-18 22:5x）

（本轮无源码改动，只做盘点 + 回归。goal rounds 2–14 的净成果：**17 个 native 占位替换为反汇编还原的实现**。）

### 已完成（native 依据 → 实现）
| 占位 | native | 实现要点 |
|---|---|---|
| UnBindGameInputComponetKey | 0x15C9C30 | InputComponent ActionBindings 里 ActionName=="Scoreboard" 的 RemoveAt |
| GetCurrentActivateInputDevice | 0x16971D0 | bOnlyGamepad && Keyboard → XboxController(2)，否则 field |
| SaveGameData | 0x86AFF0 | `ret 0` 空函数 |
| GetOnDeathWidget | 0x15B0EA0 | return OptionWidget.Get() (TWeakObjectPtr@0x7b4) |
| PushInGameMenu | 0x172CDF0 | MainMenuLayout(0x190)->InGameMenuStack(0x290)->AddWidget(class) |
| UpdateGameServerJoinability | 0x164CB50 | bool field 0x418 := arg（补 bGameServerJoinable） |
| GetAimingRatio | 0x1562D50 | HandsState 5..7 && weapon → weapon->AimingRatio(0x15d0)，else 0 |
| GetCurrentWeapon | 0x17BA810 | return CurrentWeapon(0x18a8) |
| GetAirTightness | 0x17BA400 | DNC ? DNC->AirTightness(0x140) : 80.0 |
| GetMaxAirTightness | 0x17BAD50 | DNC ? max(*ptr@0x160,0) : 80.0 |
| GetAirTightnessPercentage | 0x17BA440 | DNC ? factor@0x168 * AirTightness : 1.0 |
| GetWeaponPartMgr | 0x1887B20 | return WeaponPartMgr(0x1630) |
| GetPartMesh1P | 0x1797910 | return Cast<UMeshComponent>(PartMesh1P @0x1ed0) |
| GetPBCharacter | 0xCA5070 | return PBCharacter(0x5b0) |
| ContinueToPlayCurrentBGMusic | 0x1751040 | fade state: vol/speed←FadeIn*，flags=(flags&0xfe)|2 |
| PauseCurrentBGMusic | 0x1771F60 | flags|=3，vol/speed←FadeOut* |
| HandleLeaveOptionList | 0x16CDAB0 | jmp TrySave 本体 → TrySave() |

所有实现都有 smoke 行为断言（每轮 `native-roundN ...=1`），UBT exit 0 + `-world` smoke RESULT 0 fail 每轮已验。
为字段缺失补进 PBGenerated 的字段（名字多为按语义猜，已在 docs 注明）：bGameServerJoinable、AimingRatio、
MaxAirTightnessPtr、AirTightnessPercentageFactor、WeaponPartMgr、CurrentBGMusicFadeVolume/Speed/BGMusicFadeFlags。

### 剩余 41 个 TODO 占位（4 类阻塞）
1. **FName 不可解（BP event 通过 FindFunction 调用真实 UFunction）**：TrySave / TryBack / TryReset / UpdateMemberIcons
   —— 模式是 FindFunction(this, FName 全局) → vtable[0x220](fn, nullptr)，但 FName 全局(read 0x145C889xx)读不出字符串（无 name pool dump）。
2. **大 / 复杂本体，尚未切**：ExitTutorialPopUp 0x1712280 (1368B)、PopUp 0x172A560 (1100B)、OnConfirm→FUN_1415b7250、
   StartKillCamera 0x15C55E0、SetNormalNavigationConfig 0x15C2570、ResetInputKey 0x16B1330、ResetGameUserSettings 0x16B0EE0、
   GetWeaponSlotPartMap 0x15F4260、GetScreenPositionFromWorldLocation 0x175FB30、GetPayload、SetGameData 0x18CC4D0、
   Entry: ExitRange 0x16C9DE0 / ReturnPrevious / InGameReturnPrevious（CommonUI helper 语义未定）/ SaveOptions（虚表槽+0x270 未识别）。
3. **缺依赖（audio backend absent）**：UPBSoundManager 的 TriggerEvent_* / Stop* / Clear* 等 —— native 走共享 dispatcher，
   无独立本体；仍 record-only。
4. **BP asset 缺失 / 其它**：PCDeps 里的 FreeCamChar/PBCharacter_BP 等占位；UPBDamageNormalComponent 自己两个 getter
   （没有 symbol 行，无 native 依据）。

### 状态
- 本轮回归：UBT exit 0，`-world` smoke RESULT 0 fail。
- goal 保持 active，剩 5 轮继续（下一轮可回大件 OnConfirm / ExitTutorialPopUp，或用 capstone 继续挖小函数）。

## native 占位真实化 round 16：IsInCharacterLifeStatus 实装（2026-12-18 23:0x）

- `APBCharacter::IsInCharacterLifeStatus(EPBCharacterLifeStatus)`：exec thunk 0x17BB830 → **0x156B8F0**：
  `cmp byte ptr [rcx+0x20e0], dl ; sete al ; ret` → `return CharacterLifeStatus == InStatus;`
  （SDK schema：0x20e0 = `CharacterLifeStatus : EPBCharacterLifeStatus` ✓ 枚举 Alive/KnockedDown/Dead ✓）
- 坑：`APBCharacter_BP_C` 在 PCDeps 里有一个 **BP 级同名 override**（占位 return false，BP asset 缺失）→
  SmokeChar 是 BP 子类，第一次 smoke 调到的不是我们改的 native 基类实现，断言=0。改法：smoke 用
  `W->SpawnActor<APBCharacter>()` 的**原生基类**实例测（设 Dead → Dead true / Alive false）。
  BP 子上那个 override 仍是占位（PCDeps，BP asset 缺失），未动。
- smoke：`WORLD native-round16 is-in-character-life-status=1 (want 1)`。
- 实测：UBT exit 0；`-world` smoke RESULT 0 fail。

## native 占位真实化 round 17：全模式回归确认（2026-12-18 23:1x）

17 个 native 实现落地后，把 PBRecompSmoke 四个模式全跑一遍（同一构建，非增量）：
- default → RESULT: 0 fail(s)（exit=1 = 既有 Content malformed-tag 基线）
- `-world` → RESULT: 0 fail(s)
- `-world -pcr` → RESULT: 0 fail(s)
- `-world -lp` → RESULT: 0 fail(s)；`WORLD LP slate=0 lp-create=1 ... exitTut=1 exitTut-route=1 mgr=1 rolesel-widget=1 ...` 全 1
- 旧边界行不变：`popup-calls=0 (subsystem null ... want 0)`、`push-in-game ... num=0 (headless widget-pool null ...)`、`slate=0`。
→ 这轮 native 真实化没有破坏任何既有断言（含 round22/23 的 -lp 链）。

（本轮无源码改动。）

## native 占位真实化 round 18：手接文档（2026-12-18 23:2x）

- 新增 `docs/k2/native-handoff.md`：工具用法（native_lookup.py / disasm_rva.py / symbols_verified 列）、
  方法步骤与陷阱（native_rva 假目标列表、thunk-only 行、PBGenerated 两份差异、BP 子类 shadow）、
  17 个已完成函数清单（含 native 地址）、剩余候选的 callee 地址与已读到的结构。
- 供后续 session 接力用。本轮无源码改动。

## native 占位真实化 round 19：终章（2026-12-18 23:3x）

马拉松收尾（goal-53f6060a，19/20 轮）：
- 净成果：**17 个 native 占位按反汇编还原实现**（清单见 docs/k2/native-handoff.md），每个都有 smoke 行为断言
  `native-roundN ...=1`，每轮 UBT exit 0 + `-world` smoke RESULT 0 fail；round 17 还跑了 default / -world / -world -pcr /
  -world -lp 四模式全 RESULT 0 fail。
- 产出工具：out/native_lookup.py（repo 有副本）；capstone 反汇编套路（disasm_rva.py）。
- 补齐的 PBGenerated 字段（名字按语义猜，注释注明 offset）：bGameServerJoinable、AimingRatio、
  MaxAirTightnessPtr、AirTightnessPercentageFactor、WeaponPartMgr、CurrentBGMusicFadeVolume/Speed/BGMusicFadeFlags。
- 剩余 40 个 TODO 占位分 4 类阻塞（FName 不可解 / 大本体未切 / 音频依赖缺失 / BP asset 缺失），已全部写进
  docs/k2/progress.md round15 盘点 + docs/k2/native-handoff.md（含候选 callee 地址）。
- 下一阶段建议：按 handoff 文档接 OnConfirm（FUN_1415B7250）/ ExitTutorialPopUp / StartKillCamera 等大件；
  或回到 6624 ConfirmPage 的 Slate/PIE 验证（round22/23 的 -lp 链 + -lpconfirm 崩溃边界）。
- 本轮无源码改动。goal 收尾。

## Agent Teams 整合 round 24：FName 家族 + GetWeaponSlotPartMap + GetFloatOption（2026-12-18 21:5x）

队员只读报告落地（task-4 `fname`、task-6 `misc`；lead 整合/构建/断言）。报告在 `out/team/fname.md`、`out/team/misc.md`。

### 1. FName 全局解出（fname）

- 4 个 FName 全局都在 `.data` 的 **BSS 尾部**（文件 raw 不覆盖），启动期 `_initterm` 数组里的 thunk
  (`mov r8d,1; lea rdx,宽串; lea rcx,全局; jmp 0x1419D3BF0`) 用宽字符串构造，运行时写入。之前按文件偏移读到
  `.pdata` 字节，所以「不像 FName」——不是重定位。
  - TrySave → **`K2_ShowSaveConfirmPage`**（全局 0x145C889D0）
  - TryBack → **`K2_TryBack`**（0x145C889E0）
  - TryReset → **`K2_ShowResetConfirmPage`**（0x145C889A8）
  - UpdateMemberIcons → **`K2_UpdateMemberIcons`**（0x145C8C530）
  - 0x141BC43E0 = `UObject::FindFunctionChecked`（找不到 Fatal：「Failed to find function %s in %s」）→ vtable[0x220] ProcessEvent。
- 附带全量 **3071 个 `.data` FName 全局 → 字符串** 表：`out/team/fname_global_map.tsv`（+ `.json`、`fname_resolve.py`）。
  以后 native 里 `mov rdx,[rip+…]` 的 `.data` FName 可直接查表。
- 实现（`PBRecompNativeExt2.cpp`）：
  - 新增 `UPBOptions::HasAnyChanged()`（PBGenerated 声明；遍历 `SettingOptionMap`，任一 option `bIsDirty` 即 true；
    native 0x169A980，SDK `bIsDirty` off 0x65）。
  - `TrySave`：`HasAnyChanged()` 为真才走 `FindFunction("K2_ShowSaveConfirmPage")` → `ProcessEvent(fn, nullptr)`；
    保留 `++GPBRecompSettingTrySaveCalls`（round14 断言）。
  - `TryBack` / `TryReset` / `UpdateMemberIcons`：`FindFunction(名字)` → `ProcessEvent(fn, nullptr)`。
  - **端口用 `FindFunction` + null 检查**（原版 `FindFunctionChecked` 缺接收者会 Fatal；裸 `UPBSettingWidget`/`UPBWidget`
    没有 BP 接收者）。
  - 接收者：`UUMG_SettingBase_C` 的 4 个 `K2_*` 是 UHT 注册的 UFUNCTION（`PBRecompUMGSettingBase.h`），
    smoke 里 `FindFunction` 非空；TryReset/TrySave 经 `UPromptManager::PopUp` 计数端到端验证。
    `UpdateMemberIcons` 在 recompiled 工程里没有接收者（shipping 接收者 `GameEffect_BP_C` 未 recompile）→
    用 smoke-only 子类 `UPBRecompSmokeK2Widget`（`UFUNCTION K2_UpdateMemberIcons`）证明 `FindFunction → ProcessEvent`；
    另一个无接收者实例验证 null-safe no-op。**诚实边界**：`GameEffect_BP_C` 仍缺，产品路径上该调用目前是安全 no-op。
- 行为断言（`-world -lp`）：
  `WORLD LP round24 fname-names=1 tryreset=1 tryback=1 trysave-gated=1 trysave-dirty=1 updateicons=1 updateicons-noreceiver=1 (want all 1)`
  （TryReset 使 PopUp 计数 +1；干净 SettingOptionMap 时 TrySave 不弹；塞入 dirty option 后 +1；TryBack 无监听不崩）。

### 2. GetWeaponSlotPartMap（misc）

- thunk 0x188E360 → 真体 **0x15F4260**（symbol native_rva 0x1BAE710 是 TLS guard 假目标）：
  `WeaponSlotMap.Find(InWeapon)`（TMap，stride 0x60）命中返回 `FWeaponSlotPartInfo::TypePartMap` 的拷贝；未命中返回空 map。
- 实现：`WeaponSlotMap.Find(const_cast<APBWeapon*>(InWeapon))` → `Found->TypePartMap`，miss 返回空 TMap。
- smoke：`WORLD native-round24 get-weapon-slot-part-map=1 (want 1)`（命中且指向同一 holder / 另一把武器 miss / null key miss）。

### 3. GetFloatOption（misc）

- thunk 0x1834250 → **0x1697650**：`PBGameUserSettings`（this+0x270）为空返回 0.0f，否则尾调 **0x175C640**——
  39 段 `FName(ANSI literal)` 比较链，命中返回对应 float 字段（0x124..0x1bc = `UProjectBoundaryUserSettings` 的 39 个连续 float 属性），否则 0.0f。
- 实现：39 个 `if (OptionName == FName(TEXT("字段名"))) return S->字段;`；空指针/未知名 → 0.0f。
- **不改名字表**：BP 回调传的 `"MouseSpeed"` / `"MouseADSSpeed"` 不在 39 名里（原版同样返回 0）；占位时也是 0 → 既有灵敏度断言不受影响。
- smoke：`WORLD native-round24 get-float-option=1 (want 1)`（null → 0；4 个字段往返；未知 → 0）。
- `SetFloatOption` 仍占位（依赖 17KB 写字段 helper / pending TSet / 回调，未切）。

### 验证

- UBT exit 0（`build_r24.log`，132s）；同一构建 PBRecompSmoke 四模式：default / `-world` / `-world -pcr` / `-world -lp`
  全部 **RESULT: 0 fail(s)**（exit=1 是既有 Content malformed-tag 基线）。
- 新断言全 1；旧断言不变（`native-round14 handle-leave-option->TrySave=1`、`SettingBase ... popup-calls=0 (subsystem null ... want 0)`、
  `-lp` 行全 1、`slate=0`、push-in-game num=0 边界）。
- 净变化：native 占位真实化 **17 → 23**（+ TrySave、TryBack、TryReset、UpdateMemberIcons、GetWeaponSlotPartMap、GetFloatOption）；
  另新增 helper `UPBOptions::HasAnyChanged`。`PBRecompNativeExt2.cpp` 的 TODO(F) 37 → 31。
- 改动文件：`ue/Source/ProjectBoundary/{PBGenerated.h, PBRecompNativeExt2.cpp, PBRecompSmokeCommandlet.h, PBRecompSmokeCommandlet.cpp}`
  （已同步 `ue/Source/ProjectBoundary` 副本）。
  ⚠ 已知既有差距：`PBGenerated.h` 的 UE 侧副本仍比 repo 副本多 round10 之后补的字段/声明（repo 副本是旧骨架）；
  本轮 `HasAnyChanged` 两边都加了，UE 侧仍是构建实际使用的那份。**→ round 29 整理时已同步（repo 副本 = UE 侧副本）。**

## Agent Teams 整合 round 25：StartKillCamera + SetNormalNavigationConfig（killcam 报告，2026-12-18 22:0x）

报告：`out/team/killcam.md`（task-2，killcam）。

### StartKillCamera 0x15C55E0（thunk 0x1844160）
- **不是大件**：`FUN_15c55e0.cpp` 是 Ghidra 串流，真体 = `0x15C55E0..0x15C57D4`（500B，5 个 .pdata 分片；0x15C57E0 起是下一个函数）。
- 语义：`if (byte[this+0x6B8]) return;` → `TM=GetWorld()->GetTimerManager(); if (TM.IsTimerActive(handle@0x6C0)) return;` →
  `Delay>0`：`TM.SetTimer(handle, TFunction{[this]{Body}}, Delay, loop=false, FirstDelay=-1.0f)`；否则立即 `Body()`。
- 回调 `0x15A0050`：flag=1 → `StartKillCamLocation(0x6A0) = Pawn ? Pawn->GetActorLocation() : PlayerCameraManager->GetCameraLocation()`；
  `KillCamFocusActor(0x698)==null` → `Z += 600.0f`；`MyPBHUD(0x5A8)` 非空 → `ProcessEvent("K2_StartKillCamera")`；
  尾 → `ProcessEvent("NotifyStartKillCamera")`。
- 新增 PBGenerated 字段（native-only，SDK 空洞，名字猜）：`bKillCameraStarted`(0x6B8)、`KillCameraTimerHandle`(0x6C0)
  （两份 PBGenerated 都加；UE 侧在 `StartTPCameraLocation` 后，repo 侧在 `OnStateNameChange` 前）。
- `PBRecompPlayerControllerBP.h`：给 `NotifyStartKillCamera` / `NotifyStopKillCamera` 补 `UFUNCTION(...)`
  （原为普通 C++ 方法 → `FindFunction` 找不到；UHT 重生成）。`MyPBHUD` 的 `K2_StartKillCamera` 接收者
  `PlayerHUD_BP_C` 仍未 recompile → null-safe 跳过；smoke 用 `APBRecompSmokeKillCamHUD` 子类证明该分支。
- 与 native 的**偏差（已记录）**：`else if (PC->PlayerCameraManager)` 判空保护（native 会解引用空指针），
  `GetWorld()` 判空；`TFunction` 裸 `this` 捕获与 native 一致。

### SetNormalNavigationConfig 0x15C2570（thunk 0x1843E70）
- 操作 `FSlateApplication::Get().GetNavigationConfig()->KeyEventRules`：8 条默认规则
  `Left→Left, Gamepad_DPad_Left→Left, Right→Right, Gamepad_DPad_Right→Right, Up→Up, Gamepad_DPad_Up→Up, Down→Down, Gamepad_DPad_Down→Down`
  （= 引擎 `FNavigationConfig` 构造默认；镜像 `SetOptionsNavigationConfig` 只删横向 4 条）。
- 8 个 FKey/FName 全局从 `_initterm` 的 ASCII 字面量 thunk 解出（fname 表是 wide 变体，未收录这 8 条）。
- 实现：`PBRecompApplyNormalNavRules(FNavigationConfig&)` helper（8 个 `Rules.Add(EKeys::…, EUINavigation::…)`）+
  `SetNormalNavigationConfig`：**保留 `++GPBRecompSetNormalNavCalls`**，`!FSlateApplication::IsInitialized()` → return（headless 无 Slate）。

### 验证（round 25）
- smoke 新断言（`-world`/`-world -lp`）：
  - `WORLD PC_BP native-round25 startkillcam-immediate=1 timer-armed=1 event-dispatch=1 (want 1/1/1)`
    （0 延迟：flag=true、loc=(0,0,600)、handle invalid；timer：handle valid+IsTimerActive+rate 0.5，二次调用早退；
     BP 控制器：HUD K2 接收器计数=1 + NotifyStartKillCamera→ubergraph 7340→bIsInDyingCameraState=true，测后 NotifyStop 复位）
  - `WORLD PC_BP native-round25 setnormalnav-guard=1 setnormalnav-rules=1 (want 1/1)`（guard 计数 + helper 8 条映射）
- 边界：headless 无 Slate → 实际修改 Slate 的 `KeyEventRules` 只能在 PIE/真 Slate 验；timer 只验 armed（未手动 `TM.Tick` 触发到期）。

## Agent Teams 整合 round 26：OnConfirm 0x1415B7250（onconfirm 报告，2026-12-18 22:1x）

报告：`out/team/onconfirm.md`（task-1，onconfirm）。

- 真体 `0x1415B7250`（thunk 0x1842B50 的 call；symbol native_rva 0x1BADA00 是 TLS guard 假目标；0x15B7280 是同一函数的 funclet）。
- 语义：`if (ConfirmInfoQueue.Num()>0) { Info=Last(); RemoveAt(Num-1,1,true); }` → **`Callback.ExecuteIfBound(bConfirm)`**
  → 若队列仍非空：`ProcessEvent(this, "NotifyOnConfirmMessageShowUp", &Last())`。**LIFO**。
  反编译的 「HasSelectedRole/GetActiveCameraComponent」是假名（0x1419D72D0=FName!=None helper，0x141BE1AA0=FWeakObjectPtr::Get）。
- `FConfirmInfo`（0x78）：补 `FScriptDelegate Callback;`（SDK `TDelegate<void(bool bConfirm)>` @0x64；16B 同布局）。
  **坑：`FScriptDelegate` 不能做 `UPROPERTY`（UHT: Unrecognized type）→ 普通成员**（同文件其他 `TArray<FScriptDelegate>` 写法）。
- `APBPlayerController`：补 `TArray<FConfirmInfo> ConfirmInfoQueue;`（SDK 私有 pad `Pad_7F0[0x120]`；0x7F8/count 0x800/cap 0x804）。
- 实现：LIFO pop → `Callback.GetFunctionName()!=None` → `GetUObject()` → `FindFunction(name)` → `ProcessEvent(fn,&bConfirm)`；
  队列仍非空 → `FindFunction("NotifyOnConfirmMessageShowUp")` + null 检查 → `ProcessEvent(fn,&Next)`。
  保留 `++GPBRecompOnConfirmCalls/GPBRecompLastOnConfirm`（round12 断言）。
- **生产者穷举**：PC 队列(0x7F8) / HUD 队列(0x310) 无 native 写方；只有 `UPBLocalPlayer` 队列(0x2D8) 有写方
  （`APBPlayerController::ShowConfirm` → LP、`UPBLocalPlayer::ShowConfirmPage`）。所以实机 OnConfirm 大概率队空只计数；
  要验必须 smoke 手工 Add 队列（本构建即如此）。LP 三件套（ShowConfirm/ShowConfirmPage/ClickButton/OnlyCloseConfirmPage）
  是另一任务范围，未做。
- recomp 坑：`NotifyOnConfirmMessageShowUp` 在 `APlayerController_BP_C` 是非 UFUNCTION（且 ubergraph 6624 会撞 Slate
  ConfirmPage 边界）→ 生产实现走 `FindFunction`+null（no-op）；smoke 用 `APBRecompSmokeConfirmPC` 子类（同名 UFUNCTION）+
  `UPBRecompSmokeConfirmReceiver`（`UFUNCTION K2_SmokeConfirm(bool)`）验证弹栈/Callback/尾部事件。

### 验证（round 26）
- `WORLD PC_BP native-round26 onconfirm-empty=1 lifo-callback-tail=1 second=1 unbound=1 (want all 1)`
  （空队列只计数；A/B 入队 → OnConfirm(false) 弹 B→RB(false)、队剩 A、tail 传 A；OnConfirm(true) 弹 A→RA(true)、队空不再 tail；
   未绑 Callback 只弹不崩）。
- round 25 + 26 同一构建：UBT exit 0；PBRecompSmoke 四模式（default / -world / -world -pcr / -world -lp）全 **RESULT 0 fail**。
- 净变化：native 占位真实化 **23 → 26**（+ StartKillCamera、SetNormalNavigationConfig、OnConfirm）；
  `PBRecompNativeExt2.cpp` TODO(F) 31 → 28。新增字段：bKillCameraStarted、KillCameraTimerHandle、FConfirmInfo::Callback、ConfirmInfoQueue；
  `PBRecompPlayerControllerBP.h` 两个 NotifyKillCamera 加 UFUNCTION；smoke-only 类 3 个（KillCamHUD / ConfirmPC / ConfirmReceiver）。

## Agent Teams 整合 round 27：PromptManager 数据面（ExitTutorialPopUp + PopUp，popup 报告，2026-12-18 22:2x）

报告：`out/team/popup.md`（task-3，popup）。**Phase 1（数据面）已落地；widget 侧（Phase 2）与回调动作（Phase 3）未做**，边界见下。

### 结构 / 语义（native 证据在报告 §3–§6）
- 两函数同骨架：构造 0x58B entry（Title@+8、Description@+0x20、TArray<Option*>@+0x38、OnExit delegate@+0x48；
  Option={FText@0, TDelegate@0x18}）→ `PromptEntries(this+0x40).Insert(entry, 0)` → 若 `this+0x50==0 && Cast<ULocalPlayer>(GetOuter())`：
  `Mgr = LP->GetSubsystem<PBMainMenuManager>()` → 若 Mgr：`ShowPrompt(Mgr,&Entries.Last())` 且 `this+0x50=1`（**Mgr 非空就置 1**，与 layout/widget 无关）。
- `ShowPrompt 0x14172CE20`：`if (Mgr->MainMenuLayout@0x190) { W=AddWidget(PromptStack@Layout+0x298, ActivatablePromptWidgetClass@Mgr+0x198);
  if (Cast<PBPopUpWidget>(W)) { 写 TitleText@0x320/DescriptionText@0x338/OptionTitleTexts@0x350/OptionClickDelegates@0x360/
  ExitDelegate@0x370; ProcessEvent("K2_RefreshPopUp") } }` —— Phase 2，headless 不可达（UUMG_Prompt_C 未 recompile、无 Slate）。
- `ExitTutorialPopUp 0x1712280`：硬编码 NSLOCTEXT("PopUpPage")：Title "MENU"、Desc "YOU ARE IN TUTORIAL"、
  选项 **[0] "LEAVE TUTORIAL"、[1] "CANCEL"**（顺序是硬证据）；CANCEL/OnExit → `CloseExitTutorial`，LEAVE → 0x1415AE4B0（未识别）。
- `PopUp 0x172A560`：第 4 参 FScriptDelegate 存 `this+0x30`；每个选项建 delegate 捕获 `{index, this}`；
  点击 → `obj=weak.Get(); fn=FindFunction(obj, name); ProcessEvent(obj, fn, &index)`（0x141702AF0）。
- 新增 PBGenerated（两份）：`FPBRecompPromptOption` / `FPBRecompPromptEntry`（plain C++ 值类型，放在 UPBPromptManager 前）；
  `UPBPromptManager` 字段：`FScriptDelegate InPromptOptionClick`(0x30)、`TArray<FPBRecompPromptEntry> PromptEntries`(0x40)、
  `bool bPromptShown`(0x50)（ULocalPlayerSubsystem 在 4.27 是 0x30 字节 → 偏移与 native 一致；名字是约定名）。
- 实现（`PBRecompNativeExt2.cpp`）：`PBRecompPromptGetManager`（`Cast<ULocalPlayer>(GetOuter())->GetSubsystem<UPBMainMenuManager>()`）、
  `PBRecompPromptTryShow`（按 native 偏移 0x190/0x198 读 layout/class；PBGenerated 的 UPBMainMenuManager 布局漂移，成员偏移≠native；
  layout+class 都非空时只打日志——Phase 2 边界）、`PBRecompPromptInvokeOption(PM,index)`（0x141702AF0 等价，非 static 供 smoke 调）、
  `PopUp` / `ExitTutorialPopUp` 实装。保留 `GPBRecompPopUpCalls` / `GPBRecompExitTutorialPopUpCalls` 计数与 `GPBRecompLastPopUpTitle`。
  **坑**：头文件形参名 `InPromptOptionClick` 与成员同名 → C4458 当错误，定义里改形参名 `InClick`，成员用 `this->`。

### 验证（round 27，同一构建）
- `-world`：`WORLD native-round27 exitTut-cdo-queue=1 cdo-shown=0 (want 1/0)`（CDO outer 不是 LP → entry 入队但无 manager，bPromptShown 保持 0）。
- `-lp`：`WORLD LP round27 exitTut-data=1 exitTut-queue2=1 popup-data=1 popup-click=1 (want all 1)`
  （首次 ExitTutorialPopUp：队列 1 项、Title=MENU/Desc=YOU ARE IN TUTORIAL/2 选项顺序正确/delegates bound/bPromptShown=true；
   K2_OpenExitTutorial 后队列=2；PopUp 直接调用：Title/Desc/Options/第 4 参存下，计数+1；
   `Options[1].OnClick.ExecuteIfBound()` → `PBRecompPromptInvokeOption(PM,1)` → smoke 接收器 `K2_SmokePromptOption(int32)` 收到 1）。
- UBT exit 0；PBRecompSmoke 四模式（default / -world / -world -pcr / -world -lp）全 **RESULT 0 fail**。
- 净变化：占位真实化 **26 → 28**（ExitTutorialPopUp、PopUp 为 Phase-1 数据面完成）；NativeExt2 TODO(F) 28 → 26。
  新增 smoke-only 类 `UPBRecompSmokePromptReceiver`。

### 边界（**必须保留在交接里**）
- **Phase 2 未做**：AddWidget → Cast<PBPopUpWidget> → 写 widget 数据 → `ProcessEvent("K2_RefreshPopUp")`；需 UUMG_Prompt_C + 真 Slate/PIE。
  headless 下 `MainMenuLayout` 预期 null（本构建 layout+class 读到非空才会打日志，实际 smoke 未进该分支，bPromptShown 仍为 true）——
  即 `LP->GetSubsystem<UPBMainMenuManager>()` 的子类回退确实命中了 `UPBMainMenuManager_BP_C`。
- **Phase 3 未做**：CANCEL/OnExit 的 `CloseExitTutorial`、LEAVE 的 0x1415AE4B0、`0x14170B510` 的 timer 段未识别；
  **谁复位 `bPromptShown`、谁从 PromptEntries 弹元素未定位**（所以队列只会增，不会自动清）。
- 选项 OnClick（CANCEL/LEAVE 的语义动作）目前是空 lambda（仅记录证据注释）；PopUp 的选项 index 派发已实现并被 smoke 验证。

## Agent Teams 整合 round 28：`-lpconfirm` + `FSlateApplication::Create()` → 6624 ConfirmPage 跑通（pie 报告，2026-12-18 22:3x）

报告：`out/team/pie.md`（task-5，pie）；补丁 `out/pie/slate_lpconfirm_minimal.patch`。**验证能力突破，非 native 実装数变化。**

- **关键发现**：round23 的失败是把 `FSlateApplication::Create()` 与 `-AllowCommandletRendering` 绑在一起（后者的启动崩在
  `LoadSpecialMaterial`，根本走不到 smoke）。**只调 `FSlateApplication::Create()`、不带该 flag 即可**：commandlet 下
  `FSlateApplication::Create()` 不要求 renderer/window（`EKeys::Initialize` + `FCoreStyle` + 平台应用 + `CurrentApplication = new FSlateApplication()`）。
  于是 `HasFocusedDescendants → FSlateApplication::Get()` 不再 assert，6624 的 `AddToViewport → AddToScreen → TakeWidget →
  Construct → ShowIn → Set_Info` 整条跑通。
- 补丁（`PBRecompSmokeCommandlet.cpp`，`-lp` 块开头、`bHadSlate` 之前；`-lpconfirm` 仍 opt-in）：
  `if (Params.Contains(TEXT("lpconfirm")) && !FSlateApplication::IsInitialized()) { FSlateApplication::Create(); }`
  并新增输出字段 `slate-create-attempt`；`-lp`（无 lpconfirm）保持 `slate-create-attempt=0 slate=0`。
- round23b 断言（折进 `-lpconfirm` 块）：
  - `confirm-delegate-bound`：`PCL->ConfirmPage->Ret_bool_.Num()==1 && Ret_bool_[0].IsBound()`（Set_Info 绑上了 delegate）
  - `confirm-callback`：`ConfirmPage->OnYesClicked()` → `Confirm(true)` → `BroadcastRetBool` → `PC::OnConfirmFromUI(true)` →
    `OnConfirm(true)`：`GPBRecompOnConfirmCalls` +1 且 `GPBRecompLastOnConfirm==true`。
- 实测（真实工程、round28 构建）：
  `UE4Editor-Cmd.exe <uproject> -run=PBRecompSmoke -world -lp -lpconfirm -stdout -unattended -nosplash -log` →
  `WORLD LP slate-create-attempt=1 slate=1 lp-create=1 ... endwarm=1 (want all 1)`、
  `WORLD LP round23 confirmflow=1 (want 1)`、`WORLD LP round28 confirm-delegate-bound=1 confirm-callback=1 (want both 1)`、
  `RESULT: 0 fail(s)`；日志无 `Assertion failed` / `HasFocusedDescendants` 崩。
- 回归：default / `-world` / `-world -pcr` / `-world -lp` 全 **RESULT 0 fail**（`-lp`：`slate-create-attempt=0 slate=0`，round24–27 断言全 1）。
- **边界（诚实）**：这是 commandlet + 真 `FSlateApplication` 对象（无 renderer / 无窗口 / 无 `UGameViewportClient`），**不是 PIE**；
  `World->GetGameViewport()==nullptr` → `AddToScreen` 的 canvas 无强引用 → 事后 `IsInViewport()==0`、`GetCachedWidget()` 失效
  （**不要当断言**）；`UCard_ConfirmPage_C` 子控件/动画指针全 null → 视觉/焦点/动画未验。
  完整编辑器能启动（pie/editor_probe1.log）但 Python 触达不到非 UFUNCTION 的 6624 入口、工程无 `.umap` → PIE 路线未继续。
  `-AllowCommandletRendering` 仍是禁区（沿用 round23 结论，本轮未重跑）。
- 队友副作用（pie 报告 §9）：曾放临时 `Content/Python/init_unreal.py`（已删、未执行）；一次副本构建因 UBT 继承真实工程
  Intermediate action history 误用真实工程**自身未改源码**重编了一次；pie 的隔离副本（仓库外，~3–4GB，可删）保留；repo 未被 pie 写入。
- 状态：**6 名队员报告全部整合完毕**（task-1..6 完成）；native 実装 28 个；四模式 + `-lpconfirm` 全绿。

## 仓库整理 round 29：docs 重组 + 源同步（2026-12-18 22:2x）

非功能轮（无 native 実装变化）。目的：把仓库彻底整理干净（尤其是一大堆 md）。

### docs 重组（旧 → 新）
- 顶层只留：`README.md`（文档入口）、`STATUS.md`（现状一页纸）、`ROADMAP.md`（fwk 方向，原 `fwk-roadmap.md`）。
- `docs/k2/`：主线 —— `progress.md`（原 `k2-estage-progress.md`）、`native-handoff.md`、`pc-uppergraph-notes.md`、
  `bytecode-reversing.md`、`rewrite-summary.md`、`sdkcompile-summary.md`、`gap-to-opensource.md`、
  `task-full-opensource.md`（原 `TASK-完全开源.md`）、`disasm/`（原 `k2-disasm/`）；新增 `k2/README.md`。
- `docs/side-lines/`：`README.md`（原 `SIDE-LINES.md`）+ `pak-signing/`（8 文档 + 原 `branch-package/`）、
  `nova-01/`（4）、`metaserver/`（6）、`early-stages/`（原 `docs_STAGE_A..F` + C/D 总结 + D 阶段进度，共 9）。
- `docs/reference/`：`project-report.md`、`artifacts.md`、`known-rvas.md`（原 `handoff/`）。
- `docs/archive/`：`k2-status-summary.md`、`mainline-status.md`、`goal-global.md`、`confirm-draft.txt`、
  `sessions/`（5 个 `SESSION-*`）—— 不再更新；新增 `archive/README.md`。
- 旧 `docs_` 前缀 / `SESSION-*` / `k2-*` 名字统一改成 kebab-case；全局更新 37 个文件的 133 处引用
  （`docs/<old>` 与裸文件名都改；含 ue 源码注释里的 docs 路径）。
- 新写/重写：`docs/README.md`（全部文档一览 + 维护约定）、`docs/STATUS.md`（数字 / 验证基座 / native 28 表 / 未完成 / 边界）、
  `docs/k2/README.md`、`docs/side-lines/README.md`、`docs/archive/README.md`。
- 根 `README.md`：加文档入口、更新目录表与状态段；NOVA-01「进对局」加用户经验注（走 BRT 可进对局、不能改枪，未由本项目实测）。
- `REPRODUCE.md`：修正「PBGenerated.h 不在仓库」等过时说法；`ue/README.md`、`ue/PBGENERATED_PATCHES.md` 同步修正。

### 源同步 / 清理
- `ue/Source/ProjectBoundary/PBGenerated.h`：UE 工程侧（构建实际使用，含 round10–28 全部手补）→ 同步进 repo
  （此前 repo 是旧骨架，差 ~300 行）；并去掉重复 include（`GameFramework/GameState.h`×190、
  `CommonActivatableWidgetSwitcher.h`×19，共删 207 行）。
- 同步后 repo `ue/Source/ProjectBoundary/*` 与 UE 工程侧副本 **完全一致**（逐文件 hash 相等）。
- 重编 + smoke：UBT exit 0；`-world -lp` RESULT 0 fail（round24–27 断言全 1）；去重复 include 前后行为不变。
- 删除 repo 里 `__pycache__`（5 个目录，本就被 .gitignore 忽略）。
- 路径：占位符 `C:\Users\USER\...` 统一改为**相对路径 / 环境变量**（见下一节「round 30」）。
- 外部：pie 的隔离副本（仓库外 3–4GB）保留未删，可删。
- 验证：`docs/` 引用检查 0 条失效（`docs/...` 路径全部存在；仅剩下代码片段里 `[x](y)` 的误报）。

## 仓库整理 round 30：全部改相对路径（clone 即可复现）（2026-12-18 22:3x）

目标：仓库里**不再有写死的绝对路径**；别人 clone 下来按 `REPRODUCE.md` 就能复现。

### 约定（写进 `REPRODUCE.md` §0「路径约定」）
- **仓库根 = 工作区根**；生成物在 `out/`、`work/`、`_handoff/`、`thirdparty/`（都不入库）；
  `ue/` 就是 UE 工程目录；`tools/` `ghidra/` `patches/` `modtools/` `metaserver/` 入库。
- 外置路径走环境变量：`RE_ROOT`（默认仓库根）、`BOUNDARY_GAME_DIR`（默认 `../boundary-game`）、
  `UE427_ROOT`（默认 `%ProgramFiles%\Epic Games\UE_4.27`）、`BRT_DIR`（默认 `<RE_ROOT>/BRT`）、
  `PB_CL` / `PB_DUMPBIN` / `PB_LLVM_OBJDUMP`（可选，默认走 PATH）。
- 旧工作区若想继续用：`set RE_ROOT=..\RE`（仍是相对路径），代码不用改。

### 改了什么
- **48 个 Python 脚本**（`tools/` 45 个 + `ue/` 2 个 + gen_ue_types 等）：顶部统一注入
  `_REPO/_RE/_GAME/_UE/_UE427/_BRT` 解析；`r"C:\Users\...\RE\out"` → `os.path.join(_RE, "out")`……
  （`tools/` 与 `ue/` 的脚本都用 `dirname(dirname(__file__))` 当仓库根）。
- **12 个 Ghidra .bat**：顶部 `set "RE_ROOT=%~dp0.."`，路径用 `%RE_ROOT%\...`；`-scriptPath` 改指 `%RE_ROOT%\ghidra`。
- **3 个 Ghidra watcher .ps1 + env.ps1**：`$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path`；`scripts\` → `ghidra\`。
- `patches/.../Entry.cpp`：探针日志改 `PB_PROBE_LOG` 环境变量（默认相对 `client_probe.log`）。
- `modtools/core/game.py`：游戏目录探测去掉 `Desktop\边境项目\...` 猜测，改 `BOUNDARY_GAME_DIR` + 仓库同级/内部 `boundary-game`。
- `.gitignore` 增补 `ue/Binaries|Intermediate|Saved|DerivedDataCache|Content`、`thirdparty/ghidra_*|jdk*|repak|rizin|x64dbg`。
- 文档：`RE/out`→`out`、`RE/work`→`work`、`RE/tools`→`tools`、`RE/_handoff`→`_handoff`、`RE/thirdparty`→`thirdparty`
  等全局替换（20 个 md）；`C:\UEProjects\ProjectBoundary`→`ue/`；`C:\Users\...\RE`→仓库根相对路径；
  外置路径改 `%UE427_ROOT%` / `<BOUNDARY_GAME_DIR>` / `<MSVC>` / `<备份目录>` 等占位/环境变量；
  `REPRODUCE.md` §0/§5 重写为「路径约定 + clone 流程」；`ue/README.md` 构建命令改为相对 `ue/` 工程。
- 验证：全仓扫描 `[A-Za-z]:\` 只剩 48 处 `_UE427` 的 `%ProgramFiles%` 兜底（标准系统路径）与 1 处 `Program Files (x86)` 兜底；
  改过的 48 个 py 全 `py_compile` 通过（含一次 BOM 清理：26 个文件去 BOM）。

## fwk 仓库建仓（2026-12-19）

- 用户要求建立 fwk 仓库：GitHub 上其实已有用户 12-18 创建的 **`feimao000/boundary-fwk`**（public，只有一行 `# boundary-fwk` 的 Initial commit）→ 以它为 fwk 仓库，初始化骨架并 push（`8f537cb`）。
- 本地：`C:\Users\33735\Desktop\Daily\boundary-fwk`；内容：`README.md`（定位 / 两条产品线 / 目录规划 / 当前状态）、`docs/ROADMAP.md`（方向稿，来自 boundary-re）、`docs/README.md`、`LICENSE`（MIT）、`.gitignore`。
- GitHub 仓库 description/topics 已设（topics: boundary, framework, modding, ue4, boundary-game）。
- 现状：**骨架阶段**，尚未迁入任何工具（按 ROADMAP 的毕业门槛）；boundary-re 的 ROADMAP / STATUS / README 已更新链接。

## round 31（2026-12-19 · 四线并行：BP×2 / native / 资源 / 关卡）

- 组织：5 名队员（bp-a / bp-b / native / assets / levels）+ lead；任务板 task-9..14；共用简报 `RE/out/team/ASSIGNMENT-2026-12-19.md`；总控流水 `RE/out/team/LEAD-LOG.md`；各员报告 `RE/out/team/{native,bp-a,bp-b,assets,levels}.md`。
- 提交：`757d194`（tools）→ `a709eab`（代码：43 文件 +4,733/−45）。验证：UBT exit 0；`-world -lp` smoke **RESULT 0 fail**。
- **native**：26 TODO(F) + 3 TODO(E) 清零（`PBRecompNativeExt2.cpp` TODO=0）；新增 `PBRecompNativeOptions.cpp`（0x175A470/0x177DAF0/0x175C030/0x177CFF0/0x175C640/0x177D4D0 的 FName→字段链）；`GetRemainingTime`/`IsInPlayerLifeStatus` 等 next-batch；PBGenerated 增补（GetBool/GetEnum/SetBool/SetEnumOption、HoldEvent@0x260、bStopFlushingKeysWhenLostFocus@0x418、bVSync/DisplayMode 等）；smoke round30 断言 `option-chains/setgamedata/audio-records/boundary-dispatch/damagenormal/checkneedsave/get-remaining-time/is-in-player-life-status` 全 1；`tracker.tsv` 8,257 语义候选（PB 1,755：implemented 41 / boundary 10 / pending 1,704；engine-provided 6,490）；工具 `tools/native/`。
- **bp-a**（非 UI 核心）：17 个 GameMode 家族类 `PBCoreRecompGameModes.*`（GameMode_BP + Rush/NavalBoardingRush/Barrage/Purge/HighNoon/Jousting/GoldenGun/GoldenGunRush/SpecOps/Capture/Voxel/Developer/Test/Rush_PVE_*），10 条断言全 1；全量清单 `RE/out/bp-a_work/asset_status.tsv`（1086 非 UI BPG 类）、`RE/out/team/bp-plan.md`、`bp-a.md`。
- **bp-b**（UI）：**31 个 UI 类** `PBUIRecomp*`（batch1–5：Flag 消息 4 类 / TitleScreen / SinglePlayerSettle / MVPPlayerInfo / MVPPlayerDisplay / Squad* 5 类 / LoadingMap / MenuTitleSub / ItemQuota / FieldModPopUp / Widget_Text / Widget_GeneralFocus / Widget_ProgressBlock / Widget_Button05 / InGameHUD_InteractiveWidget / MyTeamScoreMessage / CollectiveInfo1 / WIPMark_A,B / CharacterDescriptionItem / SquadMemberInfo / PersonalGameData / TopTeamScore），26 行行为断言全过（batch5 `8b4a9b6`）；覆盖 `ui_coverage.tsv` 337 类：30 ported / 214 draft-decoded / 69 empty / 24 pending；报告 `bp-b.md`；数据源勘误：`kismet_corpus.json` 错位 + `_handoff/05-assets` 错名 → 用 `work/unpack_ui5`（629 uasset/337 UI BPG 类）+ `out/bp_extract`；`RE/out/bp-b_work/reliable_index.tsv`、`drafts_ui_all/`。
- **资源可编辑化**：`_handoff/05-assets` 双重问题（53B 记录头 + 与官方 pak 路径↔内容不符）→ **repak 重解官方 11 pak 为唯一真源**（`repak_content` 74,785 文件/28.11GB、30,620 uasset）；开放格式导出 21,701 ok / 710 fail / 8,209 仅结构 JSON：StaticMesh 1,793 glTF、Texture 12,131（13.68GB PNG/HDR）、SkeletalMesh 240、AnimSequence 708 .psa、SoundWave 2,986 .ogg、Material/MIC 3,843；结构 JSON 30,600（UMG 树 9,975 节点）；UE4.27 可编辑重建（独立工程 `C:\UEProjects\PBAssets`）resave 5,807 成功（`ue4 0→522`）；边界：BP/WidgetBlueprint 编辑器加载受限、VT 贴图 ~10、AnimMontage/字体/材质值级未做；`tools/assets/`。
- **关卡重建**：自写 UE4.27 cooked 包解析器（`tools/levels/umap.py`）；92/92 `.umap` 解析成功（15,577 actors / 112,593 mesh items（ISM 103,215）/ 1,414 lights / 210 volumes / 4,670 others）；**重建 Pass1 92/92 ok**（15,602 StaticMeshActor = 1,636 引擎原件 + 13,966 Cube 占位；1,414 灯；9,780 灯属性 0 fail；38 NavMeshBounds）→ **Pass2 真网格 remap 92/92 ok**：assets manifest 640 个 /Game 引用中 632 可对，`GLTFImporter` 导入 632/632（429s，→ `/Game/Maps/LevelsRebuilt/Meshes/`），`rebuild_real/` 92 张全部 ok：15,602 StaticMeshActor = 13,801 remap + 1,636 引擎 + 165 占位；逐图对账 0 mismatch；覆盖 92 行（F3 26 / F2 12 / F1 54）；Warehouse_Art_OP 两轮 E2E 通过（Pass2 1628 sm = 1432 remap + 195 engine + 1 占位 + 125 灯；独立回读 exports=3530 对齐）；落盘 `C:\UEProjects\ProjectBoundary\Content\Maps\LevelsRebuilt\`（92 .umap 12.3MB + 632 mesh uasset 244.6MB）。缺口：材质/贴图未重连（默认材质）、BP ISM 96,991 实例未展开、MODE/SEQ 无几何、无玩法/不可玩、NavMesh 未验证可寻路、未 bake/未截图；`tools/levels/`（12 脚本 + README）。
- 过程问题：native/levels 曾 QUOTA 402 中断后续跑；多 UBT 并发排队（`-WaitMutex`，单次曾 793s）；levels 全编辑器占用共享 `UE4Editor-ProjectBoundary.dll` → 已约定长编辑器任务用独立工程副本；lead 修 `PBCoreRecompGameModes.cpp` 3 处未引用 `L_83:` 标签。

## round 32（2026-12-19）

- 提交：`2200a0c`（代码）+ `3599064`（tools）；UBT exit 0；`-world -lp` smoke **RESULT 0 fail**。
- **bp-a**：`PBCoreRecompGameStateBP.*` = `APBGameState_BP_C`（**28 函数**：BeginPlay/RoundHasStarted/Ended/Start* 系列/Event_PlayGameStateLastMusic/4×Remove*/IsLastRound/CreateWidgets/ShowCountDown/ShowCurrent/ToggleGameEffect/Prohibit 等；125 语句 FlowStack/FlowPC，16 entry 精确落点）；PBGenerated + `RemainingTimeUpdatedEvent`/`OccupyZoneEvent` 两个 TArray<FScriptDelegate>；smoke +11 行（GameState_BP 6 项全 1）；`build_bp-a5.log` exit 0、`-world -lp` 0 fail、default 0 fail。数据纠错：`bp-a_work/pak_extract`（3508 uasset+3517 uexp）；`bp_index.tsv` **1086 非 UI BPG 类 / 354 带函数 / 3356 Function export / 319 ubergraph / 732 空壳**；`asset_status.tsv` todo 313 类 / 2674 函数（P0 14 类 92 函数）。batch1 = 12 有字节码 GameMode 类（63 函数）+5 空壳。
- **native**：`PBRecompNativeGettersBatch.cpp` **52 个** thunk-only getter（field 42 + compare 8 + heuristic 2；21 个 class；带 selftest）；`classify_getters.py` 把 334 个 PB thunk-only 分类（field 140 / compare 28 / multi_read 12 / complex 154）；tracker：**implemented 97（PB 93）/ boundary 18 / pending 1,652 / engine-provided 6,490**，PB pending P0 45 / P1 975 / P2 632；`tools/native/_paths.py` + 8 脚本去硬编码；smoke `native-round32 getters-batch tested=52 failed=0`。
- **bp-b**：batch6 **5 类**（FieldModRoleTile / Widget_ProgressBar / Widget_CharacterQuota / DoubleScoreState / RoleComponentTitle）→ **36 个 UI 类**（**口径修正：UI 全量 830 类** —— repak 全量 `Content/UI` 5,574 uasset 扫描 → `bp-b_work/full_ui_index.tsv`：830 UI BPG 类 / 603 带 ubergraph / 651 有函数 / 109 空类；unpack_ui5 的 337 全部在内，另 493 full-only；已做 36/830）；31 行断言全 1；修的一条 fail 是 smoke 用例 `NewObject` 无 world → 改 `UWidgetBlueprintLibrary::Create(W,...)`（实现未动）。新发现：UI 全量其实是 830 类（待续报告）。`ui_coverage.tsv` 337 类：30 ported（batch1–5 时）。
- **assets**：`tools/assets/_paths.py`（RE_ROOT/PBASSETS_WORK/UE427_ROOT/… 环境变量；9 脚本改无个人绝对路径）；新增 `restore_cooked.py`/`material_refs.py`/`map_materials.py`/`anim_refs.py`/`font_files.py`/`setup_pbassets.py`；**重要纠正：resave 过的 StaticMesh 重载会崩（GetRenderData null）→ repak 恢复 994 个为 cooked**；resave 续跑 **saved 8,274（+3,461）/ cooked_restored 994 / crash 16 / save_false 18 / load_none 1 / pending 21,317**（新 crash 疑似 OOM 假标）；`fonts.tsv`（6 ttf + 26 ufont 原始可编辑 + 15 Font + 26 FontFace）、`anim_montage_refs.tsv`（444 montage → 1,842 deps / 479 AnimSequence 引用 / 443 有 seq）；材质表 `manifests/materials.tsv`（6,753）+ `material_texture_refs.tsv`（18,859）+ `material_edges.tsv`；Warehouse_Art_OP 50 材质→48 有表、145 PNG ok；resave 续跑待内存。
- **levels**：新 `build_nav_in_ue.py`、`make_material_deps.py`；`rebuild_in_ue.py` +68 行、`run_ue_python.ps1` 改（材质/nav 方向，进行中）。
- 已续派：bp-a（6 个 GameState 子类等）、bp-b（下一批，830 UI 全量）、native（next_batch P0 45/P1 975）。

## round 33（2026-12-19）

- 提交：`1d06e48`（代码：bp-a GameState_Rush + native round33 + bp-b batch7）、`2baf8d2`（tools mesh slot dump 等）、tools/tracker 更新。UBT exit 0；`-world -lp` smoke **RESULT 0 fail**。
- **bp-a**：`APBGameState_Rush_BP_C`（4 函数，`PBCoreRecompGameStateChildren.*`）；`PBCoreRecompGameStateBP.h` 10 个 K2_* 改 virtual（子类 override，父实现显式调用）；PBGenerated +3：`APBGameState::K2_SetRoundEventTimer`、`UPBGameplayStatics::GetCurrentRoundRuleSetting`、`APBGameMode::DoubleScoring`；smoke 断言 `GameState_Rush started(override->base add)=1 no-server-notimer=1 rule=1(77) K2_SetRoundEventTimer-call=1 DoubleScoring-trace=1`；default smoke 0 fail。余 312 有函数类 / 2,670 函数（P0 13 类 88 函数）；各 GameState 子类依赖写进 `bp-plan.md` §3。
- **native**：round33 +5 getters（`PBRecompNativeRound33.cpp`；`native-round33 batch tested=5 failed=0`）；tracker `implemented 102 / boundary 21 / pending 1,645 / engine-provided 6,489`；`apply_r33_decls.py`。
- **bp-b**：batch7 3 个 full-only UI 类（`PBUIRecompKillerInfo` / `MVPInfo` / `MatchMessage`）→ **39 个 UI 类 / 830**；断言 KillerInfo Lv9/KillerX、MVPInfo CharA/PlayerB/42、MatchMessage 全 1。
- **assets**：`ue_dump_mesh_slots.py` → `mesh_slot_materials.tsv`（1,793 mesh / 3,674 slots / 1,476 材质 / 20 空槽）+ `mesh_default_materials_slots.json`（按真实 slot 序）；对照发现 glTF-name→material defaults 偏差（612 used mesh：same set 532 / set 不同 80 / 同序 474 / 138 顺序错；24 slot 材质不在 closure）→ **结论：cooked 原 StaticMesh 优先，glTF 仅 fallback**（原 mesh slot 顺序/名字/材质路径权威、OverrideMaterials 下标对齐、带全 LOD）；resave：**saved 21,440 / cooked_restored 994 / save_false 47 / crash_deterministic 17 / crash 1 / load_none 4 / pending 8,117**（saved+restored = 22,434/30,620 = 73.3%）；`save_false 47` = UserDefinedStruct 27 + UserDefinedEnum 20，修法找到（`EditorAssetLibrary.save_asset(path, only_if_is_dirty=False)` 对 Enum/Struct 返回 True；`ue_resave.py` 已加 fallback，待重跑）；16 crash 复测全确定性（新增 `DT_WeaponPartConfig`）；PB 自定义资产试跑 +96 saved（PBWeaponDefaultConfig 52 / PBCharacterDefaultConfig 23 / PBDataTable 21）后于 `DT_WeaponPartConfig`/`DA_SettingOption` 崩 → 停，pb 3,058 pending；`mesh_materials_import.tsv`。
- **levels**：`run_ue_python.ps1`、`make_material_deps.py` 等改进（材质重连/导航进行中）。

## round 34（2026-12-19）

- 提交：`0a3e2c7`（代码：native round34 + bp-a r4 option surface + GameState CapFlag/PlayerState_BP + bp-b batch8）、`549d4c7`（tools：native tracker 119、r34 decls、levels add_entities）、`a1a817a`（tools/assets DataTable 导出）。UBT exit 0；`-world -lp` smoke **RESULT 0 fail**。
- **native**：`PBRecompNativeRound34.cpp` 17 个实现（smoke `native-round34 batch tested=18 failed=0`）：compare 剩余 4（APBCharacter IsCatchedDestructibleMesh 0x17BB540 / IsCatchedStatic 0x17BB580 / IsCatchedStaticMesh 0x17BB5C0 / IsMoveRelatively 0x17BBA80 → `SurfaceCatchingStatus==2` + `CurrentCaughtData.CaughtObjectType`）；FVector multi_read 9（APBCharacter 6 个输入/贴墙 getter、APBMarker::GetLastLocation、UPBSpringComponent::GetPivotLocation、APBWeapon::GetAimToAlignSocketOffset）；options 4（UPBSettingOption::GetRootParent、UProjectBoundaryUserSettings::GetEnumUserSetting / GetProjectBoundaryUserSettings、UPBBoolSettingOption::SetUserSetting(bool)）；`PBRecompNativeOptions.cpp` 6 条链 helper 导出；tracker **implemented 119（PB 115）/ boundary 21 / pending 1,628 / engine 6,489**；P0 47 / P1 953 / P2 628。
- **bp-a**：r4 `PBCoreRecompOptionSurface.*`（option 簇 native surface：Apply*/GraphicsConfig/Modify*/SetUserSetting 等 + trace counters；声明进 PBGenerated r4 markers）；`APBGameState_CapFlag_BP_C`、`APBPlayerState_BP_C`（`PBCoreRecompGameStateChildren` 3 类）；option-surface 断言全过。
- **bp-b**：batch8 6 个 full-only UI 类（`PBUIRecompDisplayActor` / `AmmoCount`（UMG_CrossHair_AmmoCount + UMG_Missile_Count）/ `UnderConstructionSign` / `CareerData`（UMG_DetailedCareerData）/ `WaterMarkGroup`）→ **45 个 UI 类 / 830**；40 行断言全 1；`decode_full2.py`（子进程超时）扫完 384 有函数 full-only = 382 ok / 2 timeout（UMG_LauncherWidget_C / UMG_StoreProductInPurchasePage_C）；`full_ui_coverage.tsv` 493 = 9 ported / 375 draft-decoded / 109 empty / 0 pending；下一批 batch9 = Option 簇 63 类。
- **assets**：save_false 47 → 47/47 saved（`retry_savefalse_list.tsv`，新 fallback `save_asset(path)`）；other 136（MapBuildDataRegistry 52 / NiagaraSystem 48 等；Niagara 5 个崩 → crash_deterministic）；**saved 21,487 / cooked_restored 994 / crash_deterministic 22 / crash 1 / load_none 4 / pending 8,112**（saved+restored 22,481 = 73.4%）；**DataTable 值级导出**：`ue_dump_datatables.py` + `pb_structs.py` → 156 表（DT 105 / Composite 30 / PBDataTable 21）= **148 ok / 8 no_columns；101,479 行 / 482 列**（DT_ItemType 40,462 行；DT_WeaponPartSlotPaintingRedirection 30,774 行）→ `export/datatables/` + `manifests/datatables.tsv`。
- **levels**：`add_entities_in_ue.py`、`run_ue_python.ps1` 改动；材质重连 Pass M/Pass O 进行中（见 round33）。lead 批 (a) 整合：633 cooked SM + 材质闭包拷进共享 Content 原路径，Pass O maps 替换 LevelsRebuilt。

## round 35（2026-12-19）

- 验证：UBT exit 0；`-world -lp` smoke **RESULT 0 fail**（native-round35 options-apply 4/4、bp-a GameState_Conquest/Hardcore 断言、bp-b batch9 Option 断言全 1；`StreamerMode commit-on=1 commit-off=1`）。
- **bp-a**：`APBGameState_Conquest_BP_C`/`Hardcore_BP_C`（各 7 函数；客户端订阅 `ActiveCapturableZoneEvent`+`UpdateZoneStatusEvent`；K2_RoundHasStarted→Is_Attack_Team→Atk/DefRoundStart；RoundHasEnded→RoundWin/RoundLost_ATK|Def；CustomEvent(Zone)→Taking/Losing<Zone>Point；CustomEvent_2→Took/Lost<Zone>Point+Retreat；Is_Attack_Team=PS.GetCampID()!=Zone[0].InitialOwningCampID）；PBGenerated r5：EM `UpdateZoneStatusEvent`/`ActiveCapturableZoneEvent`、`APBCapturableZoneV2::ZoneName/ShowCapturableZone`、`APBPlayerState::IsRoundWinner`（占位）、音效 trace `GPBCoreRecompStateSoundCalls/LastStateSoundName`；删 OptionSurface 的 ApplyBrightness/VSync/ScoreboardMethod/TextChat 4 个 stub（native round35 真实现接管）。
- **native**：`PBRecompNativeOptionsApply.cpp` Apply* 4 个真实现（ApplyBrightness/ApplyVSync/ApplyScoreboardMethod/ApplyTextChat；`native-round35 options-apply tested=4 failed=0`）；`PBRecompNativeOptions.cpp` 加 `GPBRecompExtraBoolOptions` fallback map（未映射 FName 如 UI 的 StreamerMode 有存储；已知 20 链名走真字段）。
- **bp-b**：batch9 **Option 设置簇 46 类** = 9 基类（BP_Option_EnumSettingBase/EnumConfigurableOption/BoolGraphicsSettingBase/FloatConfigurableOption/AimMethodKeyboard/BoostSprintMethod/ColorDeficiency/FrameRate/PostProcessing）+ 37 叶子（Option_MouseSensitivity 族 6、音量族 6、画质 5、输入 6、语言/StreamerMode/VSync/DisplayMode/Brightness/AntiAliasing/MotionBlur 等）；BP 语义 K2_Modify→SetUserSetting、K2_Apply→Apply*、ModifyViaDependencies（root/children）；断言 40+ 行全 1。UI 类累计 ~100/830。
- **levels**：Pass O 92/92（orig 13,810 / engine 1,636 / ph 156；灯 1,414；props 9,780/0 fail；mat 19,047+10,365 / set_fail 0；nav bounds 38）；共享工程整合 (a) 完成：Content 5,955→11,187 文件/1.88GB（633 cooked SM + 材质闭包 78.5MB + Pass O 92 图替换 LevelsRebuilt；跳过 28 个 UI 重名；未删原目录）；**Warehouse navmesh 验证**：RebuildNavigation 0.08s → `RecastNavMesh-Default` 持久化（未做寻路验证）；坑：nav bounds 用全体 mesh bbox 会爆 tiles（Earth_LOGO_Shot 卡 10 分钟）→ 下轮改可玩区 bbox；实体 pass（BlockingVolume/PostProcess/ReflectionCapture 等）待续。
- 过程：**QUOTA 402 中断 3 员**（12:17，native/bp-b/levels）；共享 smoke 1 fail 三方定位（assets baseline diff + levels 回滚对照）→ 非 levels 拷贝引起，是 StreamerMode 断言 OptionName 不在 bool 链 → native 加 fallback map 解决。UHT stale generated.h 坑：改 UCLASS 头后需 `-ForceHeaderGeneration`。

## round 36（2026-12-20 · 社区 PR#2/#3 验收合入）

- teacateet 连续提交 PR#2（smoke 报告隔离/模式标记/退出码校验 + ue/run_smoke.py + 9 单测）与 PR#3（tools/levels 导航体积钳制与加载前 preflight + 16 单测），均基于 main HEAD（db77fbb）。
- **PR#2 验收合入**（26df9c8 ff + 后续）：单测 9/9；UBT exit 0；5 模式经 runner 断言全过。C++ 部分：smoke 开头即写 `RESULT: partial`（崩溃不留旧 0 fail）、补 `++Fail`（CreateWorld/GameState spawn/PCR/IsA/confirm/LP）、`Contains`→`FParse::Param`。runner 立刻抓到既有 **lpconfirm AV**：`UImage::SetBrushFromMaterial` 在 commandlet+FSlateApplication::Create（无渲染器）下必崩 —— bisect 证明与 PR 无关（round31–35 batch 引入、round28 后无人跑 lpconfirm）。修复（621fbf5）：8 个移植 widget 的 `SetBrush*` 全部加 `!IsRunningCommandlet()` 守卫；batch8 断言改读新增调用计数器（GPBRecompAmmo*/DisplayActor/UCS）。修复后 5 模式断言全过、无崩溃（editor exit=1 仍为 Content 基线）。
- **PR#3 验收合入**（rebase → cc04572）：`nav_bounds.py` 纯 Python 规划（钳制 300/300/120m、PlayerStart 锚定 → median 兜底 → nav_skip 带原因）、rebuild/nav/entities 加载旧图前 preflight、结果持久化校验。单测 16/16；实机（PBLevels）：Earth_LOGO_Shot 加载前拦截 0.3s（无卡顿）；Warehouse 导航体积 18919/52975/97345 → 6388/3673/2414 cm（median 锚定 1626 点、剔除 2 outlier、nav_actual 实测一致）。注意：旧 Pass-O 记录的超界体积会被 preflight 判为不安全 → 重跑需先以新脚本重建。
- lead 后续调整：run_smoke.py `--project`/`PB_UE_PROJECT`（仓库外构建兼容）；两个 PR 均在页面附验收结论并关闭致谢。
- 过程：PR2/PR3 文件不相交、依次 ff/rebase 合入；一次 index.lock 竞争重试解决；gh-proxy 429 重试推送。

- **PR#4 验收合入**（rebase → 3422480）：`tools/scene_batch/`（scene_batch.py 1012 行 + 106 行测试 + README）。纯 Python 标准库（Tk GUI + CLI）：
  批处理 glTF/GLB、展开 `EXT_mesh_gpu_instancing`（上限 50 万实例）、`*.scene.json` 贴图/材质槽修复（baseColor/metallicRoughness/normal/occlusion/emissive）、
  基于用户指定可行走网格的离线导航连通性巡检（坡度/窄边筛选 + 检查点分段连通 + XZ 试玩路线）。单测 8/8；`--demo` 实测：96,991 实例 → GLB 8.23 MB，
  status=connected、78 可行走面、4 检查点全命中。对接「BP ISM 96,991 未展开」缺口的离线路线（levels 导出 ISM → glTF 场景 → SceneBatch）待做转换器。
  维护者仅运行源码（作者另有二进制发布件，未使用）。作者在 PR 页附有使用边界声明。

- **PR#4 后续（lead，be4c66d）**：`tools/levels/ism_to_scenegltf.py` —— levels 导出 JSON → SceneBatch glTF 场景转换器
  （纯标准库：UE cm/Z-up → glTF m/Y-up 平移/缩放/四元数（含基变换 M·R·M⁻¹）、按 mesh 引用 / BP actor_cls 分组、
  `EXT_mesh_gpu_instancing` 节点级 TRS accessors、空 `.scene.json` sidecar）。实测 Tutorial_Combat（37,513 实例，
  其中 CrossDot2m_10X10_BP 13,503 + CrossDotm_BP_Red 23,977 两族 BP 继承网格）：12 组 → SceneBatch 展开
  **37,513/37,513** → GLB 7.17 MB，exit 0，约 1s。至此「BP ISM 离线展开+巡检」链路闭环；
  引擎内落地仍需 BP 模板网格解析（375 draft-decoded 类）+ UInstancedStaticMeshComponent::AddInstance 自动化。

- **BP 模板网格解析（d408805）**：`tools/levels/bp_ism_mesh_resolve.py` —— 用 umap.Package 解析 BP uasset
  （cooked 合并流 uasset+uexp；SCS GEN_VARIABLE InstancedStaticMeshComponent 模板的 StaticMesh 属性 → import 表路径）。
  94,949 个 BP 继承实例的两个宿主类全部解出：Instancing_CrossDot2m_10X10_BP_C → Mesh_St_Env_CrossDot_75cm、
  Instancing_CrossDotm_BP_Red_C → Mesh_St_Env_CrossDot_1X1（表：levels_work/ism_bp_mesh.json）。
- **ism_to_scenegltf v3（真实几何）**：BP 组查表后直接嵌入 assets 的逐 mesh glTF 几何
  （POSITION/NORMAL/TEXCOORD_0 + 索引，独立 bufferView/无 acc.byteOffset、自动补 POSITION min/max），
  占位盒仅用于未解析类。实测：Tutorial_Combat 12 组 → SceneBatch **37,513/37,513 展开**，GLB 7.18 MB，exit 0。
- 意义：BP ISM 离线巡检拿到**真实网格**；同时网格解析表打通了「引擎内落地」的最后一环依赖
  （rebuild_in_ue 可按表 spawn ISMC——待额度恢复后作为 levels 下一批任务）。


## round 39（2026-12-22）· BP 复杂类转写启动（bp-a）

- **`APBGameState_Capture_BP_C`（10 函数）**：`PBCoreRecompGameStateChildren.*` + PBGenerated r6（`APBGameMode::NormalScoring()`、`UPBWorldManagerV2::CheckIsAllZonesCapturedByAlly/Enemy`）；
  92 语句 FlowStack ubergraph + ScoringSpree（ScoringSpreeUIShow/Enter/End/Timer，动态 `ScoringSpreeNotify_C`）+ ZoneStatus 音效状态机（Taking/Took/Lost/Losing/Stalemate/AllPointTook/AllPointLost）。
  UBT exit 0（`-ForceHeaderGeneration`）+ `-world -lp` smoke **RESULT 0 fail**（bp-a 16 行断言全 1，native round32–36 全 0 failed；日志 `RE/out/bp-a_work/build_bp-a15.log`、`smoke_bp-a_world_lp8.log`）。
- `PBGameState_Purge_BP_C` 阻塞：依赖 `GameplayEventSystem`（`UGESAsyncAction_ListenForGameplayEvent` + `FPBGameplayEventParam_CharacterBe*`），尚未 port → 跳过并记录。
- P0 余 9 类 / 52 函数（GameState: Purge 11；GameMode: CapFlag 10/Conquest 7/Hardcore 7/Tutorials 5；PBGameStateMenu 4；PBPlayerController_Menu 2；ShowRoom 2 类）。

## round 40（2026-12-22）· BP 简单类批量转写器 v2（bp-b-v2）

- **转写器 v2**（`tools/bp/transcribe_batch.py`，接力 e046963 v1）：模式库扩展全部对照本机 UE 4.27 头文件核实
  （kismet 比较/算术/布尔、FVector2D、IsValid/GetDisplayName/GameplayStatics、USubsystemBlueprintLibrary Get*Subsystem、
  UWidgetBlueprintLibrary::Create、ClearChildren/SetActiveWidgetIndex/SetWidthOverride/SetScalarParameterValue 等
  成员调用、PlayAnimation*/StopAnimation/GetOwningPlayer 引擎自调用、PBGenerated 父链方法校验自调用、
  K2Node_Event_X 自定义事件参数成员化 + NativeTick override、BreakVector2D 多出参、Default__* 静态调用、
  FTimerHandle 定时器成员、enum cast 参数）；bug 修复（重复函数/条件 __flow/尾 label/FText 默认返回值/
  A 前缀类名/已 port 冲突跳过等）。
- **函数级 partial 模式**：逐函数 trial + 依赖修剪（兄弟调用/ubergraph 派发/未类型化成员/未声明标识符检测），
  失败函数全部进 skip 清单（复杂线精确工单）。
- **产出 85 类**（8 全量 + 77 partial）→ `PBUIRecompGenSimple1–4`（24/24/24/13），沿用 PBUIRecomp* 组织；
  pilot 5 类先行 UBT exit 0 → 全量 **UBT exit 0**（build_full_v2j.log，RE/out/bp-b_work/，10 轮构建迭代实证修复：
  actor BP A 前缀、chunk 拓扑序+父类 include、空格函数名清洗、uint8 比较转换、ERoundingMode 普通枚举、
  遮蔽重命名、Super:: 同名父调用）；`-world -lp` smoke **RESULT 0 fail(s)**（editor exit 1 = 既有 Content 基线）。
- **统计**：329 目标 = 8 全量 + 77 partial（可编译产出 85）+ 244 类级 skip；函数级 skip 664 条
  （`RE/out/bp-b_work/transcribe_out/transcribe_{skips,fn_skips}.tsv`，大头：链式调用 153 / delegate 107 /
  参数类型 76 / 依赖丢弃 190）。v1 基线 7 类 → v2 产出 85 类。
- 共享文件小改：`PBRecompSmokeCommandlet.cpp` +6 include +1 extern（unity 分组重排暴露的旧隐患），
  仓库与两 UE 工程同步；PBLevels 工程已同步 GenSimple 8 文件。未触碰 PBGenerated.h（native-v2 领地）。
- 提交：`64576ae`（转写器 v2）+ `82162fe`（全量生成）已推 origin/main；报告 `RE/out/bp-b_work/report_tail40.md`。


## round 41（2026-12-23）· PR#6 GES 集成 + Purge GameState 端（bp-a-v3）

- **PR#6 GES 事件系统集成**（teacateet 973 行，lead 审查批准）：`--no-ff` 合并 `83629fa` —— per-world
  UGESEventManager (UWorldSubsystem) 总线 + UGESAsyncAction_ListenForGameplayEvent（角色过滤
  Local/Simulated/Server + ExactMatch/IncludeChildren + FStructOnScope 类型化载荷 + 嵌套广播保护
  Depth=32 + AddReferencedObjects GC 安全）。bp-a 前任的自研 GES 草稿按 lead 指示弃用
  （备份 patch `RE/out/bp-a_work/r41_ges_purge_wip.patch`）；round30 nullptr 占位随之移除
  （NativeExt2 三计数器迁至 PBRecompGES.cpp，smoke 链由 PR 的 bGESChain 接管）。
- 验证：两工程 UBT exit 0；`-world -lp` smoke **RESULT 0 fail(s)**，`WORLD GES event-chain OK
  broadcasts=5 deliveries=2 payload-checks=2`（editor exit=1 = 既有 Content malformed-tag 基线）。
  集成期间撞上一次并发写窗口（bp-b 同步 GenSimple 与我方头文件同时落盘 → UHT 中间态误报
  PBRecompGES.h 委托宏错误），写入停止后重跑即绿——共享树多代理并发的既知风险。
- **`APBGameState_Purge_BP_C`（7 函数，前任阻塞点解锁）**：`PBCoreRecompGameStateChildren.*`。
  entries 1149/1109/26/387/748。K2_RoundHasStarted 注册 3 个 GES 监听（KnockedDown/Killed/Rescued，
  ListenForGameplayEvent + OnMessageReceived.AddDynamic + Activate）；payload 处理器经 GetPayload<T>
  模板取 BeDisabled/BeKilled/BeRescuedCharacter 走 PBPurgePlayCharacterStateSound 守卫链
  （IsValid → PlayerState≠PC 的 → Get_Camp==Friend → !DedicatedServer → PC 根组件挂
  Be*_Purge 音效，组 "Purge"）。TryToProhibit（Purge 变体）：IsServer → RoundsRuleSetting 长度
  − CurrentRoundCount == 2 → Prohibit_Players_from_Joining_the_Match 直接调用。
  BP 的 TMulticastInlineDelegate<(Proxy, Tag)> 双参签名由 PR#6 单参动态委托承载，ActualEvent
  经代理 GetReceivedTag() 回填 BP 变量（语义等价）。
- `ProjectBoundary.cpp` 补注册 native tag `Event.Character.KnockedDown`（PR#6 只注册了 4 个）；
  `PBRecompFLPlaySoundFunction.cpp` 恢复 sound-attached 冒烟计数器；smoke 新增 Purge 7 断言全 1。
  提交 `3cb66c1` 已推。
- P0 余：GameMode Menu/ShowRoom 等 + Menu/ShowRoom 受影响类批次（下一批）。


## round 41 续（2026-12-23）· Menu/ShowRoom 受影响类批次 1（bp-a-v3）

- **3 类落地**（`PBRecompMenuShowRoomBatch1.*`，提交 `c0e3ae2` 已推；round40 修正基类上端口）：
  - `APBPlayerController_Menu_BP_C`（2 函数）：BeginPlay → Delay(0.2s)（沿用代码库文档化"立即继续"近似）
    → `SetInputMode_UIOnlyEx(this, nullptr, LockAlways)`——Slate 调用按 21fbf5 先例加 IsRunningCommandlet 守卫。
  - `APBGameStateMenu_BP_C`（4 函数，2 空体）：CreateFaderWidget/FaderWidgetShow → `UBlackFader_C::Fade(1.0)`
    + `FadeOutShowDispatcher.Clear()`；**激活了 E 阶段 TODO**——PBRecompBlackFader.h 补
    FadeOutShowDispatcher（FScriptDelegate 近似）+ Fade_Out_Show_Func 接通广播。
  - `ABP_PBShowRoomCameraActor_ShowRoom_C`（4 函数）：K2_SetCameraMode → Timeline_1 PlayFromStart；
    Timeline update → CamPosUpdateAlpha + DT_ShowRoomCamDataTable 行 lerp（RLerp 旋转/FOV/光圈
    + bOverride）；Tick → StartRoll 弹簧臂滚转。熟 cook 环境资产为 null → BP 自身守卫全路径静默。
    `FShowRoomCamDataRow : FTableRowBase`（CamRotation/CamFOV/CamAperture，conv 草稿成员名去 GUID 后缀）。
  - 空壳核验：`BP_PBPlayerController_ShowRoom_C` ubergraph 0 语句（纯 ComputedJump/return）→ 空壳覆盖，
    无需端口；`PBGameMode_ShowRoom` 在 bp_chain.json（零函数链覆盖）；`PBPawn_ShowRoom` 无 BP 子类；
    `APBGameMode_Menu_BP_C` E 阶段已端口。
- **smoke 3 断言全 1**（`menu-pc=1 gamestate-menu-fader=1 showroom-camera-guards=1`）+ 全量回归
  **RESULT 0 fail(s)**。测试脚手架教训：引擎 4.27 `CreateWidget` 拒绝未附加玩家的 OwningPlayer
  （真局恒有玩家不触发）→ 冒烟用 Purge 块同款 GI+CreateLocalPlayer+SetPlayer 夹具；
  `GetDataTableRowFromName` 的 `FTableRowBase&` 重载是 check(0) 存根 → 原生调用走
  `Generic_GetDataTableRowFromName`；UHT 拦下 `CameraComponent` 遮蔽（引擎 ACameraActor 的
  AllowPrivateAccess 成员）→ C++ 侧 `GetCameraComponent()`。
- **批次 2 记录跳过**：`PBGameMode_Tutorials_C` decode 草稿只有函数头无函数体（5 函数 4,459B 字节码
  未解码）→ 无法端口，待重跑 decode；`PBGameMode_CapFlag_BP_C / Conquest / Hardcore` 三份草稿完整
  但依赖两个未端口入口：`UPBWorldManagerV2::QueryDynamicObjectSpawnStartArrayOfClass`、
  `SpawnCarriedObject`（+ BP_PBFlag_C/BP_PBFlagSpawnStart_C 两 BP 类草稿已在 offs2）——事件面已就绪
  （PBGenerated 17404 CarriedActorLifeStatusChangedEvent/BaseRecycleFlagEvent + 12396
  ScoreRoundPointsToCampDirectly + 21164 GetCapturableZoneArray），下一批补 2 入口 + 2 类即可。


## round 42（2026-12-23）· 客户端在线栈最小登录链 port（bp-a-v3）

**meta server-v1 审计（gap_audit.md §5.3）的最大客户端断点**：在线 5 类全空壳、无 -LogicServerURL 解析。
真值三件套：SDK 签名（5 个游戏类无函数面、仅 UPROPERTY/delegates）+ vanilla 抓包（12-16）+ metaserver
契约（index.js 23 路 RPC + e2e-probe.js —— 探针的 frame() = 4 字节大端长度 + RequestWrapper protobuf，
握手 = frame(1, gateToken-172B-JWT) 原字节回显，RPC 应答 = 4 字节长度 + ResponseWrapper）。

### 实现（`PBOnlineStack.h/.cpp` 新文件，1367 行；提交 `46e846c` 已推）
- **传输层**：手写 protobuf wire（varint/string/bytes；RequestWrapper 编码 + ResponseWrapper 解码 +
  SetPartyPresence/QueryNotification/StartMatchmaking 三个请求体）；最小阻塞 HTTP/1.1 over ISocketSubsystem
  （GET / 发现、POST /connectServer JSON，从应答取 endpoint + gateToken）；TCP 门服 6969（帧收发、
  握手回显比对、逐路 RPC、MessageId=-1 推送帧跳过）。**无新模块依赖**（Build.cs 仅加 Sockets）。
- **链路 worker**（FRunnable，不卡游戏线程）：HTTP GET / → POST /connectServer → gate connect →
  frame(1, gateToken) 握手回显 → 主菜单 RPC 批（探针 ack 8 路 + typed 11 路：QueryCurrency/
  QueryNotification(steam,en)/QueryAssets/GetPlayerArchiveV2/UpdateRoleArchiveV2/UpdateWeaponArchiveV2/
  GetDataStatisticsInfo/Create/SetPresence(InHall)/QueryPresence/Ready）→ region+playlist →
  **15s QueryPresence 心跳**（可配；smoke 用 2s）→ 退出。另有按需 RPC 队列（游戏线程→worker，8s 超时）
  供 party/lobby/matchmaking 钩子使用。
- **5 类 + 接线**：`UPBOnlineSessionClient`（链生命周期）、`UPBAuthManager`（PBOnlineLogin/Logout——
  -LogicServerURL 驱动）、`UPBPartyManager`（SDK 4 委托 + Create/Get/SetPresence/QueryPresence/Ready）、
  `UPBLobbyManager`（SDK 11 委托 + EnterHall/QueryNotifications/QueryAssets/GetPlayerArchive/QueryCurrency/
  IsInHall；3 个 beacon 指针保留为死代码）、`UPBMatchmakingManager`（SDK 5 委托 + Start/Query/Stop/
  QueryRegion/QueryPlayList；**StartUnityMatchmaking 必带 Payload.MatchmakingRequestorUserId**）、
  `APBGameSession::RegisterServer/UnregisterServer`（原 FUN_167de00 未移植 → 日志边界）、
  `UPBLogicServerLibrary`（-LogicServerURL/PlayerId/链状态静态帮助）、`PB_GameInstance_C::Init/Shutdown`
  （补上从未挂接的 ubergraph 295 → ReceiveInit→WaterMark；再解析 -LogicServerURL 启动链）。
- **smoke**：`run_smoke.py --mode online`（-world -lp -online -LogicServerURL=http://127.0.0.1:8000），
  PBRecompSmokeCommandlet 的 `-online` opt-in 块等待 http-login/handshake/batch/≥2 心跳后跑匹配三件套，
  断言行 `ONLINE chain http-login=.. handshake=.. batch=..(count ..) heartbeats=.. matchmaking-trio=..`。

### 验证状态（**编译通过、待联调** —— lead 22:32 紧急约束：禁启编辑器/客户端进程）
- **UBT exit 0 两工程**（主工程 build_online_pb9.log；PBLevels build_online_pblevels2.log）。
- 联调在禁令前已实跑到：HTTP GET / 发现 OK（ipv4=127.0.0.1 port=9000）→ POST /connectServer OK
  （endpoint=127.0.0.1:6969，gateToken 172B）→ gate TCP connect OK；随后 handshake echo mismatch。
  **静态定位根因**：EncodeRequest 只产 RequestWrapper 正文、从未加 4 字节 BE 长度头 → 服务端
  frameReader 把正文前 4 字节当长度（>16MB 上限）直接断连。修复：SendFrameAll 统一加帧头；
  EncodeRequest 始终编码 Message 字段（`1a 00`，与探针字节完全一致，避免服务端 `MessageBytes.length`
  取到 undefined）。修复后仅编译验证，未再起进程。
- 过程记录：`-world` 不带 `-lp` 时 Purge 夹具的 CreateLocalPlayer 会走 CommonInput→SlateApplication::Get
  断言崩溃（既有环境约束）→ online 模式带上 `-lp`；本地起过的 metaserver 已按禁令 kill。
- 下一步（用户发话后）：`node metaserver/index.js` + `python ue/run_smoke.py --mode online`
  （或带 -LogicServerURL 启编辑器）→ 看 `ONLINE chain ... want all 1` 与 metaserver 端
  `=== Client connected ===` / `[RECV] ...` 日志。

### round42 fix2（2026-12-23 23:10，提交 `1baec94`）· 联调收口：采样时序 + ticket 链路
- **首轮联调（lead 跑）主链全通**：`ONLINE chain http-login=1 handshake=1 batch=1(count 21)
  heartbeats=2 matchmaking-trio=1`。lead 反馈两小修：
  1. smoke 报告快照竞态（Saved\PBRecompSmoke.txt 是 22:29 直跑无 SmokeRunId 的旧失败快照；
     成功报告在 Saved\PBRecompSmoke-<uuid>.txt）。**加固**：`-online` 块改为四阶段——
     ready 等待（http-login+handshake+batch+≥2 心跳）→ 匹配三件套 → **RequestStop 并轮询
     IsFinished()（10s 上限）** → 冻结后采样断言（报告与日志一致）；匹配改走
     UPBMatchmakingManager 的端口 API（NewObject with PBRecompSmokeWithinOuter）。
  2. Matchmaking Query/Stop 缺参：对 `matchmaking_ext.proto` + index.js 实证**字段语义对调**：
     wire 上 field1=userId(steamid)、field2=ticketId(uuid)（proto 字段名 ticketId=1/userId=2 是反的；
     服务端按本地实测解析）。新增 `EncodeQueryUnityMatchmaking`/`EncodeStopUnityMatchmaking`
     （Query 带 userId+ticketId，Stop 带 ticketId）；`DecodeResponse` 增加 field4=JSONMessage 输出；
     `NotePushFrame` 从 `CreateTicketServerCall` / `QueryTicketServerCall` JSON push 解析
     ticketId/gameServerIP；manager 增 `PBOnlineGetTicketId/GetGameServerIP`。
  - **丢帧 bug**：`ReadFrame` 用局部缓冲——一次 Recv 到达多帧（Start 应答后紧跟二进制 push +
    JSON push）时只返回首帧、其余被丢 → CreateTicketServerCall（ticketId）丢失 → Stop 空参。
    修：`ReadBuf` 提为成员持久化；`TryReadFrame(MaxWait)` + `DrainPushes(Idle)`；队列 RPC 应答后
    drain 尾随 push 再置 bDone（下一路 RPC 才能用上 ticketId）。
- **复跑证据（干净服务 + `/api/ds/pool/self` seed DS 池 + 8s 心跳保活，否则 60s TTL 让票据 queued）**：
  - 报告 `PBRecompSmoke-57f05f3a…txt`：`ONLINE chain http-login=1 handshake=1 batch=1(count 21)
    heartbeats=2 matchmaking-trio=1 (want all 1)` + **RESULT: 0 fail(s)**（exit=1=既有 Content 基线）。
  - 客户端日志 15:07:14：connectServer OK → handshake OK → batch answered=19 fail=0 →
    `push CreateTicketServerCall json={ticketId:f71d4cf5-…}` → 三路 queued RPC replied=1 →
    `PBOnline smoke: matchmaking start=1 query=1 stop=1 ticket=f71d4cf5-… ds=127.0.0.1:7777`。
  - metaserver 日志（`RE/out/metaserver_work/metaserver_bp-a-v3_joint3.log`）：ticket=f71d4cf5-…
    status=found ds=127.0.0.1:7777 → **`Query user=76561198222833676 ticket=f71d4cf5-… -> found`** →
    **`Stop ticket=f71d4cf5-… (released)`** ✓。
  - 备注：queued 票据服务端不披露 ticketId（只有 found 的 Start push / Query push 带）→ 无 DS 池时
    Stop 只能 unknown；联调需 `/api/ds/pool/self` seed（DS 池 TTL 60s，smoke 到 online 段约 90s →
    需后台心跳保活）。跑完已停心跳与 metaserver（端口无 LISTENING）。

## round 43��2026-12-24���� P0-3 PlayerHUD �н��ƽ� + port_queue ��Ӯ�̵㣨bp-b-v3��

- **PlayerHUD_BP_C ��ͼ decode ���루P0-3 �ݸ�?��**���� `tools/bp/decode_ubergraph.py`
  ��decode_full2 �� `tot==buf` �ϸ���Ѵ� padding �� ubergraph �ܵ����ſ� `tot<=buf`+ENDOFSCRIPT����
  PlayerHUD_BP_C ubergraph **111 ��� 0 TODO** �� `drafts_ui_full/PlayerHUD_BP/ExecuteUbergraph_PlayerHUD_BP.cpp`��
  13 ����������NotifyBeKilled/UpdateKillInfoShowDemoWidget/NotifyPlayerEnter/K2_ReceiveMessage �Ȳ����� wrapper����
- **transcribe_batch v4 ģʽ��չ**��delegate ������� `Recv->Event.Add(Del)`��PBGenerated �ֶ�У�飩��
  struct �ֶν������� `AttackInfo.VictimPlayerState->GetPlayerName()`��PBGenerated struct �ֶα� + ENGINE_METHODS
  GetPlayerName/IsInViewport����typed �������ֶζ�͸����`Ctrl->PlayerState`�������� BP ���� shim
  ��PBBPParentShims.h `UPBHUDShim:UUserWidget`��PBHUD �ʲ������κ� paklist�������ո� BP ��������ϴ
  ��Kill Distance��Kill_Distance����K2Node_CustomEvent_X ���� memberization��EVENT_PARAM_TYPES /
  BOUND_EVENT_PARAMS��ShowKillInfo��KillEvent FPBEventAttackDetailInfo��sdk_schema ���룩��FFloor/FTrunc/Conv_IntToFloat��
- **���ֿ��㣨skip �������� RE/out/LEAD-LOG.md��**��������ά�� 96 �ࣨPlayerHUD/InitShowKillInfo δ��أ���
  ������ȫ�� BP �ֵ��෽����ȱʧ��`KillList_C->RemoveAll`��`ScoreIcon->SetTitleText/AddKillScore/KillInfoShow`
  ��UMG_InGameUI_ScoreIcon_C 11 fn δ port�������� SetTitleText �����ࣩ��
  `DSP_OnSwitchInputDevice`/`OnCompletedMedalDelegate`/`OnTriggerEventDelegate` ί��δ�� PBGenerated��P1-5����
  QuickRespawnTips ������ P0-4 `GetEnableQuickRespawnRemainTime` native �塣
  InitShowKillInfo ���� ShowKillInfo��UFUNCTION ��Ŀ�꣩�� ���� ScoreIcon �����棬��ʽ�ƽ���
- ȫ�� dry 3 �ֻع飺329 Ŀ�� 96 ����������� v3 ��ȫһ�£��޻ع飩���༶ expr skip 23��12��
- δ���� PBGenerated.h/������ native �ļ���tool + shim + �ݸ����ύ��
