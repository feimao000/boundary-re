// bp-b (task-10): K2 rewrite of UMG_SinglePlayerSettle_C / UMG_MVPPlayerInfo_C (scripted UFunctions).
// K2 UMG_SinglePlayerSettle::SetPlayerInfo:
//   Score      -> Conv_IntToText(InScore, false, false, 1, 324)      (bUseGrouping=false)
//   kill       -> Conv_IntToText(InKill,  false, true,  1, 324)
//   death      -> Conv_IntToText(InDeath, false, true,  1, 324)
//   Assist     -> Conv_IntToText(InAssist,false, true,  1, 324)
//   PlayerName -> Conv_StringToText(InPlayerName)
// K2 UMG_MVPPlayerInfo::SetPlayerInfo:
//   PlayerName -> Conv_StringToText(InPlayerMatchInfo.PlayerName)
//   KillNumber -> Conv_IntToText(InPlayerMatchInfo.Kill, false, true, 1, 324)
//   MVPTitle   -> IsMVP ? NSLOCTEXT("ns","DE91BBC944F4CCAC1B9F0A8368C84CC5","MVP")
//                       : NSLOCTEXT("ns","AA579CE14E65FF767CA7F2B294846ABF","SVP")
#include "PBUIRecompSettleWidgets.h"

#include "Components/TextBlock.h"
#include "Kismet/KismetTextLibrary.h"

void UUMG_SinglePlayerSettle_C::SetPlayerInfo(const FString& InPlayerName, int32 InScore, int32 InKill, int32 InDeath, int32 InAssist)
{
	if (Score) Score->SetText(UKismetTextLibrary::Conv_IntToText(InScore, false, false, 1, 324));
	if (kill) kill->SetText(UKismetTextLibrary::Conv_IntToText(InKill, false, true, 1, 324));
	if (death) death->SetText(UKismetTextLibrary::Conv_IntToText(InDeath, false, true, 1, 324));
	if (Assist) Assist->SetText(UKismetTextLibrary::Conv_IntToText(InAssist, false, true, 1, 324));
	if (PlayerName) PlayerName->SetText(UKismetTextLibrary::Conv_StringToText(InPlayerName));
}

void UUMG_MVPPlayerInfo_C::SetPlayerInfo(const FPlayerMatchResultInfo& InPlayerMatchInfo, bool IsMVP)
{
	if (PlayerName) PlayerName->SetText(UKismetTextLibrary::Conv_StringToText(InPlayerMatchInfo.PlayerName));
	if (KillNumber) KillNumber->SetText(UKismetTextLibrary::Conv_IntToText(InPlayerMatchInfo.Kill, false, true, 1, 324));
	if (MVPTitle)
	{
		MVPTitle->SetText(IsMVP
			? NSLOCTEXT("ns", "DE91BBC944F4CCAC1B9F0A8368C84CC5", "MVP")
			: NSLOCTEXT("ns", "AA579CE14E65FF767CA7F2B294846ABF", "SVP"));
	}
}
