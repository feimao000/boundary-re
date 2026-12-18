// E-stage port of BP class Effect_WinBoard_C (from K2 rewrite / SDK type map).
// Hand-transcribed from the full 111-statement ubergraph dump (offsets kept as comments).
#include "PBRecompEffectWinBoard.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Animation/WidgetAnimation.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetTextLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerController.h"
#include "PBRecompStubs.h"
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompNativeGetters.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompWinBoard, Log, All);

// BP helper: play a UI sound / game music (FL_PlaySoundFunction_C is still a stub - silent).
static void PBSoundWB(UObject* WorldContext, FName EventID)
{
	UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(EventID, WorldContext);
}

static FText PBTeamTitleTextWin(bool bForceTeamA)
{
	// BP: text table /Game/StringTable/Localization/System/Match.Match -> System_Match_ForceA.Title / System_Match_ForceB.Title
	return FText::FromStringTable(FName(TEXT("/Game/StringTable/Localization/System/Match.Match")),
		bForceTeamA ? TEXT("System_Match_ForceA.Title") : TEXT("System_Match_ForceB.Title"));
}

void UEffect_WinBoard_C::PlayResultSound() { ExecuteUbergraph_Effect_WinBoard(2906); }
void UEffect_WinBoard_C::WinOrLost()       { ExecuteUbergraph_Effect_WinBoard(755); }

void UEffect_WinBoard_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_Effect_WinBoard(1307)
	ExecuteUbergraph_Effect_WinBoard(1307);
}

void UEffect_WinBoard_C::ExecuteUbergraph_Effect_WinBoard(int32 EntryPoint)
{
	TArray<int32> FlowStack;
	int32 FlowPC = EntryPoint;
	FlowStack.Push(2953); // [0]
	// ubergraph frame locals shared across regions (bytecode uses one persistent frame)
	APBGameState* GS_Ctx = nullptr;
	APBPlayerState* PS_Ctx = nullptr;
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 15:   goto L_15;
	case 74:   goto L_74;
	case 318:  goto L_318;
	case 537:  goto L_537;
	case 755:  goto L_755;
	case 1307: goto L_1307;
	case 2499: goto L_2499;
	case 2906: goto L_2906;
	case 2067: goto L_2067;
	case 1282: goto L_1282;
	case 2953: goto L_2953;
	default: return;
	}

L_15: // [15] set game data to the widget's own display name
	{
		FString N = UKismetSystemLibrary::GetDisplayName(this);
		UPBSystemLibrary::SetGameData(this, N, N);
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }

L_74: // [74] play the Summary animation forward, then read the owning player's match result
	if (Summary) PlayAnimationForward(Summary, 1.0f, false);
	{
		APlayerController* PC0 = GetOwningPlayer();
		APBPlayerState* PS0 = PC0 ? Cast<APBPlayerState>(PC0->PlayerState) : nullptr;
		if (!PS0) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }
		FlowStack.Push(537);
		FlowStack.Push(318);
		IsSelfWin = PBGetMatchResult(PS0);
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }

L_318: // [318] bind the result sound to whichever Win/Lose/Draw animation will play
	switch (IsSelfWin)
	{
	case 0:
		ResultSoundName = FName(TEXT("MatchWon"));
		{
			FWidgetAnimationDynamicEvent D;
			D.BindUFunction(this, FName(TEXT("PlayResultSound")));
			if (Win) BindToAnimationStarted(Win, D);
		}
		break;
	case 1:
		ResultSoundName = FName(TEXT("MatchLost"));
		{
			FWidgetAnimationDynamicEvent D;
			D.BindUFunction(this, FName(TEXT("PlayResultSound")));
			if (Lose) BindToAnimationStarted(Lose, D);
		}
		break;
	case 2:
		ResultSoundName = FName(TEXT("MatchDraw"));
		{
			FWidgetAnimationDynamicEvent D;
			D.BindUFunction(this, FName(TEXT("PlayResultSound")));
			if (Draw) BindToAnimationStarted(Draw, D);
		}
		break;
	default:
		break;
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2953;

L_537: // [537] when the Summary animation finishes -> WinOrLost
	{
		FWidgetAnimationDynamicEvent D;
		D.BindUFunction(this, FName(TEXT("WinOrLost")));
		if (Summary) BindToAnimationFinished(Summary, D);
	}
	if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; }
	goto L_2953;

L_755: // [755] WinOrLost: replay the matching end animation in reverse (Win=0 / Lose=1 / Draw=2)
	if (IsSelfWin == 0)      goto L_963;
	if (IsSelfWin == 1)      goto L_927;
	if (IsSelfWin == 2)      goto L_891;
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }
L_891:
	if (Draw) PlayAnimationForward(Draw, 1.0f, false);
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }
L_927:
	if (Lose) PlayAnimationReverse(Lose, 1.0f, false);
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }
L_963:
	if (Win) PlayAnimationReverse(Win, 1.0f, false);
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }

L_999: // [999] fill the score / team-name texts
	if (AllyScore) AllyScore->SetText(UKismetTextLibrary::Conv_IntToText(AllyScore_Value, false, true, 1, 324));
	if (AllyTeamName) AllyTeamName->SetText(AllyTeamName_Text);
	if (EnemyScore) EnemyScore->SetText(UKismetTextLibrary::Conv_IntToText(EnemyScore_Value, false, true, 1, 324));
	if (EnemyTeamName) EnemyTeamName->SetText(EnemyTeamName_Text);
	goto L_74;

L_1307: // [1307] Construct cascade
	FlowStack.Push(15);
	FlowStack.Push(2499);
	FlowStack.Push(1282);
	{
		AGameStateBase* GS0 = UGameplayStatics::GetGameState(this);
		GS_Ctx = Cast<APBGameState>(GS0);
		if (!GS_Ctx) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }
		APlayerController* PC1 = UGameplayStatics::GetPlayerController(this, 0);
		PS_Ctx = PC1 ? Cast<APBPlayerState>(PC1->PlayerState) : nullptr;
		if (!PS_Ctx) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }
		FlowStack.Push(2067);
		// [1546] team titles depend on the player's team enum (0 vs rest)
		if (PBGetTeamEnum(PS_Ctx) == 0)
		{
			AllyTeamName_Text = PBTeamTitleTextWin(true);
			EnemyTeamName_Text = PBTeamTitleTextWin(false);
		}
		else
		{
			AllyTeamName_Text = PBTeamTitleTextWin(false);
			EnemyTeamName_Text = PBTeamTitleTextWin(true);
		}
		{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }
	}

L_2067: // [2051] score selection by team number
	if (PBGetTeamNum(PS_Ctx) == 0)
	{
		AllyScore_Value = PBGetTeamMatchScores(GS_Ctx)[0];
		EnemyScore_Value = PBGetTeamMatchScores(GS_Ctx)[1];
	}
	else
	{
		AllyScore_Value = PBGetTeamMatchScores(GS_Ctx)[1];
		EnemyScore_Value = PBGetTeamMatchScores(GS_Ctx)[0];
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }

L_1282: // [1282] default: treat as win, then fill labels
	IsSelfWin = 0;
	goto L_999;

L_2499: // [2483] logos by team id + result music
	{
		APlayerController* PC2 = UGameplayStatics::GetPlayerController(this, 0);
		APBPlayerState* PS2 = PC2 ? Cast<APBPlayerState>(PC2->PlayerState) : nullptr;
		if (!PS2) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }
		if (PBGetTeamID(PS2) == 0)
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
	L_2906:
	PBSoundWB(this, ResultSoundName);
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_2953; }

L_2953:
	return;
}


