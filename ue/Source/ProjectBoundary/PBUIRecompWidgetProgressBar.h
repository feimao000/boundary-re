// bp-b (task-10): K2 rewrite of BP class UMG_Widget_ProgressBar_C
// (reliable asset: work/unpack_ui5/.../UI/Styles/Widgets/UMG_Widget_ProgressBar.uasset).
// Segmented progress bar: RefreshBlock() builds MaxValue UMG_Widget_ProgressBlock_C children in
// HorizontalBox_Bar (when CurrentMaxValue != MaxValue) and colours them by state:
//   Selected:    1..min(Preview,Current)
//   PreviewPlus: min+1..max when CurrentValue - PreviewValue < 0
//   PreviewMinus: min+1..max when CurrentValue - PreviewValue >= 0
//   Unselected:  max+1..CurrentMaxValue
// K2 Setup(MaxValue, CurrentValue) -> PreviewValue=CurrentValue; RefreshBlock()
// K2 SetPreviewValue(InValue); ComfirmPreviewValue(): CurrentValue=PreviewValue; RefreshBlock()
// PreConstruct -> 29 -> 10: RefreshBlock().
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompWidgetProgressBar.generated.h"

class UHorizontalBox;
class UUMG_Widget_ProgressBlock_C;

UCLASS()
class UUMG_Widget_ProgressBar_C : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHorizontalBox* HorizontalBox_Bar = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UUMG_Widget_ProgressBlock_C*> BlockList;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxValue = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentValue = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 PreviewValue = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentMaxValue = 0;

	virtual void NativePreConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Setup(int32 InMaxValue, int32 InCurrentValue);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetPreviewValue(int32 InValue);

	// BP spelling kept ("Comfirm")
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void ComfirmPreviewValue();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RefreshBlock();

	void ExecuteUbergraph_UMG_Widget_ProgressBar(int32 EntryPoint);
};
