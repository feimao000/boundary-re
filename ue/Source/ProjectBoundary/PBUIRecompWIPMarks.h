// bp-b (task-10): K2 rewrite of the "WIP mark" placeholder widgets
// (reliable assets: work/unpack_ui5/.../UI/Styles/WIPMark_A.uasset, WIPMark_B.uasset).
// K2:
//   WIPMark_A: Construct -> 53 -> jump 10: CanvasPenel_LabelFrench_Text->SetVisibility(0 = Visible); goto 58
//   WIPMark_B: Construct -> 10: return (empty ubergraph; its image/text are static)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompWIPMarks.generated.h"

class UImage;
class UTextBlock;

UCLASS()
class UWIPMark_A_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* CanvasPenel_LabelFrench_Text = nullptr;

	virtual void NativeConstruct() override;
	void ExecuteUbergraph_WIPMark_A(int32 EntryPoint);
};

UCLASS()
class UWIPMark_B_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UImage* Image_LabelFrench_Main = nullptr;

	virtual void NativeConstruct() override;
	void ExecuteUbergraph_WIPMark_B(int32 EntryPoint);
};
