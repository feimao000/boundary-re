// bp-b (task-10): K2 rewrite of BP class TitleScreen_C
// (reliable asset: bp-a pak_extract -> Benchmark/Props/TitleScreen.uasset; parent=UserWidget).
// K2 ubergraph: L_10: PlayAnimation(Title, 0.0f, 1, Forward, 1.0f, false); goto 67.
// Construct -> ExecuteUbergraph_TitleScreen(62) -> jump 10.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompTitleScreen.generated.h"

class UWidgetAnimation;

UCLASS()
class UTitleScreen_C : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Title = nullptr;

	virtual void NativeConstruct() override;
	void ExecuteUbergraph_TitleScreen(int32 EntryPoint);
};
