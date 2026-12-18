#include "Entry.h"
#include "GameOffsets.h"

#include <Windows.h>
#include <thread>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <memory>
#include <mutex>
#include <cstdlib>

#include "../SDK.hpp"
#include "../SDK/Engine_parameters.hpp"
#include "../SDK/ProjectBoundary_parameters.hpp"
#include "../Libs/safetyhook.hpp"
#include "../Libs/json.hpp"

#include "../Logging/LogManager.h"
#include "../Config/Config.h"
#include "../Hooking/HookCore.h"
#include "../Server/Replication.h"
#include "../Server/LateJoin.h"
#include "../Server/RoundManager.h"
#include "../Server/Backend.h"
#include "../Client/AutoConnect.h"
#include "../API/ExternalCommandPipe.h"
#include "../API/APIInternal.h"
#include "IntegrityProof.h"
#include "../Server/PlayerNaming.h"

using namespace SDK;

// ======================================================
//  Global variables
// ======================================================

uintptr_t BaseAddress = 0x0;
LibReplicate* libReplicate = nullptr; // was static in original, but extern needed by other modules
ExternalCommandPipe* g_CmdFramework = nullptr;
static std::mutex g_CmdFrameworkMutex;

// ---- RE 2026-12-16: client-side probes for the lobby-beacon search chain ----
static safetyhook::InlineHook gProbeSearchInit;
static safetyhook::InlineHook gProbeBeaconSpawn;

static void ProbeLog(const char *msg)
{
    FILE *f = nullptr;
    // 路径约定（见 REPRODUCE.md）：优先用环境变量 PB_PROBE_LOG；未设置时写到进程工作目录下的 client_probe.log
    const char *logPath = std::getenv("PB_PROBE_LOG");
    if (!logPath || !*logPath) logPath = "client_probe.log";
    if (fopen_s(&f, logPath, "a") == 0 && f)
    {
        fprintf(f, "%s\n", msg);
        fclose(f);
    }
}

static safetyhook::InlineHook gProbeGameStateRetry;

// APBGameState retry tick (FUN_165e5b0): client crashed here with this==NULL
// (read at null+0x258 = param[0x4b]) right after the beacon connection succeeded.
// Guard: skip the call when this is null so the client survives; log everything.
static void ProbeGameStateRetry_Detour(void *self)
{
    char b[128];
    sprintf_s(b, "[CLI-PROBE] gameStateRetry FUN_165e5b0 this=%llx%s",
              static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(self)),
              self ? "" : "  (NULL -> skipped)");
    ProbeLog(b);
    if (!self)
        return;
    gProbeGameStateRetry.call<void>(self);
}

static safetyhook::InlineHook gProbeConnect;

// PBLobbyBeaconClient::ConnectToLobby (FUN_165d8a0): computes host:(gamePort+1)
// and InitClient()s the beacon connection. Log attempt + outcome (DestSessionId
// at this+0x2C8 is only set on success).
struct ProbeFStr { const wchar_t *Data; int Num; int Max; };

static void ProbeLogStr(const char *tag, const void *fstr)
{
    const ProbeFStr *fs = reinterpret_cast<const ProbeFStr *>(fstr);
    char out[512] = {0};
    if (fs && fs->Data && fs->Num > 0)
    {
        int len = WideCharToMultiByte(CP_UTF8, 0, fs->Data, fs->Num, out, sizeof(out) - 1, nullptr, nullptr);
        if (len < 0) len = 0;
        out[len] = 0;
    }
    char line[700];
    sprintf_s(line, "%s [%s]", tag, out);
    ProbeLog(line);
}

static void ProbeConnect_Detour(void *self, void *result)
{
    ProbeLog("[CLI-PROBE] ConnectToLobby FUN_165d8a0 attempt");
    gProbeConnect.call<void>(self, result);
    ProbeLogStr("[CLI-PROBE] ConnectToLobby destSessionId=", reinterpret_cast<char *>(self) + 0x2C8);
}

static void ProbeSearchInit_Detour(void *self)
{
    ProbeLog("[CLI-PROBE] FUN_14172fe00 search-init CALLED");
    gProbeSearchInit.call<void>(self);
}

struct ProbeFString { const wchar_t *Data; int Num; int Max; };

static void ProbeLogFString(const char *tag, const void *fstr)
{
    const ProbeFString *fs = reinterpret_cast<const ProbeFString *>(fstr);
    char out[512] = {0};
    if (fs && fs->Data && fs->Num > 0)
    {
        int len = WideCharToMultiByte(CP_UTF8, 0, fs->Data, fs->Num, out, sizeof(out) - 1, nullptr, nullptr);
        if (len < 0) len = 0;
        out[len] = 0;
    }
    char line[700];
    sprintf_s(line, "%s [%s]", tag, out);
    ProbeLog(line);
}

static void ProbeBeaconSpawn_Detour(void *self, void *result)
{
    ProbeLog("[CLI-PROBE] FUN_14165dca0 beacon-client-spawn CALLED");
    gProbeBeaconSpawn.call<void>(self, result);
    ProbeLogFString("[CLI-PROBE] after spawn hostport=", reinterpret_cast<char *>(self) + 0x128);
    char b[160];
    sprintf_s(b, "[CLI-PROBE] after spawn manager+0x120=%llx",
              static_cast<unsigned long long>(*reinterpret_cast<uintptr_t *>(reinterpret_cast<char *>(self) + 0x120)));
    ProbeLog(b);
}

// ======================================================
//  Pipe join callback
// ======================================================

static bool OnJoinFromPipe(const std::string& ip, const std::string& token)
{
    (void)token;

    ClientDebugLog("[PIPE] Join request received: " + ip);
    return QueueConnectToMatch(ip);
}

// Process termination is left to Windows. Explicit DLL unloaders must call
// this outside DllMain so Stop() can join without holding the loader lock.
extern "C" __declspec(dllexport) void ShutdownPayloadCommandFramework()
{
    ExternalCommandPipe* framework = nullptr;
    bool calledFromListener = false;
    {
        std::lock_guard<std::mutex> lock(g_CmdFrameworkMutex);
        if (g_CmdFramework != nullptr && g_CmdFramework->IsListenerThread())
        {
            calledFromListener = true;
        }
        else
        {
            framework = g_CmdFramework;
            g_CmdFramework = nullptr;
        }
    }

    if (calledFromListener)
    {
        ClientDebugLog("[PIPE] Shutdown must be requested by an external owner thread.");
        return;
    }
    if (framework != nullptr)
    {
        framework->Stop();
        delete framework;
    }
}

// ======================================================
//  DllMain
// ======================================================

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        std::thread t(MainThread);
        t.detach();
    }

    return TRUE;
}

// ======================================================
//  MainThread — full server/client initialization
// ======================================================

void MainThread()
{
    ClientDebugLog("[BOOT] DLL injected, starting...");
    try
    {
        // Calms down the ui font missing panic
        InitMessageBoxHook();

        BaseAddress = (uintptr_t)GetModuleHandleA(nullptr);

        UC::FMemory::Init(GameOffsets::Resolve(BaseAddress, GameOffsets::Memory::FMemoryInit));

        if (std::string(GetCommandLineA()).contains("-server"))
        {
            amServer = true;
        }

        while (!UWorld::GetWorld())
        {
            if (amServer)
            {
                *reinterpret_cast<__int8*>(BaseAddress + GameOffsets::Memory::ServerModeFlag0) = 0;
                *reinterpret_cast<__int8*>(BaseAddress + GameOffsets::Memory::ServerModeFlag1) = 1;
            }

            Sleep(10);
        }

        // DebugLocateSubsystems();
        // DebugDumpSubsystemsToFile();

        if (amServer)
        {
            // ---- Server path ----

            InitServerHooks();
            ServerLog("[SERVER] Hooks installed.");

            // Wait for world
            ServerLog("[SERVER] Waiting for UWorld...");
            while (!UWorld::GetWorld())
                Sleep(10);
            ServerLog("[SERVER] UWorld is ready.");

            // Initialize LibReplicate exactly like original code
            libReplicate = new LibReplicate(
                LibReplicate::EReplicationMode::Minimal,
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::InitListen),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::CreateChannel),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::SetChannelActor),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::ReplicateActor),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::FMemoryMalloc),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::FMemoryFree),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::OrigNotifyControlMessage),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::CreateNamedNetDriver),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::ActorChannelClose),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::SetWorld),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::CallPreReplication),
                GameOffsets::Resolve(BaseAddress, GameOffsets::LibReplicate::SendClientAdjustment));
            ServerLog("[SERVER] LibReplicate initialized.");

            // Initialize LateJoinManager
            gLateJoinManager = new LateJoinManager(
                DidProcStartMatch,
                PlayerRespawnAllowedMap,
                nullptr // ReportRoomStarted callback — can be wired later
            );
            ServerLog("[SERVER] LateJoinManager initialized.");

            StartServer();

            // Create named-pipe server so ToolBox can read server_status.
            // Must run after StartServer() because LoadConfig() is called inside it.
            if (!MatchPipeName.empty())
            {
                auto framework = std::make_unique<ExternalCommandPipe>();
                framework->SetPipeName(MatchPipeName);
                framework->SetLogCallback([](const std::string& msg) { ServerLog(msg); });
                framework->SetServerStatusCallback([]() -> nlohmann::json {
                    int pc = GetCurrentPlayerCount();
                    std::string round = "Unknown";
                    UWorld* world = UWorld::GetWorld();
                    if (world && world->AuthorityGameMode && world->AuthorityGameMode->GameState)
                    {
                        APBGameState* gs = static_cast<APBGameState*>(world->AuthorityGameMode->GameState);
                        round = gs->RoundState.ToString();
                    }
                    return nlohmann::json{
                        {"state", "READY"},
                        {"player_count", pc},
                        {"round_state", round}
                    };
                });
                // Integrity challenge: ToolBox sends nonce, DLL proves it has the PEM.
                framework->SetDebugCallback([](const nlohmann::json& args) -> nlohmann::json {
                    if (args.contains("integrity_nonce") && args["integrity_nonce"].is_string())
                    {
                        std::string nonce = args["integrity_nonce"].get<std::string>();
                        return nlohmann::json{{"proof", IntegrityProof::Compute(nonce)}};
                    }
                    return nlohmann::json{{"error", "unknown debug command"}};
                });

                if (framework->Start())
                {
                    std::lock_guard<std::mutex> lock(g_CmdFrameworkMutex);
                    g_CmdFramework = framework.release();
                    ServerLog("[SERVER] Command pipe started.");
                }
                else
                {
                    ServerLog("[SERVER] Command pipe FAILED to start.");
                }
            }

            // Heartbeat thread (game + backend)
            StartHeartbeatThread();
        }
        else
        {
            // ---- Client path ----

            // We're client
            LoadClientConfig();

            // Initialize client debug log
            if (ClientDebugLogEnabled)
            {
                std::filesystem::create_directory("clientlogs");

                std::string path = "clientlogs/clientlog-" + CurrentTimestamp() + ".txt";
                clientLogFile.open(path, std::ios::app);

                std::cout << "[CLIENT] Debug logging enabled: " << path << std::endl;
            }

            InitDebugConsole();
            EnableUnrealConsole();

            InitClientHook();

            // ---- RE 2026-12-16: probe the client lobby-beacon search chain ----
            {
                void *pSearchInit = reinterpret_cast<void *>(BaseAddress + 0x172fe00);
                void *pBeaconSpawn = reinterpret_cast<void *>(BaseAddress + 0x165dca0);
                void *pGameStateRetry = reinterpret_cast<void *>(BaseAddress + 0x165e5b0);
                void *pConnect = reinterpret_cast<void *>(BaseAddress + 0x165d8a0);
                gProbeSearchInit = safetyhook::create_inline(pSearchInit, reinterpret_cast<void *>(&ProbeSearchInit_Detour));
                gProbeBeaconSpawn = safetyhook::create_inline(pBeaconSpawn, reinterpret_cast<void *>(&ProbeBeaconSpawn_Detour));
                gProbeGameStateRetry = safetyhook::create_inline(pGameStateRetry, reinterpret_cast<void *>(&ProbeGameStateRetry_Detour));
                gProbeConnect = safetyhook::create_inline(pConnect, reinterpret_cast<void *>(&ProbeConnect_Detour));
                ProbeLog("[CLI-PROBE] hooks installed");
            }

            // Disabled LocalURL override; add a GameOffsets constant before restoring this path.
            // auto dump below
            // std::thread(ClientAutoDumpThread).detach();

            // Init Hotkey Check
            // Only start the hotkey thread if the -debug flag is present
            if (std::string(GetCommandLineA()).find("-debug") != std::string::npos)
            {
                std::thread(HotkeyThread).detach();
            }

            InitClientArmory();

            if (!MatchPipeName.empty())
            {
                auto framework = std::make_unique<ExternalCommandPipe>();
                framework->SetPipeName(MatchPipeName);
                framework->SetJoinCallback(OnJoinFromPipe);
                framework->SetLogCallback([](const std::string& msg) { ClientDebugLog(msg); });

                if (framework->Start())
                {
                    std::lock_guard<std::mutex> lock(g_CmdFrameworkMutex);
                    g_CmdFramework = framework.release();
                }
            }

            bool hasInitialMatchTarget = false;
            {
                std::lock_guard<std::mutex> lock(MatchIPMutex);
                hasInitialMatchTarget = !MatchIP.empty();
            }
            if (hasInitialMatchTarget)
            {
                AutoConnectToMatchFromCmdline();
            }

            /*
            Sleep(10 * 1000);

            UCommonActivatableWidget* widget = nullptr;
            reinterpret_cast<UPBMainMenuManager_BP_C*>(getObjectsOfClass(UPBMainMenuManager_BP_C::StaticClass(), false).back())->GetTopMenuWidget(&widget);
            widget->SetVisibility(ESlateVisibility::Hidden);
            widget->DeactivateWidget();

            UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"open 73.130.167.222", nullptr);
            */

            // UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"open 127.0.0.1", nullptr);
        }
    }
    catch (...)
    {
        ServerLog("[ERROR] Unhandled exception in MainThread!");
        ServerLog("Press ENTER to exit...");
        std::cin.get();
    }
}
