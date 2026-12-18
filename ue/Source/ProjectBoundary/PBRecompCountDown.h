// E-stage port of BP class CountDown_C (from K2 rewrite / SDK type map).
// Replaces the empty stub in PBRecompStubs.h (removed there).
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompCountDown.generated.h"

class UWidgetAnimation;
class UTextBlock;
class APBCharacter;

UCLASS()
class UCountDown_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// BP animations
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* NewAnimation = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Anim_VS = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* TextOpacity = nullptr;

	// BP sub-widgets
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Text_CountDown = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBlock_RoundNum = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextBlock_VS = nullptr;

	// BP members / persistent frame vars
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float WaitTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimeLine = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MyTeamNum = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 OtherTeamNum = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 TempMyTeamNum = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 TempOtherTeamNum = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxMyTeamAlive = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxOtherTeamAlive = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CommanderOtherTeamMoreThanOurTeamDoOnce = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CommanderOtherTeamLastOneDoOnce = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CommanderYouAreLastOneDoOnce = false;

	// latent loop storage (BP GetAllActorsOfClass loop over PBCharacter)
	TArray<AActor*> CallFunc_GetAllActorsOfClass_OutActors;
	AActor* CallFunc_Array_Get_Item = nullptr;

	FGeometry K2Node_Event_MyGeometry;
	float K2Node_Event_InDeltaTime = 0.0f;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void ExecuteUbergraph_CountDown(int32 EntryPoint);
	void EventVSUpdate();
	void ShowVS();
	void CommanderSoundEvent();
};
