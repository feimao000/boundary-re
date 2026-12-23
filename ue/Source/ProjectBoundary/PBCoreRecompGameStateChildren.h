// bp-a (task-9): BP GameState children group 1 - PBGameState_Rush_BP_C (4 bytecode functions).
// Source: Online/GameState/PBGameState_Rush_BP.uasset (offset listing:
// RE/out/bp-a_work/offs2/conv_PBGameState_Rush_BP_C.txt).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBCoreRecompGameStateBP.h"
#include "PBCoreRecompGameStateChildren.generated.h"

// Observable trace counters for smoke assertions (native-side surface below is approximated).
extern int32 GPBCoreRecompRoundEventTimerCalls;
extern FString GPBCoreRecompLastRoundEventTimerName;
extern int32 GPBCoreRecompDoubleScoringCalls;

UCLASS()
class APBGameState_Rush_BP_C : public APBGameState_BP_C
{
	GENERATED_BODY()

public:
	// BP override: K2_RoundHasEnded -> entry 54 -> parent K2_RoundHasEnded
	virtual void K2_RoundHasEnded() override;
	// BP override: K2_RoundHasStarted -> entry 25 -> parent K2_RoundHasStarted + TryToProhibitPlayersFromJoiningTheMatch
	virtual void K2_RoundHasStarted() override;

	void TryToProhibitPlayersFromJoiningTheMatch();
	void ExecuteUbergraph_PBGameState_Rush_BP(int32 EntryPoint);
};


// ---------------------------------------------------------------------------------------------
// BP PBPlayerState_BP_C: empty BP shell (0 bytecode functions; Online/Player/PBPlayerState_BP,
// parent PBPlayerState). Needed by the CapFlag GameState cast (HoldingCharacter->PlayerState).
// ---------------------------------------------------------------------------------------------
UCLASS()
class APBPlayerState_BP_C : public APBPlayerState
{
	GENERATED_BODY()
};

// ---------------------------------------------------------------------------------------------
// APBGameState_CapFlag_BP_C (parent PBGameState_BP_C; 9 bytecode functions).
// entries: 15 CustomEvent_3(InObject, InReason) / 92 ReceiveBeginPlay / 432 K2_RoundHasStarted /
// 574 K2_RoundHasEnded / 585 CustomEvent_2(InFlagBase) / 1008 CustomEvent_4(InObject).
// Source: Online/GameState/PBGameState_CapFlag_BP.uasset (verts: offs2/conv_PBGameState_CapFlag_BP_C.txt).
// ---------------------------------------------------------------------------------------------
UCLASS()
class APBGameState_CapFlag_BP_C : public APBGameState_BP_C
{
	GENERATED_BODY()

public:
	// BP persistent var (default true: the first life-status change is the initial spawn -> no "Regenerated" sound).
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool FirstSpawnFlag = true;

	// BP custom-event payloads (persistent vars in the BP)
	AActor* K2Node_CustomEvent_InObject = nullptr;
	AActor* K2Node_CustomEvent_InObject_2 = nullptr;
	APBFlagBase* K2Node_CustomEvent_InFlagBase = nullptr;
	EPBCarriedActorLifeStatusChangedReason K2Node_CustomEvent_InReason = EPBCarriedActorLifeStatusChangedReason::Spawn_Normally;

	// BP event overrides
	virtual void BeginPlay() override;            // ReceiveBeginPlay -> entry 92
	virtual void K2_RoundHasEnded() override;     // entry 574 -> parent K2_RoundHasEnded
	virtual void K2_RoundHasStarted() override;   // entry 432 -> parent + TryToProhibit + sound + "Double Scoring" timer

	// delegate targets (bound by name: CustomEvent_2/3/4 -> must be UFUNCTION)
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CustomEvent_2(APBFlagBase* InFlagBase);      // -> 585 (BaseRecycleFlagEvent: "Commander_BombPlant")
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CustomEvent_3(AActor* InObject, EPBCarriedActorLifeStatusChangedReason InReason); // -> 15 (life status: first spawn / "Commander_Regenerated")
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CustomEvent_4(AActor* InObject);             // -> 1008 (status changed: BombDrop / Friendly|EnemyGotBomb)

	void TryToProhibitPlayersFromJoiningTheMatch();
	void DoubleScoring();
	void ExecuteUbergraph_PBGameState_CapFlag_BP(int32 EntryPoint);
};


// sound trace (smoke assertions for Conquest/Hardcore GameState: "Commander_*" event names)
extern int32 GPBCoreRecompStateSoundCalls;
extern FName GPBCoreRecompLastStateSoundName;

// ---------------------------------------------------------------------------------------------
// APBGameState_Conquest_BP_C / APBGameState_Hardcore_BP_C (parent PBGameState_BP_C; 7 bytecode
// functions each; the two ubergraphs are bytecode-identical except class name).
// entries: 247 K2_RoundHasStarted / 443 K2_RoundHasEnded / 988 ReceiveBeginPlay /
//          1003 CustomEvent_2(Zone, bIsActive) [ActiveCapturableZoneEvent] / 1617 CustomEvent(Zone) [UpdateZoneStatusEvent].
// Sources: Online/GameState/PBGameState_{Conquest,Hardcore}_BP.uasset (offs2/conv_PBGameState_*.txt).
// ---------------------------------------------------------------------------------------------
UCLASS()
class APBGameState_Conquest_BP_C : public APBGameState_BP_C
{
	GENERATED_BODY()

public:
	APBCapturableZoneV2* K2Node_CustomEvent_Zone = nullptr;
	APBCapturableZoneV2* K2Node_CustomEvent_Zone_2 = nullptr;
	bool K2Node_CustomEvent_bIsActive = false;

	virtual void BeginPlay() override;             // ReceiveBeginPlay -> 988
	virtual void K2_RoundHasEnded() override;      // 443
	virtual void K2_RoundHasStarted() override;    // 247

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CustomEvent(APBCapturableZoneV2* Zone);                        // -> 1617 (UpdateZoneStatusEvent)
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CustomEvent_2(APBCapturableZoneV2* Zone, bool bIsActive);      // -> 1003 (ActiveCapturableZoneEvent)

	void Is_Attack_Team(bool& IsAttackArmay);
	void PlaySound(APBCapturableZoneV2* InZone);
	void ExecuteUbergraph_PBGameState_Conquest_BP(int32 EntryPoint);
};

UCLASS()
class APBGameState_Hardcore_BP_C : public APBGameState_BP_C
{
	GENERATED_BODY()

public:
	APBCapturableZoneV2* K2Node_CustomEvent_Zone = nullptr;
	APBCapturableZoneV2* K2Node_CustomEvent_Zone_2 = nullptr;
	bool K2Node_CustomEvent_bIsActive = false;

	virtual void BeginPlay() override;             // ReceiveBeginPlay -> 988
	virtual void K2_RoundHasEnded() override;      // 443
	virtual void K2_RoundHasStarted() override;    // 247

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CustomEvent(APBCapturableZoneV2* Zone);                        // -> 1617 (UpdateZoneStatusEvent)
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CustomEvent_2(APBCapturableZoneV2* Zone, bool bIsActive);      // -> 1003 (ActiveCapturableZoneEvent)

	void Is_Attack_Team(bool& IsAttackArmay);
	void PlaySound(APBCapturableZoneV2* InZone);
	void ExecuteUbergraph_PBGameState_Hardcore_BP(int32 EntryPoint);
};


// ---------------------------------------------------------------------------------------------
// APBGameState_Capture_BP_C (parent PBGameState_BP_C; 10 bytecode functions).
// entries: 2238 ReceiveBeginPlay / 2253 K2_RoundHasStarted / 2278 K2_RoundHasEnded /
//          2303 CustomEvent_1(Zone) [UpdateZoneStatusEvent handler].
// Sources: Online/GameState/PBGameState_Capture_BP.uasset (offs2/conv_PBGameState_Capture_BP_C.txt).
// ---------------------------------------------------------------------------------------------
extern int32 GPBCoreRecompNormalScoringCalls;

UCLASS()
class APBGameState_Capture_BP_C : public APBGameState_BP_C
{
	GENERATED_BODY()

public:
	APBCapturableZoneV2* K2Node_CustomEvent_Zone = nullptr;

	// BP persistent vars (used across the zone-status state machine blocks)
	bool OnceTakedZone = false;
	FString EventName_Prefix;
	FString EventName_Suffix;
	FString EventType;

	virtual void BeginPlay() override;             // ReceiveBeginPlay -> 2238
	virtual void K2_RoundHasStarted() override;    // 2253
	virtual void K2_RoundHasEnded() override;      // 2278

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void CustomEvent_1(APBCapturableZoneV2* Zone);   // -> 2303 (UpdateZoneStatusEvent handler)

	// K2_SetRoundEventTimer binds by name -> these three must be UFUNCTION with the BP names
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ScoringSpreeUIShow();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void EnterScoringSpree();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void EndScoringSpree();

	void ScoringSpreeTimer();
	void TryToProhibitPlayersFromJoiningTheMatch();
	void Try_to_Play_All_Zone_Are_Captured_Sound(FName SoundName, bool& PlayedSound);
	void ExecuteUbergraph_PBGameState_Capture_BP(int32 EntryPoint);
};


// ---------------------------------------------------------------------------------------------
// APBGameState_Purge_BP_C (parent PBGameState_BP_C; 7 bytecode functions).
// entries: 1149 K2_RoundHasEnded / 1109 K2_RoundHasStarted / 26|387|748 OnMessageReceived_* (the GES
//          gameplay-event payload handlers) + OnCharacterBeHitDown/Killed/Rescued + Get Camp.
// RoundHasStarted registers three listeners (Event.Character.KnockedDown/Killed/Rescued,
// NumTrigger=-1) and the payload handlers route BeDisabledCharacter/BeKilledCharacter/BeRescuedCharacter
// to the "BeHitDown_Purge"/"BeKilled_Purge"/"BeRescued_Purge" attached in-game sounds (group "Purge").
// GES backend: PR#6 per-world bus (PBRecompGES.h) -- the BP TMulticastInlineDelegate<(ProxyObject,
// ActualEvent)> is the dynamic delegate OnMessageReceived(void(UObject* ProxyObject)); the actual tag
// is read back from the proxy via GetReceivedTag() into the BP var.
// Source: Online/GameState/PBGameState_Purge_BP.uasset (offs2/conv_PBGameState_Purge_BP_C.txt).
// ---------------------------------------------------------------------------------------------
UCLASS()
class APBGameState_Purge_BP_C : public APBGameState_BP_C
{
	GENERATED_BODY()

public:
	// BP persistent vars: the three GES custom-event payload pairs (proxy + actual tag).
	UGESAsyncAction_ListenForGameplayEvent* K2Node_CustomEvent_ProxyObject = nullptr;      // Rescued
	FGameplayTag K2Node_CustomEvent_ActualEvent;
	UGESAsyncAction_ListenForGameplayEvent* K2Node_CustomEvent_ProxyObject_2 = nullptr;    // Killed
	FGameplayTag K2Node_CustomEvent_ActualEvent_2;
	UGESAsyncAction_ListenForGameplayEvent* K2Node_CustomEvent_ProxyObject_3 = nullptr;    // KnockedDown
	FGameplayTag K2Node_CustomEvent_ActualEvent_3;

	// BP event overrides
	virtual void K2_RoundHasEnded() override;    // 1149 -> parent K2_RoundHasEnded (via ubergraph L_15)
	virtual void K2_RoundHasStarted() override;  // 1109 -> parent + TryToProhibit + 3x GES listener registration

	// OnMessageReceived dynamic-delegate targets bound by AddDynamic from the ubergraph -> UFUNCTION
	// with the exact FPBGESMessageReceived signature void(UObject* ProxyObject).
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void OnMessageReceived_8CEB195949D35CBB083AEB952880C378(UObject* ProxyObject);   // 26  KnockedDown
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void OnMessageReceived_109BF58F4AC67E46E7298CA2E5D589CD(UObject* ProxyObject);   // 387 Killed
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void OnMessageReceived_344674CF479EDABC82EDE6B1D88855E1(UObject* ProxyObject);   // 748 Rescued

	void OnCharacterBeHitDown(APBCharacter* InPawn);
	void OnCharacterBeKilled(APBCharacter* InPawn);
	void OnCharacterBeRescued(APBCharacter* InPawn);
	void TryToProhibitPlayersFromJoiningTheMatch();
	void Get_Camp(APBPlayerState* InPlayerStateLeft, APBPlayerState* InPlayerStateRight, EPBCamp& OutCamp);
	void ExecuteUbergraph_PBGameState_Purge_BP(int32 EntryPoint);
};
