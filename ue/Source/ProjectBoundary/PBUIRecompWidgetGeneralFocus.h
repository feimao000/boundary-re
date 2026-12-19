// bp-b (task-10): K2 rewrite of BP class UMG_Widget_GeneralFocus_C
// (reliable asset: work/unpack_ui5/.../UI/Menu_V2/Widgets/UMG_Widget_GeneralFocus.uasset).
// BP class has NO ubergraph: two scripted UFunctions (Focus / Unfocus) that drive FocusOn animation
// and swap visibility between HitTestInvisible (3) and Collapsed (1).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompWidgetGeneralFocus.generated.h"

class UWidgetAnimation;

UCLASS()
class UUMG_Widget_GeneralFocus_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* FocusOn = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float InPlaySpeed = 1.0f;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Focus();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Unfocus();
};
