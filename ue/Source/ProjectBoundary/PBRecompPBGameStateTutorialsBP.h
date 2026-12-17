// E-stage port of BP class PBGameState_Tutorials_BP (from K2 rewrite / SDK type map).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompStubs.h"
#include "PBRecompPBGameStateTutorialsBP.generated.h"

class UCountDown_C;
class UEffect_SubWinBoard_C;
class UEffect_WinBoard_C;

// BP user-defined enum (from SDK Enum_GameStateLastMusicTime), needed for the SoundConfig field
UENUM()
enum class Enum_GameStateLastMusicTime : uint8
{
	NewEnumerator0 = 0,
	NewEnumerator1 = 1,
	NewEnumerator2 = 2,
	Enum_MAX = 3,
};

UCLASS()
class APBGameState_Tutorials_BP_C : public APBGameState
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

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	Enum_GameStateLastMusicTime SoundConfig = Enum_GameStateLastMusicTime::NewEnumerator0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UEffect_WinBoard_C* MatchResultWidget = nullptr;

	// BP persistent frame vars (were TU-static in the SDK test)
	FName K2Node_CustomEvent_InChangeToState;
	FName K2Node_CustomEvent_InChangeToState_2;
	FName K2Node_CustomEvent_InChangeToState_3;
	FName K2Node_CustomEvent_InChangeToState_4;

	// BP ReceiveBeginPlay / ReceiveDestroyed -> native virtual hooks
	virtual void BeginPlay() override;
	virtual void Destroyed() override;

	void ExecuteUbergraph_PBGameState_Tutorials_BP(int32 EntryPoint);
	void RemoveMatchResultWidgetWhenStateChanged(FName InChangeToState);
	void RemoveCountDownWidgetWhenStateChanged(FName InChangeToState);
	void RemoveRoundResultWidgetWhenStateChanged(FName InChangeToState);
	void RemoveCurrentGameStateWidgetWhenStateChanged(FName InChangeToState);
	void K2_StartShowingMatchResult();
	void PlaySoundAtLast90s();
	void PlaySoundAtLast60s();
	void PlaySoundAtLast30s();
	void K2_StartWaitingToJoin();
	void K2_StartMatchEnding();
	void K2_StartCountdownToStart();
	void K2_StartMatchIntro();
	void K2_StartRoleSelection();
	void K2_UpdateTeamMemberInfo();
	void K2_RoundHasEnded();
	void K2_RoundHasStarted();
	void CommonInit();
	void ServerInit();
	void ClientInit();
	void CreateWidgets();
	void ToggleGameEffectWidget(bool bIsVisible);
	void ShowCountDownWidget();
	void ShowCurrentGameStateWidget();
	void Prohibit_Players_from_Joining_the_Match();
	void RemoveMatchState();
	void IsLastRound(bool* bIsLastRound) const;
};
