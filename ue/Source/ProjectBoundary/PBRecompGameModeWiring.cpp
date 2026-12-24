// pie-v2 (attempt5, lead-assigned): wire APBGameMode class-defaults to the project classes.
// Why: the ported APBGameMode CDO ships with empty PlayerControllerClass/GameStateClass/
// HUDClass/PlayerStateClass/GameSessionClass/DefaultPawnClass, so PIE/simulate/-game fall
// back to engine-default classes and the project gameplay chain never instantiates.
// This file ADDS wiring only -- it does not modify any existing port file (regen-race safe):
// a static initializer registers an OnPostEngineInit hook that patches the APBGameMode CDO.
// The hook runs once per editor/game boot, well before any world spawns a GameMode.
// Diagnostic wiring: the original BP defaults were lost with the asset purge; real values
// (incl. per-mode GameModes like PBGameMode_Tutorial) should supersede this later.
#pragma once

#include "CoreMinimal.h"
#include "Misc/CoreDelegates.h"
#include "UObject/UObjectGlobals.h"
#include "GameFramework/GameMode.h"
#include "GameFramework/HUD.h"
#include "PBGenerated.h"

namespace PBGameModeWiring
{
	static void WireAPBGameModeDefaults()
	{
		if (APBGameMode* CDO = GetMutableDefault<APBGameMode>())
		{
			CDO->PlayerControllerClass = APBPlayerController::StaticClass();
			CDO->GameStateClass        = APBGameState::StaticClass();
			CDO->HUDClass              = APBHUD::StaticClass();
			CDO->PlayerStateClass      = APBPlayerState::StaticClass();
			CDO->GameSessionClass      = APBGameSession::StaticClass();
			CDO->DefaultPawnClass      = APBCharacter::StaticClass();
			UE_LOG(LogTemp, Log, TEXT("PBWire: APBGameMode defaults wired to project classes (PC/GameState/HUD/PlayerState/GameSession/DefaultPawn)."));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("PBWire: APBGameMode CDO not available -- wiring skipped."));
		}
	}

	struct FRegisterAPBGameModeWiring
	{
		FRegisterAPBGameModeWiring()
		{
			FCoreDelegates::OnPostEngineInit.AddStatic(&WireAPBGameModeDefaults);
		}
	};
	static FRegisterAPBGameModeWiring GPBGameModeWiringRegister;
} // namespace PBGameModeWiring
