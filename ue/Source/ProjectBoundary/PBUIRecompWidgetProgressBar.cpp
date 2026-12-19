// bp-b (task-10): K2 rewrite of BP class UMG_Widget_ProgressBar_C.
// RefreshBlock is K2 flow-stack code (PushExecutionFlow 2277/1711/941/495 + loop-local pushes):
//   FlowStack = [2277(return), 1711(unselected loop), 941(preview loop), 495(selected loop)]
//   - no rebuild if CurrentMaxValue == MaxValue (pop -> 495)
//   - rebuild: CurrentMaxValue=MaxValue; ClearChildren; BlockList.Reset(); for i in 0..CurrentMaxValue-1:
//       Block = WidgetBlueprintLibrary::Create(this, UMG_Widget_ProgressBlock_C, GetOwningPlayer());
//       HorizontalBox_Bar->AddChild(Block); BlockList.Add(Block);
//   - selected loop: for i in 1..Min(Preview,Current): BlockList[i-1]->Selected()
//   - preview loop:  for i in Min+1..Max: (Current-Preview<0 ? PreviewPlus : PreviewMinus) on BlockList[i-1]
//   - unselected:    for i in Max+1..CurrentMaxValue: BlockList[i-1]->Unselected()
// (invalid indices skip that iteration, matching the BP's `ifnot IsValidIndex -> pop to loop increment`.)
#include "PBUIRecompWidgetProgressBar.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/HorizontalBox.h"
#include "PBUIRecompWidgetProgressBlock.h"

void UUMG_Widget_ProgressBar_C::NativePreConstruct()
{
	Super::NativePreConstruct();
	// BP PreConstruct -> ExecuteUbergraph_UMG_Widget_ProgressBar(29) -> jump 10 -> RefreshBlock()
	ExecuteUbergraph_UMG_Widget_ProgressBar(29);
}

void UUMG_Widget_ProgressBar_C::Setup(int32 InMaxValue, int32 InCurrentValue)
{
	// K2 Setup: MaxValue := MaxValue(param); CurrentValue := CurrentValue(param);
	//           PreviewValue := CurrentValue; RefreshBlock()
	MaxValue = InMaxValue;
	CurrentValue = InCurrentValue;
	PreviewValue = CurrentValue;
	RefreshBlock();
}

void UUMG_Widget_ProgressBar_C::SetPreviewValue(int32 InValue)
{
	// K2: PreviewValue := InValue; RefreshBlock()
	PreviewValue = InValue;
	RefreshBlock();
}

void UUMG_Widget_ProgressBar_C::ComfirmPreviewValue()
{
	// K2: CurrentValue := PreviewValue; RefreshBlock()
	CurrentValue = PreviewValue;
	RefreshBlock();
}

void UUMG_Widget_ProgressBar_C::RefreshBlock()
{
	// --- rebuild blocks only when the max changed ---
	if (CurrentMaxValue != MaxValue)
	{
		CurrentMaxValue = MaxValue;
		if (HorizontalBox_Bar) HorizontalBox_Bar->ClearChildren();
		BlockList.Reset();
		for (int32 i = 0; i <= CurrentMaxValue - 1; ++i)
		{
			UUMG_Widget_ProgressBlock_C* Block = Cast<UUMG_Widget_ProgressBlock_C>(
				UWidgetBlueprintLibrary::Create(this, UUMG_Widget_ProgressBlock_C::StaticClass(), GetOwningPlayer()));
			if (Block)
			{
				if (HorizontalBox_Bar) HorizontalBox_Bar->AddChild(Block);
				BlockList.Add(Block);
			}
		}
	}

	const int32 MinVal = FMath::Min(PreviewValue, CurrentValue);
	const int32 MaxVal = FMath::Max(PreviewValue, CurrentValue);

	// --- selected: 1..Min(Preview,Current) ---
	for (int32 i = 1; i <= MinVal; ++i)
	{
		const int32 Idx = i - 1;
		if (BlockList.IsValidIndex(Idx) && BlockList[Idx]) BlockList[Idx]->Selected();
	}

	// --- preview: Min+1..Max ---
	for (int32 i = MinVal + 1; i <= MaxVal; ++i)
	{
		const int32 Idx = i - 1;
		if (!BlockList.IsValidIndex(Idx)) continue;
		UUMG_Widget_ProgressBlock_C* Block = BlockList[Idx];
		if (!Block) continue;
		if (CurrentValue - PreviewValue < 0) Block->PreviewPlus();
		else Block->PreviewMinus();
	}

	// --- unselected: Max+1..CurrentMaxValue ---
	for (int32 i = MaxVal + 1; i <= CurrentMaxValue; ++i)
	{
		const int32 Idx = i - 1;
		if (!BlockList.IsValidIndex(Idx)) continue;
		if (BlockList[Idx]) BlockList[Idx]->Unselected();
	}
}

void UUMG_Widget_ProgressBar_C::ExecuteUbergraph_UMG_Widget_ProgressBar(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 29:
	case 10:
		RefreshBlock();
		break;
	default:
		break;
	}
}
