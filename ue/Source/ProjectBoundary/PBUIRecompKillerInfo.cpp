// bp-b (task-10): K2 rewrite of BP class UMG_KillerInfo_C.
#include "PBUIRecompKillerInfo.h"
#include "Misc/CoreMisc.h"   // IsRunningCommandlet (port: no Slate renderer in commandlet)

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UUMG_KillerInfo_C::K2_RefreshKillerInfo()
{
	// BP K2_RefreshKillerInfo -> ExecuteUbergraph_UMG_KillerInfo(197) -> jump 10
	ExecuteUbergraph_UMG_KillerInfo(197);
}

void UUMG_KillerInfo_C::ExecuteUbergraph_UMG_KillerInfo(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
	case 197:
		// K2 [10]: SetBrushFromSoftTexture(PlayerDogTag, false) / (PlayerCard, false); 2 SetText
		if (Image_DogTag && !IsRunningCommandlet()) Image_DogTag->SetBrushFromSoftTexture(PlayerDogTag, false);
		if (Image_Card && !IsRunningCommandlet()) Image_Card->SetBrushFromSoftTexture(PlayerCard, false);
		if (TextBlock_Level) TextBlock_Level->SetText(PlayerLevelText);
		if (TextBlock_PlayerName) TextBlock_PlayerName->SetText(KillerName);
		break;
	default:
		break;
	}
}
