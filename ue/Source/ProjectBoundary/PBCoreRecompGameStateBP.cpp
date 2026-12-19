// bp-a (task-9): PBGameState_BP_C port (base match GameState state machine, 28 BP functions).
// Translated from the K2 bytecode listing in RE/out/bp-a_work/offs2/conv_PBGameState_BP.txt.
#include "PBCoreRecompGameStateBP.h"

#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Widget.h"
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PBRecompCountDown.h"
#include "PBRecompEffectSubWinBoard.h"
#include "PBRecompEffectWinBoard.h"
#include "PBRecompFLPlaySoundFunction.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBCoreGameState, Log, All);

// Shared synthetic fixture from PBRecompPBGameStateTutorialsBP.cpp (set only by the smoke; not game data).
extern FPBModeRuleSetting GPBRecompModeRuleSettingFixture;
extern bool GPBRecompModeRuleSettingFixtureSet;

namespace
{
	FPBModeRuleSetting PBGetModeRuleSettingState(const UObject* WorldContextObject)
	{
		if (WorldContextObject)
		{
			if (APBGameMode* GM = Cast<APBGameMode>(UGameplayStatics::GetGameMode(WorldContextObject)))
			{
				return GM->GetModeRuleSetting();
			}
		}
		if (GPBRecompModeRuleSettingFixtureSet)
		{
			return GPBRecompModeRuleSettingFixture;
		}
		return FPBModeRuleSetting();
	}

	// UI BP assets UMG_MatchState / SelectStartSpotsView are bp-b's UI scope and not ported to C++ yet
	// (PBGameState_BP.CreateWidgets creates them). Resolve their generated classes from the asset
	// path; when absent (uncooked commandlet) Create() is skipped -- the BP would store null too.
	UClass* PBFindWidgetClassByPath(const TCHAR* Path)
	{
		return LoadObject<UClass>(nullptr, Path, nullptr, LOAD_NoWarn | LOAD_Quiet);
	}
}

// =============================================================================================
// BP events -> native virtual hooks
// =============================================================================================
void APBGameState_BP_C::BeginPlay()
{
	Super::BeginPlay();
	// BP ReceiveBeginPlay -> entry 1217
	ExecuteUbergraph_PBGameState_BP(1217);
}

void APBGameState_BP_C::Destroyed()
{
	Super::Destroyed();
	// BP ReceiveDestroyed -> entry 1452
	ExecuteUbergraph_PBGameState_BP(1452);
}

// =============================================================================================
// BP event entries (each stub only stores the event arg / fires ExecuteUbergraph(entry))
// =============================================================================================
void APBGameState_BP_C::K2_RoundHasStarted()      { ExecuteUbergraph_PBGameState_BP(1296); }
void APBGameState_BP_C::K2_RoundHasEnded()        { ExecuteUbergraph_PBGameState_BP(1401); }
void APBGameState_BP_C::K2_UpdateTeamMemberInfo() { ExecuteUbergraph_PBGameState_BP(1453); }
void APBGameState_BP_C::K2_StartRoleSelection()   { ExecuteUbergraph_PBGameState_BP(1541); }
void APBGameState_BP_C::K2_StartMatchIntro()      { ExecuteUbergraph_PBGameState_BP(1606); }
void APBGameState_BP_C::K2_StartCountdownToStart() { ExecuteUbergraph_PBGameState_BP(1708); }
void APBGameState_BP_C::K2_StartMatchEnding()     { ExecuteUbergraph_PBGameState_BP(1788); }
void APBGameState_BP_C::K2_StartWaitingToJoin()   { ExecuteUbergraph_PBGameState_BP(1789); }
void APBGameState_BP_C::K2_StartShowingMatchResult() { ExecuteUbergraph_PBGameState_BP(1854); }
void APBGameState_BP_C::Event_PlayGameStateLastMusic() { ExecuteUbergraph_PBGameState_BP(2392); }

void APBGameState_BP_C::RemoveMatchResultWidgetWhenStateChanged(FName InChangeToState)
{
	ExecuteUbergraph_PBGameState_BP(2487);
}

void APBGameState_BP_C::RemoveCountDownWidgetWhenStateChanged(FName InChangeToState)
{
	ExecuteUbergraph_PBGameState_BP(2482);
}

void APBGameState_BP_C::RemoveRoundResultWidgetWhenStateChanged(FName InChangeToState)
{
	ExecuteUbergraph_PBGameState_BP(2477);
}

void APBGameState_BP_C::RemoveCurrentGameStateWidgetWhenStateChanged(FName InChangeToState)
{
	ExecuteUbergraph_PBGameState_BP(1012);
}

// =============================================================================================
// ExecuteUbergraph_PBGameState_BP - FlowStack/FlowPC machine (mirrors the BP VM Push/Pop flow)
// Entries: 1217 BeginPlay / 1296 RoundHasStarted / 1401 RoundHasEnded / 1452 Destroyed /
// 1453 UpdateTeamMemberInfo / 1541 StartRoleSelection / 1606 StartMatchIntro / 1708 CountdownToStart /
// 1788 StartMatchEnding / 1789 StartWaitingToJoin / 1854 StartShowingMatchResult /
// 2392 Event_PlayGameStateLastMusic / 2477,2482,2487,1012 Remove*WidgetWhenStateChanged.
// =============================================================================================
void APBGameState_BP_C::ExecuteUbergraph_PBGameState_BP(int32 EntryPoint)
{
	bool CallFunc_IsValid_ReturnValue = false;
	bool CallFunc_IsValid_ReturnValue_2 = false;
	bool CallFunc_IsValid_ReturnValue_3 = false;
	bool CallFunc_IsValid_ReturnValue_4 = false;
	bool CallFunc_IsDedicatedServer_ReturnValue = false;
	bool CallFunc_IsDedicatedServer_ReturnValue_2 = false;
	bool CallFunc_IsDedicatedServer_ReturnValue_3 = false;
	bool CallFunc_IsDedicatedServer_ReturnValue_4 = false;
	int32 CallFunc_EqualEqual_IntInt_ReturnValue = 0;
	bool K2Node_SwitchEnum_CmpSuccess = false;
	bool CallFunc_Map_Find_ReturnValue = false;
	int32 CallFunc_Map_Find_Value = 0;
	bool CallFunc_GreaterEqual_IntInt_ReturnValue = false;
	UPBGameplayEventManager* CallFunc_GetWorldSubsystem_ReturnValue = nullptr;
	UPBGameplayEventManager* CallFunc_GetWorldSubsystem_ReturnValue_2 = nullptr;
	UEffect_SubWinBoard_C* CallFunc_Create_ReturnValue = nullptr;
	UEffect_WinBoard_C* CallFunc_Create_ReturnValue_2 = nullptr;
	FTimerHandle CallFunc_K2_SetTimerDelegate_ReturnValue;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_3;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_4;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_5;
	FTimerDynamicDelegate K2Node_CreateDelegate_OutputDelegate_6;
	TArray<int32> FlowStack;
	int32 FlowPC = EntryPoint;
	FlowStack.Push(2492);
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 1012: goto L_1012;
	case 1217: goto L_1217;
	case 1296: goto L_1296;
	case 1352: goto L_1352;
	case 1401: goto L_1401;
	case 1452: goto L_1452;
	case 1453: goto L_1453;
	case 1541: goto L_1541;
	case 1606: goto L_1606;
	case 1708: goto L_1708;
	case 1788: goto L_1788;
	case 1789: goto L_1789;
	case 1854: goto L_1854;
	case 2392: goto L_2392;
	case 2477: goto L_2477;
	case 2482: goto L_2482;
	case 2487: goto L_2487;
	case 2492: goto L_2492;
	default: return;
	}

L_15:
	CurrentGameStateWidget->PBAddWidgetToViewport(EWidgetContainerType::HUD, 0);
	K2Node_CreateDelegate_OutputDelegate_6.BindUFunction(this, FName(TEXT("RemoveMatchState")));
	CallFunc_K2_SetTimerDelegate_ReturnValue = UKismetSystemLibrary::K2_SetTimerDelegate(K2Node_CreateDelegate_OutputDelegate_6, 3.0f, false, 0.0f, 0.0f);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_135:
	CallFunc_IsValid_ReturnValue = UKismetSystemLibrary::IsValid(CurrentGameStateWidget);
	if (!(CallFunc_IsValid_ReturnValue)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_15;

L_179:
	CallFunc_GetWorldSubsystem_ReturnValue_2 = PBGameplayEventManager;
	CallFunc_GetWorldSubsystem_ReturnValue_2->RemainingTimeUpdatedEvent.Empty();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_242:
	CallFunc_GetWorldSubsystem_ReturnValue = PBGameplayEventManager;
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("Event_PlayGameStateLastMusic")));
	CallFunc_GetWorldSubsystem_ReturnValue->RemainingTimeUpdatedEvent.Add(K2Node_CreateDelegate_OutputDelegate);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_337:
	RoundResultWidget->RemoveFromParent();
	RoundResultWidget = nullptr;
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("RemoveRoundResultWidgetWhenStateChanged")));
	PBGameplayEventManager->StateHasChangedEvent.Remove(K2Node_CreateDelegate_OutputDelegate_2);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_449:
	RoundResultWidget->StartShow();
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("RemoveRoundResultWidgetWhenStateChanged")));
	PBGameplayEventManager->StateHasChangedEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_550:
	RoundResultWidget->PBAddWidgetToViewport(EWidgetContainerType::InGameMenu, 0);
	goto L_449;

L_598:
	CallFunc_Create_ReturnValue = (UEffect_SubWinBoard_C*)UWidgetBlueprintLibrary::Create(this, UEffect_SubWinBoard_C::StaticClass(), nullptr);
	RoundResultWidget = CallFunc_Create_ReturnValue;
	RoundResultWidget->Init(FinishAnimationNameInRoundResultWidget);
	goto L_550;

L_720:
	CallFunc_Create_ReturnValue_2 = (UEffect_WinBoard_C*)UWidgetBlueprintLibrary::Create(this, UEffect_WinBoard_C::StaticClass(), nullptr);
	MatchResultWidget = CallFunc_Create_ReturnValue_2;
	MatchResultWidget->PBAddWidgetToViewport(EWidgetContainerType::InGameMenu, 0);
	K2Node_CreateDelegate_OutputDelegate_3.BindUFunction(this, FName(TEXT("RemoveMatchResultWidgetWhenStateChanged")));
	PBGameplayEventManager->StateHasChangedEvent.Add(K2Node_CreateDelegate_OutputDelegate_3);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_900:
	MatchResultWidget->RemoveFromParent();
	MatchResultWidget = nullptr;
	K2Node_CreateDelegate_OutputDelegate_3.BindUFunction(this, FName(TEXT("RemoveMatchResultWidgetWhenStateChanged")));
	PBGameplayEventManager->StateHasChangedEvent.Remove(K2Node_CreateDelegate_OutputDelegate_3);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	// [1011] PopExecutionFlow (fall-through when the flow stack is empty)

L_1012:
	CallFunc_IsValid_ReturnValue_4 = UKismetSystemLibrary::IsValid(CurrentGameStateWidget);
	if (!(CallFunc_IsValid_ReturnValue_4)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	CurrentGameStateWidget->RemoveFromParent();
	K2Node_CreateDelegate_OutputDelegate_5.BindUFunction(this, FName(TEXT("RemoveRoundResultWidgetWhenStateChanged")));
	PBGameplayEventManager->StateHasChangedEvent.Remove(K2Node_CreateDelegate_OutputDelegate_5);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1152:
	K2Node_CreateDelegate_OutputDelegate_4.BindUFunction(this, FName(TEXT("RemoveCountDownWidgetWhenStateChanged")));
	PBGameplayEventManager->StateHasChangedEvent.Remove(K2Node_CreateDelegate_OutputDelegate_4);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1217:
	CommonInit();
	CallFunc_IsDedicatedServer_ReturnValue = UKismetSystemLibrary::IsDedicatedServer(this);
	if (!(CallFunc_IsDedicatedServer_ReturnValue)) goto L_1281;
	ServerInit();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1281:
	ClientInit();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1296:
	FlowStack.Push(1352);
	ToggleGameEffectWidget(true);
	CallFunc_IsDedicatedServer_ReturnValue_2 = UKismetSystemLibrary::IsDedicatedServer(this);
	if (!(CallFunc_IsDedicatedServer_ReturnValue_2)) goto L_242;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1352:
	CallFunc_EqualEqual_IntInt_ReturnValue = UKismetMathLibrary::EqualEqual_IntInt(CurrentRoundCount, 0);
	if (!(CallFunc_EqualEqual_IntInt_ReturnValue)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_135;

L_1401:
	ToggleGameEffectWidget(false);
	CallFunc_IsDedicatedServer_ReturnValue_3 = UKismetSystemLibrary::IsDedicatedServer(this);
	if (!(CallFunc_IsDedicatedServer_ReturnValue_3)) goto L_598;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }   // [1451]

L_1452:
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1453:
	CallFunc_IsValid_ReturnValue_2 = UKismetSystemLibrary::IsValid(TopScoreBoardWidget);
	if (!(CallFunc_IsValid_ReturnValue_2)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	TopScoreBoardWidget->UpdateMemberIcons();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1525:
	CountDownWidget = nullptr;
	goto L_1152;

L_1541:
	ShowCountDownWidget();
	UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("SelectRole_General")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1606:
	ShowCurrentGameStateWidget();
	UFL_PlaySoundFunction_C::ClearAllSoundsAndVoices(this);
	UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("MatchIntroMusic")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1708:
	ShowCurrentGameStateWidget();
	OnCountDownStart.Broadcast();
	UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(StartGameMusicName, this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1788:
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1789:
	ShowCurrentGameStateWidget();
	UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("WaitingRoomBG")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1854:
	CallFunc_IsDedicatedServer_ReturnValue_4 = UKismetSystemLibrary::IsDedicatedServer(this);
	if (!(CallFunc_IsDedicatedServer_ReturnValue_4)) goto L_720;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_1890:
	K2Node_SwitchEnum_CmpSuccess = UKismetMathLibrary::NotEqual_ByteByte(SoundConfig, 0);
	if (!(K2Node_SwitchEnum_CmpSuccess)) goto L_2026;
	K2Node_SwitchEnum_CmpSuccess = UKismetMathLibrary::NotEqual_ByteByte(SoundConfig, 1);
	if (!(K2Node_SwitchEnum_CmpSuccess)) goto L_2081;
	K2Node_SwitchEnum_CmpSuccess = UKismetMathLibrary::NotEqual_ByteByte(SoundConfig, 2);
	if (!(K2Node_SwitchEnum_CmpSuccess)) goto L_2136;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }

L_2026:
	UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("FightEnd30")), this);
	goto L_179;

L_2081:
	UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("FightEnd60")), this);
	goto L_179;

L_2136:
	UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("FightEnd90")), this);
	goto L_179;

L_2191:
	{
		const int32* FoundPtr = SoundConfigMap.Find(SoundConfig);
		CallFunc_Map_Find_ReturnValue = (FoundPtr != nullptr);
		if (FoundPtr) { CallFunc_Map_Find_Value = *FoundPtr; }
	}
	if (!(CallFunc_Map_Find_ReturnValue)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	{
		const int32* FoundPtr = SoundConfigMap.Find(SoundConfig);
		CallFunc_Map_Find_ReturnValue = (FoundPtr != nullptr);
		if (FoundPtr) { CallFunc_Map_Find_Value = *FoundPtr; }
	}
	CallFunc_GreaterEqual_IntInt_ReturnValue = UKismetMathLibrary::GreaterEqual_IntInt(CallFunc_Map_Find_Value, RemainingTime);
	if (!(CallFunc_GreaterEqual_IntInt_ReturnValue)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_1890;

L_2392:
	goto L_2191;

L_2397:
	CallFunc_IsValid_ReturnValue_3 = UKismetSystemLibrary::IsValid(CountDownWidget);
	if (!(CallFunc_IsValid_ReturnValue_3)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	CountDownWidget->RemoveFromParent();
	goto L_1525;

L_2477:
	goto L_337;

L_2482:
	goto L_2397;

L_2487:
	goto L_900;

L_2492:
	return;
}

// =============================================================================================
// BP functions (non-ubergraph bodies; from the same bytecode, RE/out/k2cpp/funcs/PBGameState_BP/)
// =============================================================================================
void APBGameState_BP_C::CommonInit()
{
	// BP body: return (empty)
}

void APBGameState_BP_C::ServerInit()
{
	// BP body: return (empty)
}

void APBGameState_BP_C::ClientInit()
{
	// BP: CreateWidgets();
	CreateWidgets();
}

void APBGameState_BP_C::CreateWidgets()
{
	// BP: three independent conditional creates, each "if invalid -> skip".
	// 1) TopScoreBoardWidgetClass (set on the class defaults) -> TopScoreBoardWidget
	if (UKismetSystemLibrary::IsValidClass(TopScoreBoardWidgetClass))
	{
		TopScoreBoardWidget = Cast<UPBTopScoreBoardWidget>(UWidgetBlueprintLibrary::Create(this, TopScoreBoardWidgetClass, nullptr));
	}
	// 2) Create(this, UMG_MatchState_C) -> CurrentGameStateWidget  (UI BP, dynamic class lookup)
	{
		UClass* MatchStateClass = PBFindWidgetClassByPath(TEXT("/Game/UI/InGameWidget/MatchState/UMG_MatchState.UMG_MatchState_C"));
		if (MatchStateClass)
		{
			CurrentGameStateWidget = Cast<UPBUserWidget>(UWidgetBlueprintLibrary::Create(this, MatchStateClass, nullptr));
		}
	}
	// 3) Create(this, SelectStartSpotsView_C) -> SelectStartSpotsViewWidget (UI BP, dynamic class lookup)
	{
		UClass* SelectStartClass = PBFindWidgetClassByPath(TEXT("/Game/Online/GameModeTestAssets/SelectStartSpotsView.SelectStartSpotsView_C"));
		if (SelectStartClass)
		{
			SelectStartSpotsViewWidget = Cast<UUserWidget>(UWidgetBlueprintLibrary::Create(this, SelectStartClass, nullptr));
		}
	}
}

void APBGameState_BP_C::ToggleGameEffectWidget(bool bIsVisible)
{
	bool CallFunc_IsValid_ReturnValue = false;
	bool CallFunc_IsValid_ReturnValue_2 = false;
	if (!bIsVisible) goto L_105;
	CallFunc_IsValid_ReturnValue_2 = UKismetSystemLibrary::IsValid(TopScoreBoardWidget);
	if (!(CallFunc_IsValid_ReturnValue_2)) goto L_184;
	TopScoreBoardWidget->PBAddWidgetToViewport(EWidgetContainerType::HUD, 0);
	goto L_184;
L_105:
	CallFunc_IsValid_ReturnValue = UKismetSystemLibrary::IsValid(TopScoreBoardWidget);
	if (!(CallFunc_IsValid_ReturnValue)) goto L_184;
	TopScoreBoardWidget->RemoveFromParent();
L_184:
	return;
}

void APBGameState_BP_C::ShowCountDownWidget()
{
	bool CallFunc_IsDedicatedServer_ReturnValue = false;
	UCountDown_C* CallFunc_Create_ReturnValue = nullptr;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	CallFunc_IsDedicatedServer_ReturnValue = UKismetSystemLibrary::IsDedicatedServer(this);
	if (!(CallFunc_IsDedicatedServer_ReturnValue)) goto L_40;
	goto L_219;
L_40:
	CallFunc_Create_ReturnValue = (UCountDown_C*)UWidgetBlueprintLibrary::Create(this, UCountDown_C::StaticClass(), nullptr);
	CountDownWidget = CallFunc_Create_ReturnValue;
	CountDownWidget->PBAddWidgetToViewport(EWidgetContainerType::InGameMenu, 1);
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("RemoveCountDownWidgetWhenStateChanged")));
	PBGameplayEventManager->StateHasChangedEvent.Add(K2Node_CreateDelegate_OutputDelegate);
L_219:
	return;
}

void APBGameState_BP_C::ShowCurrentGameStateWidget()
{
	bool CallFunc_IsValid_ReturnValue = false;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	CallFunc_IsValid_ReturnValue = UKismetSystemLibrary::IsValid(CurrentGameStateWidget);
	if (!(CallFunc_IsValid_ReturnValue)) goto L_150;
	CurrentGameStateWidget->PBAddWidgetToViewport(EWidgetContainerType::HUD, 0);
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("RemoveCurrentGameStateWidgetWhenStateChanged")));
	PBGameplayEventManager->StateHasChangedEvent.Add(K2Node_CreateDelegate_OutputDelegate);
L_150:
	return;
}

void APBGameState_BP_C::IsLastRound(bool* OutIsLastRound) const
{
	FPBModeRuleSetting CallFunc_GetModeRuleSetting_ReturnValue;
	int32 CallFunc_Array_Length_ReturnValue = 0;
	int32 CallFunc_Subtract_IntInt_ReturnValue = 0;
	bool CallFunc_EqualEqual_IntInt_ReturnValue = false;
	CallFunc_GetModeRuleSetting_ReturnValue = PBGetModeRuleSettingState(this);
	CallFunc_Array_Length_ReturnValue = CallFunc_GetModeRuleSetting_ReturnValue.RoundsRuleSetting.Num();
	CallFunc_Subtract_IntInt_ReturnValue = UKismetMathLibrary::Subtract_IntInt(CallFunc_Array_Length_ReturnValue, 1);
	CallFunc_EqualEqual_IntInt_ReturnValue = UKismetMathLibrary::EqualEqual_IntInt(CallFunc_Subtract_IntInt_ReturnValue, CurrentRoundCount);
	if (OutIsLastRound)
	{
		*OutIsLastRound = CallFunc_EqualEqual_IntInt_ReturnValue;
	}
	const_cast<APBGameState_BP_C*>(this)->bIsLastRound = CallFunc_EqualEqual_IntInt_ReturnValue;
	return;
}

void APBGameState_BP_C::Prohibit_Players_from_Joining_the_Match()
{
	AGameModeBase* CallFunc_GetGameMode_ReturnValue = nullptr;
	APBGameMode* K2Node_DynamicCast_AsPBGame_Mode = nullptr;
	bool K2Node_DynamicCast_bSuccess = false;
	CallFunc_GetGameMode_ReturnValue = UGameplayStatics::GetGameMode(this);
	K2Node_DynamicCast_AsPBGame_Mode = Cast<APBGameMode>(CallFunc_GetGameMode_ReturnValue);
	K2Node_DynamicCast_bSuccess = (K2Node_DynamicCast_AsPBGame_Mode != nullptr);
	if (!(K2Node_DynamicCast_bSuccess)) goto L_133;
	K2Node_DynamicCast_AsPBGame_Mode->UpdateGameServerJoinability(false);
L_133:
	return;
}

void APBGameState_BP_C::RemoveMatchState()
{
	bool CallFunc_IsValid_ReturnValue = false;
	CallFunc_IsValid_ReturnValue = UKismetSystemLibrary::IsValid(CurrentGameStateWidget);
	if (!(CallFunc_IsValid_ReturnValue)) goto L_79;
	CurrentGameStateWidget->RemoveFromParent();
L_79:
	return;
}
