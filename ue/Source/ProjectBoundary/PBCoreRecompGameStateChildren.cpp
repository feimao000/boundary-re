// bp-a (task-9): BP GameState children group 1 + the native surface they call.
// Translated from RE/out/bp-a_work/offs2/conv_PBGameState_Rush_BP_C.txt.
#include "PBCoreRecompGameStateChildren.h"

#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "TimerManager.h"
#include "UObject/UnrealType.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "PBCoreRecompGameModes.h"
#include "PBRecompFLPlaySoundFunction.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBCoreGameStateChildren, Log, All);

// synthetic fixture shared with PBCoreRecompGameStateBP.cpp (set only by smoke)
extern FPBModeRuleSetting GPBRecompModeRuleSettingFixture;
extern bool GPBRecompModeRuleSettingFixtureSet;

int32 GPBCoreRecompRoundEventTimerCalls = 0;
FString GPBCoreRecompLastRoundEventTimerName;
int32 GPBCoreRecompDoubleScoringCalls = 0;

// =============================================================================================
// native-side surface added to PBGenerated.h for the GameState children (SDK declarations):
//   FTimerHandle APBGameState::K2_SetRoundEventTimer(UObject*, const FString&, float, bool, float, float)
//   static FPBRoundRuleSetting UPBGameplayStatics::GetCurrentRoundRuleSetting(const UObject*)
//   virtual void APBGameMode::DoubleScoring()
// Real native bodies are not reconstructed; the BP-observable behaviour is kept (timer armed by
// function name; current round rule read from GameMode.ModeRuleSetting; DoubleScoring records a call).
// =============================================================================================
FTimerHandle APBGameState::K2_SetRoundEventTimer(UObject* Object, const FString& FunctionName, float Time, bool bLooping, float InitialStartDelay, float InitialStartDelayVariance)
{
	++GPBCoreRecompRoundEventTimerCalls;
	GPBCoreRecompLastRoundEventTimerName = FunctionName;
	FTimerHandle Handle;
	if (Object)
	{
		// K2_SetTimer binds a dynamic delegate by function name on Object (the GameState) and arms it.
		Handle = UKismetSystemLibrary::K2_SetTimer(Object, FunctionName, Time, bLooping, InitialStartDelay, InitialStartDelayVariance);
	}
	return Handle;
}

FPBRoundRuleSetting UPBGameplayStatics::GetCurrentRoundRuleSetting(const UObject* WorldContextObject)
{
	// Current round's rule = GameMode.ModeRuleSetting.RoundsRuleSetting[GameState.CurrentRoundCount].
	if (WorldContextObject)
	{
		APBGameMode* GM = Cast<APBGameMode>(UGameplayStatics::GetGameMode(WorldContextObject));
		APBGameState* GS = Cast<APBGameState>(UGameplayStatics::GetGameState(WorldContextObject));
		if (GM)
		{
			const TArray<FPBRoundRuleSetting>& Rounds = GM->ModeRuleSetting.RoundsRuleSetting;
			const int32 Idx = GS ? GS->CurrentRoundCount : 0;
			if (Rounds.IsValidIndex(Idx))
			{
				return Rounds[Idx];
			}
		}
	}
	// smoke fixture fallback (no GameMode in the commandlet world)
	if (GPBRecompModeRuleSettingFixtureSet)
	{
		const TArray<FPBRoundRuleSetting>& Rounds = GPBRecompModeRuleSettingFixture.RoundsRuleSetting;
		if (Rounds.IsValidIndex(0))
		{
			return Rounds[0];
		}
	}
	return FPBRoundRuleSetting();
}

void APBGameMode::DoubleScoring()
{
	// TODO(native): real APBGameMode::DoubleScoring body not reconstructed; record trace.
	++GPBCoreRecompDoubleScoringCalls;
	UE_LOG(LogPBCoreGameStateChildren, Verbose, TEXT("APBGameMode::DoubleScoring()"));
}

// =============================================================================================
// APBGameState_Rush_BP_C  (parent PBGameState_BP_C; 4 functions)
// entries: 25 K2_RoundHasStarted / 54 K2_RoundHasEnded.
// ubergraph (10 stmts): 10 parent K2_RoundHasEnded; 25 parent K2_RoundHasStarted + TryToProhibit...; 54 goto 10.
// =============================================================================================
void APBGameState_Rush_BP_C::K2_RoundHasEnded()
{
	// BP K2_RoundHasEnded -> entry 54
	ExecuteUbergraph_PBGameState_Rush_BP(54);
}

void APBGameState_Rush_BP_C::K2_RoundHasStarted()
{
	// BP K2_RoundHasStarted -> entry 25
	ExecuteUbergraph_PBGameState_Rush_BP(25);
}

void APBGameState_Rush_BP_C::ExecuteUbergraph_PBGameState_Rush_BP(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 25: goto L_25;
	case 54: goto L_54;
	default: return;
	}

L_10:
	// BP: K2_RoundHasEnded() -- resolves to the PARENT (PBGameState_BP_C) implementation, not this override.
	APBGameState_BP_C::K2_RoundHasEnded();
	goto L_59;

L_25:
	// BP: K2_RoundHasStarted() -- parent implementation, then the Rush-specific prohibit timer.
	APBGameState_BP_C::K2_RoundHasStarted();
	TryToProhibitPlayersFromJoiningTheMatch();
	goto L_59;

L_54:
	goto L_10;

L_59:
	return;
}

void APBGameState_Rush_BP_C::TryToProhibitPlayersFromJoiningTheMatch()
{
	bool CallFunc_IsServer_ReturnValue = false;
	bool CallFunc_IsLastRound_bIsLastRound = false;
	FPBRoundRuleSetting CallFunc_GetCurrentRoundRuleSetting_ReturnValue;
	int32 CallFunc_Subtract_IntInt_ReturnValue = 0;
	int32 CallFunc_Max_ReturnValue = 0;
	float CallFunc_Conv_IntToFloat_ReturnValue = 0.0f;
	FTimerHandle CallFunc_K2_SetRoundEventTimer_ReturnValue;

	CallFunc_IsServer_ReturnValue = UKismetSystemLibrary::IsServer(this);
	if (!(CallFunc_IsServer_ReturnValue)) goto L_321;
	IsLastRound(&CallFunc_IsLastRound_bIsLastRound);
	if (!(CallFunc_IsLastRound_bIsLastRound)) goto L_321;
	CallFunc_GetCurrentRoundRuleSetting_ReturnValue = UPBGameplayStatics::GetCurrentRoundRuleSetting(this);
	CallFunc_Subtract_IntInt_ReturnValue = UKismetMathLibrary::Subtract_IntInt(CallFunc_GetCurrentRoundRuleSetting_ReturnValue.RoundTime, 180);
	CallFunc_Max_ReturnValue = FMath::Max(CallFunc_Subtract_IntInt_ReturnValue, 0);
	CallFunc_Conv_IntToFloat_ReturnValue = (float)CallFunc_Max_ReturnValue;
	CallFunc_K2_SetRoundEventTimer_ReturnValue = K2_SetRoundEventTimer(this, FString(TEXT("Prohibit Players from Joining the Match")), CallFunc_Conv_IntToFloat_ReturnValue, false, 0.0f, 0.0f);
	// NOTE: the timer target is the BP custom event "Prohibit Players from Joining the Match"; in C++ the
	// equivalent function is Prohibit_Players_from_Joining_the_Match (name differs by spaces/underscores,
	// so a real timer fire would not resolve through FindFunction -- documented boundary).
L_321:
	return;
}


// =============================================================================================
// CapFlag GameState native surface (SDK declarations added in PBGenerated r4):
//   APBCarriedObject::GetCurrentActorStatus()/GetHolderCampID(), UPBGameplayStatics::GetCampAttitude
// Real native bodies not reconstructed -> conservative placeholders (documented).
// =============================================================================================
FPBCarriedActorAttributes APBCarriedObject::GetCurrentActorStatus() const
{
	// TODO(native): real body reads the carried object's carried-component status. Placeholder:
	// no holder (HoldingCharacter null) -> BP CustomEvent_4 takes the "Commander_BombDrop" branch.
	FPBCarriedActorAttributes Status{};
	Status.HoldingCharacter = nullptr;
	Status.HoldingPlayerState = nullptr;
	Status.HolderCampID = 0;
	return Status;
}

int32 APBCarriedObject::GetHolderCampID() const
{
	return GetCurrentActorStatus().HolderCampID;
}

EPBCamp UPBGameplayStatics::GetCampAttitude(const APBPlayerState* PSLeft, const APBPlayerState* PSRight)
{
	// Same camp -> Friend (0), different camp -> Enemy (1), null -> Neutral. (BP compares == 0 for "Friendly".)
	if (!PSLeft || !PSRight)
	{
		return EPBCamp::Neutral;
	}
	return (PSLeft->GetCampID() == PSRight->GetCampID()) ? EPBCamp::Friend : EPBCamp::Enemy;
}

// =============================================================================================
// APBGameState_CapFlag_BP_C  (parent PBGameState_BP_C; 9 bytecode functions)
// entries: 15 CustomEvent_3 / 92 ReceiveBeginPlay / 432 K2_RoundHasStarted / 574 K2_RoundHasEnded /
//          585 CustomEvent_2 / 1008 CustomEvent_4.
// ubergraph (64 stmts; FlowStack/Pop labels 1350/337/242/512; labels 41/137/242/337/512/636/687/738/789/1350).
// =============================================================================================
void APBGameState_CapFlag_BP_C::BeginPlay()
{
	Super::BeginPlay();   // AActor::BeginPlay + base ReceiveBeginPlay (1217: CommonInit, ClientInit->CreateWidgets)
	ExecuteUbergraph_PBGameState_CapFlag_BP(92);
}

void APBGameState_CapFlag_BP_C::K2_RoundHasEnded()
{
	ExecuteUbergraph_PBGameState_CapFlag_BP(574);
}

void APBGameState_CapFlag_BP_C::K2_RoundHasStarted()
{
	ExecuteUbergraph_PBGameState_CapFlag_BP(432);
}

void APBGameState_CapFlag_BP_C::CustomEvent_2(APBFlagBase* InFlagBase)
{
	K2Node_CustomEvent_InFlagBase = InFlagBase;
	ExecuteUbergraph_PBGameState_CapFlag_BP(585);
}

void APBGameState_CapFlag_BP_C::CustomEvent_3(AActor* InObject, EPBCarriedActorLifeStatusChangedReason InReason)
{
	K2Node_CustomEvent_InObject = InObject;
	K2Node_CustomEvent_InReason = InReason;
	ExecuteUbergraph_PBGameState_CapFlag_BP(15);
}

void APBGameState_CapFlag_BP_C::CustomEvent_4(AActor* InObject)
{
	K2Node_CustomEvent_InObject_2 = InObject;
	ExecuteUbergraph_PBGameState_CapFlag_BP(1008);
}

void APBGameState_CapFlag_BP_C::DoubleScoring()
{
	// BP: GetGameMode(this) -> dyncast<PBGameMode_BP_C> -> DoubleScoring()
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	APBGameMode_BP_C* GM_BP = Cast<APBGameMode_BP_C>(GM);
	if (GM_BP)
	{
		GM_BP->DoubleScoring();
	}
}

void APBGameState_CapFlag_BP_C::TryToProhibitPlayersFromJoiningTheMatch()
{
	// Same body as APBGameState_Rush_BP_C::TryToProhibitPlayersFromJoiningTheMatch (841B, identical bytecode).
	bool CallFunc_IsServer_ReturnValue = false;
	bool CallFunc_IsLastRound_bIsLastRound = false;
	FPBRoundRuleSetting CallFunc_GetCurrentRoundRuleSetting_ReturnValue;
	int32 CallFunc_Subtract_IntInt_ReturnValue = 0;
	int32 CallFunc_Max_ReturnValue = 0;
	float CallFunc_Conv_IntToFloat_ReturnValue = 0.0f;
	FTimerHandle CallFunc_K2_SetRoundEventTimer_ReturnValue;

	CallFunc_IsServer_ReturnValue = UKismetSystemLibrary::IsServer(this);
	if (!(CallFunc_IsServer_ReturnValue)) goto L_321;
	IsLastRound(&CallFunc_IsLastRound_bIsLastRound);
	if (!(CallFunc_IsLastRound_bIsLastRound)) goto L_321;
	CallFunc_GetCurrentRoundRuleSetting_ReturnValue = UPBGameplayStatics::GetCurrentRoundRuleSetting(this);
	CallFunc_Subtract_IntInt_ReturnValue = UKismetMathLibrary::Subtract_IntInt(CallFunc_GetCurrentRoundRuleSetting_ReturnValue.RoundTime, 180);
	CallFunc_Max_ReturnValue = FMath::Max(CallFunc_Subtract_IntInt_ReturnValue, 0);
	CallFunc_Conv_IntToFloat_ReturnValue = (float)CallFunc_Max_ReturnValue;
	CallFunc_K2_SetRoundEventTimer_ReturnValue = K2_SetRoundEventTimer(this, FString(TEXT("Prohibit Players from Joining the Match")), CallFunc_Conv_IntToFloat_ReturnValue, false, 0.0f, 0.0f);
L_321:
	return;
}

void APBGameState_CapFlag_BP_C::ExecuteUbergraph_PBGameState_CapFlag_BP(int32 EntryPoint)
{
	bool CallFunc_HasAuthority_ReturnValue = false;
	bool CallFunc_IsValid_ReturnValue = false;
	bool CallFunc_EqualEqual_ByteByte_ReturnValue = false;
	EPBCamp CallFunc_GetCampAttitude_ReturnValue = EPBCamp::Neutral;
	APlayerController* CallFunc_GetPlayerController_ReturnValue = nullptr;
	APBPlayerState* K2Node_DynamicCast_AsPBPlayer_State = nullptr;
	APBPlayerState_BP_C* K2Node_DynamicCast_AsPBPlayer_State_BP = nullptr;
	APBFlag* K2Node_DynamicCast_AsPBFlag = nullptr;
	bool K2Node_DynamicCast_bSuccess = false;
	bool K2Node_DynamicCast_bSuccess_2 = false;
	bool K2Node_DynamicCast_bSuccess_3 = false;
	FPBCarriedActorAttributes CallFunc_GetCurrentActorStatus_ReturnValue{};
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate_3;
	TArray<int32> FlowStack;
	int32 FlowPC = EntryPoint;
	FlowStack.Push(1350);
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 15: goto L_15;
	case 92: goto L_92;
	case 242: goto L_242;
	case 337: goto L_337;
	case 432: goto L_432;
	case 512: goto L_512;
	case 574: goto L_574;
	case 585: goto L_585;
	case 636: goto L_636;
	case 687: goto L_687;
	case 738: goto L_738;
	case 789: goto L_789;
	case 1008: goto L_1008;
	case 1350: goto L_1350;
	default: return;
	}

L_15:
	if (!FirstSpawnFlag) goto L_41;
	FirstSpawnFlag = false;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;
L_41:
	UFL_PlaySoundFunction_C::TriggerOtherSoundEvent(FName(TEXT("Commander_Regenerated")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_92:
	// BP: ReceiveBeginPlay() -- parent ReceiveBeginPlay already ran via Super::BeginPlay() in BeginPlay().
	CallFunc_HasAuthority_ReturnValue = HasAuthority();
	if (!(CallFunc_HasAuthority_ReturnValue)) goto L_137;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_137:
	FlowStack.Push(337);
	FlowStack.Push(242);
	K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("CustomEvent_4")));
	if (PBGameplayEventManager)
	{
		PBGameplayEventManager->CarriedActorStatusChangedEvent.Add(K2Node_CreateDelegate_OutputDelegate);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_242:
	K2Node_CreateDelegate_OutputDelegate_3.BindUFunction(this, FName(TEXT("CustomEvent_2")));
	if (PBGameplayEventManager)
	{
		PBGameplayEventManager->BaseRecycleFlagEvent.Add(K2Node_CreateDelegate_OutputDelegate_3);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_337:
	K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(this, FName(TEXT("CustomEvent_3")));
	if (PBGameplayEventManager)
	{
		PBGameplayEventManager->CarriedActorLifeStatusChangedEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_432:
	APBGameState_BP_C::K2_RoundHasStarted();
	FlowStack.Push(512);
	TryToProhibitPlayersFromJoiningTheMatch();
	UFL_PlaySoundFunction_C::TriggerOtherSoundEvent(FName(TEXT("Commander_RoundStart")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_512:
	K2_SetRoundEventTimer(this, FString(TEXT("Double Scoring")), 480.0f, false, 0.0f, 0.0f);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_574:
	APBGameState_BP_C::K2_RoundHasEnded();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_585:
	UFL_PlaySoundFunction_C::TriggerOtherSoundEvent(FName(TEXT("Commander_BombPlant")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_636:
	UFL_PlaySoundFunction_C::TriggerOtherSoundEvent(FName(TEXT("Commander_BombDrop")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_687:
	UFL_PlaySoundFunction_C::TriggerOtherSoundEvent(FName(TEXT("Commander_FriendlyGotBomb")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_738:
	UFL_PlaySoundFunction_C::TriggerOtherSoundEvent(FName(TEXT("Commander_EnemyGotBomb")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_789:
	CallFunc_GetPlayerController_ReturnValue = UGameplayStatics::GetPlayerController(this, 0);
	K2Node_DynamicCast_AsPBPlayer_State = (CallFunc_GetPlayerController_ReturnValue && CallFunc_GetPlayerController_ReturnValue->PlayerState)
		? Cast<APBPlayerState>(CallFunc_GetPlayerController_ReturnValue->PlayerState) : nullptr;
	K2Node_DynamicCast_bSuccess = (K2Node_DynamicCast_AsPBPlayer_State != nullptr);
	if (!(K2Node_DynamicCast_bSuccess)) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } return; }
	CallFunc_GetCampAttitude_ReturnValue = UPBGameplayStatics::GetCampAttitude(K2Node_DynamicCast_AsPBPlayer_State, K2Node_DynamicCast_AsPBPlayer_State_BP);
	CallFunc_EqualEqual_ByteByte_ReturnValue = UKismetMathLibrary::EqualEqual_ByteByte((uint8)CallFunc_GetCampAttitude_ReturnValue, 0);
	if (!(CallFunc_EqualEqual_ByteByte_ReturnValue)) goto L_738;
	goto L_687;

L_1008:
	K2Node_DynamicCast_AsPBFlag = Cast<APBFlag>(K2Node_CustomEvent_InObject_2);
	K2Node_DynamicCast_bSuccess_2 = (K2Node_DynamicCast_AsPBFlag != nullptr);
	if (!(K2Node_DynamicCast_bSuccess_2)) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } return; }
	CallFunc_GetCurrentActorStatus_ReturnValue = K2Node_DynamicCast_AsPBFlag->GetCurrentActorStatus();
	CallFunc_IsValid_ReturnValue = UKismetSystemLibrary::IsValid(CallFunc_GetCurrentActorStatus_ReturnValue.HoldingCharacter);
	if (!(CallFunc_IsValid_ReturnValue)) goto L_636;
	CallFunc_GetCurrentActorStatus_ReturnValue = K2Node_DynamicCast_AsPBFlag->GetCurrentActorStatus();
	K2Node_DynamicCast_AsPBPlayer_State_BP = (CallFunc_GetCurrentActorStatus_ReturnValue.HoldingCharacter && CallFunc_GetCurrentActorStatus_ReturnValue.HoldingCharacter->GetPlayerState())
		? Cast<APBPlayerState_BP_C>(CallFunc_GetCurrentActorStatus_ReturnValue.HoldingCharacter->GetPlayerState()) : nullptr;
	K2Node_DynamicCast_bSuccess_3 = (K2Node_DynamicCast_AsPBPlayer_State_BP != nullptr);
	if (!(K2Node_DynamicCast_bSuccess_3)) goto L_636;
	goto L_789;

L_1350:
	return;
}


// =============================================================================================
// Conquest / Hardcore GameState cluster (r5):
//   native surface: UPBGameplayEventManager::UpdateZoneStatusEvent/ActiveCapturableZoneEvent (PBGenerated r5),
//   APBCapturableZoneV2::ZoneName + ShowCapturableZone(bool), APBPlayerState::IsRoundWinner().
// =============================================================================================
int32 GPBCoreRecompStateSoundCalls = 0;
FName GPBCoreRecompLastStateSoundName;

bool APBPlayerState::IsRoundWinner() const
{
	// TODO(native): real body (did this player's camp win the round) not reconstructed -> conservative false.
	return false;
}

void APBCapturableZoneV2::ShowCapturableZone(bool bNewIsShown)
{
	// SDK: void ShowCapturableZone(bool bNewIsShown) -- writes bIsShown (OnRep side effects not reconstructed).
	bIsShown = bNewIsShown;
}

namespace
{
	UPBWorldManagerV2* PBStateWorldMgr()
	{
		return GPBCoreRecompWorldManagerFixture;
	}

	// Trace wrapper around the BP function library call (the sound backend is null in the commandlet,
	// so the trace is what smoke asserts on: "Commander_*" event names / order).
	void PBStateSound(const FName& InName, UObject* Ctx)
	{
		++GPBCoreRecompStateSoundCalls;
		GPBCoreRecompLastStateSoundName = InName;
		UFL_PlaySoundFunction_C::TriggerOtherSoundEvent(InName, Ctx);
	}

	// BP: Is Attack Team (1142B): local PC -> Cast<PBPlayerState_BP_C>(PC->PlayerState) -> world manager
	// (BP_PBWorldManagerV2_C) -> GetCapturableZoneArray()[0] -> (PS.GetCampID() != Zone.InitialOwningCampID).
	bool PBStateIsAttackTeam(APBGameState_BP_C* Self)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(Self, 0);
		APBPlayerState_BP_C* PS_BP = (PC && PC->PlayerState) ? Cast<APBPlayerState_BP_C>(PC->PlayerState) : nullptr;
		if (!PS_BP)
		{
			return false;
		}
		UPBWorldManagerV2* WM = PBStateWorldMgr();
		if (!WM)
		{
			return false;
		}
		TArray<APBCapturableZoneV2*> Zones = WM->GetCapturableZoneArray();
		APBCapturableZoneV2* Zone = Zones.IsValidIndex(0) ? Zones[0] : nullptr;
		if (!Zone)
		{
			return false;   // BP Array_Get(0) on empty array would be undefined; guarded
		}
		return PS_BP->GetCampID() != Zone->InitialOwningCampID;
	}

	// BP: PlaySound(APBCapturableZoneV2* InZone) (1436B):
	//   ZoneStatus==CAPTURING(1): attack team -> "Commander_Invasion_Taking<ZoneName>Point"
	//   ZoneStatus==LOSING(2):    non-attack -> "Commander_Invasion_Losing<ZoneName>Point"
	void PBStatePlayZoneSound(APBGameState_BP_C* Self, APBCapturableZoneV2* InZone)
	{
		if (!InZone)
		{
			return;
		}
		const uint8 St = (uint8)InZone->ZoneStatus;
		if (St == 1) // CAPTURING
		{
			if (!PBStateIsAttackTeam(Self)) return;
			PBStateSound(FName(*(FString(TEXT("Commander_Invasion_Taking")) + InZone->ZoneName + FString(TEXT("Point")))), Self);
		}
		else if (St == 2) // LOSING
		{
			if (PBStateIsAttackTeam(Self)) return;
			PBStateSound(FName(*(FString(TEXT("Commander_Invasion_Losing")) + InZone->ZoneName + FString(TEXT("Point")))), Self);
		}
	}

	// ubergraph body shared by PBGameState_Conquest_BP_C and PBGameState_Hardcore_BP_C (bytecode-identical).
	void PBConquestUbergraph(APBGameState_BP_C* Self, int32 EntryPoint,
		APBCapturableZoneV2*& K2Node_CustomEvent_Zone, APBCapturableZoneV2*& K2Node_CustomEvent_Zone_2, bool& K2Node_CustomEvent_bIsActive)
	{
		bool CallFunc_HasAuthority_ReturnValue = false;
		bool CallFunc_HasAuthority_ReturnValue_2 = false;
		bool CallFunc_HasAuthority_ReturnValue_3 = false;
		bool CallFunc_Is_Attack_Team_IsAttackArmay = false;
		bool CallFunc_Is_Attack_Team_IsAttackArmay_2 = false;
		bool CallFunc_Is_Attack_Team_IsAttackArmay_3 = false;
		bool CallFunc_Is_Attack_Team_IsAttackArmay_4 = false;
		bool CallFunc_IsRoundWinner_ReturnValue = false;
		bool CallFunc_IsRoundWinner_ReturnValue_2 = false;
		bool Temp_bool_Variable = false;
		APlayerController* CallFunc_GetPlayerController_ReturnValue = nullptr;
		APBPlayerState* K2Node_DynamicCast_AsPBPlayer_State = nullptr;
		bool K2Node_DynamicCast_bSuccess = false;
		FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
		FScriptDelegate K2Node_CreateDelegate_OutputDelegate_2;
		FString CallFunc_Concat_StrStr_ReturnValue;
		FString CallFunc_Concat_StrStr_ReturnValue_2;
		FString CallFunc_Concat_StrStr_ReturnValue_3;
		FString CallFunc_Concat_StrStr_ReturnValue_4;
		FName CallFunc_Conv_StringToName_ReturnValue;
		FName CallFunc_Conv_StringToName_ReturnValue_2;

		switch (EntryPoint)
		{
		case 247: goto L_247;
		case 443: goto L_443;
		case 988: goto L_988;
		case 1003: goto L_1003;
		case 1617: goto L_1617;
		default: return;
		}

	L_10:
		if (Self->PBGameplayEventManager)
		{
			K2Node_CreateDelegate_OutputDelegate.BindUFunction(Self, FName(TEXT("CustomEvent")));
			Self->PBGameplayEventManager->UpdateZoneStatusEvent.Add(K2Node_CreateDelegate_OutputDelegate);
		}
		goto L_1640;
	L_109:
		CallFunc_HasAuthority_ReturnValue = Self->HasAuthority();
		if (!(CallFunc_HasAuthority_ReturnValue)) goto L_148;
		goto L_1640;
	L_148:
		if (Self->PBGameplayEventManager)
		{
			K2Node_CreateDelegate_OutputDelegate_2.BindUFunction(Self, FName(TEXT("CustomEvent_2")));
			Self->PBGameplayEventManager->ActiveCapturableZoneEvent.Add(K2Node_CreateDelegate_OutputDelegate_2);
		}
		goto L_10;
	L_247:
		Self->APBGameState_BP_C::K2_RoundHasStarted();
		CallFunc_HasAuthority_ReturnValue_2 = Self->HasAuthority();
		if (!(CallFunc_HasAuthority_ReturnValue_2)) goto L_296;
		goto L_1640;
	L_296:
		CallFunc_Is_Attack_Team_IsAttackArmay = PBStateIsAttackTeam(Self);
		if (!(CallFunc_Is_Attack_Team_IsAttackArmay)) goto L_388;
		PBStateSound(FName(TEXT("Commander_AtkRoundStart")), Self);
		goto L_1640;
	L_388:
		PBStateSound(FName(TEXT("Commander_DefRoundStart")), Self);
		goto L_1640;
	L_443:
		Self->APBGameState_BP_C::K2_RoundHasEnded();
		CallFunc_HasAuthority_ReturnValue_3 = Self->HasAuthority();
		if (!(CallFunc_HasAuthority_ReturnValue_3)) goto L_492;
		goto L_1640;
	L_492:
		CallFunc_GetPlayerController_ReturnValue = UGameplayStatics::GetPlayerController(Self, 0);
		K2Node_DynamicCast_AsPBPlayer_State = (CallFunc_GetPlayerController_ReturnValue && CallFunc_GetPlayerController_ReturnValue->PlayerState)
			? Cast<APBPlayerState>(CallFunc_GetPlayerController_ReturnValue->PlayerState) : nullptr;
		K2Node_DynamicCast_bSuccess = (K2Node_DynamicCast_AsPBPlayer_State != nullptr);
		if (!(K2Node_DynamicCast_bSuccess)) goto L_1640;
		CallFunc_Is_Attack_Team_IsAttackArmay_2 = PBStateIsAttackTeam(Self);
		if (!(CallFunc_Is_Attack_Team_IsAttackArmay_2)) goto L_767;
		CallFunc_IsRoundWinner_ReturnValue_2 = K2Node_DynamicCast_AsPBPlayer_State->IsRoundWinner();
		if (!(CallFunc_IsRoundWinner_ReturnValue_2)) goto L_933;
		PBStateSound(FName(TEXT("Commander_RoundWin")), Self);
		goto L_1640;
	L_767:
		CallFunc_IsRoundWinner_ReturnValue = K2Node_DynamicCast_AsPBPlayer_State->IsRoundWinner();
		if (!(CallFunc_IsRoundWinner_ReturnValue)) goto L_878;
		PBStateSound(FName(TEXT("Commander_RoundWin")), Self);
		goto L_1640;
	L_878:
		PBStateSound(FName(TEXT("Commander_Invasion_RoundLost_ATK")), Self);
		goto L_1640;
	L_933:
		PBStateSound(FName(TEXT("Commander_Invasion_RoundLost_Def")), Self);
		goto L_1640;
	L_988:
		// BP: ReceiveBeginPlay() -- parent ReceiveBeginPlay already ran via Super::BeginPlay() in BeginPlay().
		goto L_109;
	L_1003:
		if (!K2Node_CustomEvent_bIsActive) goto L_1022;
		goto L_1640;
	L_1022:
		if (!(K2Node_CustomEvent_Zone_2 && K2Node_CustomEvent_Zone_2->bIsShown)) goto L_1640;
		CallFunc_Is_Attack_Team_IsAttackArmay_3 = PBStateIsAttackTeam(Self);
		Temp_bool_Variable = CallFunc_Is_Attack_Team_IsAttackArmay_3;
		CallFunc_Concat_StrStr_ReturnValue = FString(TEXT("Commander_Invasion_Lost")) + K2Node_CustomEvent_Zone_2->ZoneName;
		CallFunc_Concat_StrStr_ReturnValue_2 = CallFunc_Concat_StrStr_ReturnValue + FString(TEXT("Point"));
		CallFunc_Concat_StrStr_ReturnValue_3 = FString(TEXT("Commander_Invasion_Took")) + K2Node_CustomEvent_Zone_2->ZoneName;
		CallFunc_Conv_StringToName_ReturnValue = FName(*CallFunc_Concat_StrStr_ReturnValue_2);
		CallFunc_Concat_StrStr_ReturnValue_4 = CallFunc_Concat_StrStr_ReturnValue_3 + FString(TEXT("Point"));
		CallFunc_Conv_StringToName_ReturnValue_2 = FName(*CallFunc_Concat_StrStr_ReturnValue_4);
		// BP switch Temp_bool_Variable: false -> "...Lost<ZoneName>Point"; true -> "...Took<ZoneName>Point"
		PBStateSound(Temp_bool_Variable ? CallFunc_Conv_StringToName_ReturnValue_2 : CallFunc_Conv_StringToName_ReturnValue, Self);
		CallFunc_Is_Attack_Team_IsAttackArmay_4 = PBStateIsAttackTeam(Self);
		if (!(CallFunc_Is_Attack_Team_IsAttackArmay_4)) goto L_1562;
		goto L_1640;
	L_1562:
		PBStateSound(FName(TEXT("Commander_Invasion_Retreat")), Self);
		goto L_1640;
	L_1617:
		PBStatePlayZoneSound(Self, K2Node_CustomEvent_Zone);
		goto L_1640;
	L_1640:
		return;
	}
}

// =============================================================================================
// APBGameState_Conquest_BP_C
// =============================================================================================
void APBGameState_Conquest_BP_C::BeginPlay()
{
	Super::BeginPlay();   // AActor::BeginPlay + base ReceiveBeginPlay (1217)
	ExecuteUbergraph_PBGameState_Conquest_BP(988);
}

void APBGameState_Conquest_BP_C::K2_RoundHasStarted()
{
	ExecuteUbergraph_PBGameState_Conquest_BP(247);
}

void APBGameState_Conquest_BP_C::K2_RoundHasEnded()
{
	ExecuteUbergraph_PBGameState_Conquest_BP(443);
}

void APBGameState_Conquest_BP_C::CustomEvent(APBCapturableZoneV2* Zone)
{
	K2Node_CustomEvent_Zone = Zone;
	ExecuteUbergraph_PBGameState_Conquest_BP(1617);
}

void APBGameState_Conquest_BP_C::CustomEvent_2(APBCapturableZoneV2* Zone, bool bIsActive)
{
	K2Node_CustomEvent_Zone_2 = Zone;
	K2Node_CustomEvent_bIsActive = bIsActive;
	ExecuteUbergraph_PBGameState_Conquest_BP(1003);
}

void APBGameState_Conquest_BP_C::Is_Attack_Team(bool& IsAttackArmay)
{
	IsAttackArmay = PBStateIsAttackTeam(this);
}

void APBGameState_Conquest_BP_C::PlaySound(APBCapturableZoneV2* InZone)
{
	PBStatePlayZoneSound(this, InZone);
}

void APBGameState_Conquest_BP_C::ExecuteUbergraph_PBGameState_Conquest_BP(int32 EntryPoint)
{
	PBConquestUbergraph(this, EntryPoint, K2Node_CustomEvent_Zone, K2Node_CustomEvent_Zone_2, K2Node_CustomEvent_bIsActive);
}

// =============================================================================================
// APBGameState_Hardcore_BP_C  (same bytecode as Conquest)
// =============================================================================================
void APBGameState_Hardcore_BP_C::BeginPlay()
{
	Super::BeginPlay();
	ExecuteUbergraph_PBGameState_Hardcore_BP(988);
}

void APBGameState_Hardcore_BP_C::K2_RoundHasStarted()
{
	ExecuteUbergraph_PBGameState_Hardcore_BP(247);
}

void APBGameState_Hardcore_BP_C::K2_RoundHasEnded()
{
	ExecuteUbergraph_PBGameState_Hardcore_BP(443);
}

void APBGameState_Hardcore_BP_C::CustomEvent(APBCapturableZoneV2* Zone)
{
	K2Node_CustomEvent_Zone = Zone;
	ExecuteUbergraph_PBGameState_Hardcore_BP(1617);
}

void APBGameState_Hardcore_BP_C::CustomEvent_2(APBCapturableZoneV2* Zone, bool bIsActive)
{
	K2Node_CustomEvent_Zone_2 = Zone;
	K2Node_CustomEvent_bIsActive = bIsActive;
	ExecuteUbergraph_PBGameState_Hardcore_BP(1003);
}

void APBGameState_Hardcore_BP_C::Is_Attack_Team(bool& IsAttackArmay)
{
	IsAttackArmay = PBStateIsAttackTeam(this);
}

void APBGameState_Hardcore_BP_C::PlaySound(APBCapturableZoneV2* InZone)
{
	PBStatePlayZoneSound(this, InZone);
}

void APBGameState_Hardcore_BP_C::ExecuteUbergraph_PBGameState_Hardcore_BP(int32 EntryPoint)
{
	PBConquestUbergraph(this, EntryPoint, K2Node_CustomEvent_Zone, K2Node_CustomEvent_Zone_2, K2Node_CustomEvent_bIsActive);
}


// =============================================================================================
// Capture GameState cluster (r6):
//   native surface: APBGameMode::NormalScoring(), UPBWorldManagerV2::CheckIsAllZonesCapturedByAlly/Enemy
// =============================================================================================
int32 GPBCoreRecompNormalScoringCalls = 0;

void APBGameMode::NormalScoring()
{
	// TODO(native): real APBGameMode::NormalScoring body not reconstructed; record trace.
	++GPBCoreRecompNormalScoringCalls;
	UE_LOG(LogPBCoreGameStateChildren, Verbose, TEXT("APBGameMode::NormalScoring()"));
}

bool UPBWorldManagerV2::CheckIsAllZonesCapturedByAlly() const
{
	// TODO(native): real predicate (are all capturable zones captured by the local player's camp) not
	// reconstructed -> conservative false (BP: Try_to_Play_All_Zone_Are_Captured_Sound then falls through).
	return false;
}

bool UPBWorldManagerV2::CheckIsAllZonesCapturedByEnemy() const
{
	// TODO(native): real predicate not reconstructed -> conservative false.
	return false;
}

namespace
{
	UClass* PBCaptureFindWidgetClass(const TCHAR* Path)
	{
		return LoadObject<UClass>(nullptr, Path, nullptr, LOAD_NoWarn | LOAD_Quiet);
	}

	// BP: ScoringSpreeNotify_C.OriginalTheTimeOfScoringSpree = 15.0f (UI BP class not C++ yet -> by reflection).
	void PBCaptureSetFloatProperty(UObject* Obj, FName Name, float Value)
	{
		if (!Obj) return;
		if (FFloatProperty* Prop = FindFProperty<FFloatProperty>(Obj->GetClass(), Name))
		{
			Prop->SetPropertyValue_InContainer(Obj, Value);
		}
	}

	// BP: Format(text " {EventType}{Event_Prefix}{Zone}{Event_Suffix}" ...) -- leading space is verbatim
	// from the bytecode's format literal.
	FString PBCaptureFormatEventName(const FString& InEventType, const FString& InPrefix, const FString& InZoneName, const FString& InSuffix)
	{
		FString S = FString(TEXT(" {EventType}{Event_Prefix}{Zone}{Event_Suffix}"));
		S = S.Replace(TEXT("{EventType}"), *InEventType);
		S = S.Replace(TEXT("{Event_Prefix}"), *InPrefix);
		S = S.Replace(TEXT("{Zone}"), *InZoneName);
		S = S.Replace(TEXT("{Event_Suffix}"), *InSuffix);
		return S;
	}
}

// =============================================================================================
// APBGameState_Capture_BP_C  (parent PBGameState_BP_C; 92-stmt ubergraph + 6 helper bodies)
// =============================================================================================
void APBGameState_Capture_BP_C::BeginPlay()
{
	Super::BeginPlay();   // AActor::BeginPlay + base ReceiveBeginPlay (1217)
	ExecuteUbergraph_PBGameState_Capture_BP(2238);
}

void APBGameState_Capture_BP_C::K2_RoundHasStarted()
{
	ExecuteUbergraph_PBGameState_Capture_BP(2253);
}

void APBGameState_Capture_BP_C::K2_RoundHasEnded()
{
	ExecuteUbergraph_PBGameState_Capture_BP(2278);
}

void APBGameState_Capture_BP_C::CustomEvent_1(APBCapturableZoneV2* Zone)
{
	K2Node_CustomEvent_Zone = Zone;
	ExecuteUbergraph_PBGameState_Capture_BP(2303);
}

void APBGameState_Capture_BP_C::ScoringSpreeUIShow()
{
	bool CallFunc_IsDedicatedServer_ReturnValue = false;
	CallFunc_IsDedicatedServer_ReturnValue = UKismetSystemLibrary::IsDedicatedServer(this);
	if (!CallFunc_IsDedicatedServer_ReturnValue) goto L_40;
	goto L_224;
L_40:
	{
		// BP: Create(this, ScoringSpreeNotify_C, nullptr) -- UI BP (bp-b scope, not C++ yet) -> dynamic lookup.
		UClass* Cls = PBCaptureFindWidgetClass(TEXT("/Game/Online/GameModeTestAssets/ScoringSpreeNotify.ScoringSpreeNotify_C"));
		UUserWidget* W = Cls ? UWidgetBlueprintLibrary::Create(this, Cls, nullptr) : nullptr;
		if (!W) goto L_224;   // BP: IsValid(Create(...)) guard
		PBCaptureSetFloatProperty(W, FName(TEXT("OriginalTheTimeOfScoringSpree")), 15.0f);
		if (UPBUserWidget* PUW = Cast<UPBUserWidget>(W))
		{
			PUW->PBAddWidgetToViewport(EWidgetContainerType::HUD, 0);
		}
	}
L_224:
	return;
}

void APBGameState_Capture_BP_C::EnterScoringSpree()
{
	// BP: dyncast<PBGameMode>(AuthorityGameMode) -> DoubleScoring()
	APBGameMode* GM = Cast<APBGameMode>(GetWorld() ? GetWorld()->GetAuthGameMode() : nullptr);
	if (GM)
	{
		GM->DoubleScoring();
	}
}

void APBGameState_Capture_BP_C::EndScoringSpree()
{
	// BP: dyncast<PBGameMode>(AuthorityGameMode) -> NormalScoring()
	APBGameMode* GM = Cast<APBGameMode>(GetWorld() ? GetWorld()->GetAuthGameMode() : nullptr);
	if (GM)
	{
		GM->NormalScoring();
	}
}

void APBGameState_Capture_BP_C::ScoringSpreeTimer()
{
	K2_SetRoundEventTimer(this, FString(TEXT("ScoringSpreeUIShow")), 45.0f, false, 0.0f, 0.0f);
	K2_SetRoundEventTimer(this, FString(TEXT("EnterScoringSpree")), 60.0f, false, 0.0f, 0.0f);
	K2_SetRoundEventTimer(this, FString(TEXT("EndScoringSpree")), 120.0f, false, 0.0f, 0.0f);
}

void APBGameState_Capture_BP_C::TryToProhibitPlayersFromJoiningTheMatch()
{
	// Same body as APBGameState_Rush_BP_C::TryToProhibitPlayersFromJoiningTheMatch (841B, identical bytecode).
	bool CallFunc_IsServer_ReturnValue = false;
	bool CallFunc_IsLastRound_bIsLastRound = false;
	FPBRoundRuleSetting CallFunc_GetCurrentRoundRuleSetting_ReturnValue;
	int32 CallFunc_Subtract_IntInt_ReturnValue = 0;
	int32 CallFunc_Max_ReturnValue = 0;
	float CallFunc_Conv_IntToFloat_ReturnValue = 0.0f;
	FTimerHandle CallFunc_K2_SetRoundEventTimer_ReturnValue;

	CallFunc_IsServer_ReturnValue = UKismetSystemLibrary::IsServer(this);
	if (!(CallFunc_IsServer_ReturnValue)) goto L_321;
	IsLastRound(&CallFunc_IsLastRound_bIsLastRound);
	if (!(CallFunc_IsLastRound_bIsLastRound)) goto L_321;
	CallFunc_GetCurrentRoundRuleSetting_ReturnValue = UPBGameplayStatics::GetCurrentRoundRuleSetting(this);
	CallFunc_Subtract_IntInt_ReturnValue = UKismetMathLibrary::Subtract_IntInt(CallFunc_GetCurrentRoundRuleSetting_ReturnValue.RoundTime, 180);
	CallFunc_Max_ReturnValue = FMath::Max(CallFunc_Subtract_IntInt_ReturnValue, 0);
	CallFunc_Conv_IntToFloat_ReturnValue = (float)CallFunc_Max_ReturnValue;
	CallFunc_K2_SetRoundEventTimer_ReturnValue = K2_SetRoundEventTimer(this, FString(TEXT("Prohibit Players from Joining the Match")), CallFunc_Conv_IntToFloat_ReturnValue, false, 0.0f, 0.0f);
L_321:
	return;
}

void APBGameState_Capture_BP_C::Try_to_Play_All_Zone_Are_Captured_Sound(FName SoundName, bool& PlayedSound)
{
	UPBWorldManagerV2* WM = GPBCoreRecompWorldManagerFixture;
	if (WM && WM->CheckIsAllZonesCapturedByAlly())
	{
		PBStateSound(SoundName, this);
		PlayedSound = true;
		return;
	}
	if (WM && WM->CheckIsAllZonesCapturedByEnemy())
	{
		PBStateSound(SoundName, this);
		PlayedSound = true;
		return;
	}
	PlayedSound = false;
	return;
}

void APBGameState_Capture_BP_C::ExecuteUbergraph_PBGameState_Capture_BP(int32 EntryPoint)
{
	FScriptDelegate K2Node_CreateDelegate_OutputDelegate;
	TArray<int32> FlowStack;
	int32 FlowPC = EntryPoint;
	FlowStack.Push(2327);
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 15: goto L_15;
	case 145: goto L_145;
	case 1877: goto L_1877;
	case 2095: goto L_2095;
	case 2238: goto L_2238;
	case 2253: goto L_2253;
	case 2278: goto L_2278;
	case 2303: goto L_2303;
	case 2327: goto L_2327;
	default: return;
	}

L_15:
	if (PBGameplayEventManager)
	{
		K2Node_CreateDelegate_OutputDelegate.BindUFunction(this, FName(TEXT("CustomEvent_1")));
		PBGameplayEventManager->UpdateZoneStatusEvent.Add(K2Node_CreateDelegate_OutputDelegate);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_110:
	if (!HasAuthority()) goto L_15;
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_145:
	// BP switch on Zone->ZoneStatus (EPBZoneStatus): CAPTURING=1, DEFFEND=3, CONTESTED=4, CAPTURED=5, BEINGCAPTURED=6
	if (!K2Node_CustomEvent_Zone) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } return; }
	switch ((uint8)K2Node_CustomEvent_Zone->ZoneStatus)
	{
	case 1: goto L_481;
	case 3: goto L_1807;
	case 4: goto L_1964;
	case 5: goto L_2015;
	case 6: goto L_2182;
	default: if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } return;
	}

L_481:
	EventName_Prefix = FString(TEXT("Taking"));
	EventName_Suffix = FString(TEXT("Point"));
	goto L_532;

L_1807:
	FlowStack.Push(1877);
	OnceTakedZone = true;
	EventName_Prefix = FString(TEXT("Took"));
	EventName_Suffix = FString(TEXT("Point"));
	goto L_532;

L_1877:
	{
		bool PlayedSound_2 = false;
		Try_to_Play_All_Zone_Are_Captured_Sound(FName(TEXT("Commander_AllPointTook")), PlayedSound_2);
	}
	UFL_PlaySoundFunction_C::TriggerEventUISound(FName(TEXT("UI_PointTook")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_1964:
	PBStateSound(FName(TEXT("Commander_PointIsStalemating")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_2015:
	FlowStack.Push(2095);
	if (!OnceTakedZone) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	OnceTakedZone = false;
	EventName_Prefix = FString(TEXT("Lost"));
	EventName_Suffix = FString(TEXT("Point"));
	goto L_532;

L_2095:
	{
		bool PlayedSound = false;
		Try_to_Play_All_Zone_Are_Captured_Sound(FName(TEXT("Commander_AllPointLost")), PlayedSound);
	}
	UFL_PlaySoundFunction_C::TriggerEventUISound(FName(TEXT("UI_PointLost")), this);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_2182:
	EventName_Prefix = FString(TEXT("Losing"));
	EventName_Suffix = FString(TEXT("Point"));
	goto L_532;

L_532:
	EventType = FString(TEXT("Commander_"));
	{
		const FString ZoneName = K2Node_CustomEvent_Zone ? K2Node_CustomEvent_Zone->ZoneName : FString();
		PBStateSound(FName(*PBCaptureFormatEventName(EventType, EventName_Prefix, ZoneName, EventName_Suffix)), this);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_2238:
	// BP: ReceiveBeginPlay() -- parent ReceiveBeginPlay already ran via Super::BeginPlay() in BeginPlay().
	goto L_110;

L_2253:
	APBGameState_BP_C::K2_RoundHasStarted();
	TryToProhibitPlayersFromJoiningTheMatch();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_2278:
	APBGameState_BP_C::K2_RoundHasEnded();
	EndScoringSpree();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_2303:
	goto L_145;

L_2327:
	return;
}


// =============================================================================================
// APBGameState_Purge_BP_C (parent PBGameState_BP_C; 7 bytecode functions).
// Source: Online/GameState/PBGameState_Purge_BP.uasset (offs2/conv_PBGameState_Purge_BP_C.txt).
// GES backend: PR#6 per-world bus (PBRecompGES.h/PBRecompGES.cpp) -- ListenForGameplayEvent +
// OnMessageReceived.AddDynamic + typed template GetPayload.
// =============================================================================================
namespace
{
	// same route as PBCoreRecompGameStateBP.cpp PBGetModeRuleSettingState: GameMode -> ModeRuleSetting,
	// falling back to the smoke fixture (no GameMode in the commandlet world).
	FPBModeRuleSetting PBGetModeRuleSettingStatePurge(const UObject* WorldContextObject)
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

	// Purge OnCharacterBe* shared guard chain (three identical 507-byte bodies, sound names differ):
	//   IsValid(InPawn) -> InPawn->PlayerState != GetPlayerController(this,0)->PlayerState
	//   -> Get_Camp(Local, LocalPC's) == Friend(0) -> !IsDedicatedServer -> PC root -> attached sound.
	// BP VM reads through a null context object are guarded (return null); the port mirrors that.
	void PBPurgePlayCharacterStateSound(UObject* Context, APBCharacter* InPawn, FName SoundEventID)
	{
		if (!IsValid(InPawn))
		{
			return;
		}
		APBPlayerState* LocalPlayerState = Cast<APBPlayerState>(InPawn->GetPlayerState());
		APlayerController* LocalPC = UGameplayStatics::GetPlayerController(Context, 0);
		APlayerState* PCPlayerState = LocalPC ? LocalPC->PlayerState : nullptr;
		if (!(LocalPlayerState != PCPlayerState))
		{
			return;   // NotEqual_ObjectObject false -> same (or both null) player state -> skip
		}
		EPBCamp CallFunc_Get_Camp_OutCamp = EPBCamp::Friend;
		if (APBGameState_Purge_BP_C* GS = Cast<APBGameState_Purge_BP_C>(Context))
		{
			GS->Get_Camp(LocalPlayerState, Cast<APBPlayerState>(PCPlayerState), CallFunc_Get_Camp_OutCamp);
		}
		if ((uint8)CallFunc_Get_Camp_OutCamp != 0)
		{
			return;   // K2Node_SwitchEnum: only Friend (== 0) continues
		}
		if (UKismetSystemLibrary::IsDedicatedServer(Context))
		{
			return;
		}
		APlayerController* CallFunc_GetPlayerController_ReturnValue = UGameplayStatics::GetPlayerController(Context, 0);
		USceneComponent* CallFunc_K2_GetRootComponent_ReturnValue = CallFunc_GetPlayerController_ReturnValue
			? CallFunc_GetPlayerController_ReturnValue->K2_GetRootComponent()
			: nullptr;
		UFL_PlaySoundFunction_C::TriggerEventInGameSoundAttached(SoundEventID, FName(TEXT("Purge")), CallFunc_K2_GetRootComponent_ReturnValue, EAttachLocation::KeepRelativeOffset, Context);
	}
}

void APBGameState_Purge_BP_C::K2_RoundHasEnded()
{
	ExecuteUbergraph_PBGameState_Purge_BP(1149);
}

void APBGameState_Purge_BP_C::K2_RoundHasStarted()
{
	ExecuteUbergraph_PBGameState_Purge_BP(1109);
}

void APBGameState_Purge_BP_C::OnMessageReceived_8CEB195949D35CBB083AEB952880C378(UObject* ProxyObject)
{
	// KnockedDown payload handler (entry 26). The BP custom event stored (ProxyObject, ActualEvent);
	// the PR#6 dynamic delegate carries the proxy only -> the actual tag is read back from the proxy.
	K2Node_CustomEvent_ProxyObject_3 = Cast<UGESAsyncAction_ListenForGameplayEvent>(ProxyObject);
	K2Node_CustomEvent_ActualEvent_3 = K2Node_CustomEvent_ProxyObject_3
		? K2Node_CustomEvent_ProxyObject_3->GetReceivedTag()
		: FGameplayTag();
	ExecuteUbergraph_PBGameState_Purge_BP(26);
}

void APBGameState_Purge_BP_C::OnMessageReceived_109BF58F4AC67E46E7298CA2E5D589CD(UObject* ProxyObject)
{
	// Killed payload handler (entry 387)
	K2Node_CustomEvent_ProxyObject_2 = Cast<UGESAsyncAction_ListenForGameplayEvent>(ProxyObject);
	K2Node_CustomEvent_ActualEvent_2 = K2Node_CustomEvent_ProxyObject_2
		? K2Node_CustomEvent_ProxyObject_2->GetReceivedTag()
		: FGameplayTag();
	ExecuteUbergraph_PBGameState_Purge_BP(387);
}

void APBGameState_Purge_BP_C::OnMessageReceived_344674CF479EDABC82EDE6B1D88855E1(UObject* ProxyObject)
{
	// Rescued payload handler (entry 748)
	K2Node_CustomEvent_ProxyObject = Cast<UGESAsyncAction_ListenForGameplayEvent>(ProxyObject);
	K2Node_CustomEvent_ActualEvent = K2Node_CustomEvent_ProxyObject
		? K2Node_CustomEvent_ProxyObject->GetReceivedTag()
		: FGameplayTag();
	ExecuteUbergraph_PBGameState_Purge_BP(748);
}

void APBGameState_Purge_BP_C::OnCharacterBeHitDown(APBCharacter* InPawn)
{
	PBPurgePlayCharacterStateSound(this, InPawn, FName(TEXT("BeHitDown_Purge")));
}

void APBGameState_Purge_BP_C::OnCharacterBeKilled(APBCharacter* InPawn)
{
	PBPurgePlayCharacterStateSound(this, InPawn, FName(TEXT("BeKilled_Purge")));
}

void APBGameState_Purge_BP_C::OnCharacterBeRescued(APBCharacter* InPawn)
{
	PBPurgePlayCharacterStateSound(this, InPawn, FName(TEXT("BeRescued_Purge")));
}

void APBGameState_Purge_BP_C::TryToProhibitPlayersFromJoiningTheMatch()
{
	// Purge variant (638B): IsServer -> Array_Length(GetModeRuleSetting().RoundsRuleSetting)
	// - CurrentRoundCount == 2 -> Prohibit_Players_from_Joining_the_Match() (direct call, no timer).
	bool CallFunc_IsServer_ReturnValue = UKismetSystemLibrary::IsServer(this);
	if (!(CallFunc_IsServer_ReturnValue))
	{
		return;   // goto L_240
	}
	FPBModeRuleSetting CallFunc_GetModeRuleSetting_ReturnValue = PBGetModeRuleSettingStatePurge(this);
	int32 CallFunc_Array_Length_ReturnValue = CallFunc_GetModeRuleSetting_ReturnValue.RoundsRuleSetting.Num();
	int32 CallFunc_Subtract_IntInt_ReturnValue = UKismetMathLibrary::Subtract_IntInt(CallFunc_Array_Length_ReturnValue, CurrentRoundCount);
	bool CallFunc_EqualEqual_IntInt_ReturnValue = (CallFunc_Subtract_IntInt_ReturnValue == 2);
	if (!(CallFunc_EqualEqual_IntInt_ReturnValue))
	{
		return;   // goto L_240
	}
	Prohibit_Players_from_Joining_the_Match();
}

void APBGameState_Purge_BP_C::Get_Camp(APBPlayerState* InPlayerStateLeft, APBPlayerState* InPlayerStateRight, EPBCamp& OutCamp)
{
	// BP: dyncast both sides to PBPlayerState (success pins unused) -> GetCampAttitude -> OutCamp.
	APBPlayerState* K2Node_DynamicCast_AsPBPlayer_State = Cast<APBPlayerState>(InPlayerStateLeft);
	APBPlayerState* K2Node_DynamicCast_AsPBPlayer_State_2 = Cast<APBPlayerState>(InPlayerStateRight);
	OutCamp = UPBGameplayStatics::GetCampAttitude(K2Node_DynamicCast_AsPBPlayer_State, K2Node_DynamicCast_AsPBPlayer_State_2);
}

void APBGameState_Purge_BP_C::ExecuteUbergraph_PBGameState_Purge_BP(int32 EntryPoint)
{
	// BP temp payload structs (the ubergraph copies GetPayload results through Temp_struct_Variable*)
	FPBGameplayEventParam_CharacterBeDisabled Temp_struct_Variable;
	FPBGameplayEventParam_CharacterBeKilled Temp_struct_Variable_4;
	FPBGameplayEventParam_CharacterBeRescued Temp_struct_Variable_7;
	UGESAsyncAction_ListenForGameplayEvent* CallFunc_ListenForGameplayEvent_ReturnValue = nullptr;
	UGESAsyncAction_ListenForGameplayEvent* CallFunc_ListenForGameplayEvent_ReturnValue_2 = nullptr;
	UGESAsyncAction_ListenForGameplayEvent* CallFunc_ListenForGameplayEvent_ReturnValue_3 = nullptr;
	bool CallFunc_IsValid_ReturnValue = false;
	bool CallFunc_IsValid_ReturnValue_2 = false;
	bool CallFunc_IsValid_ReturnValue_3 = false;
	TArray<int32> FlowStack;
	int32 FlowPC = EntryPoint;
	FlowStack.Push(1154);
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 15: goto L_15;
	case 26: goto L_26;
	case 183: goto L_183;
	case 383:
	case 387: goto L_383;      // entry 387 ~= region start 383 (k2conv pc rounding)
	case 540:
	case 544: goto L_540;
	case 740:
	case 748: goto L_740;
	case 897:
	case 905: goto L_897;
	case 1097:
	case 1109: goto L_1097;    // entry 1109 ~= region start 1097
	case 1149: goto L_1149;
	case 1154: return;
	default:
		if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
		return;
	}

L_15:
	// 15: K2_RoundHasEnded() -- parent implementation (the override entry 1149 lands here; a self call
	// would recurse forever, so the bytecode target is the parent's UFunction).
	APBGameState_BP_C::K2_RoundHasEnded();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_26:
	// KnockedDown payload: ProxyObject->GetPayload(Disabled) -> OnCharacterBeHitDown(BeDisabledCharacter)
	if (K2Node_CustomEvent_ProxyObject_3)
	{
		K2Node_CustomEvent_ProxyObject_3->GetPayload(Temp_struct_Variable);
	}
	OnCharacterBeHitDown(Temp_struct_Variable.BeDisabledCharacter);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_183:
	// KnockedDown listener registration: ListenForGameplayEvent -> IsValid -> AddDynamic bind + Activate
	CallFunc_ListenForGameplayEvent_ReturnValue = UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(this, PBRecompGESTag(TEXT("Event.Character.KnockedDown")), true, true, true, nullptr, 0.0f, -1, EGESEventMatch::ExactMatch);
	CallFunc_IsValid_ReturnValue = IsValid(CallFunc_ListenForGameplayEvent_ReturnValue);
	if (!CallFunc_IsValid_ReturnValue) goto L_Pop183;
	CallFunc_ListenForGameplayEvent_ReturnValue->OnMessageReceived.AddDynamic(this, &APBGameState_Purge_BP_C::OnMessageReceived_8CEB195949D35CBB083AEB952880C378);
	CallFunc_ListenForGameplayEvent_ReturnValue->Activate();
L_Pop183:
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_383:
	// Killed payload: ProxyObject->GetPayload(Killed) -> OnCharacterBeKilled(BeKilledCharacter)
	if (K2Node_CustomEvent_ProxyObject_2)
	{
		K2Node_CustomEvent_ProxyObject_2->GetPayload(Temp_struct_Variable_4);
	}
	OnCharacterBeKilled(Temp_struct_Variable_4.BeKilledCharacter);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_540:
	// Killed listener registration
	CallFunc_ListenForGameplayEvent_ReturnValue_2 = UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(this, PBRecompGESTag(TEXT("Event.Character.Killed")), true, true, true, nullptr, 0.0f, -1, EGESEventMatch::ExactMatch);
	CallFunc_IsValid_ReturnValue_2 = IsValid(CallFunc_ListenForGameplayEvent_ReturnValue_2);
	if (!CallFunc_IsValid_ReturnValue_2) goto L_Pop540;
	CallFunc_ListenForGameplayEvent_ReturnValue_2->OnMessageReceived.AddDynamic(this, &APBGameState_Purge_BP_C::OnMessageReceived_109BF58F4AC67E46E7298CA2E5D589CD);
	CallFunc_ListenForGameplayEvent_ReturnValue_2->Activate();
L_Pop540:
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_740:
	// Rescued payload: ProxyObject->GetPayload(Rescued) -> OnCharacterBeRescued(BeRescuedCharacter)
	if (K2Node_CustomEvent_ProxyObject)
	{
		K2Node_CustomEvent_ProxyObject->GetPayload(Temp_struct_Variable_7);
	}
	OnCharacterBeRescued(Temp_struct_Variable_7.BeRescuedCharacter);
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_897:
	// Rescued listener registration
	CallFunc_ListenForGameplayEvent_ReturnValue_3 = UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(this, PBRecompGESTag(TEXT("Event.Character.Rescued")), true, true, true, nullptr, 0.0f, -1, EGESEventMatch::ExactMatch);
	CallFunc_IsValid_ReturnValue_3 = IsValid(CallFunc_ListenForGameplayEvent_ReturnValue_3);
	if (!CallFunc_IsValid_ReturnValue_3) goto L_Pop897;
	CallFunc_ListenForGameplayEvent_ReturnValue_3->OnMessageReceived.AddDynamic(this, &APBGameState_Purge_BP_C::OnMessageReceived_344674CF479EDABC82EDE6B1D88855E1);
	CallFunc_ListenForGameplayEvent_ReturnValue_3->Activate();
L_Pop897:
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_1097:
	// K2_RoundHasStarted body: parent call first, then register the three listeners via the pushed
	// flow chain: Push(905 Rescued) / Push(544 Killed) / Push(183 KnockedDown) -> TryToProhibit ->
	// Pop chain: 183 -> 544 -> 897 -> 1154 (return).
	APBGameState_BP_C::K2_RoundHasStarted();
	FlowStack.Push(905);
	FlowStack.Push(544);
	FlowStack.Push(183);
	TryToProhibitPlayersFromJoiningTheMatch();
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	return;

L_1149:
	// K2_RoundHasEnded entry lands in the tail -> goto L_15 (parent call + pop)
	goto L_15;
}
