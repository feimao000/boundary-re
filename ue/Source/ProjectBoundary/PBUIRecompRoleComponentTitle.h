// bp-b (task-10): K2 rewrite of BP class UMG_RoleComponentTitle_C
// (reliable asset: work/unpack_ui5/.../UI/MainMenu/Armory/CustomizeComponents/UMG_RoleComponentTitle.uasset).
// K2 ubergraph:
//   [10]  FlashOn:  if On: PlayAnimation(Flash, 0, 0 loops, Forward, 1, false)
//                   else:  PlayAnimation(Flash, 0, 1, Forward, 1, true)
//   [128] PreConstruct: HANDHELDText->SetText(TitleText)
//   [178] TintOn:   if On: PlayAnimation(Tint, 0, 1, Forward, 1, false)
//                   else:  PlayAnimation(Tint, 0, 1, Reverse, 1, false)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompRoleComponentTitle.generated.h"

class UWidgetAnimation;
class UTextBlock;

UCLASS()
class UUMG_RoleComponentTitle_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Flash = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Tint = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* HANDHELDText = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText TitleText;

	// BP persistent frame vars (custom events On / On_2 + PreConstruct IsDesignTime)
	bool K2Node_CustomEvent_On = false;
	bool K2Node_CustomEvent_On_2 = false;
	bool K2Node_Event_IsDesignTime = false;

	virtual void NativePreConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void FlashOn(bool On);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void TintOn(bool On);

	void ExecuteUbergraph_UMG_RoleComponentTitle(int32 EntryPoint);
};
