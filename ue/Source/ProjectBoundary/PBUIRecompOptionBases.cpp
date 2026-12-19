// bp-b (task-10, batch 9): BP option base classes implementation.
#include "PBUIRecompOptionBases.h"

// ---------------------------------------------------------------------------------------------
// UBP_Option_EnumSettingBase_C
// ---------------------------------------------------------------------------------------------
void UBP_Option_EnumSettingBase_C::GetGraphicsOptionConfigValue(FName InOptionName, uint8& OutValue)
{
	// K2: S = GetProjectBoundaryUserSettings(); E = S->GetEnumUserSetting(OptionName);
	//     Value = S->GetEnumGraphicsOptionConfigValue(OptionName, E);
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (!Settings)
	{
		OutValue = 0;
		return;
	}
	const uint8 EnumValue = Settings->GetEnumUserSetting(InOptionName);
	OutValue = Settings->GetEnumGraphicsOptionConfigValue(InOptionName, EnumValue);
}

void UBP_Option_EnumSettingBase_C::ModifyViaDependencies(bool IsDependencyChanged)
{
	if (!IsDependencyChanged)
	{
		// K2 L_394: Root = GetRootParent(); Root->ModifyValue(true); SetUserSetting(Value); return;
		UPBSettingOption* Root = GetRootParent();
		if (Root) Root->ModifyValue(true);
		SetUserSetting(Value);
		return;
	}
	// K2: Root = GetRootParent(); GetGraphicsOptionConfigValue(Root->OptionName, Val); SetUserSetting(Val);
	UPBSettingOption* Root = GetRootParent();
	const FName RootOptionName = Root ? Root->OptionName : FName();
	uint8 ConfigValue = 0;
	GetGraphicsOptionConfigValue(RootOptionName, ConfigValue);
	SetUserSetting(ConfigValue);
	// K2 L_158 loop: for each child in Children: child->ModifyValue(true)
	for (int32 i = 0; i < Children.Num(); ++i)
	{
		if (UPBSettingOption* Child = Children[i]) Child->ModifyValue(true);
	}
}

// ---------------------------------------------------------------------------------------------
// UBP_Option_BoolGraphicsSettingBase_C
// ---------------------------------------------------------------------------------------------
void UBP_Option_BoolGraphicsSettingBase_C::ModifyViaDependencies(bool IsDependencyChanged)
{
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (IsDependencyChanged)
	{
		// K2: Root = GetRootParent(); S->GetEnumUserSetting(Root->OptionName);
		//     b = S->GetBoolGraphicsOptionConfigValue(this->OptionName, E); SetUserSetting(b);
		UPBSettingOption* Root = GetRootParent();
		if (Settings && Root)
		{
			const uint8 EnumValue = Settings->GetEnumUserSetting(Root->OptionName);
			const bool bConfigValue = Settings->GetBoolGraphicsOptionConfigValue(OptionName, EnumValue);
			SetUserSetting(bConfigValue);
		}
		return;
	}
	// K2 L_219: Root = GetRootParent(); Root->ModifyValue(true); SetUserSetting(Value);
	UPBSettingOption* Root = GetRootParent();
	if (Root) Root->ModifyValue(true);
	SetUserSetting(Value);
}

// ---------------------------------------------------------------------------------------------
// Configurable bases (enum + float): ShouldBeConfigurable returns true; ModifyConfigurability pushes it to OptionWidget
// ---------------------------------------------------------------------------------------------
void UBP_Option_EnumConfigurableOption_C::ShouldBeConfigurable(bool& IsConfigurable)
{
	// K2: IsConfigurable = true
	IsConfigurable = true;
}

void UBP_Option_EnumConfigurableOption_C::ModifyConfigurability()
{
	// K2: ShouldBeConfigurable(IsConfigurable); OptionWidget->SetConfigurable(IsConfigurable)
	bool IsConfigurable = false;
	ShouldBeConfigurable(IsConfigurable);
	if (OptionWidget) OptionWidget->SetConfigurable(IsConfigurable);
}

void UBP_Option_FloatConfigurableOption_C::ShouldBeConfigurable(bool& IsConfigurable)
{
	IsConfigurable = true;
}

void UBP_Option_FloatConfigurableOption_C::ModifyConfigurability()
{
	bool IsConfigurable = false;
	ShouldBeConfigurable(IsConfigurable);
	if (OptionWidget) OptionWidget->SetConfigurable(IsConfigurable);
}
