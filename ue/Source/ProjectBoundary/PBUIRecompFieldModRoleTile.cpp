// bp-b (task-10): K2 rewrite of BP class UMG_FieldModRoleTile_C.
#include "PBUIRecompFieldModRoleTile.h"
#include "Misc/CoreMisc.h"   // IsRunningCommandlet (port: no Slate renderer in commandlet)

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"

void UUMG_FieldModRoleTile_C::K2_SetRoleTileInfo()
{
	// BP K2_SetRoleTileInfo -> ExecuteUbergraph_UMG_FieldModRoleTile(10)
	ExecuteUbergraph_UMG_FieldModRoleTile(10);
}

void UUMG_FieldModRoleTile_C::ExecuteUbergraph_UMG_FieldModRoleTile(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		// K2 [10]: SetBrushFromSoftTexture(CurrentRoleIcon, true)   (BP passes its UTexture2D* member to the soft-texture node)
		if (Image_RoleIcon && !IsRunningCommandlet()) Image_RoleIcon->SetBrushFromSoftTexture(CurrentRoleIcon, true);
		if (Text_PurchasePoint) Text_PurchasePoint->SetText(RoleCurrentQuotaText);
		if (Text_RoleName) Text_RoleName->SetText(CurrentRoleName);
		if (Text_MaxQuota) Text_MaxQuota->SetText(RoleMaxQuotaText);
		if (RoleMaxQuota == RoleCurrentQuota)
		{
			// K2 MakeStruct SlateColor {SpecifiedColor=(0.023153,0.088656,0.246201,1), ColorUseRule=0}
			if (Text_PurchasePoint) Text_PurchasePoint->SetColorAndOpacity(FSlateColor(FLinearColor(0.023153f, 0.088656f, 0.246201f, 1.0f)));
		}
		else
		{
			// K2 MakeStruct SlateColor {SpecifiedColor=(1,1,1,1), ColorUseRule=0}
			if (Text_PurchasePoint) Text_PurchasePoint->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f)));
		}
		break;
	default:
		break;
	}
}
