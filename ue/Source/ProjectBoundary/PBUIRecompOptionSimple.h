// bp-b (task-10): Option cluster leaves - pattern S (K2_Modify -> SetUserSetting(Value)).
// Generated from decoded K2 drafts (drafts_ui_full/Option_*, see opt_probe.py); each class keeps the BP
// class name (UOption_X_C / UBP_Option_X_C) and the BP parent.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompOptionSimple.generated.h"

UCLASS()
class UOption_ADSSensitivityMultiplier_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_AimAssist_C : public UPBBoolSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_DisplayMode_C : public UPBEnumSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_HorizontalSensitivityMultiplier_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_InvertY_C : public UPBBoolSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_LeftStickDeadZone_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_MouseHorizontalSensitivityADS_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_MouseHorizontalSensitivity_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_MouseSensitivityADS_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_MouseSensitivity_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_MouseVerticalSensitivityADS_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_MouseVerticalSensitivity_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_RightStickDeadZone_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_StickSensitivity_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_StreamerMode_C : public UPBBoolSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_VIbration_C : public UPBBoolSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UOption_VerticalSensitivityMultiplier_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UBP_Option_AimMethodKeyboard_C : public UPBEnumSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

UCLASS()
class UBP_Option_BoostSprintMethod_C : public UPBEnumSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
};

