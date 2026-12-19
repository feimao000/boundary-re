// bp-b (task-10): Option cluster leaves - pattern M.
#include "PBUIRecompOptionDeps.h"

void UOption_AntiAliasing_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: ModifyViaDependencies(bIsDependencyChanged)
	ModifyViaDependencies(bIsDependencyChanged);
}

void UOption_AntiAliasing_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyAntiAliasing();
}

void UOption_DepthofField_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: ModifyViaDependencies(bIsDependencyChanged)
	ModifyViaDependencies(bIsDependencyChanged);
}

void UOption_DepthofField_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyAntiAliasing();
}

void UOption_MotionBlur_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: ModifyViaDependencies(bIsDependencyChanged)
	ModifyViaDependencies(bIsDependencyChanged);
}

void UOption_MotionBlur_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyMotionBlur();
}

void UOption_PostprocessingQuality_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: ModifyViaDependencies(bIsDependencyChanged)
	ModifyViaDependencies(bIsDependencyChanged);
}

void UOption_PostprocessingQuality_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyPostprocessingQuality();
}

void UOption_ShadowQuality_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: ModifyViaDependencies(bIsDependencyChanged)
	ModifyViaDependencies(bIsDependencyChanged);
}

void UOption_ShadowQuality_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyShadowQuality();
}

void UOption_TextureQuality_C::K2_Modify(bool bIsDependencyChanged)
{
	// BP K2_Modify -> ExecuteUbergraph: ModifyViaDependencies(bIsDependencyChanged)
	ModifyViaDependencies(bIsDependencyChanged);
}

void UOption_TextureQuality_C::K2_Apply()
{
	// BP K2_Apply -> ExecuteUbergraph -> GetProjectBoundaryUserSettings()->Apply...
	UProjectBoundaryUserSettings* Settings = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
	if (Settings) Settings->ApplyTextureQuality();
}

