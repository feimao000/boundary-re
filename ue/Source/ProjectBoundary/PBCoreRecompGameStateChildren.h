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
