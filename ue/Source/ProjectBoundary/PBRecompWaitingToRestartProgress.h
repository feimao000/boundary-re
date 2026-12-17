// E-stage port of BP class WaitingToRestartProgress (from K2 rewrite / SDK type map).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompWaitingToRestartProgress.generated.h"

class UTextBlock;
class UImage;

UCLASS()
class UWaitingToRestartProgress_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UWaitingToRestartProgress_C();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* CountDownText = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* ProgressBar = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TheTimeOfWaitToRestart = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float InitTheTimeOfWaitToRestart = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 DestTime = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RemainingTime = 0;

	// BP persistent frame vars
	FGeometry K2Node_Event_MyGeometry;
	float K2Node_Event_InDeltaTime = 0.0f;

	// BP events Construct / Tick -> native virtual hooks
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void ExecuteUbergraph_WaitingToRestartProgress(int32 EntryPoint);
};
