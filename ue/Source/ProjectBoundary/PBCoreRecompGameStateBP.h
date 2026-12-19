// bp-a (task-9): BP GameState base cluster - PBGameState_BP_C (28 bytecode functions).
// Source: Online/GameState/PBGameState_BP.uasset K2 bytecode (offset listing:
// RE/out/bp-a_work/offs2/conv_PBGameState_BP.txt; entries from the stub ExecuteUbergraph constants).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBCoreRecompGameStateBP.generated.h"

class UCountDown_C;
class UEffect_SubWinBoard_C;
class UEffect_WinBoard_C;

// BP multicast OnCountDownStart (OnCountDownStart__DelegateSignature: no params)
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBCoreOnCountDownStart);

UCLASS()
class APBGameState_BP_C : public APBGameState
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UClass* TopScoreBoardWidgetClass = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBTopScoreBoardWidget* TopScoreBoardWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UEffect_SubWinBoard_C* RoundResultWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCountDown_C* CountDownWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPBUserWidget* CurrentGameStateWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUserWidget* SelectStartSpotsViewWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName FinishAnimationNameInRoundResultWidget;

	// BP Enum_GameStateLastMusicTime (uint8 enum: 0/1/2); kept as uint8 to avoid duplicating the UENUM.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 SoundConfig = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UEffect_WinBoard_C* MatchResultWidget = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<uint8, int32> SoundConfigMap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName StartGameMusicName;

	// BP transient: IsLastRound() result (persistent bool in the BP)
	bool bIsLastRound = false;

	FPBCoreOnCountDownStart OnCountDownStart;

	// BP events -> native virtual hooks
	virtual void BeginPlay() override;   // ReceiveBeginPlay -> entry 1217
	virtual void Destroyed() override;   // ReceiveDestroyed  -> entry 1452

	void ExecuteUbergraph_PBGameState_BP(int32 EntryPoint);

	// ---- BP event entries (called by the match flow / native / other BPs). virtual: child state BPs
	// override K2_RoundHasStarted / K2_RoundHasEnded (they call back into this base implementation).
	virtual void K2_RoundHasStarted();      // -> 1296
	virtual void K2_RoundHasEnded();        // -> 1401
	virtual void K2_UpdateTeamMemberInfo(); // -> 1453
	virtual void K2_StartRoleSelection();   // -> 1541
	virtual void K2_StartMatchIntro();      // -> 1606
	virtual void K2_StartCountdownToStart();// -> 1708
	virtual void K2_StartMatchEnding();     // -> 1788
	virtual void K2_StartWaitingToJoin();   // -> 1789
	virtual void K2_StartShowingMatchResult(); // -> 1854
	virtual void Event_PlayGameStateLastMusic(); // -> 2392

	// delegate targets (bound by name via FScriptDelegate::BindUFunction -> must be UFUNCTION)
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RemoveMatchResultWidgetWhenStateChanged(FName InChangeToState);      // -> 2487
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RemoveCountDownWidgetWhenStateChanged(FName InChangeToState);        // -> 2482
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RemoveRoundResultWidgetWhenStateChanged(FName InChangeToState);      // -> 2477
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RemoveCurrentGameStateWidgetWhenStateChanged(FName InChangeToState); // -> 1012
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RemoveMatchState();                                                  // timer target (3s)

	// ---- BP functions (non-ubergraph) ----
	void CommonInit();
	void ServerInit();
	void ClientInit();
	void CreateWidgets();
	void ToggleGameEffectWidget(bool bIsVisible);
	void ShowCountDownWidget();
	void ShowCurrentGameStateWidget();
	void IsLastRound(bool* OutIsLastRound) const;
	void Prohibit_Players_from_Joining_the_Match();
};
