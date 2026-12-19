// bp-b (task-10, batch 9): BP option base classes of the Option_* setting cluster (full-only UI).
// Decoded from drafts_ui_full/BP_Option_* (see opt_probe.py output):
//   BP_Option_EnumSettingBase_C (parent PBEnumSettingOption):
//       GetGraphicsOptionConfigValue(OptionName, out Value): Settings->GetEnumGraphicsOptionConfigValue(OptionName, Settings->GetEnumUserSetting(OptionName))
//       ModifyViaDependencies(IsDependencyChanged):
//           if (!IsDependencyChanged) { Root=GetRootParent(); Root->ModifyValue(true); SetUserSetting(Value); return; }
//           Root=GetRootParent(); GetGraphicsOptionConfigValue(Root->OptionName, Val); SetUserSetting(Val);
//           for child in Children: child->ModifyValue(true);
//   BP_Option_BoolGraphicsSettingBase_C (parent PBBoolSettingOption):
//       ModifyViaDependencies(IsDependencyChanged):
//           if (IsDependencyChanged) { Root=GetRootParent(); S->GetBoolGraphicsOptionConfigValue(this->OptionName, S->GetEnumUserSetting(Root->OptionName)) -> SetUserSetting }
//           else { Root=GetRootParent(); Root->ModifyValue(true); SetUserSetting(Value); }
//   BP_Option_EnumConfigurableOption_C (parent PBEnumSettingOption) / BP_Option_FloatConfigurableOption_C (parent PBFloatSettingOption):
//       ShouldBeConfigurable(out IsConfigurable) = true; ModifyConfigurability(): ShouldBeConfigurable(IsConfigurable); OptionWidget->SetConfigurable(IsConfigurable)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompOptionBases.generated.h"

UCLASS()
class UBP_Option_EnumSettingBase_C : public UPBEnumSettingOption
{
	GENERATED_BODY()

public:
	// BP function GetGraphicsOptionConfigValue(OptionName, out Value)
	// (C++ parameter names differ from the BP ones because OptionName/Value would shadow members)
	virtual void GetGraphicsOptionConfigValue(FName InOptionName, uint8& OutValue);
	// BP function ModifyViaDependencies(IsDependencyChanged) (called by subclass K2_Modify)
	virtual void ModifyViaDependencies(bool IsDependencyChanged);
};

UCLASS()
class UBP_Option_BoolGraphicsSettingBase_C : public UPBBoolSettingOption
{
	GENERATED_BODY()

public:
	virtual void ModifyViaDependencies(bool IsDependencyChanged);
};

UCLASS()
class UBP_Option_EnumConfigurableOption_C : public UPBEnumSettingOption
{
	GENERATED_BODY()

public:
	virtual void ShouldBeConfigurable(bool& IsConfigurable);
	void ModifyConfigurability();
};

UCLASS()
class UBP_Option_FloatConfigurableOption_C : public UPBFloatSettingOption
{
	GENERATED_BODY()

public:
	virtual void ShouldBeConfigurable(bool& IsConfigurable);
	void ModifyConfigurability();
};
