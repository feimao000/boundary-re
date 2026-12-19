// bp-b (task-10): K2 rewrite of the CapFlag HUD message widgets.
// Assets (reliably extracted, work/unpack_ui5/ProjectBoundary/Content/UI/InGameWidget/CapFlag/):
//   UMG_CapWarningMessage, UMG_EnemyTeamCapFlagMessage, UMG_MyTeamCapFlagMessage, UMG_NormalFlagMessage.
// All four derive from native UPBMessageBaseWidget. K2 ubergraph entry map:
//   Construct -> 50; UMG_CapWarningMessage::K2_PendingDesctruct -> 135.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompCapFlagMessages.generated.h"

class UWidgetAnimation;
class UCommonTextBlock;

UCLASS()
class UUMG_EnemyTeamCapFlagMessage_C : public UPBMessageBaseWidget
{
	GENERATED_BODY()

public:
	// BP animation + persistent message text
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Display = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText MessageText;

	// BP sub-widget (spelling as authored in the asset: "MEssage")
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_MEssage = nullptr;

	virtual void NativeConstruct() override;
	void ExecuteUbergraph_UMG_EnemyTeamCapFlagMessage(int32 EntryPoint);
};

UCLASS()
class UUMG_MyTeamCapFlagMessage_C : public UPBMessageBaseWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Display = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText MessageText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_Message = nullptr;

	virtual void NativeConstruct() override;
	void ExecuteUbergraph_UMG_MyTeamCapFlagMessage(int32 EntryPoint);
};

UCLASS()
class UUMG_NormalFlagMessage_C : public UPBMessageBaseWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Display = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText MessageText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_Message = nullptr;

	virtual void NativeConstruct() override;
	void ExecuteUbergraph_UMG_NormalFlagMessage(int32 EntryPoint);
};

UCLASS()
class UUMG_CapWarningMessage_C : public UPBMessageBaseWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetAnimation* Display = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText MessageText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCommonTextBlock* TextBlock_Message = nullptr;

	virtual void NativeConstruct() override;
	void ExecuteUbergraph_UMG_CapWarningMessage(int32 EntryPoint);

	// BP custom function (K2 ubergraph entry 135): replay the message animation without re-setting the text.
	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void K2_PendingDesctruct();
};
