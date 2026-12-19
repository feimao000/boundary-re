// bp-b (task-10): K2 rewrite of BP class UMG_CharacterDescriptionItem_C
// (reliable asset: work/unpack_ui5/.../UI/Menu_V2/Widgets/InGameOption/Item/UMG_CharacterDescriptionItem.uasset).
// K2:
//   PreConstruct -> 10: BreakVector2D(WidgetSize, X, Y); SizeBox_1->SetWidthOverride(X); SetHeightOverride(Y)
//   RefreshDescription(InTitle, InDescription):
//       Text_Title->UpdateText(InTitle, false); Text_Description->UpdateText(InDescription, false)
//       (Text_Title / Text_Description are UMG_STD_Text_C widgets - already ported in PBRecompUMGSTDText.h)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompCharacterDescriptionItem.generated.h"

class USizeBox;
class UUMG_STD_Text_C;

UCLASS()
class UUMG_CharacterDescriptionItem_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USizeBox* SizeBox_1 = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D WidgetSize = FVector2D::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_STD_Text_C* Text_Title = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UUMG_STD_Text_C* Text_Description = nullptr;

	bool K2Node_Event_IsDesignTime = false;

	virtual void NativePreConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "PBRecomp")
	void RefreshDescription(const FText& InTitle, const FText& InDescription);

	void ExecuteUbergraph_UMG_CharacterDescriptionItem(int32 EntryPoint);
};
