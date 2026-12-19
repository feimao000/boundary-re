// bp-b (task-10, batch 9): Option cluster - custom-pattern classes implementation.
#include "PBUIRecompOptionCustom.h"
#include "PBUIRecompOptionBases.h"

// ---------------------------------------------------------------------------------------------
// UOption_AutoClimb_C: K2_Modify(29): SetUserSetting(Value); goto 10 -> SetChildrenConfigurability()
// ---------------------------------------------------------------------------------------------
void UOption_AutoClimb_C::K2_Modify(bool bIsDependencyChanged)
{
	SetUserSetting(Value);
	SetChildrenConfigurability();
}

void UOption_AutoClimb_C::SetChildrenConfigurability()
{
	// K2 loop: child->OptionWidget->SetConfigurable(Value == 0)
	const bool bConfigurable = (Value == 0);
	for (int32 i = 0; i < Children.Num(); ++i)
	{
		if (UPBSettingOption* Child = Children[i])
		{
			// BP accesses Child->OptionWidget without a null check (would crash on a child without widget)
			if (Child->OptionWidget) Child->OptionWidget->SetConfigurable(bConfigurable);
		}
	}
}

// ---------------------------------------------------------------------------------------------
// UOption_ManuallyClimbInput_C / UOption_ManuallyDetachInput_C
// ---------------------------------------------------------------------------------------------
void UOption_ManuallyClimbInput_C::K2_Modify(bool bIsDependencyChanged)
{
	SetUserSetting(Value);
}

void UOption_ManuallyClimbInput_C::ShouldBeConfigurable(bool& IsConfigurable)
{
	// K2: S = GetProjectBoundaryUserSettings(); E = S->GetEnumUserSetting(Parent->OptionName);
	//     IsConfigurable = (E == 0)
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (!Settings)
	{
		IsConfigurable = false;
		return;
	}
	const FName ParentOptionName = Parent ? Parent->OptionName : FName();
	IsConfigurable = (Settings->GetEnumUserSetting(ParentOptionName) == 0);
}

void UOption_ManuallyDetachInput_C::K2_Modify(bool bIsDependencyChanged)
{
	SetUserSetting(Value);
}

void UOption_ManuallyDetachInput_C::ShouldBeConfigurable(bool& IsConfigurable)
{
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (!Settings)
	{
		IsConfigurable = false;
		return;
	}
	const FName ParentOptionName = Parent ? Parent->OptionName : FName();
	IsConfigurable = (Settings->GetEnumUserSetting(ParentOptionName) == 0);
}

// ---------------------------------------------------------------------------------------------
// UBP_Option_PostProcessing_C: K2_Modify(384): loop Children -> ModifyValue(bIsDependencyChanged)
// ---------------------------------------------------------------------------------------------
void UBP_Option_PostProcessing_C::K2_Modify(bool bIsDependencyChanged)
{
	for (int32 i = 0; i < Children.Num(); ++i)
	{
		if (UPBSettingOption* Child = Children[i]) Child->ModifyValue(bIsDependencyChanged);
	}
}
