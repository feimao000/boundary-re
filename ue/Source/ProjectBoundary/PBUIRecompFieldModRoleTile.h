// bp-b (task-10): K2 rewrite of BP class UMG_FieldModRoleTile_C
// (reliable asset: work/unpack_ui5/.../UI/InGameWidget/FieldMod/Utility/UMG_FieldModRoleTile.uasset).
// K2 ubergraph [10]:
//   Image_RoleIcon->SetBrushFromSoftTexture(CurrentRoleIcon, true);
//   Text_PurchasePoint->SetText(RoleCurrentQuotaText);
//   Text_RoleName->SetText(CurrentRoleName);
//   Text_MaxQuota->SetText(RoleMaxQuotaText);
//   if (RoleMaxQuota == RoleCurrentQuota) Text_PurchasePoint tint = (0.023153,0.088656,0.246201,1)
//   else                                   Text_PurchasePoint tint = (1,1,1,1)
// K2_SetRoleTileInfo -> ExecuteUbergraph(10).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompFieldModRoleTile.generated.h"

class UImage;
class UTextBlock;
class UTexture2D;

UCLASS()
class UUMG_FieldModRoleTile_C : public UPBFieldModRoleInfoWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_RoleIcon = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_PriceIcon = nullptr;

	// NOTE: CurrentRoleIcon (TSoftObjectPtr<UTexture2D>), RoleCurrentQuota and RoleMaxQuota are
	// inherited from the native base UPBFieldModRoleInfoWidget (PBGenerated.h) - not redeclared here.

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText CurrentRoleName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText RoleCurrentQuotaText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText RoleMaxQuotaText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Text_PurchasePoint = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Text_RoleName = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Text_MaxQuota = nullptr;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_SetRoleTileInfo();

	void ExecuteUbergraph_UMG_FieldModRoleTile(int32 EntryPoint);
};
