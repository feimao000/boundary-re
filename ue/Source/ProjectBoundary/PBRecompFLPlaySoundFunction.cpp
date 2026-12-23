// F deep-water port of BP function library FL_PlaySoundFunction_C (K2 bytecode restored).
// All 13 BP functions share one shape (from the disasm):
//   CallFunc_GetGameInstanceSubsystem_ReturnValue = GetGameInstanceSubsystem(__WorldContext, PBSoundManager);
//   if (IsValid(...)) ... -><nopath>-><NativeMethod>(...);
#include "PBRecompFLPlaySoundFunction.h"

#include "Subsystems/SubsystemBlueprintLibrary.h"

static UPBSoundManager* PBGetSoundManager(UObject* WorldContext)
{
	return Cast<UPBSoundManager>(USubsystemBlueprintLibrary::GetGameInstanceSubsystem(WorldContext, UPBSoundManager::StaticClass()));
}

// bp-a r41: smoke-visible trace for the attached in-game sound entry (BP Purge sound rules assert
// through this record; extern'd by PBRecompSmokeCommandlet.cpp)
int32 GPBRecompAttachedSoundCalls = 0;
FName GPBRecompLastAttachedSoundEvent = NAME_None;
FName GPBRecompLastAttachedSoundGroup = NAME_None;

void UFL_PlaySoundFunction_C::TriggerEventUISound(FName InSoundEffectID, UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->TriggerEvent_UISound(InSoundEffectID);
}

void UFL_PlaySoundFunction_C::TriggerRoleSoundEvent(FName InSoundEventID, EPBRole InRoleType, APBCharacter* InSpeaker, UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->TriggerRoleSoundEvent(InSoundEventID, InRoleType, InSpeaker);
}

void UFL_PlaySoundFunction_C::TriggerOtherSoundEvent(FName InSoundEventID, UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->TriggerOtherSoundEvent(InSoundEventID);
}

void UFL_PlaySoundFunction_C::TriggerEvent_CharacterSoundAttached(FName InSoundEffectID, USceneComponent* AttachComponent, float VolumeMultiplier, float PitchMultiplier, UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->TriggerEvent_CharacterSoundAttached(InSoundEffectID, AttachComponent, VolumeMultiplier, PitchMultiplier);
}

void UFL_PlaySoundFunction_C::Trigger_Event_Character_Sound_2D(FName InSoundEffectID, UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->TriggerEvent_CharacterSound2D(InSoundEffectID);
}

void UFL_PlaySoundFunction_C::TriggerEvent_GameMusic(FName InMusicEventID, UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->TriggerEvent_GameMusic(InMusicEventID);
}

void UFL_PlaySoundFunction_C::Pause_CurrentBGMusic(UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->PauseCurrentBGMusic();
}

void UFL_PlaySoundFunction_C::Continue_to_Play_Current_BGMusic(UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->ContinueToPlayCurrentBGMusic();
}

void UFL_PlaySoundFunction_C::StopCurrentBGMusic(UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->StopCurrentBGMusic();
}

void UFL_PlaySoundFunction_C::TriggerEvent_InGameSoundAtLocation(FName InSoundEventID, FName InEventGroup, const FVector& InLocation, UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->TriggerEvent_InGameSoundAtLocation(InSoundEventID, InEventGroup, InLocation);
}

void UFL_PlaySoundFunction_C::StopInGameSoundByEventGroup(FName InEventGroup, UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->StopInGameSoundByEventGroup(InEventGroup);
}

void UFL_PlaySoundFunction_C::ClearAllSoundsAndVoices(UObject* __WorldContext)
{
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->ClearAllSoundsAndVoices();
}

void UFL_PlaySoundFunction_C::TriggerEventInGameSoundAttached(FName InSoundEventID, FName InEventGroup, USceneComponent* AttachComponent, TEnumAsByte<EAttachLocation::Type> LocationType, UObject* __WorldContext)
{
	++GPBRecompAttachedSoundCalls;
	GPBRecompLastAttachedSoundEvent = InSoundEventID;
	GPBRecompLastAttachedSoundGroup = InEventGroup;
	if (UPBSoundManager* SM = PBGetSoundManager(__WorldContext)) SM->TriggerEvent_InGameSoundAttached(InSoundEventID, InEventGroup, AttachComponent, LocationType);
}
