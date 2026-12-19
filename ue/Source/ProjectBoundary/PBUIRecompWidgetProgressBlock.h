// bp-b (task-10): K2 rewrite of BP class UMG_Widget_ProgressBlock_C
// (reliable asset: work/unpack_ui5/.../UI/Styles/Widgets/UMG_Widget_ProgressBlock.uasset).
// BP class has NO ubergraph: four scripted UFunctions that tint Image_Block with one of four
// FLinearColor states.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompWidgetProgressBlock.generated.h"

class UImage;

UCLASS()
class UUMG_Widget_ProgressBlock_C : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_Block = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor PreviewMinusColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor PreviewPlusColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SelectedColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor UnselectedColor = FLinearColor::White;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void PreviewMinus();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void PreviewPlus();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Selected();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Unselected();
};
