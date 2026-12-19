// bp-b (task-10): K2 rewrite of BP class UMG_WaterMarkGroup_C.
#include "PBUIRecompWaterMarkGroup.h"

#include "Components/TextBlock.h"

void UUMG_WaterMarkGroup_C::SetContent()
{
	// K2: three SetText calls
	if (Text_PlayerID_3) Text_PlayerID_3->SetText(PlayerID);
	if (SteamTextID) SteamTextID->SetText(SteamID);
	if (Version_3) Version_3->SetText(Version);
}
