// bp-a (task-9): native surface for the Option_* / BP_Option_* / UMG_*OptionItem UI cluster
// (bp-b's UI scope). Declarations live in PBGenerated.h (r4 marker blocks); implementations are
// deterministic placeholders/traces where the real native body could not be reconstructed.
// Native round34 owns: UPBSettingOption::GetRootParent, UProjectBoundaryUserSettings::GetEnumUserSetting /
// GetProjectBoundaryUserSettings, UPBBoolSettingOption::SetUserSetting(bool) -- NOT defined here.
#pragma once

#include "CoreMinimal.h"

// Observable trace counters for smoke assertions.
extern int32 GPBCoreRecompOptionApplyCalls;
extern FString GPBCoreRecompLastOptionApplyName;
extern int32 GPBCoreRecompOptionClickBroadcastCalls;
extern int32 GPBCoreRecompOptionModifyCalls;
extern int32 GPBCoreRecompOptionConfigValueCalls;
extern int32 GPBCoreRecompOptionSetUserSettingCalls;
// FName -> last value written through UProjectBoundaryUserSettings::SetUserSetting(FName, uint8)
extern TMap<FName, uint8> GPBCoreRecompUserSettingValues;
