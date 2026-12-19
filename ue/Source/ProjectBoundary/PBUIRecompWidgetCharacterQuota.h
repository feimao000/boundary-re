// bp-b (task-10): K2 rewrite of BP class UMG_Widget_CharacterQuota_C
// (reliable asset: work/unpack_ui5/.../UI/Menu/CustomizeSystem/Widgets/UMG_Widget_CharacterQuota.uasset).
// K2 ubergraph [10]:
//   TextBlock_MaxQuota->SetText(CharacterOwnedQuotaText);
//   TextBlock_CurrentQuota->SetText(CharacterUsedQuotaText);
//   UMG_Widget_ProgressBar->Setup(CharacterOwnedQuota, CharacterUsedQuota);
// K2_RefreshWidget -> ExecuteUbergraph(10).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompWidgetCharacterQuota.generated.h"

class UTextBlock;
class UUMG_Widget_ProgressBar_C;

UCLASS()
class UUMG_Widget_CharacterQuota_C : public UPBCharacterQuotaWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBlock_MaxQuota = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBlock_CurrentQuota = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_Widget_ProgressBar_C* UMG_Widget_ProgressBar = nullptr;

	// NOTE: CharacterOwnedQuota / CharacterUsedQuota (int32) are inherited from the native base
	// UPBCharacterQuotaWidget (PBGenerated.h) - not redeclared here.

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText CharacterOwnedQuotaText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText CharacterUsedQuotaText;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_RefreshWidget();

	void ExecuteUbergraph_UMG_Widget_CharacterQuota(int32 EntryPoint);
};
