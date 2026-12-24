// uniqid-v1 (route A): seed ULocalPlayer::CachedUniqueNetId with a Steam-shaped FUniqueNetId.
#include "PBSteamLoginId.h"

#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "HAL/PlatformMisc.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/OnlineReplStructs.h"
#include "OnlineSubsystemTypes.h"
#include "UObject/CoreOnline.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBSteamLoginId, Log, All);

namespace
{
	FString DescribeUniqueId(const FUniqueNetIdRepl& Id)
	{
		if (!Id.IsValid())
		{
			return TEXT("INVALID");
		}
		return FString::Printf(TEXT("type=%s contents=%s"), *Id.GetType().ToString(), *Id.ToString());
	}
}

void PBSteamLoginId::ApplyToLocalPlayer(ULocalPlayer* LocalPlayer, const FString& SteamId64)
{
	if (!LocalPlayer)
	{
		return;
	}
	if (SteamId64.IsEmpty() || !SteamId64.IsNumeric())
	{
		UE_LOG(LogPBSteamLoginId, Warning, TEXT("PBOnline: Login UniqueId override skipped (not a numeric SteamID64: '%s')"), *SteamId64);
		return;
	}

	// GetPreferredUniqueNetId() prefers CachedUniqueNetId when it is valid (LocalPlayer.cpp:1634).
	// FUniqueNetIdString with type "Steam" serializes like FUniqueNetIdSteam: TypeHash 3
	// (STEAM_SUBSYSTEM) + ToString() = decimal SteamID64 (FUniqueNetIdSteam::ToString is "%llu").
	// The retail DS's own default online subsystem is "SSS" (OnlineSubsystemSSS): after the game's
	// PreLogin token gate passes, AGameModeBase::PreLogin requires
	// UniqueId.GetType() == IOnlineSubsystem::Get()->GetSubsystemName(), otherwise it answers
	// NMT_Failure "incompatible_unique_net_id". Probed with env PB_UNIQUEID_TYPE: NULL/Steam/
	// Official/MCP/LIVE/EOS/TENCENT/... were all incompatible; "SSS" passed (NMT_Welcome).
	// "SSS" has no entry in OnlineSubsystemUtils' name->hash table, so FUniqueNetIdRepl serializes
	// it as TypeHash_Other(31) + TypeString "SSS" + the numeric contents (same scheme for any
	// out-of-engine subsystem name); the DS resolves the type from the TypeString.
	FName IdType(TEXT("SSS"));
	const FString TypeOverride = FPlatformMisc::GetEnvironmentVariable(TEXT("PB_UNIQUEID_TYPE"));
	if (!TypeOverride.IsEmpty())
	{
		IdType = FName(*TypeOverride);
	}
	const FUniqueNetIdRepl Before = LocalPlayer->GetPreferredUniqueNetId();
	const FUniqueNetIdStringRef NewId = FUniqueNetIdString::Create(SteamId64, IdType);
	LocalPlayer->SetCachedUniqueNetId(NewId);
	const FUniqueNetIdRepl After = LocalPlayer->GetPreferredUniqueNetId();

	UE_LOG(LogPBSteamLoginId, Display, TEXT("PBOnline: Login UniqueId override (CachedUniqueNetId): [%s] -> [%s] (steamId=%s)"),
		*DescribeUniqueId(Before), *DescribeUniqueId(After), *SteamId64);
}

FString PBSteamLoginId::GetPlatformUniqueNetIdJsonValue(const FString& SteamId64)
{
	// Experimental override (lets us probe the DS-side JSON parser without rebuilding).
	const FString Override = FPlatformMisc::GetEnvironmentVariable(TEXT("PB_PLATFORM_UNIQUEID_JSON"));
	if (!Override.IsEmpty())
	{
		return Override;
	}
	// The retail client builds FString::Printf("%s:%s", <platform>, <unique id>) in its
	// GetGameLoginOptions override (exe 0x1416674A0 / 0x1433E1AD0).
	return FString::Printf(TEXT("Steam:%s"), *SteamId64);
}

bool PBSteamLoginId::ApplyToFirstLocalPlayer(const FString& SteamId64)
{
	if (!GEngine)
	{
		return false;
	}
	for (const FWorldContext& Ctx : GEngine->GetWorldContexts())
	{
		if (Ctx.WorldType != EWorldType::Game && Ctx.WorldType != EWorldType::PIE)
		{
			continue;
		}
		UWorld* World = Ctx.World();
		UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
		ULocalPlayer* LocalPlayer = GameInstance ? GameInstance->GetFirstGamePlayer() : nullptr;
		if (!LocalPlayer)
		{
			APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
			LocalPlayer = PC ? PC->GetLocalPlayer() : nullptr;
		}
		if (LocalPlayer)
		{
			ApplyToLocalPlayer(LocalPlayer, SteamId64);
			return true;
		}
	}
	return false;
}
