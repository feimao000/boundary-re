// E-stage port of BP class BlackFader_C (from K2 rewrite / SDK type map).
// Replaces the empty stub in PBRecompStubs.h (removed there).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompBlackFader.generated.h"

class UBackgroundBlur;
class UBorder;
class UCanvasPanel;
class UWidgetAnimation;

UCLASS()
class UBlackFader_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBackgroundBlur* BackgroundBlur = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBorder* Border_bg = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCanvasPanel* CanvasPanel = nullptr;

	// BP sub-object animations (compiled inside the widget BP). Null until wired to animation data.
	UPROPERTY(Transient)
	UWidgetAnimation* FadeIn = nullptr;

	UPROPERTY(Transient)
	UWidgetAnimation* FadeOut = nullptr;

	// BP custom-event dispatcher FadeOutShowDispatcher (TMulticastInlineDelegate<void()>; FScriptDelegate
	// is the port approximation). r41: APBGameStateMenu_BP_C::FaderWidgetShow Clear()s it -- the
	// E-stage TODO "expose once a subscriber exists" lands here.
	TArray<FScriptDelegate> FadeOutShowDispatcher;

	// BP events -> native virtual hooks
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// bound by the ubergraph to the FadeOut animation's "finished" event (must be a UFUNCTION for BindUFunction)
	UFUNCTION(BlueprintCallable, Category="PBRecomp")
	void CustomEvent_1();

	void ExecuteUbergraph_BlackFader(int32 EntryPoint);
	void CustomEvent_0();
	void Fade(float PlaybackSpeed);
	void Fade_Out_Show_Func();
	void Fade_In();
	void Fade_Out();
};
