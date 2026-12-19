// bp-b (task-10): K2 rewrite of BP class UMG_Widget_CharacterQuota_C.
#include "PBUIRecompWidgetCharacterQuota.h"

#include "Components/TextBlock.h"
#include "PBUIRecompWidgetProgressBar.h"

void UUMG_Widget_CharacterQuota_C::K2_RefreshWidget()
{
	// BP K2_RefreshWidget -> ExecuteUbergraph_UMG_Widget_CharacterQuota(10)
	ExecuteUbergraph_UMG_Widget_CharacterQuota(10);
}

void UUMG_Widget_CharacterQuota_C::ExecuteUbergraph_UMG_Widget_CharacterQuota(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		if (TextBlock_MaxQuota) TextBlock_MaxQuota->SetText(CharacterOwnedQuotaText);
		if (TextBlock_CurrentQuota) TextBlock_CurrentQuota->SetText(CharacterUsedQuotaText);
		// K2: Setup(CharacterOwnedQuota, CharacterUsedQuota)  (max, current)
		if (UMG_Widget_ProgressBar) UMG_Widget_ProgressBar->Setup(CharacterOwnedQuota, CharacterUsedQuota);
		break;
	default:
		break;
	}
}
