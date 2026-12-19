// bp-b (task-10): K2 rewrite of BP class UMG_CharacterDescriptionItem_C.
#include "PBUIRecompCharacterDescriptionItem.h"

#include "Components/SizeBox.h"
#include "Kismet/KismetMathLibrary.h"
#include "PBRecompUMGSTDText.h"

void UUMG_CharacterDescriptionItem_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	K2Node_Event_IsDesignTime = IsDesignTime();   // UWidget::IsDesignTime()
	// BP PreConstruct -> ExecuteUbergraph_UMG_CharacterDescriptionItem(10)
	ExecuteUbergraph_UMG_CharacterDescriptionItem(10);
}

void UUMG_CharacterDescriptionItem_C::RefreshDescription(const FText& InTitle, const FText& InDescription)
{
	// K2 body: Text_Title->UpdateText(InTitle, false); Text_Description->UpdateText(InDescription, false)
	if (Text_Title) Text_Title->UpdateText(InTitle, false);
	if (Text_Description) Text_Description->UpdateText(InDescription, false);
}

void UUMG_CharacterDescriptionItem_C::ExecuteUbergraph_UMG_CharacterDescriptionItem(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10:
		// K2: BreakVector2D(WidgetSize, X, Y); SizeBox_1->SetWidthOverride(X); SetHeightOverride(Y)
		if (SizeBox_1)
		{
			float X = 0.0f, Y = 0.0f;
			UKismetMathLibrary::BreakVector2D(WidgetSize, X, Y);
			SizeBox_1->SetWidthOverride(X);
			SizeBox_1->SetHeightOverride(Y);
		}
		break;
	default:
		break;
	}
}
