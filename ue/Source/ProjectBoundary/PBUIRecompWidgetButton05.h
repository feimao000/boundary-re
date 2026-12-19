// bp-b (task-10): K2 rewrite of BP class UMG_Widget_Button05_C
// (reliable asset: work/unpack_ui5/.../UI/Styles/Widgets/Button/UMG_Widget_Button05.uasset).
// K2:
//   Hover()   : PlayAnimationForward(Anim_OnHover, 1.0f, false)
//   Unhover() : PlayAnimationReverse(Anim_OnHover, 1.0f, false)
//   Select()/Unselect(): empty bodies
//   Destruct -> ExecuteUbergraph(50) -> [50] goto 10: PlayAnimationReverse(Anim_OnHover, 1.0f, true)
// Event dispatchers Hovered / UnHovered exist on the BP class (Broadcast is not in this class's script).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompWidgetButton05.generated.h"

class UWidgetAnimation;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FHovered__DelegateSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FUnHovered__DelegateSignature);

UCLASS()
class UUMG_Widget_Button05_C : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Anim_OnHover = nullptr;

	UPROPERTY(BlueprintAssignable, Category = "PBRecomp")
	FHovered__DelegateSignature Hovered;

	UPROPERTY(BlueprintAssignable, Category = "PBRecomp")
	FUnHovered__DelegateSignature UnHovered;

	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Hover();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Unhover();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Select();

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void Unselect();

	void ExecuteUbergraph_UMG_Widget_Button05(int32 EntryPoint);
};
