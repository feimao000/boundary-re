// bp-b (task-10): K2 rewrite of BP class UMG_Widget_Text_C
// (reliable asset: work/unpack_ui5/.../UI/Styles/Widgets/Text/UMG_Widget_Text.uasset).
// BP class has NO ubergraph: three scripted UFunctions (SetText / Hover / Unhover).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompWidgetText.generated.h"

class UWidgetAnimation;
class UCommonTextBlock;

UCLASS()
class UUMG_Widget_Text_C : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Anim_OnHover = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* CommonTextBlock_ItemName = nullptr;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetText(const FText& InText);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Hover();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Unhover();
};
