// bp-b (task-10): K2 rewrite of BP class UMG_TopTeamScore_C.
#include "PBUIRecompTopTeamScore.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Materials/MaterialInterface.h"
#include "Misc/CoreMisc.h"   // IsRunningCommandlet

void UUMG_TopTeamScore_C::K2_SetTeamScore()
{
	// BP K2_SetTeamScore -> ExecuteUbergraph_UMG_TopTeamScore(10)
	ExecuteUbergraph_UMG_TopTeamScore(10);
}

void UUMG_TopTeamScore_C::ExecuteUbergraph_UMG_TopTeamScore(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		if (TeamScore) TeamScore->SetText(TeamInfoUI.TeamScoreText);
		if (TeamInfoUI.bIsMyTeam)
		{
			// K2 MakeStruct SlateColor {SpecifiedColor=(0.2,0.578947,1.0,1), ColorUseRule=0}
			if (TeamScore) TeamScore->SetColorAndOpacity(FSlateColor(FLinearColor(0.2f, 0.578947f, 1.0f, 1.0f)));
			// PORT ADAPTATION: SetBrushFromMaterial AVs in commandlet+FSlateApplication::Create (no renderer);
			// real game always has a renderer, so behavior is unchanged there.
			if (TeamBG && Inst_NormalHUD_CampGradual_Ally && !IsRunningCommandlet()) TeamBG->SetBrushFromMaterial(Inst_NormalHUD_CampGradual_Ally);
		}
		else
		{
			// K2 MakeStruct SlateColor {SpecifiedColor=(1.0,0.105263,0.0,1), ColorUseRule=0}
			if (TeamScore) TeamScore->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.105263f, 0.0f, 1.0f)));
			if (TeamBG && Inst_NormalHUD_CampGradual_Enemy && !IsRunningCommandlet()) TeamBG->SetBrushFromMaterial(Inst_NormalHUD_CampGradual_Enemy);
		}
		break;
	default:
		break;
	}
}
