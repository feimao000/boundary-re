#include "ProjectBoundary.h"
#include "GameplayTagsManager.h"
#include "Misc/NetworkVersion.h"
#include "Modules/ModuleManager.h"

// FNetworkVersion gate (netver-v1). The retail Shipping DS rejects the recompiled -game client's
// Hello checksum 6289939 ("ProjectBoundary 1.0.0.0, NetCL: 17155196, EngineNetVer: 17,
// GameNetVer: 0") with NMT_Upgrade(0xE4EFB10E) + OutdatedClient. 0xE4EFB10E (3840913678) was
// read directly out of that NMT_Upgrade packet on the wire (data channel message type 0x02
// + uint32 LE; see RE/out/netver/runs/sniff_v2/relay_hex.log and parsed_frames.txt).
// Bind before the first GetLocalNetworkVersion() call (module startup runs before the game
// instance and before the travel Hello). UEngine::Init later calls SetProjectVersion("1.0.0.0"),
// which invalidates the cached checksum, so the delegate is also honoured for the actual Hello.
static constexpr uint32 GPBRetailDSNetworkVersion = 0xE4EFB10Eu; // 3840913678

static uint32 PBGetRetailDSNetworkVersion()
{
	return GPBRetailDSNetworkVersion;
}

class FProjectBoundaryModule : public FDefaultGameModuleImpl
{
public:
	virtual void StartupModule() override
	{
		FDefaultGameModuleImpl::StartupModule();

		// netver-v1: make the client Hello advertise the retail DS's network version.
		FNetworkVersion::GetLocalNetworkVersionOverride.BindStatic(&PBGetRetailDSNetworkVersion);
		UE_LOG(LogTemp, Display, TEXT("PBOnline: FNetworkVersion::GetLocalNetworkVersionOverride -> %u (0x%08X, retail DS NMT_Upgrade value)"),
			GPBRetailDSNetworkVersion, GPBRetailDSNetworkVersion);

		// 在模块启动时注册本工程使用的标签；不依赖关卡或外部配置文件。
		UGameplayTagsManager& Tags = UGameplayTagsManager::Get();
		for (const TCHAR* Name : { TEXT("Event.Character.Killed"), TEXT("Event.Character.Rescued"),
			TEXT("Event.Character.KillEnemy"), TEXT("Event.Character.ArmorDestroy"),
			TEXT("Event.Character.KnockedDown") })   // bp-a r41: PBGameState_Purge_BP_C listener tag
		{
			Tags.AddNativeGameplayTag(FName(Name), TEXT("ProjectBoundary GES"));
		}
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FProjectBoundaryModule, ProjectBoundary, "ProjectBoundary");
