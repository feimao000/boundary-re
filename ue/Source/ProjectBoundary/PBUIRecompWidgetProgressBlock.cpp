// bp-b (task-10): K2 rewrite of BP class UMG_Widget_ProgressBlock_C (scripted UFunctions, no ubergraph).
// K2 bodies: Image_Block->SetColorAndOpacity(<state>Color) for PreviewMinus / PreviewPlus / Selected /
// Unselected.
#include "PBUIRecompWidgetProgressBlock.h"

#include "Components/Image.h"

void UUMG_Widget_ProgressBlock_C::PreviewMinus()
{
	if (Image_Block) Image_Block->SetColorAndOpacity(PreviewMinusColor);
}

void UUMG_Widget_ProgressBlock_C::PreviewPlus()
{
	if (Image_Block) Image_Block->SetColorAndOpacity(PreviewPlusColor);
}

void UUMG_Widget_ProgressBlock_C::Selected()
{
	if (Image_Block) Image_Block->SetColorAndOpacity(SelectedColor);
}

void UUMG_Widget_ProgressBlock_C::Unselected()
{
	if (Image_Block) Image_Block->SetColorAndOpacity(UnselectedColor);
}
