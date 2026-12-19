// bp-b (task-10, batch 9): Option cluster - classes whose K2 differs from the 3 simple patterns.
//   Option_AutoClimb_C (parent PBEnumSettingOption): K2_Modify -> SetUserSetting(Value); then SetChildrenConfigurability():
//       for child in Children: child->OptionWidget->SetConfigurable(Value == 0)
//   Option_ManuallyClimbInput_C / Option_ManuallyDetachInput_C (parent BP_Option_EnumConfigurableOption_C):
//       K2_Modify -> SetUserSetting(Value);
//       ShouldBeConfigurable(out IsConfigurable) = (Settings->GetEnumUserSetting(Parent->OptionName) == 0)
//   BP_Option_PostProcessing_C (parent PBSettingOption): K2_Modify(bIsDependencyChanged):
//       for child in Children: child->ModifyValue(bIsDependencyChanged)
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompOptionBases.h"
#include "PBUIRecompOptionCustom.generated.h"

UCLASS()
class UOption_AutoClimb_C : public UPBEnumSettingOption
{
	GENERATED_BODY()

public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	void SetChildrenConfigurability();
};

UCLASS()
class UOption_ManuallyClimbInput_C : public UBP_Option_EnumConfigurableOption_C
{
	GENERATED_BODY()

public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void ShouldBeConfigurable(bool& IsConfigurable) override;
};

UCLASS()
class UOption_ManuallyDetachInput_C : public UBP_Option_EnumConfigurableOption_C
{
	GENERATED_BODY()

public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void ShouldBeConfigurable(bool& IsConfigurable) override;
};

UCLASS()
class UBP_Option_PostProcessing_C : public UPBSettingOption
{
	GENERATED_BODY()

public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};
