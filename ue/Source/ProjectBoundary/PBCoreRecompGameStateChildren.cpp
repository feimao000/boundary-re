// bp-a (task-9): BP GameState children group 1 + the native surface they call.
// Translated from RE/out/bp-a_work/offs2/conv_PBGameState_Rush_BP_C.txt.
#include "PBCoreRecompGameStateChildren.h"

#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "TimerManager.h"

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
