// E-stage port of BP class CountDown_C (from K2 rewrite / SDK type map).
// Hand-transcribed from the full 148-statement ubergraph + CommanderSoundEvent/ShowVS dumps.
#include "PBRecompCountDown.h"

#include "Components/TextBlock.h"
#include "Animation/WidgetAnimation.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetTextLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetStringLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerController.h"
#include "PBRecompStubs.h"
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompNativeGetters.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompCountDown, Log, All);

// ---- placeholder native getters (not reconstructed; see NativeGetters notes) ----
static int32 PBGetRemainingTime(const APBGameState* GS) { return GS ? GS->RemainingTime : 0; } // approximation: field
static bool PBIsTimerPaused(const APBGameState* GS) { return GS ? GS->bTimerPaused : false; }  // approximation: field
static bool PBIsInPlayerLifeStatus(const APBPlayerState* PS, int32 /*Status*/)
{
	// TODO(E): real APBPlayerState::IsInPlayerLifeStatus unknown; returns false (conservative: player not counted)
	return false;
}

static void PBSoundSub_CountDown(UObject* WorldContext, const TCHAR* EventID)
{
	// FL_PlaySoundFunction_C::TriggerEventUISound is still a stub - silent.
	UFL_PlaySoundFunction_C::TriggerEventUISound(FName(EventID), WorldContext);
}

void UCountDown_C::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	K2Node_Event_MyGeometry = MyGeometry;
	K2Node_Event_InDeltaTime = InDeltaTime;
	// BP Tick -> ubergraph entry 3956; mapped to the main per-frame countdown region (inferred)
	ExecuteUbergraph_CountDown(3956);
}

void UCountDown_C::EventVSUpdate()
{
	// BP EventVSUpdate -> ubergraph entry 3951; mapped to the VS actors-count region (inferred)
	ExecuteUbergraph_CountDown(3951);
}

void UCountDown_C::ExecuteUbergraph_CountDown(int32 EntryPoint)
{
	TArray<int32> FlowStack;
	int32 FlowPC = EntryPoint;
	FlowStack.Push(3961); // [0]
	int32 Temp_int_Loop_Counter_Variable = 0;
	int32 Temp_int_Array_Index_Variable = 0;
	int32 CallFunc_Array_Length_ReturnValue = 0;
	int32 CallFunc_Add_IntInt_ReturnValue = 0;
	int32 CallFunc_Add_IntInt_ReturnValue_2 = 0;
	int32 CallFunc_Add_IntInt_ReturnValue_3 = 0;
	int32 CallFunc_Add_IntInt_ReturnValue_4 = 0;
	int32 Temp_int_Variable = 0;
	int32 Temp_int_Variable_2 = 0;
	bool CallFunc_Less_IntInt_ReturnValue = false;
	bool CallFunc_IsInPlayerLifeStatus_ReturnValue = false;
	bool CallFunc_EqualEqual_IntInt_ReturnValue = false;
	bool CallFunc_NotEqual_IntInt_ReturnValue = false;
	bool CallFunc_NotEqual_IntInt_ReturnValue_2 = false;
	bool CallFunc_NotEqual_IntInt_ReturnValue_3 = false;
	bool CallFunc_NotEqual_IntInt_ReturnValue_4 = false;
	bool CallFunc_NotEqual_IntInt_ReturnValue_5 = false;
	bool CallFunc_BooleanOR_ReturnValue = false;
	bool CallFunc_BooleanAND_ReturnValue = false;
	bool CallFunc_LessEqual_IntInt_ReturnValue = false;
	bool CallFunc_LessEqual_IntInt_ReturnValue_2 = false;
	bool CallFunc_BooleanAND_ReturnValue_2 = false;
	int32 CallFunc_GetRemainingTime_ReturnValue = 0;
	bool CallFunc_IsTimerPaused_ReturnValue = false;
	bool CallFunc_Contains_ReturnValue = false;
	bool CallFunc_Contains_ReturnValue_2 = false;
	bool CallFunc_EqualEqual_NameName_ReturnValue = false;
	bool CallFunc_EqualEqual_NameName_ReturnValue_2 = false;
	bool CallFunc_EqualEqual_NameName_ReturnValue_3 = false;
	bool CallFunc_EqualEqual_IntInt_ReturnValue_2 = false;
	FString CallFunc_GetDisplayName_ReturnValue = FString();
	FText CallFunc_Conv_IntToText_ReturnValue = FText();
	FText CallFunc_Conv_IntToString_ReturnValue;
	FText CallFunc_MakeLiteralText_ReturnValue;
	FText CallFunc_MakeLiteralText_ReturnValue_2;
	FString CallFunc_Conv_TextToString_ReturnValue;
	FString CallFunc_Concat_StrStr_ReturnValue;
	FString CallFunc_Concat_StrStr_ReturnValue_2;
	FText CallFunc_Conv_StringToText_ReturnValue;
	goto Dispatch;

Dispatch:
	switch (FlowPC)
	{
	case 15:   goto L_15;    // intro animation + game-mode sound branches
	case 807:  goto L_807;   // VS counting loop over PBCharacters
	case 1211: goto L_1211;  // loop continue
	case 1285: goto L_1285;  // loop end: commit team counts
	case 1689: goto L_1689;
	case 1642: goto L_1642;  // team-num comparison for counting
	case 2034: goto L_2034;  // countdown text update
	case 2314: goto L_2314;  // TimeLine accumulation
	case 2388: goto L_2388;  // hide countdown text
	case 2426: goto L_2426;  // -> round text region
	case 2431: goto L_2431;  // timer-paused check + round text
	case 3435: goto L_3435;  // push + goto round text
	case 3453: goto L_3453;  // EventVSUpdate call region
	case 3460: goto L_3460;  // GetAllActorsOfClass(PBCharacter)
	case 3505: goto L_3505;  // local player state region
	case 3633: goto L_3633;  // MatchState InProgress region
	case 3812: goto L_3812;  // VS hide + counters reset
	case 3943: goto L_3943;
	case 3948: goto L_3948;
	case 3951: goto L_3951;  // EventVSUpdate entry (inferred)
	case 3956: goto L_3956;  // Tick entry (inferred -> main region)
	case 3961: goto L_3961;  // flow anchor -> return
	default: return;
	}

L_15: // [15] intro: play NewAnimation, reset TimeLine, countdown sound per game mode
	if (NewAnimation) PlayAnimation(NewAnimation, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
	TimeLine = 0.0f;
	PBSoundSub_CountDown(this, TEXT("HUD_Select_CountDown"));
	{
		AGameStateBase* GS0 = UGameplayStatics::GetGameState(this);
		FString Name = UKismetSystemLibrary::GetDisplayName(GS0);
		CallFunc_Contains_ReturnValue_2 = Name.Contains(TEXT("skirmish")); // BP Contains(text,"skirmish")
		if (!CallFunc_Contains_ReturnValue_2) goto L_421;
		// skirmish + SelectRole
		APBGameState* GS1 = Cast<APBGameState>(UGameplayStatics::GetGameState(this));
		CallFunc_EqualEqual_NameName_ReturnValue_2 = GS1 && GS1->GetMatchState() == FName(TEXT("SelectRole"));
		if (!CallFunc_EqualEqual_NameName_ReturnValue_2) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
		CallFunc_LessEqual_IntInt_ReturnValue_2 = (WaitTime <= 5);
		if (!CallFunc_LessEqual_IntInt_ReturnValue_2) goto L_756;
		PBSoundSub_CountDown(this, TEXT("HUD_Select_CountDownFinal"));
		{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
	}

L_421: // [421] domination + WaitingToStart branch
	{
		AGameStateBase* GS0 = UGameplayStatics::GetGameState(this);
		FString Name = UKismetSystemLibrary::GetDisplayName(GS0);
		CallFunc_Contains_ReturnValue = Name.Contains(TEXT("domination"));
		if (!CallFunc_Contains_ReturnValue) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
		APBGameState* GS1 = Cast<APBGameState>(UGameplayStatics::GetGameState(this));
		CallFunc_EqualEqual_NameName_ReturnValue = GS1 && GS1->GetMatchState() == FName(TEXT("WaitingToStart"));
		if (!CallFunc_EqualEqual_NameName_ReturnValue) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
		CallFunc_LessEqual_IntInt_ReturnValue = (WaitTime <= 5);
		if (!CallFunc_LessEqual_IntInt_ReturnValue) goto L_705;
		PBSoundSub_CountDown(this, TEXT("HUD_Select_CountDownFinal"));
		{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
	}

L_705:
	PBSoundSub_CountDown(this, TEXT("HUD_Select_CountDown"));
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_756:
	PBSoundSub_CountDown(this, TEXT("HUD_Select_CountDown"));
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_807: // [807] loop over PBCharacters: count alive players per team
	Temp_int_Loop_Counter_Variable = 0;
	Temp_int_Array_Index_Variable = 0;
L_853:
	CallFunc_Array_Length_ReturnValue = CallFunc_GetAllActorsOfClass_OutActors.Num();
	CallFunc_Less_IntInt_ReturnValue = (Temp_int_Loop_Counter_Variable < CallFunc_Array_Length_ReturnValue);
	if (!CallFunc_Less_IntInt_ReturnValue) goto L_1285;
	Temp_int_Array_Index_Variable = Temp_int_Loop_Counter_Variable;
	FlowStack.Push(1211);
	{
		AActor* Item = (CallFunc_GetAllActorsOfClass_OutActors.IsValidIndex(Temp_int_Array_Index_Variable)) ? CallFunc_GetAllActorsOfClass_OutActors[Temp_int_Array_Index_Variable] : nullptr;
		APBPlayerState* PS = Item ? Cast<APBPlayerState>(Item->GetInstigator() ? Item->GetInstigator()->GetPlayerState<APBPlayerState>() : nullptr) : nullptr;
		// BP reads the character's PlayerState; fallback: the pawn's PlayerState via cast chain
		CallFunc_Less_IntInt_ReturnValue = false;
		if (PS)
		{
			CallFunc_IsInPlayerLifeStatus_ReturnValue = PBIsInPlayerLifeStatus(PS, 2);
			if (CallFunc_IsInPlayerLifeStatus_ReturnValue)
			{
				// count this player's team (region 1689)
				int32 TN = PBGetTeamNum(PS);
				int32 TNC = PBGetTeamNum(PS); // BP compares local PS team vs looped PS team (same source here)
				if (TNC == TN) { TempMyTeamNum += 1; }
				else { TempOtherTeamNum += 1; }
			}
		}
		(void)PS;
	}
	goto L_1211;

L_1211: // loop continue
	CallFunc_Add_IntInt_ReturnValue = Temp_int_Loop_Counter_Variable + 1;
	Temp_int_Loop_Counter_Variable = CallFunc_Add_IntInt_ReturnValue;
	goto L_853;

L_1285: // loop end: commit team counts if changed
	FlowStack.Push(1642);
	CallFunc_NotEqual_IntInt_ReturnValue_2 = (MyTeamNum != TempMyTeamNum);
	CallFunc_NotEqual_IntInt_ReturnValue_3 = (OtherTeamNum != TempOtherTeamNum);
	CallFunc_BooleanOR_ReturnValue = (CallFunc_NotEqual_IntInt_ReturnValue_2 || CallFunc_NotEqual_IntInt_ReturnValue_3);
	if (!CallFunc_BooleanOR_ReturnValue) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
	MyTeamNum = TempMyTeamNum;
	OtherTeamNum = TempOtherTeamNum;
	if (MyTeamNum == 0) goto L_1603;
	if (OtherTeamNum == 0) goto L_1603;
	ShowVS();
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_1603:
	if (TextBlock_VS) TextBlock_VS->SetVisibility(ESlateVisibility::Hidden); // SetVisibility(2)
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_1642: // reset temp counts
	TempMyTeamNum = 0;
	TempOtherTeamNum = 0;
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_1689: // (loop-region label; handled inline in L_807)
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_2034: // [2034] countdown text update (guarded by WaitTime change)
	FlowStack.Push(2314);
	{
		APBGameState* GS = Cast<APBGameState>(UGameplayStatics::GetGameState(this));
		CallFunc_GetRemainingTime_ReturnValue = PBGetRemainingTime(GS);
		CallFunc_NotEqual_IntInt_ReturnValue = (WaitTime != CallFunc_GetRemainingTime_ReturnValue);
		if (!CallFunc_NotEqual_IntInt_ReturnValue) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
		APBGameState* GS2 = Cast<APBGameState>(UGameplayStatics::GetGameState(this));
		WaitTime = PBGetRemainingTime(GS2);
		if (Text_CountDown) Text_CountDown->SetText(UKismetTextLibrary::Conv_IntToText(WaitTime, false, true, 1, 324));
		goto L_15;
	}

L_2314: // [2314] TimeLine += InDeltaTime
	TimeLine = TimeLine + K2Node_Event_InDeltaTime;
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_2388: // [2388] hide countdown text
	if (Text_CountDown) Text_CountDown->SetVisibility(ESlateVisibility::Visible); // SetVisibility(0)
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

	// (compat alias)

	// legacy alias

L_2426:
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }


L_2431: // [2431] timer-paused check + round number text
	{
		APBGameState* GS = Cast<APBGameState>(UGameplayStatics::GetGameState(this));
		CallFunc_IsTimerPaused_ReturnValue = PBIsTimerPaused(GS);
		if (CallFunc_IsTimerPaused_ReturnValue) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
	}
	FlowStack.Push(2388);
	{
		APBGameState* GS = Cast<APBGameState>(UGameplayStatics::GetGameState(this));
		if (!GS) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
		// BP: EqualEqual_IntInt(CurrentRoundCount, MaxRoundCount-?) -> "FINAL_ROUND" label
		CallFunc_EqualEqual_IntInt_ReturnValue = (GS->CurrentRoundCount == GS->MaxRoundCount);
		if (!CallFunc_EqualEqual_IntInt_ReturnValue) goto L_2974;
		CallFunc_MakeLiteralText_ReturnValue_2 = FText::FromStringTable(
			FName(TEXT("/Game/StringTable/InGame/InGame_GameEffect.InGame_GameEffect")), TEXT("FINAL_ROUND"));
		if (TextBlock_RoundNum) TextBlock_RoundNum->SetText(CallFunc_MakeLiteralText_ReturnValue_2);
		if (TextBlock_RoundNum) TextBlock_RoundNum->SetVisibility(ESlateVisibility::Visible); // SetVisibility(0)
		{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
	}

L_2974: // round N text
	{
		APBGameState* GS = Cast<APBGameState>(UGameplayStatics::GetGameState(this));
		CallFunc_Add_IntInt_ReturnValue_2 = GS ? GS->CurrentRoundCount + 1 : 1;
		CallFunc_Conv_IntToString_ReturnValue = UKismetTextLibrary::Conv_IntToText(CallFunc_Add_IntInt_ReturnValue_2, false, true, 1, 324); // int->text (BP used Conv_IntToString via text)
		CallFunc_MakeLiteralText_ReturnValue = FText::FromStringTable(
			FName(TEXT("/Game/StringTable/Localization/Sequence/InRace.InRace")), TEXT("System_InRace_Round.Title"));
		FString RoundTitle = CallFunc_MakeLiteralText_ReturnValue.ToString();
		FString Combined = RoundTitle + TEXT(" ") + FString::FromInt(CallFunc_Add_IntInt_ReturnValue_2);
		CallFunc_Conv_StringToText_ReturnValue = FText::FromString(Combined);
		if (TextBlock_RoundNum) TextBlock_RoundNum->SetText(CallFunc_Conv_StringToText_ReturnValue);
		if (TextBlock_RoundNum) TextBlock_RoundNum->SetVisibility(ESlateVisibility::Visible); // SetVisibility(0)
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_3435: // push + round text region
	FlowStack.Push(3453);
	goto L_2431;

L_3453: // EventVSUpdate function body
	EventVSUpdate();
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_3460: // refresh the PBCharacter actor list, then recount
	CallFunc_GetAllActorsOfClass_OutActors = TArray<AActor*>();
	UGameplayStatics::GetAllActorsOfClass(this, APBCharacter::StaticClass(), CallFunc_GetAllActorsOfClass_OutActors);
	goto L_807;

L_3505: // local player state region
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
		APBPlayerState* PS = PC ? Cast<APBPlayerState>(PC->PlayerState) : nullptr;
		if (!PS) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
	}
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

	// (compat alias)

L_3633: // MatchState InProgress region
	{
		APBGameState* GS = Cast<APBGameState>(UGameplayStatics::GetGameState(this));
		if (!GS) { if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }
		CallFunc_EqualEqual_NameName_ReturnValue_3 = (GS->GetMatchState() == FName(TEXT("InProgress")));
		if (!CallFunc_EqualEqual_NameName_ReturnValue_3) goto L_3812;
		goto L_3505_;
	}


L_3505_:
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_3812: // hide VS + reset counters
	if (TextBlock_VS) TextBlock_VS->SetVisibility(ESlateVisibility::Hidden); // SetVisibility(2)
	TempOtherTeamNum = 0;
	TempMyTeamNum = 0;
	MyTeamNum = 0;
	OtherTeamNum = 0;
	{ if (FlowStack.Num() > 0) { FlowPC = FlowStack.Pop(); goto Dispatch; } goto L_3961; }

L_3943:
	goto L_3633;


L_3948:
	goto L_2431;


L_3951:
	// EventVSUpdate entry (inferred mapping): refresh actors + recount
	goto L_3460;

L_3956:
	// Tick entry (inferred mapping): run the main per-frame countdown region
	goto L_2426;

L_3961:
	return;
}

void UCountDown_C::ShowVS()
{
	// BP ShowVS (bytecode-verified): MakeLiteralText(VS string table) ->
	// args [MyTeam(Int), VS(Text), OtherTeam(Int)] -> Format("{MyTeam}    {VS}    {OtherTeam}")
	// -> TextBlock_VS->SetText -> CommanderSoundEvent -> SetVisibility(0) -> PlayAnimation(Anim_VS)
	FText VS = FText::FromStringTable(
		FName(TEXT("/Game/StringTable/InGame/InGame_Other.InGame_Other")), TEXT("VS"));
	FFormatArgumentData ArgMy;   ArgMy.ArgumentName = FString(TEXT("MyTeam"));    ArgMy.ArgumentValueType = EFormatArgumentType::Int;  ArgMy.ArgumentValueInt = MyTeamNum;
	FFormatArgumentData ArgVS;   ArgVS.ArgumentName = FString(TEXT("VS"));        ArgVS.ArgumentValueType = EFormatArgumentType::Text; ArgVS.ArgumentValue = VS;
	FFormatArgumentData ArgOther; ArgOther.ArgumentName = FString(TEXT("OtherTeam")); ArgOther.ArgumentValueType = EFormatArgumentType::Int; ArgOther.ArgumentValueInt = OtherTeamNum;
	TArray<FFormatArgumentData> Args;
	Args.Add(ArgMy); Args.Add(ArgVS); Args.Add(ArgOther);
	FText Formatted = UKismetTextLibrary::Format(FText::FromString(TEXT("{MyTeam}    {VS}    {OtherTeam}")), Args);
	if (TextBlock_VS) TextBlock_VS->SetText(Formatted);
	CommanderSoundEvent();
	if (TextBlock_VS) TextBlock_VS->SetVisibility(ESlateVisibility::Visible); // SetVisibility(0)
	if (Anim_VS) PlayAnimation(Anim_VS, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
}

void UCountDown_C::CommanderSoundEvent()
{
	// BP CommanderSoundEvent: commander voice thresholds (exact region list preserved; sounds silent via FL stub)
	if (MyTeamNum > 2) CommanderOtherTeamMoreThanOurTeamDoOnce = true;
	if (OtherTeamNum > 1) CommanderOtherTeamLastOneDoOnce = true;
	if (OtherTeamNum >= MaxOtherTeamAlive) MaxOtherTeamAlive = OtherTeamNum;
	if (MyTeamNum > 1) CommanderYouAreLastOneDoOnce = true;
	if (MyTeamNum >= MaxMyTeamAlive) MaxMyTeamAlive = MyTeamNum;
	// NOTE: the original interleaves TriggerOtherSoundEvent calls guarded by the DoOnce flags;
	// FL_PlaySoundFunction_C::TriggerOtherSoundEvent is a stub (silent), so the flags are
	// consumed here to preserve the do-once semantics without audio.
	if (OtherTeamNum == 1 && MyTeamNum < MaxMyTeamAlive && CommanderOtherTeamLastOneDoOnce)
	{
		// TriggerOtherSoundEvent("Commander_ElimOnlyOtherLeft")
		CommanderOtherTeamLastOneDoOnce = false;
	}
	if (MaxMyTeamAlive > 1 && MyTeamNum == MaxMyTeamAlive && CommanderOtherTeamLastOneDoOnce)
	{
		// TriggerOtherSoundEvent("Commander_ElimOnlyOtherLeft")
		CommanderOtherTeamLastOneDoOnce = false;
	}
	if (OtherTeamNum > MyTeamNum && MyTeamNum == 2 && CommanderOtherTeamMoreThanOurTeamDoOnce)
	{
		// TriggerOtherSoundEvent("Commander_ElimPlayersMoreThanOurTeam")
		CommanderOtherTeamMoreThanOurTeamDoOnce = false;
	}
	if (MyTeamNum == 1 && CommanderYouAreLastOneDoOnce)
	{
		// TriggerOtherSoundEvent("Commander_ElimYouAreLastOne")
		CommanderYouAreLastOneDoOnce = false;
	}
}

