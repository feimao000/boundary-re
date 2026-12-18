// F deep-water port of BP function library FL_PlaySoundFunction_C (K2 bytecode restored; replaces PBRecompStubs stub).
// SDK: UFL_PlaySoundFunction_C : UBlueprintFunctionLibrary.  Every function is a thin wrapper:
//   SM = GetGameInstanceSubsystem(WorldContext, UPBSoundManager); if (SM) SM-><same-name native method>(...);
// The audio backend is absent in this port, so the native methods only record their calls
// (PBRecompNativeExt2.cpp) - documented in k2-estage-progress.md.
#pragma once

#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "PBRecompFLPlaySoundFunction.generated.h"

class USceneComponent;

UCLASS()
class UFL_PlaySoundFunction_C : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void TriggerEventUISound(FName InSoundEffectID, UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void TriggerRoleSoundEvent(FName InSoundEventID, EPBRole InRoleType, class APBCharacter* InSpeaker, UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void TriggerOtherSoundEvent(FName InSoundEventID, UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void TriggerEvent_CharacterSoundAttached(FName InSoundEffectID, USceneComponent* AttachComponent, float VolumeMultiplier, float PitchMultiplier, UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void Trigger_Event_Character_Sound_2D(FName InSoundEffectID, UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void TriggerEvent_GameMusic(FName InMusicEventID, UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void Pause_CurrentBGMusic(UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void Continue_to_Play_Current_BGMusic(UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void StopCurrentBGMusic(UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void TriggerEvent_InGameSoundAtLocation(FName InSoundEventID, FName InEventGroup, const FVector& InLocation, UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void StopInGameSoundByEventGroup(FName InEventGroup, UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void ClearAllSoundsAndVoices(UObject* __WorldContext);

	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Sound")
	static void TriggerEventInGameSoundAttached(FName InSoundEventID, FName InEventGroup, USceneComponent* AttachComponent, TEnumAsByte<EAttachLocation::Type> LocationType, UObject* __WorldContext);
};
