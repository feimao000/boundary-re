// bp-b (task-10): K2 rewrite of BP class UMG_Widget_ItemQuota_C
// (reliable asset: work/unpack_ui5/.../UI/Menu/CustomizeSystem/Widgets/UMG_Widget_ItemQuota.uasset).
// K2 ubergraph [10]: CommonTextBlock_Quota->SetText(ItemQuotaText); return.
// K2_RefreshWidget -> ExecuteUbergraph(10).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompItemQuota.generated.h"

class UCommonTextBlock;

UCLASS()
class UUMG_Widget_ItemQuota_C : public UPBItemQuotaWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* CommonTextBlock_Quota = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText ItemQuotaText;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_RefreshWidget();

	void ExecuteUbergraph_UMG_Widget_ItemQuota(int32 EntryPoint);
};
