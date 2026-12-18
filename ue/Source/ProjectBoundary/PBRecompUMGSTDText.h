// E-stage port of BP class UMG_STD_Text_C (from K2 rewrite / SDK type map).
// Replaces the previous minimal stub with the real reconstructed behavior.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompUMGSTDText.generated.h"

class URetainerBox;
class UTextBlock;
class UMaterialInterface;

UCLASS()
class UUMG_STD_Text_C : public UPBUserWidget
{
	GENERATED_BODY()

public:
	// BP sub-widgets (compiled inside the widget BP; null until wired to a widget tree)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	URetainerBox* RetainerText = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTextBlock* TextMain = nullptr;

	// BP members (defaults from the BP class layout)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText TextContent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool FX_ForceUpperCase = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSlateFontInfo InFontInfo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool FX_RenderAsLabelWithHollowText = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* HollowLableMat = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TEnumAsByte<ETextJustify::Type> TextJustify = ETextJustify::Left;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D ShadowOffset = FVector2D::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor ShadowColor = FLinearColor::Black;

	virtual void NativePreConstruct() override;

	void ExecuteUbergraph_UMG_STD_Text(int32 EntryPoint);
	void UpdateFont(const FSlateFontInfo& InFontInfo_0, TEnumAsByte<ETextJustify::Type> Justification);
	void UpdateText(const FText& InText, bool ForceUpperCase);
	void UpdateShadow(const FVector2D& InShadowOffset, const FLinearColor& InShadowColorAndOpacity);
};
