// F deep-water round 4: minimal port impls for PBRecompPCDeps.h.
#include "PBRecompPCDeps.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompPCDeps, Log, All);

int32 GPBRecompFreeCamEnterCalls = 0;
int32 GPBRecompFreeCamLeaveCalls = 0;
int32 GPBRecompChangeToSeeMeshCalls = 0;
bool GPBRecompLastChangeToSeeMesh = false;

void AFreeCamChar_C::EnteringFreeCam()
{
	// TODO(F): FreeCamChar BP asset not extracted; placeholder record.
	++GPBRecompFreeCamEnterCalls;
}

void AFreeCamChar_C::LeavingFreeCam()
{
	// TODO(F): FreeCamChar BP asset not extracted; placeholder record.
	++GPBRecompFreeCamLeaveCalls;
}

void APBCharacter_BP_C::ChangeToSeeMesh(bool bSee)
{
	// TODO(F): PBCharacter_BP asset not extracted; placeholder record.
	++GPBRecompChangeToSeeMeshCalls;
	GPBRecompLastChangeToSeeMesh = bSee;
}

bool APBCharacter_BP_C::IsInCharacterLifeStatus(EPBCharacterLifeStatus InStatus)
{
	// TODO(F): BP asset not extracted; matches the established native getter boundary (constant false).
	(void)InStatus;
	return false;
}

void APBGameState_Menu_BP_C::FaderWidgetShow()
{
	// TODO(F): BP asset not extracted; placeholder.
}

void APlayerCameraMgr_BP_C::RemoveScreenDamageModifier()
{
	// TODO(F): BP asset not extracted; placeholder.
}

void APlayerCameraMgr_BP_C::RemoveScreenArmorBreakModifier()
{
	// TODO(F): BP asset not extracted; placeholder.
}

void USetMouseInput_C::SetADSSensitivity()
{
	// TODO(F): BP asset not extracted; placeholder.
}

void USetMouseInput_C::SetCameraSensitivity()
{
	// TODO(F): BP asset not extracted; placeholder.
}

void ABP_CameraActorDeath_C::FocusActor(AActor* Actor)
{
	// TODO(F): BP asset not extracted; placeholder.
	(void)Actor;
}
