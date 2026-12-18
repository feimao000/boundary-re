// E-stage port of BP class UMG_STD_Text_C (from K2 rewrite / SDK type map).
#include "PBRecompUMGSTDText.h"

#include "Components/RetainerBox.h"
#include "Components/TextBlock.h"
#include "Kismet/KismetTextLibrary.h"

void UUMG_STD_Text_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	// BP PreConstruct -> ExecuteUbergraph_UMG_STD_Text(10)
	ExecuteUbergraph_UMG_STD_Text(10);
}

void UUMG_STD_Text_C::ExecuteUbergraph_UMG_STD_Text(int32 EntryPoint)
{
	// single entry (10, from PreConstruct): apply the current style state to the sub-widgets
	UpdateFont(InFontInfo, TextJustify);
	UpdateText(TextContent, FX_ForceUpperCase);
	if (RetainerText)
	{
		RetainerText->SetRetainRendering(FX_RenderAsLabelWithHollowText);
		RetainerText->SetEffectMaterial(HollowLableMat);
	}
	UpdateShadow(ShadowOffset, ShadowColor);
}

void UUMG_STD_Text_C::UpdateFont(const FSlateFontInfo& InFontInfo_0, TEnumAsByte<ETextJustify::Type> Justification)
{
	if (TextMain)
	{
		TextMain->SetFont(InFontInfo_0);
		TextMain->SetJustification(Justification);
	}
}

void UUMG_STD_Text_C::UpdateText(const FText& InText, bool ForceUpperCase)
{
	// BP: TextContent = ForceUpperCase ? TextToUpper(InText) : InText; TextMain->SetText(TextContent)
	if (ForceUpperCase)
	{
		TextContent = UKismetTextLibrary::TextToUpper(InText);
	}
	else
	{
		TextContent = InText;
	}
	if (TextMain)
	{
		TextMain->SetText(TextContent);
	}
}

void UUMG_STD_Text_C::UpdateShadow(const FVector2D& InShadowOffset, const FLinearColor& InShadowColorAndOpacity)
{
	if (TextMain)
	{
		TextMain->SetShadowOffset(InShadowOffset);
		TextMain->SetShadowColorAndOpacity(InShadowColorAndOpacity);
	}
}
