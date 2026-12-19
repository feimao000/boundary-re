// bp-b (task-10): Option cluster leaves - pattern A.
#include "PBUIRecompOptionApply.h"

void UOption_Brightness_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_Brightness_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyBrightness();
}

void UOption_DialogVolume_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_DialogVolume_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyAdjustSoundVolume(FName(TEXT("Conversation")));
}

void UOption_Language_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_Language_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyLanguage();
}

void UOption_MainVolume_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_MainVolume_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyAdjustSoundVolume(FName(TEXT("MainVolumn")));
}

void UOption_MusicVolume_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_MusicVolume_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyAdjustSoundVolume(FName(TEXT("MusicVolumn")));
}

void UOption_ScoreboardMethod_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_ScoreboardMethod_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyScoreboardMethod();
}

void UOption_SoundEffectsVolume_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_SoundEffectsVolume_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyAdjustSoundVolume(FName(TEXT("EffectVolumn")));
}

void UOption_VSync_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_VSync_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyVSync();
}

void UOption_VoiceChatRecordMode_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_VoiceChatRecordMode_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyVoiceChatRecordMode();
}

void UOption_VoiceChatVolume_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_VoiceChatVolume_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyAdjustVoiceChatVolume();
}

void UOption_VoiceLanguage_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UOption_VoiceLanguage_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyVoiceLanguage();
}

void UBP_Option_ColorDeficiency_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UBP_Option_ColorDeficiency_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyColorDeficiency();
}

void UBP_Option_FrameRate_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: SetUserSetting(Value)
	SetUserSetting(Value);
}

void UBP_Option_FrameRate_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyFrameRate();
}

