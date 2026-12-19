// bp-b (task-10): Option cluster leaves - pattern M (K2_Modify -> ModifyViaDependencies; K2_Apply -> ApplyX).
// Generated from decoded K2 drafts (drafts_ui_full/Option_*, see opt_probe.py); each class keeps the BP
// class name (UOption_X_C / UBP_Option_X_C) and the BP parent.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompOptionDeps.generated.h"

UCLASS()
class UOption_AntiAliasing_C : public UBP_Option_EnumSettingBase_C
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_DepthofField_C : public UBP_Option_BoolGraphicsSettingBase_C
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_MotionBlur_C : public UBP_Option_BoolGraphicsSettingBase_C
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_PostprocessingQuality_C : public UBP_Option_EnumSettingBase_C
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_ShadowQuality_C : public UBP_Option_EnumSettingBase_C
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_TextureQuality_C : public UBP_Option_EnumSettingBase_C
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

