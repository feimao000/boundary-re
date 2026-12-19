// bp-b (task-10): K2 rewrite of BP class UMG_Widget_ItemQuota_C.
#include "PBUIRecompItemQuota.h"

#include "CommonTextBlock.h"

void UUMG_Widget_ItemQuota_C::K2_RefreshWidget()
{
	// BP K2_RefreshWidget -> ExecuteUbergraph_UMG_Widget_ItemQuota(10)
	ExecuteUbergraph_UMG_Widget_ItemQuota(10);
}

void UUMG_Widget_ItemQuota_C::ExecuteUbergraph_UMG_Widget_ItemQuota(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		if (CommonTextBlock_Quota)
		{
			CommonTextBlock_Quota->SetText(ItemQuotaText);
		}
		break;
	default:
		break;
	}
}
