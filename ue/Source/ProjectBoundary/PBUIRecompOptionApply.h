// bp-b (task-10): Option cluster leaves - pattern A (K2_Modify -> SetUserSetting(Value); K2_Apply -> ApplyX).
// Generated from decoded K2 drafts (drafts_ui_full/Option_*, see opt_probe.py); each class keeps the BP
// class name (UOption_X_C / UBP_Option_X_C) and the BP parent.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBUIRecompOptionApply.generated.h"

UCLASS()
class UOption_Brightness_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_DialogVolume_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_Language_C : public UPBEnumSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_MainVolume_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_MusicVolume_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_ScoreboardMethod_C : public UPBEnumSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_SoundEffectsVolume_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_VSync_C : public UPBBoolSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_VoiceChatRecordMode_C : public UPBEnumSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_VoiceChatVolume_C : public UPBFloatSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UOption_VoiceLanguage_C : public UPBEnumSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UBP_Option_ColorDeficiency_C : public UPBEnumSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

UCLASS()
class UBP_Option_FrameRate_C : public UPBEnumSettingOption
{
	GENERATED_BODY()
public:
	virtual void K2_Modify(bool bIsDependencyChanged) override;
	virtual void K2_Apply() override;
};

