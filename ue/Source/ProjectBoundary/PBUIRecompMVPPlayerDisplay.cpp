// bp-b (task-10): K2 rewrite of BP class UMG_MVPPlayerDisplay_C.
#include "PBUIRecompMVPPlayerDisplay.h"

#include "PBUIRecompSettleWidgets.h"

void UUMG_MVPPlayerDisplay_C::K2_SetMVPPlayerInfo()
{
	// BP K2_SetMVPPlayerInfo -> ExecuteUbergraph_UMG_MVPPlayerDisplay(10)
	ExecuteUbergraph_UMG_MVPPlayerDisplay(10);
}

void UUMG_MVPPlayerDisplay_C::ExecuteUbergraph_UMG_MVPPlayerDisplay(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		// K2 [10]: MVPPlayerInfo->SetPlayerInfo(MVPInfo, true); SVPPlayerInfo->SetPlayerInfo(SVPInfo, false)
		if (MVPPlayerInfo) MVPPlayerInfo->SetPlayerInfo(MVPInfo, true);
		if (SVPPlayerInfo) SVPPlayerInfo->SetPlayerInfo(SVPInfo, false);
		break;
	default:
		break;
	}
}
