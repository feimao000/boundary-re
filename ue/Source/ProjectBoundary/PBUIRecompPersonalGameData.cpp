// bp-b (task-10): K2 rewrite of BP class UMG_PersonalGameData_C.
#include "PBUIRecompPersonalGameData.h"

#include "Components/TextBlock.h"

void UUMG_PersonalGameData_C::K2_SetPlayerGameData()
{
	// BP K2_SetPlayerGameData -> ExecuteUbergraph_UMG_PersonalGameData(15)
	ExecuteUbergraph_UMG_PersonalGameData(15);
}

void UUMG_PersonalGameData_C::ExecuteUbergraph_UMG_PersonalGameData(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 15:
		// The BP uses PushExecutionFlow(622) -> Push(459) -> Push(242) and pops through the three groups;
		// all three groups always run, so the net effect is the 11 assignments below.
		// group 1
		if (ScoreText) ScoreText->SetText(PersonalDataUI.ScoreText);
		if (KillsText) KillsText->SetText(PersonalDataUI.KillText);
		if (DeathsText) DeathsText->SetText(PersonalDataUI.DeathText);
		if (AssistsText) AssistsText->SetText(PersonalDataUI.AssistText);
		// L_242 group 2
		if (HeadShotText) HeadShotText->SetText(PersonalDataUI.HeadShotText);
		if (LKText) LKText->SetText(PersonalDataUI.LongestKillText);
		if (ACCText) ACCText->SetText(PersonalDataUI.AccuracyText);
		if (AKDText) AKDText->SetText(PersonalDataUI.AVGKillDistanceText);
		// L_459 group 3
		if (SPMText) SPMText->SetText(PersonalDataUI.ScorePerMinText);
		if (KSText) KSText->SetText(PersonalDataUI.KillStreakText);
		if (KDText) KDText->SetText(PersonalDataUI.KDText);
		break;
	default:
		break;
	}
}
