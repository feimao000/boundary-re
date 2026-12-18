// F deep-water port of BP class UMG_SettingPageBase_C (K2 bytecode restored).
// Ubergraph entry map (PC -> semantics):
//   10  Construct      -> InitializeSubPageCard
//   129 BP_OnActivated -> FocusOptionWidget ? FocusOptionWidget->SetFocus() : SetFocus()
//   134 end
#include "PBRecompUMGSettingPageBase.h"
#include "PBRecompSettingDeps.h"

#include "Blueprint/UserWidget.h"
#include "Components/PanelWidget.h"
#include "Components/ScrollBox.h"
#include "Components/WidgetSwitcher.h"
#include "Engine/Engine.h"

void UUMG_SettingPageBase_C::NativeConstruct()
{
	Super::NativeConstruct();
	// BP Construct -> ExecuteUbergraph_UMG_SettingPageBase(10)
	ExecuteUbergraph_UMG_SettingPageBase(10);
}

void UUMG_SettingPageBase_C::BroadcastOnSwitchOptionListEvent()
{
	for (FScriptDelegate& D : OnSwitchOptionListEvent)
	{
		if (D.IsBound()) D.ProcessDelegate<UObject>(nullptr);
	}
}

void UUMG_SettingPageBase_C::BP_OnActivated()
{
	ExecuteUbergraph_UMG_SettingPageBase(129);
}

void UUMG_SettingPageBase_C::SwitchOptionList(int32 Index_0)
{
	// BP: OnSwitchOptionListEvent.Broadcast() (Index unused in the captured script)
	BroadcastOnSwitchOptionListEvent();
}

void UUMG_SettingPageBase_C::InitializeFocus()
{
	// BP: SubPagePanel->GetChildAt(SubPageIndex) -> Cast Card_MainOption -> Selected() + InitializeFocusOption()
	if (!SubPagePanel) return;
	if (SubPageIndex < 0 || SubPageIndex >= SubPagePanel->GetChildrenCount()) return;
	UWidget* Child = SubPagePanel->GetChildAt(SubPageIndex);
	UCard_MainOption_C* Card = Cast<UCard_MainOption_C>(Child);
	if (!Card) return;
	Card->Selected();
	InitializeFocusOption();
}

void UUMG_SettingPageBase_C::InitializeFocusOption()
{
	// BP: OptionListSwitcher->GetChildAt(SubPageIndex) -> Cast PanelWidget -> GetAllChildren ->
	//     Set_Focus_Option_Widget(children); then FocusOptionWidget->SetFocus()
	if (!OptionListSwitcher) return;
	if (SubPageIndex < 0 || SubPageIndex >= OptionListSwitcher->GetNumWidgets()) return;
	UWidget* Child = OptionListSwitcher->GetChildAt(SubPageIndex);
	if (!Child) return;
	UPanelWidget* Panel = Cast<UPanelWidget>(Child);
	if (!Panel) return;
	TArray<UWidget*> Children = Panel->GetAllChildren();
	Set_Focus_Option_Widget(Children);
	if (FocusOptionWidget) FocusOptionWidget->SetFocus();
}

void UUMG_SettingPageBase_C::InitializeSubPageCard()
{
	// BP: for each child of SubPagePanel: Cast Card_MainOption -> bind SelectedSubPageCard -> Clicked
	if (!SubPagePanel) return;
	const TArray<UWidget*> Children = SubPagePanel->GetAllChildren();
	for (UWidget* Item : Children)
	{
		UCard_MainOption_C* Card = Cast<UCard_MainOption_C>(Item);
		if (!Card) continue;
		FScriptDelegate Delegate;
		Delegate.BindUFunction(this, FName(TEXT("SelectedSubPageCard")));
		Card->Clicked.Add(Delegate);
	}
}

void UUMG_SettingPageBase_C::SelectedSubPageCard(int32 Index_0)
{
	// BP: if Index != SubPageIndex: unselect old card, SubPageIndex = Index, InitializeFocusOption()
	if (Index_0 == SubPageIndex) return;
	if (SubPagePanel)
	{
		if (SubPageIndex >= 0 && SubPageIndex < SubPagePanel->GetChildrenCount())
		{
			UWidget* OldChild = SubPagePanel->GetChildAt(SubPageIndex);
			if (OldChild)
			{
				UCard_MainOption_C* OldCard = Cast<UCard_MainOption_C>(OldChild);
				if (OldCard) OldCard->Unselected();
			}
		}
	}
	SubPageIndex = Index_0;
	InitializeFocusOption();
}

void UUMG_SettingPageBase_C::Set_Focus_Option_Widget(TArray<UWidget*>& WidgetArray)
{
	// BP: first child that is a focusable UserWidget becomes FocusOptionWidget (break)
	Temp_bool_True_if_break_was_hit_Variable = false;
	for (UWidget* Item : WidgetArray)
	{
		if (Temp_bool_True_if_break_was_hit_Variable) break;
		if (!Item) continue;
		UUserWidget* AsUserWidget = Cast<UUserWidget>(Item);
		if (!AsUserWidget) continue;
		if (!AsUserWidget->bIsFocusable) continue;
		FocusOptionWidget = AsUserWidget;
		Temp_bool_True_if_break_was_hit_Variable = true;
	}
}

void UUMG_SettingPageBase_C::Reset()
{
	// empty in the BP
}

void UUMG_SettingPageBase_C::ResetOption(UUMG_Option_C* Option)
{
	// BP: switch Option->OptionType: 1..4 -> PBOptions->ResetGameUserSettings(Name, Type);
	//     5 -> PBOptions->ResetInputKey((EInputDevice)0, Name) + Option->RefreshItemValue()
	if (!Option) return;
	const uint8 T = Option->OptionType;
	UPBOptions* Opt = (UPBOptions*)GEngine->GetEngineSubsystemBase(UPBOptions::StaticClass());
	if (!Opt) return;
	if (T >= 1 && T <= 4)
	{
		Opt->ResetGameUserSettings(Option->OptionName, (EPBOptionsTypes)T);
	}
	else if (T == 5)
	{
		Opt->ResetInputKey((EInputDevice)0, Option->OptionName);
		Option->RefreshItemValue();
	}
}

void UUMG_SettingPageBase_C::ResetOptionBySwitcher(UWidgetSwitcher* Switcher)
{
	// BP: Switcher->GetActiveWidget() -> Cast ScrollBox -> children -> Cast UMG_Option -> ResetOption
	if (!Switcher) return;
	UWidget* Active = Switcher->GetActiveWidget();
	if (!Active) return;
	UScrollBox* Scroll = Cast<UScrollBox>(Active);
	if (!Scroll) return;
	const TArray<UWidget*> Children = Scroll->GetAllChildren();
	for (UWidget* Item : Children)
	{
		UUMG_Option_C* Opt = Cast<UUMG_Option_C>(Item);
		if (Opt) ResetOption(Opt);
	}
}

void UUMG_SettingPageBase_C::ExecuteUbergraph_UMG_SettingPageBase(int32 EntryPoint)
{
	switch (EntryPoint)
	{
	case 10: // Construct
		InitializeSubPageCard();
		break;
	case 129: // BP_OnActivated
		if (FocusOptionWidget) FocusOptionWidget->SetFocus();
		else SetFocus();
		break;
	default:
		break;
	}
}
