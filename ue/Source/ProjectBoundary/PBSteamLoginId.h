// uniqid-v1 (route A): make the NMT_Login UniqueId pass the retail DS's platform-user gates.
//
// Why: with the NULL online subsystem, ULocalPlayer::GetPreferredUniqueNetId() falls back to
// UOnlineEngineInterface::GetUniquePlayerId(), i.e. FUniqueNetIdString(hostname, "NULL").
// PendingNetGame builds NMT_Login from that (Runtime/Engine/Private/PendingNetGame.cpp:264),
// so the retail DS rejects the connection in GameMode::PreLogin ("Illegal platform user").
//
// ULocalPlayer::GetPreferredUniqueNetId() returns CachedUniqueNetId when it is valid, so seeding
// it with FUniqueNetIdString(SteamID64, "SSS") makes the Login carry type "SSS" + the 7656... id.
// "SSS" is the retail DS's own default online subsystem name: AGameModeBase::PreLogin rejects a
// valid UniqueId whose GetType() != IOnlineSubsystem::Get()->GetSubsystemName() with
// "incompatible_unique_net_id". (FUniqueNetIdRepl serializes an out-of-table type as
// TypeHash_Other + TypeString, which the DS resolves back to "SSS".)
//
// The other half of the gate is the URL option PlatformUniqueNetIDJsonString, which the retail
// client adds from ULocalPlayer::GetGameLoginOptions(); PBOnlineStack::PumpTravel appends it to the
// travel URL and this module supplies its value ("Steam:<SteamID64>").
#pragma once

#include "CoreMinimal.h"

class ULocalPlayer;

namespace PBSteamLoginId
{
	/** Override LocalPlayer's cached unique net id with an SSS-type id (SteamID64 string). */
	void ApplyToLocalPlayer(ULocalPlayer* LocalPlayer, const FString& SteamId64);

	/** Finds the game's first local player (Game/PIE world) and applies the override; logs and returns false if none. */
	bool ApplyToFirstLocalPlayer(const FString& SteamId64);

	/**
	 * Value of the PlatformUniqueNetIDJsonString URL option the retail DS requires in NMT_Login.
	 * Default: "Steam:<SteamID64>" (the retail client formats "<platform>:<uniqueid>").
	 * Overridable for experiments via env PB_PLATFORM_UNIQUEID_JSON.
	 */
	FString GetPlatformUniqueNetIdJsonValue(const FString& SteamId64);
}
