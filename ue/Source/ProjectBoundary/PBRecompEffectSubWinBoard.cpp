// E-stage port of BP class Effect_SubWinBoard_C (from K2 rewrite / SDK type map).
// Hand-transcribed from the full 144-statement ubergraph + 92-statement StartShow dump.
#include "PBRecompEffectSubWinBoard.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Animation/WidgetAnimation.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetTextLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerController.h"
#include "PBRecompStubs.h"
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompNativeGetters.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompSubWin, Log, All);

// ---- placeholder native getters (not reconstructed; see PBRecompNativeGetters.h notes) ----
static FPBRecompRoundResult PBGetLastRoundResultSub(const APBPlayerState* PS)
{
	// TODO(E): real APBGameState::GetLastRoundResult unknown; returns Win with bFinalRound=false
	FPBRecompRoundResult R;
	return R; // TODO(E): real APBPlayerState::GetLastRoundResult unknown; returns Win, not final round
}
static TArray<int32> PBGetCurrentTeamRoundScores(const APBGameState* GS)
{
	// approximation: CurrentTeamRoundScores is the BP-visible name of GS TeamRoundScores
	return GS ? GS->TeamRoundScores : TArray<int32>();
}
static FPBModeRuleSetting PBGetModeRuleSettingSub(const UObject* WorldContextObject)
{
	// TODO(E): native UPBGameplayStatics::GetModeRuleSetting not reconstructed; returns default
	return FPBModeRuleSetting();
}
static void PBSoundSub(UObject* WorldContext, const TCHAR* EventID)
{
	UFL_PlaySoundFunction_C::TriggerEventUISound(FName(EventID), WorldContext); // still a stub - silent
}

static FText PBTeamTitleTextSub(bool bForceTeamA)
{
	// BP: text table /Game/StringTable/Localization/System/Match.Match -> System_Match_ForceA/B.Title
	return FText::FromStringTable(FName(TEXT("/Game/StringTable/Localization/System/Match.Match")),
		bForceTeamA ? TEXT("System_Match_ForceA.Title") : TEXT("System_Match_ForceB.Title"));
}
static FText PBFormatRoundTips(bool bWinTips, int32 Num, bool bUseNum)
{
	// BP: Format(text table InRace.InRace Sequence_InRace_Round{Win|Lost|Draw}.Tips, [num=RoundNum+1] or [])
	FText FormatText = FText::FromStringTable(
		FName(TEXT("/Game/StringTable/Localization/Sequence/InRace.InRace")),
		bWinTips ? TEXT("Sequence_InRace_RoundWin.Tips") : (bUseNum ? TEXT("Sequence_InRace_RoundLost.Tips") : TEXT("Sequence_InRace_RoundDraw.Tips")));
	TArray<FFormatArgumentData> Args;
	if (bUseNum)
	{
		FFormatArgumentData A;
		A.ArgumentName = FString(TEXT("num"));
		A.ArgumentValueType = EFormatArgumentType::Int;
		A.ArgumentValueInt = Num;
		Args.Add(A);
	}
	return UKismetTextLibrary::Format(FormatText, Args);
}

void UEffect_SubWinBoard_C::Init(FName FinishAnimationName)
{
	K2Node_CustomEvent_FinishAnimationName = FinishAnimationName;
	ExecuteUbergraph_Effect_SubWinBoard(3944);
}

void UEffect_SubWinBoard_C::ChangeTeam()              { ExecuteUbergraph_Effect_SubWinBoard(4343); }
void UEffect_SubWinBoard_C::AnimEvent_PlayFInish_FC_TDM() { ExecuteUbergraph_Effect_SubWinBoard(4307); }
void UEffect_SubWinBoard_C::Pause_Exchange()          { ExecuteUbergraph_Effect_SubWinBoard(4266); }
void UEffect_SubWinBoard_C::PlayFinished()            { ExecuteUbergraph_Effect_SubWinBoard(4211); }
void UEffect_SubWinBoard_C::PlayFinish_FC_TDM()       { ExecuteUbergraph_Effect_SubWinBoard(4105); }
void UEffect_SubWinBoard_C::ResultPause()             { ExecuteUbergraph_Effect_SubWinBoard(3747); }
void UEffect_SubWinBoard_C::PlayFinish_OP_SKM()       { ExecuteUbergraph_Effect_SubWinBoard(3707); }
void UEffect_SubWinBoard_C::PlayResult_OP_SKM()       { ExecuteUbergraph_Effect_SubWinBoard(3652); }
void UEffect_SubWinBoard_C::SequenceEvent()           { ExecuteUbergraph_Effect_SubWinBoard(3564); }

void UEffect_SubWinBoard_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	// BP Tick branch exists in the ubergraph (entry 2522-like); the dump had no separate Tick export,
	// so nothing extra runs here.
}

void UEffect_SubWinBoard_C::ExecuteUbergraph_Effect_SubWinBoard(int32 EntryPoint)
{
	TArray<int32> FlowStack;
	int32 FlowPC = EntryPoint;
	FlowStack.Push(4348); // [0]
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 15:   goto L_15;    // recovered main body: last-round result sequence
	case 3944: goto L_3944;  // Init: stop-all + finish animation + (tail) continue to result sequence
	case 4211: goto L_4211;  // PlayFinished: hide black bg (tail-mapped)
	case 3564:                 // tail entries below: bytecode truncated -> empty branch (documented)
	case 3652:
	case 3707:
	case 3747:
	case 4105:
	case 4266:
	case 4307:
	case 4343:
	default:
		goto L_4316_empty;
	} // NOTE: ubergraph tail bytecode (4105..4348) analyzed truncated; those entries route to the empty branch.

L_15: // recovered main body start: read last round result for the local player
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
		APBPlayerState* PS = PC ? Cast<APBPlayerState>(PC->PlayerState) : nullptr;
		if (!PS) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }
		FPBRecompRoundResult LR = PBGetLastRoundResultSub(PS);
		uint8 R = LR.Result;
		if (R != 0) goto L_324;
		if (R != 1) goto L_1364;
		if (R != 2) goto L_2406;
		{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }
	}

L_324: // RoundWon
	PBSoundSub(this, TEXT("RoundWon"));
	if (Result_AllyWin) PlayAnimationForward(Result_AllyWin, 1.0f, false);
	{
		// single-round mode (RoundsRuleSetting.Num() == 1): tips without a round number
		bool bSingle = (PBGetModeRuleSettingSub(this).RoundsRuleSetting.Num() == 1);
		if (bSingle)
		{
			if (WinText) WinText->SetText(PBFormatRoundTips(true, 0, false));
			{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }
		}
		// multi-round: tips with RoundNum+1
		if (WinText) WinText->SetText(PBFormatRoundTips(true, RoundNum + 1, true));
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_1364: // RoundLost
	PBSoundSub(this, TEXT("RoundLost"));
	if (Result_EnemyWin) PlayAnimationForward(Result_EnemyWin, 1.0f, false);
	{
		bool bSingle = (PBGetModeRuleSettingSub(this).RoundsRuleSetting.Num() == 1);
		if (bSingle)
		{
			if (LostText) LostText->SetText(PBFormatRoundTips(false, 0, false));
			{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }
		}
		if (LostText) LostText->SetText(PBFormatRoundTips(false, RoundNum + 1, true));
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_2406: // RoundDraw
	PBSoundSub(this, TEXT("RoundDraw"));
	if (Result_Draw) PlayAnimationForward(Result_Draw, 1.0f, false);
	{
		bool bSingle = (PBGetModeRuleSettingSub(this).RoundsRuleSetting.Num() == 1);
		if (bSingle)
		{
			if (DrawText) DrawText->SetText(PBFormatRoundTips(true, 0, true));
			{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }
		}
		if (DrawText) DrawText->SetText(PBFormatRoundTips(true, RoundNum + 1, true));
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_3424: // [3424] finish-with-score reverse + optional ChangeTeam binding
	if (Finish_WIthScore) PlayAnimationReverse(Finish_WIthScore, 1.0f, false);
	if (Finish_WIthScore) UnbindAllFromAnimationFinished(Finish_WIthScore);
	if (IsExchangeTeam)
	{
		FWidgetAnimationDynamicEvent D;
		D.BindUFunction(this, FName(TEXT("ChangeTeam")));
		if (Finish_WIthScore) BindToAnimationFinished(Finish_WIthScore, D);
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_3540: // [3540] finish-normal: play + bind PlayResult_OP_SKM
	if (Finish_Normal) PlayAnimationForward(Finish_Normal, 1.0f, false);
	{
		FWidgetAnimationDynamicEvent D3;
		D3.BindUFunction(this, FName(TEXT("PlayResult_OP_SKM")));
		if (Finish_Normal) BindToAnimationFinished(Finish_Normal, D3);
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_3628: // [3628] Delay(0.5s) latent - approximated as immediate continue
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_3679: // [3679] show black background
	if (ShowBlackBG) PlayAnimationForward(ShowBlackBG, 1.0f, false);
	goto L_3565;

L_3565:
	// jump anchor (falls to dispatch)
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_4348;

L_3908:
L_3719: // [3719] pause result animations + play exchange-team animation
	if (IsExchangeTeam) goto L_3908;
	if (Result_AllyWin) PauseAnimation(Result_AllyWin);
	if (Result_EnemyWin) PauseAnimation(Result_EnemyWin);
	if (Result_Draw) PauseAnimation(Result_Draw);
	if (ExchangeTeam) PlayAnimationForward(ExchangeTeam, 1.0f, false);
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_3880: // [3880] hide black background
	if (ShowBlackBG) PlayAnimationReverse(ShowBlackBG, 1.0f, false);
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_3944: // [3944] Init body: stop everything, then play the requested finish animation
	Name = K2Node_CustomEvent_FinishAnimationName;
	if (ShowBlackBG) StopAnimation(ShowBlackBG);
	if (ExchangeTeam) StopAnimation(ExchangeTeam);
	if (Finish_Normal) StopAnimation(Finish_Normal);
	if (Result_Draw) StopAnimation(Result_Draw);
	if (Result_EnemyWin) StopAnimation(Result_EnemyWin);
	if (Result_AllyWin) StopAnimation(Result_AllyWin);
	if (Finish_WIthScore) StopAnimation(Finish_WIthScore);
	if (Finish_WIthScore) PlayAnimationForward(Finish_WIthScore, 1.0f, false);
	if (Finish_WIthScore) UnbindAllFromAnimationFinished(Finish_WIthScore);
	{
		FWidgetAnimationDynamicEvent D2;
		D2.BindUFunction(this, FName(TEXT("PlayFinished")));
		if (Finish_WIthScore) BindToAnimationFinished(Finish_WIthScore, D2);
	}
	// Delay(0.5s) latent - approximated as immediate continue.
	// Tail bytecode beyond 4076 was truncated; per BP semantics the round-result sequence
	// (L_15 region) follows the Init finish-animation setup - linked explicitly here.
	FlowPC = 15;
	goto Dispatch;

L_4211: // [4211] PlayFinished: hide black bg (tail region truncated; mapped to hide+dispatch)
	if (ShowBlackBG) PlayAnimationReverse(ShowBlackBG, 1.0f, false);
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_4239: // [4239] play exchange team (tail region truncated; mapped per goto L_3908 chain)
	if (ExchangeTeam) PlayAnimationForward(ExchangeTeam, 1.0f, false);
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_4275: // [4275] if finish-with-score still playing forward -> keep exchange paused
	{
		// BP: IsAnimationPlayingForward(Finish_WIthScore) then unconditional pop - replicate pop only
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_4348; }

L_4316_empty:
	// tail entries (4105 PlayFinish_FC_TDM / 4211 PlayFinished / 4266 Pause_Exchange /
	// 4307 AnimEvent / 4343 ChangeTeam): ubergraph tail bytecode was truncated in analysis.
	UE_LOG(LogPBRecompSubWin, Verbose, TEXT("tail entry %d (bytecode truncated)"), FlowPC);
	return;

L_4348:
	return;

	// keep restored regions referenced (jumpers live in truncated tail bytecode)
	if (false) { goto L_15; goto L_3424; goto L_3540; goto L_3628; goto L_3679; goto L_3719; goto L_3880; goto L_4239; goto L_4275; }
}

void UEffect_SubWinBoard_C::StartShow()
{
	// BP StartShow (92 statements): read teams/titles/scores, then stop-all + finish animation
	AGameStateBase* GSBase = UGameplayStatics::GetGameState(this);
	APBGameState* GS4 = Cast<APBGameState>(GSBase);
	APlayerController* PC2 = UGameplayStatics::GetPlayerController(this, 0);
	APBPlayerState* PS2 = PC2 ? Cast<APBPlayerState>(PC2->PlayerState) : nullptr;
	if (!GS4 || !PS2) return;

	// titles by team enum
	if (PBGetTeamEnum(PS2) == 0)
	{
		AllyTeamName_Text = PBTeamTitleTextSub(true);
		EnemyTeamName_Text = PBTeamTitleTextSub(false);
	}
	else
	{
		AllyTeamName_Text = PBTeamTitleTextSub(false);
		EnemyTeamName_Text = PBTeamTitleTextSub(true);
	}
	// round number + scores
	RoundNum = GS4->CurrentRoundCount;
	if (Ally_Score)  Ally_Score->SetText(UKismetTextLibrary::Conv_IntToText(AllyScore, false, true, 1, 324));
	if (Enemy_Score) Enemy_Score->SetText(UKismetTextLibrary::Conv_IntToText(EnemyScore, false, true, 1, 324));
	// exchange-team flag from the last round result (bFinalRound) + mode rule setting
	FPBRecompRoundResult LR = PBGetLastRoundResultSub(PS2);
	if (LR.bFinalRound)
	{
		IsExchangeTeam = false;
	}
	else
	{
		IsExchangeTeam = false; // TODO(E): real expression reads RoundsRuleSetting[CurrentRoundCount].<flag>
	}
	// finish animation name switch
	if (K2Node_CustomEvent_FinishAnimationName != FName(TEXT("Finish_WIthScore")))
	{
		if (K2Node_CustomEvent_FinishAnimationName != FName(TEXT("Finish_Normal")))
		{
			UE_LOG(LogPBRecompSubWin, Verbose, TEXT("Input finish animation name is wrong"));
			PlayFinish_OP_SKM();
			{
				APBGameState* GS3 = Cast<APBGameState>(UGameplayStatics::GetGameState(this));
				if (GS3) RoundNum = GS3->CurrentRoundCount;
			}
			PlayFinish_FC_TDM();
			return;
		}
	}
	// logos by team id
	{
		APlayerController* PC1 = UGameplayStatics::GetPlayerController(this, 0);
		APBPlayerState* PS1 = PC1 ? Cast<APBPlayerState>(PC1->PlayerState) : nullptr;
		if (PS1 && PBGetTeamID(PS1) == 0)
		{
			if (AllyLogo)  AllyLogo->SetBrushFromTexture(Tex_UI_CampsSD_fade, true);
			if (EnemyLogo) EnemyLogo->SetBrushFromTexture(Tex_UI_CampsSE_fade, true);
		}
		else
		{
			if (AllyLogo)  AllyLogo->SetBrushFromTexture(Tex_UI_CampsSE_fade, true);
			if (EnemyLogo) EnemyLogo->SetBrushFromTexture(Tex_UI_CampsSD_fade, true);
		}
	}
	// scores by team number
	if (PBGetTeamNum(PS2) == 0)
	{
		AllyScore = PBGetCurrentTeamRoundScores(GS4)[0];
		EnemyScore = PBGetCurrentTeamRoundScores(GS4)[1];
	}
	else
	{
		AllyScore = PBGetCurrentTeamRoundScores(GS4)[1];
		EnemyScore = PBGetCurrentTeamRoundScores(GS4)[0];
	}
	if (AllyTeamName) AllyTeamName->SetText(AllyTeamName_Text);
	if (EnemyTeamName) EnemyTeamName->SetText(EnemyTeamName_Text);
}


