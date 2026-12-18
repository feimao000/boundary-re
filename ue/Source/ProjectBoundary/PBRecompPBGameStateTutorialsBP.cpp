#include "PBRecompPBGameStateTutorialsBP.h"
#include "PBRecompFLPlaySoundFunction.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/GameModeBase.h"
#include "Engine/World.h"
#include "PBRecompEffectWinBoard.h"
#include "PBRecompEffectSubWinBoard.h"
#include "PBRecompCountDown.h"

// TODO(E): native UPBGameplayStatics::GetModeRuleSetting not reconstructed; placeholder returns default.
// E-stage: synthetic test fixture (set only by the smoke commandlet; NOT game data)
FPBModeRuleSetting GPBRecompModeRuleSettingFixture;
bool GPBRecompModeRuleSettingFixtureSet = false;

static FPBModeRuleSetting PBGetModeRuleSettingTutorials(const UObject* WorldContextObject)
{
	if (WorldContextObject)
	{
		if (APBGameMode* GM = Cast<APBGameMode>(UGameplayStatics::GetGameMode(WorldContextObject)))
			return GM->ModeRuleSetting;
	}
	if (GPBRecompModeRuleSettingFixtureSet) return GPBRecompModeRuleSettingFixture;
	return FPBModeRuleSetting();
}
static FTimerHandle K2_SetRoundEventTimerDelegate(FScriptDelegate Delegate, float Time, bool bLooping, float InitialStartDelay, float InitialStartDelayVariance)
{
	return FTimerHandle();
}

void APBGameState_Tutorials_BP_C::ExecuteUbergraph_PBGameState_Tutorials_BP(int32 EntryPoint)
{
    float CallFunc_Conv_IntToFloat_ReturnValue{};
    float CallFunc_Conv_IntToFloat_ReturnValue_2{};
    float CallFunc_Conv_IntToFloat_ReturnValue_3{};
    UEffect_SubWinBoard_C* CallFunc_Create_ReturnValue{};
    UEffect_WinBoard_C* CallFunc_Create_ReturnValue_2{};
    bool CallFunc_EqualEqual_IntInt_ReturnValue{};
    FPBModeRuleSetting CallFunc_GetModeRuleSetting_ReturnValue{};
    bool CallFunc_IsDedicatedServer_ReturnValue{};
    bool CallFunc_IsDedicatedServer_ReturnValue_2{};
    bool CallFunc_IsDedicatedServer_ReturnValue_3{};
    bool CallFunc_IsValid_ReturnValue{};
    bool CallFunc_IsValid_ReturnValue_2{};
    bool CallFunc_IsValid_ReturnValue_3{};
    bool CallFunc_IsValid_ReturnValue_4{};
    FTimerHandle CallFunc_K2_SetRoundEventTimerDelegate_ReturnValue{};
    FTimerHandle CallFunc_K2_SetRoundEventTimerDelegate_ReturnValue_2{};
    FTimerHandle CallFunc_K2_SetRoundEventTimerDelegate_ReturnValue_3{};
    FTimerHandle CallFunc_K2_SetTimerDelegate_ReturnValue{};
    int32 CallFunc_Subtract_IntInt_ReturnValue{};
    int32 CallFunc_Subtract_IntInt_ReturnValue_2{};
    int32 CallFunc_Subtract_IntInt_ReturnValue_3{};
    bool K2Node_SwitchEnum_CmpSuccess{};
    FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
    FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;
    FScriptDelegate K2Node_CreateDelegate_OutputDelegate_7;
    FScriptDelegate K2Node_CreateDelegate_OutputDelegate_3;
    FScriptDelegate K2Node_CreateDelegate_OutputDelegate_4;
    FScriptDelegate K2Node_CreateDelegate_OutputDelegate_5;
    FScriptDelegate K2Node_CreateDelegate_OutputDelegate_6;
    FTimerDynamicDelegate K2Node_CreateDelegate_OutputDelegate_8;
    TArray<int32> FlowStack;
    int32 FlowPC = EntryPoint;
    FlowStack.Push(2602);
    goto Dispatch;
Dispatch:
    switch (FlowPC) { case 1000: goto L_1000; case 1140: goto L_1140; case 1256: goto L_1256; case 2112: goto L_2112; case 2163: goto L_2163; case 2164: goto L_2164; case 2236: goto L_2236; case 2251: goto L_2251; case 2353: goto L_2353; case 2368: goto L_2368; case 2383: goto L_2383; case 2398: goto L_2398; case 2449: goto L_2449; case 2500: goto L_2500; case 2551: goto L_2551; case 2587: goto L_2587; case 2592: goto L_2592; case 2597: goto L_2597; case 1412: goto L_1412; case 2602: goto L_2602; default: return; }
L_15:
    CallFunc_IsValid_ReturnValue = UKismetSystemLibrary::IsValid(CountDownWidget);
    if (!(CallFunc_IsValid_ReturnValue)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
    CountDownWidget->RemoveFromParent();
    CountDownWidget = nullptr;
    K2Node_CreateDelegate_OutputDelegate_5.BindUFunction(this, FName(TEXT("RemoveCountDownWidgetWhenStateChanged")));
    PBGameplayEventManager->StateHasChangedEvent.Remove(K2Node_CreateDelegate_OutputDelegate_5);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_166:
    CallFunc_IsValid_ReturnValue_2 = UKismetSystemLibrary::IsValid(CurrentGameStateWidget);
    if (!(CallFunc_IsValid_ReturnValue_2)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
    CurrentGameStateWidget->PBAddWidgetToViewport(EWidgetContainerType::Notify, 0);
    K2Node_CreateDelegate_OutputDelegate_8.BindUFunction(this, FName(TEXT("RemoveMatchState")));
    CallFunc_K2_SetTimerDelegate_ReturnValue = UKismetSystemLibrary::K2_SetTimerDelegate(K2Node_CreateDelegate_OutputDelegate_8, 3.0f, false, 0.0f, 0.0f);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_325:
    RoundResultWidget->RemoveFromParent();
    RoundResultWidget = nullptr;
    K2Node_CreateDelegate_OutputDelegate_3.BindUFunction(this, FName(TEXT("RemoveRoundResultWidgetWhenStateChanged")));
    PBGameplayEventManager->StateHasChangedEvent.Remove(K2Node_CreateDelegate_OutputDelegate_3);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_437:
    RoundResultWidget->StartShow();
    K2Node_CreateDelegate_OutputDelegate_3.BindUFunction(this, FName(TEXT("RemoveRoundResultWidgetWhenStateChanged")));
    PBGameplayEventManager->StateHasChangedEvent.Add(K2Node_CreateDelegate_OutputDelegate_3);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_538:
    RoundResultWidget->PBAddWidgetToViewport(EWidgetContainerType::InGameMenu, 0);
    goto L_437;
L_586:
    CallFunc_Create_ReturnValue = (UEffect_SubWinBoard_C*)UWidgetBlueprintLibrary::Create(this, UEffect_SubWinBoard_C::StaticClass(), nullptr);
    RoundResultWidget = CallFunc_Create_ReturnValue;
    RoundResultWidget->Init(FinishAnimationNameInRoundResultWidget);
    goto L_538;
L_708:
    CallFunc_Create_ReturnValue_2 = (UEffect_WinBoard_C*)UWidgetBlueprintLibrary::Create(this, UEffect_WinBoard_C::StaticClass(), nullptr);
    MatchResultWidget = CallFunc_Create_ReturnValue_2;
    MatchResultWidget->PBAddWidgetToViewport(EWidgetContainerType::InGameMenu, 0);
    K2Node_CreateDelegate_OutputDelegate_4.BindUFunction(this, FName(TEXT("RemoveMatchResultWidgetWhenStateChanged")));
    PBGameplayEventManager->StateHasChangedEvent.Add(K2Node_CreateDelegate_OutputDelegate_4);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_888:
    MatchResultWidget->RemoveFromParent();
    MatchResultWidget = nullptr;
    K2Node_CreateDelegate_OutputDelegate_4.BindUFunction(this, FName(TEXT("RemoveMatchResultWidgetWhenStateChanged")));
    PBGameplayEventManager->StateHasChangedEvent.Remove(K2Node_CreateDelegate_OutputDelegate_4);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_1000:
    CallFunc_IsValid_ReturnValue_4 = UKismetSystemLibrary::IsValid(CurrentGameStateWidget);
    if (!(CallFunc_IsValid_ReturnValue_4)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
    CurrentGameStateWidget->RemoveFromParent();
    K2Node_CreateDelegate_OutputDelegate_6.BindUFunction(this, FName(TEXT("RemoveRoundResultWidgetWhenStateChanged")));
    PBGameplayEventManager->StateHasChangedEvent.Remove(K2Node_CreateDelegate_OutputDelegate_6);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_1140:
    CommonInit();
    CallFunc_IsDedicatedServer_ReturnValue = UKismetSystemLibrary::IsDedicatedServer(this);
    if (!(CallFunc_IsDedicatedServer_ReturnValue)) goto L_1204;
    ServerInit();
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_1204:
    ClientInit();
    UFL_PlaySoundFunction_C::StopCurrentBGMusic(this);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_1256:
    FlowStack.Push(1412);
    ToggleGameEffectWidget(true);
    K2Node_SwitchEnum_CmpSuccess = UKismetMathLibrary::NotEqual_ByteByte((uint8)SoundConfig, 0);
    if (!(K2Node_SwitchEnum_CmpSuccess)) goto L_1461;
    K2Node_SwitchEnum_CmpSuccess = UKismetMathLibrary::NotEqual_ByteByte((uint8)SoundConfig, 1);
    if (!(K2Node_SwitchEnum_CmpSuccess)) goto L_1678;
    K2Node_SwitchEnum_CmpSuccess = UKismetMathLibrary::NotEqual_ByteByte((uint8)SoundConfig, 2);
    if (!(K2Node_SwitchEnum_CmpSuccess)) goto L_1895;
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_1412:
    CallFunc_EqualEqual_IntInt_ReturnValue = UKismetMathLibrary::EqualEqual_IntInt(CurrentRoundCount, 0);
    if (!(CallFunc_EqualEqual_IntInt_ReturnValue)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
    goto L_166;
L_1461:
    K2Node_CreateDelegate_OutputDelegate_7.BindUFunction(this, FName(TEXT("PlaySoundAtLast30s")));
    CallFunc_GetModeRuleSetting_ReturnValue = PBGetModeRuleSettingTutorials(this);
    CallFunc_Subtract_IntInt_ReturnValue_3 = UKismetMathLibrary::Subtract_IntInt(CallFunc_GetModeRuleSetting_ReturnValue.RoundsRuleSetting[CurrentRoundCount].RoundTime, 30);
    CallFunc_Conv_IntToFloat_ReturnValue_3 = UKismetMathLibrary::Conv_IntToFloat(CallFunc_Subtract_IntInt_ReturnValue_3);
    CallFunc_K2_SetRoundEventTimerDelegate_ReturnValue_3 = K2_SetRoundEventTimerDelegate(K2Node_CreateDelegate_OutputDelegate_7, CallFunc_Conv_IntToFloat_ReturnValue_3, false, 0.0f, 0.0f);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_1678:
    K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("PlaySoundAtLast60s")));
    CallFunc_GetModeRuleSetting_ReturnValue = PBGetModeRuleSettingTutorials(this);
    CallFunc_Subtract_IntInt_ReturnValue_2 = UKismetMathLibrary::Subtract_IntInt(CallFunc_GetModeRuleSetting_ReturnValue.RoundsRuleSetting[CurrentRoundCount].RoundTime, 60);
    CallFunc_Conv_IntToFloat_ReturnValue_2 = UKismetMathLibrary::Conv_IntToFloat(CallFunc_Subtract_IntInt_ReturnValue_2);
    CallFunc_K2_SetRoundEventTimerDelegate_ReturnValue_2 = K2_SetRoundEventTimerDelegate(K2Node_CreateDelegate_OutputDelegate, CallFunc_Conv_IntToFloat_ReturnValue_2, false, 0.0f, 0.0f);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_1895:
    K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("PlaySoundAtLast90s")));
    CallFunc_GetModeRuleSetting_ReturnValue = PBGetModeRuleSettingTutorials(this);
    CallFunc_Subtract_IntInt_ReturnValue = UKismetMathLibrary::Subtract_IntInt(CallFunc_GetModeRuleSetting_ReturnValue.RoundsRuleSetting[CurrentRoundCount].RoundTime, 90);
    CallFunc_Conv_IntToFloat_ReturnValue = UKismetMathLibrary::Conv_IntToFloat(CallFunc_Subtract_IntInt_ReturnValue);
    CallFunc_K2_SetRoundEventTimerDelegate_ReturnValue = K2_SetRoundEventTimerDelegate(K2Node_CreateDelegate_OutputDelegate_2, CallFunc_Conv_IntToFloat_ReturnValue, false, 0.0f, 0.0f);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2112:
    ToggleGameEffectWidget(false);
    CallFunc_IsDedicatedServer_ReturnValue_2 = UKismetSystemLibrary::IsDedicatedServer(this);
    if (!(CallFunc_IsDedicatedServer_ReturnValue_2)) goto L_586;
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2163:
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2164:
    CallFunc_IsValid_ReturnValue_3 = UKismetSystemLibrary::IsValid(TopScoreBoardWidget);
    if (!(CallFunc_IsValid_ReturnValue_3)) if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
    TopScoreBoardWidget->UpdateMemberIcons();
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2236:
    ShowCountDownWidget();
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2251:
    ShowCurrentGameStateWidget();
    UFL_PlaySoundFunction_C::ClearAllSoundsAndVoices(this);
    UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("SelectRole_General")), this);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2353:
    ShowCurrentGameStateWidget();
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2368:
    ShowCurrentGameStateWidget();
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2383:
    ShowCurrentGameStateWidget();
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2398:
    UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("FightEnd30")), this);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2449:
    UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("FightEnd60")), this);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2500:
    UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName(TEXT("FightEnd90")), this);
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2551:
    CallFunc_IsDedicatedServer_ReturnValue_3 = UKismetSystemLibrary::IsDedicatedServer(this);
    if (!(CallFunc_IsDedicatedServer_ReturnValue_3)) goto L_708;
    if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
L_2587:
    goto L_325;
L_2592:
    goto L_15;
L_2597:
    goto L_888;
L_2602:
    return;
    ; // nothing
    /* ENDOFSCRIPT */
}


void APBGameState_Tutorials_BP_C::K2_RoundHasEnded()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2112);
    return;
}

void APBGameState_Tutorials_BP_C::K2_RoundHasStarted()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(1256);
    return;
}

void APBGameState_Tutorials_BP_C::K2_StartCountdownToStart()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2353);
    return;
}

void APBGameState_Tutorials_BP_C::K2_StartMatchEnding()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2368);
    return;
}

void APBGameState_Tutorials_BP_C::K2_StartMatchIntro()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2251);
    return;
}

void APBGameState_Tutorials_BP_C::K2_StartRoleSelection()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2236);
    return;
}

void APBGameState_Tutorials_BP_C::K2_StartShowingMatchResult()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2551);
    return;
}

void APBGameState_Tutorials_BP_C::K2_StartWaitingToJoin()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2383);
    return;
}

void APBGameState_Tutorials_BP_C::K2_UpdateTeamMemberInfo()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2164);
    return;
}

void APBGameState_Tutorials_BP_C::PlaySoundAtLast30s()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2398);
    return;
}

void APBGameState_Tutorials_BP_C::PlaySoundAtLast60s()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2449);
    return;
}

void APBGameState_Tutorials_BP_C::PlaySoundAtLast90s()
{
    ExecuteUbergraph_PBGameState_Tutorials_BP(2500);
    return;
}



void APBGameState_Tutorials_BP_C::RemoveCountDownWidgetWhenStateChanged(FName InChangeToState)
{
    K2Node_CustomEvent_InChangeToState_2 = InChangeToState;
    ExecuteUbergraph_PBGameState_Tutorials_BP(2592);
    return;
}

void APBGameState_Tutorials_BP_C::RemoveCurrentGameStateWidgetWhenStateChanged(FName InChangeToState)
{
    K2Node_CustomEvent_InChangeToState_4 = InChangeToState;
    ExecuteUbergraph_PBGameState_Tutorials_BP(1000);
    return;
}

void APBGameState_Tutorials_BP_C::RemoveMatchResultWidgetWhenStateChanged(FName InChangeToState)
{
    K2Node_CustomEvent_InChangeToState = InChangeToState;
    ExecuteUbergraph_PBGameState_Tutorials_BP(2597);
    return;
}

void APBGameState_Tutorials_BP_C::RemoveRoundResultWidgetWhenStateChanged(FName InChangeToState)
{
    K2Node_CustomEvent_InChangeToState_3 = InChangeToState;
    ExecuteUbergraph_PBGameState_Tutorials_BP(2587);
    return;
}

void APBGameState_Tutorials_BP_C::ClientInit()
{
    CreateWidgets();
    return;
}

void APBGameState_Tutorials_BP_C::CommonInit()
{
    return;
}

void APBGameState_Tutorials_BP_C::CreateWidgets()
{
    return;
}

void APBGameState_Tutorials_BP_C::ServerInit()
{
    return;
}



void APBGameState_Tutorials_BP_C::IsLastRound(bool* bIsLastRound) const
{
    FPBModeRuleSetting CallFunc_GetModeRuleSetting_ReturnValue;
    int32 CallFunc_Array_Length_ReturnValue=0;
    int32 CallFunc_Subtract_IntInt_ReturnValue=0;
    bool CallFunc_EqualEqual_IntInt_ReturnValue=false;
    CallFunc_GetModeRuleSetting_ReturnValue = PBGetModeRuleSettingTutorials(this);
    CallFunc_Array_Length_ReturnValue = CallFunc_GetModeRuleSetting_ReturnValue.RoundsRuleSetting.Num();
    CallFunc_Subtract_IntInt_ReturnValue = UKismetMathLibrary::Subtract_IntInt(CallFunc_Array_Length_ReturnValue, 1);
    CallFunc_EqualEqual_IntInt_ReturnValue = UKismetMathLibrary::EqualEqual_IntInt(CallFunc_Subtract_IntInt_ReturnValue, CurrentRoundCount);
    *bIsLastRound = CallFunc_EqualEqual_IntInt_ReturnValue;
    return;
}

void APBGameState_Tutorials_BP_C::RemoveMatchState()
{
    bool CallFunc_IsValid_ReturnValue=false;
    CallFunc_IsValid_ReturnValue = UKismetSystemLibrary::IsValid(CurrentGameStateWidget);
    if (!(CallFunc_IsValid_ReturnValue)) goto L_79;
    CurrentGameStateWidget->RemoveFromParent();
L_79:
    return;
}

void APBGameState_Tutorials_BP_C::ShowCurrentGameStateWidget()
{
    bool CallFunc_IsValid_ReturnValue=false;
    FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
    CallFunc_IsValid_ReturnValue = UKismetSystemLibrary::IsValid(CurrentGameStateWidget);
    if (!(CallFunc_IsValid_ReturnValue)) goto L_150;
    CurrentGameStateWidget->PBAddWidgetToViewport(EWidgetContainerType::Notify, 0);
    K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("RemoveCurrentGameStateWidgetWhenStateChanged")));
    PBGameplayEventManager->StateHasChangedEvent.Add(K2Node_CreateDelegate_OutputDelegate);
L_150:
    return;
}

void APBGameState_Tutorials_BP_C::Prohibit_Players_from_Joining_the_Match()
{
    AGameModeBase* CallFunc_GetGameMode_ReturnValue=nullptr;
    APBGameMode* K2Node_DynamicCast_AsPBGame_Mode=nullptr;
    bool K2Node_DynamicCast_bSuccess=false;
    CallFunc_GetGameMode_ReturnValue = UGameplayStatics::GetGameMode(this);
    K2Node_DynamicCast_AsPBGame_Mode = Cast<APBGameMode>(CallFunc_GetGameMode_ReturnValue);
    K2Node_DynamicCast_bSuccess = (K2Node_DynamicCast_AsPBGame_Mode != nullptr);
    if (!(K2Node_DynamicCast_bSuccess)) goto L_133;
    K2Node_DynamicCast_AsPBGame_Mode->UpdateGameServerJoinability(false);
L_133:
    return;
}

void APBGameState_Tutorials_BP_C::ShowCountDownWidget()
{
    bool CallFunc_IsDedicatedServer_ReturnValue=false;
    UCountDown_C* CallFunc_Create_ReturnValue=nullptr;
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

void APBGameState_Tutorials_BP_C::ToggleGameEffectWidget(bool bIsVisible)
{
    bool CallFunc_IsValid_ReturnValue=false, CallFunc_IsValid_ReturnValue_2=false;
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


void APBGameState_Tutorials_BP_C::BeginPlay()
{
	Super::BeginPlay();
	ExecuteUbergraph_PBGameState_Tutorials_BP(1140);
}

void APBGameState_Tutorials_BP_C::Destroyed()
{
	Super::Destroyed();
	ExecuteUbergraph_PBGameState_Tutorials_BP(2163);
}


