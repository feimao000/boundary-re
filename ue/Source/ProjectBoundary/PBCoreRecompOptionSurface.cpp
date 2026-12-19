// bp-a (task-9): option cluster native surface implementations (see PBCoreRecompOptionSurface.h).
// NOTE: UPBSettingOption::GetRootParent, UProjectBoundaryUserSettings::GetEnumUserSetting /
// GetProjectBoundaryUserSettings, UPBBoolSettingOption::SetUserSetting(bool) are implemented by
// native round34 (PBRecompNativeRound34.cpp) -- intentionally not defined here.
#include "PBCoreRecompOptionSurface.h"

#include "PBGenerated.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBCoreOptions, Log, All);

int32 GPBCoreRecompOptionApplyCalls = 0;
FString GPBCoreRecompLastOptionApplyName;
int32 GPBCoreRecompOptionClickBroadcastCalls = 0;
int32 GPBCoreRecompOptionModifyCalls = 0;
int32 GPBCoreRecompOptionConfigValueCalls = 0;
int32 GPBCoreRecompOptionSetUserSettingCalls = 0;
TMap<FName, uint8> GPBCoreRecompUserSettingValues;

namespace
{
	void PBApplyTrace(const TCHAR* Name)
	{
		++GPBCoreRecompOptionApplyCalls;
		GPBCoreRecompLastOptionApplyName = Name;
		UE_LOG(LogPBCoreOptions, Verbose, TEXT("Apply%s (stub)"), Name);
	}
}

// =============================================================================================
// UProjectBoundaryUserSettings: Apply* (trace placeholders) + config getters + user-setting map.
// Real native bodies read/write UGameUserSettings/engine config; not reconstructed -> placeholders.
// =============================================================================================
void UProjectBoundaryUserSettings::ApplyAdjustSoundVolume(const FName OptionName)  { PBApplyTrace(TEXT("AdjustSoundVolume")); }
void UProjectBoundaryUserSettings::ApplyAdjustVoiceChatVolume()                    { PBApplyTrace(TEXT("AdjustVoiceChatVolume")); }
void UProjectBoundaryUserSettings::ApplyAntiAliasing()                             { PBApplyTrace(TEXT("AntiAliasing")); }
void UProjectBoundaryUserSettings::ApplyBrightness()                               { PBApplyTrace(TEXT("Brightness")); }
void UProjectBoundaryUserSettings::ApplyColorDeficiency()                          { PBApplyTrace(TEXT("ColorDeficiency")); }
void UProjectBoundaryUserSettings::ApplyDepthOfField()                             { PBApplyTrace(TEXT("DepthOfField")); }
void UProjectBoundaryUserSettings::ApplyFrameRate()                                { PBApplyTrace(TEXT("FrameRate")); }
void UProjectBoundaryUserSettings::ApplyGraphicsQuality()                          { PBApplyTrace(TEXT("GraphicsQuality")); }
void UProjectBoundaryUserSettings::ApplyLanguage()                                 { PBApplyTrace(TEXT("Language")); }
void UProjectBoundaryUserSettings::ApplyMotionBlur()                               { PBApplyTrace(TEXT("MotionBlur")); }
void UProjectBoundaryUserSettings::ApplyPostprocessingQuality()                    { PBApplyTrace(TEXT("PostprocessingQuality")); }
void UProjectBoundaryUserSettings::ApplyRayTracing()                               { PBApplyTrace(TEXT("RayTracing")); }
void UProjectBoundaryUserSettings::ApplyScoreboardMethod()                         { PBApplyTrace(TEXT("ScoreboardMethod")); }
void UProjectBoundaryUserSettings::ApplyShadowQuality()                            { PBApplyTrace(TEXT("ShadowQuality")); }
void UProjectBoundaryUserSettings::ApplySuperResolution()                          { PBApplyTrace(TEXT("SuperResolution")); }
void UProjectBoundaryUserSettings::ApplyTextChat()                                 { PBApplyTrace(TEXT("TextChat")); }
void UProjectBoundaryUserSettings::ApplyTextureQuality()                           { PBApplyTrace(TEXT("TextureQuality")); }
void UProjectBoundaryUserSettings::ApplyVoiceChatRecordMode()                      { PBApplyTrace(TEXT("VoiceChatRecordMode")); }
void UProjectBoundaryUserSettings::ApplyVoiceLanguage()                            { PBApplyTrace(TEXT("VoiceLanguage")); }
void UProjectBoundaryUserSettings::ApplyVSync()                                    { PBApplyTrace(TEXT("VSync")); }

bool UProjectBoundaryUserSettings::GetBoolGraphicsOptionConfigValue(const FName& OptionName, uint8 Value)
{
	// TODO(native): real body derives the bool option's config from the graphics-quality enum. Placeholder:
	// config value is "on" when the dependency enum value is non-zero (deterministic for BP/smoke).
	++GPBCoreRecompOptionConfigValueCalls;
	return Value != 0;
}

uint8 UProjectBoundaryUserSettings::GetEnumGraphicsOptionConfigValue(const FName& OptionName, uint8 Value)
{
	// TODO(native): real body reads the enum option's config value. Placeholder: echo Value (0..2).
	++GPBCoreRecompOptionConfigValueCalls;
	return Value;
}

void UProjectBoundaryUserSettings::SetUserSetting(FName OptionName, uint8 Val)
{
	// BP-visible user-setting store: ProcessEvent/save paths not reconstructed -> in-memory map.
	++GPBCoreRecompOptionSetUserSettingCalls;
	GPBCoreRecompUserSettingValues.Add(OptionName, Val);
}

bool UProjectBoundaryUserSettings::GetBoolUserSetting(FName OptionName) const
{
	const uint8* V = GPBCoreRecompUserSettingValues.Find(OptionName);
	return V ? (*V != 0) : false;
}

float UProjectBoundaryUserSettings::GetFloatUserSetting(FName OptionName) const
{
	const uint8* V = GPBCoreRecompUserSettingValues.Find(OptionName);
	return V ? (float)(*V) : 0.0f;
}

EVoiceChatRecordMode UProjectBoundaryUserSettings::GetVoiceChatRecordMode() const
{
	const uint8* V = GPBCoreRecompUserSettingValues.Find(FName(TEXT("VoiceChatRecordMode")));
	return V ? (EVoiceChatRecordMode)(*V) : EVoiceChatRecordMode::PushToTalk;
}

// =============================================================================================
// UPBSettingOption: BP-event base bodies + helpers (GetRootParent is native round34).
// =============================================================================================
void UPBSettingOption::K2_Apply() {}
void UPBSettingOption::K2_DiscardModification() {}
void UPBSettingOption::K2_Modify(bool bIsDependencyChanged) {}
void UPBSettingOption::K2_OnInitialization() {}
void UPBSettingOption::K2_Save() {}

void UPBSettingOption::BroadcastOnOptionClickEvent(bool bIsInGame, UPBMainMenuManager* MainMenuManagerBP)
{
	// BP event dispatcher OnOptionClickEvent has no C++ subscribers in the recompiled project yet.
	++GPBCoreRecompOptionClickBroadcastCalls;
}

UObject* UPBSettingOption::GetDefaultObject(TSubclassOf<UObject> ObjectClass)
{
	return ObjectClass ? ObjectClass->GetDefaultObject() : nullptr;
}

void UPBSettingOption::ManuallyInitialize()
{
	bIsInitializedManually = true;
	K2_OnInitialization();
}

void UPBSettingOption::ModifyValue(bool bIsDependencyChanged)
{
	// BP: root.ModifyValue(true) -> run the option's K2_Modify override (the BP subclass decides what to do).
	++GPBCoreRecompOptionModifyCalls;
	K2_Modify(bIsDependencyChanged);
}

// =============================================================================================
// Option value subclasses: SetUserSetting writes Value + marks dirty; IsValidValue / titles.
// =============================================================================================
void UPBEnumSettingOption::SetUserSetting(uint8 InValue)
{
	++GPBCoreRecompOptionSetUserSettingCalls;
	Value = InValue;
	bIsDirty = true;
}

TArray<FText> UPBEnumSettingOption::GetValueTitleArray()
{
	// Titles array holds the display names; fall back to Values[].Title if Titles is empty.
	if (Titles.Num() > 0)
	{
		return Titles;
	}
	TArray<FText> Out;
	for (const FPBEnumOptionItem& Item : Values)
	{
		Out.Add(Item.Title);
	}
	return Out;
}

bool UPBEnumSettingOption::IsValidValue()
{
	return Values.IsValidIndex(Value) || Titles.IsValidIndex(Value);
}

void UPBEnumSettingOption::K2_GetValueTitleArray() {}

void UPBFloatSettingOption::SetUserSetting(float InValue)
{
	++GPBCoreRecompOptionSetUserSettingCalls;
	Value = InValue;
	bIsDirty = true;
}

bool UPBFloatSettingOption::IsValidValue()
{
	return Value >= MinValue && Value <= MaxValue;
}

// =============================================================================================
// UPBOptionBaseWidget (SDK 18303): SetConfigurable just writes bConfigurable.
// =============================================================================================
void UPBOptionBaseWidget::SetConfigurable(bool bInConfigurable)
{
	bConfigurable = bInConfigurable;
}
