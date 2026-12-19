// bp-b (task-10): K2 rewrite of BP class UMG_Widget_MenuTitleSub_C
// (reliable asset: work/unpack_ui5/.../UI/Menu_V2/Widgets/1_Currency_Board/UMG_Widget_MenuTitleSub.uasset).
// K2 ubergraph: [10] FText U := TextToUpper(MainTitle); Text_MainTitle->SetText(U); return.
// PreConstruct -> 10; SetInfo(InTitle): MainTitle := InTitle then the same upper-cased SetText.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompMenuTitleSub.generated.h"

class UTextBlock;

UCLASS()
class UUMG_Widget_MenuTitleSub_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText MainTitle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* Text_MainTitle = nullptr;

	// BP persistent frame var (PreConstruct event)
	bool K2Node_Event_IsDesignTime = false;

	virtual void NativePreConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void SetInfo(const FText& InTitle);

	void ExecuteUbergraph_UMG_Widget_MenuTitleSub(int32 EntryPoint);
};
