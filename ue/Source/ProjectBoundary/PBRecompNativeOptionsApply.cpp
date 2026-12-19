// PBRecompNativeOptionsApply.cpp -- task-11 round35: first real bodies of the option Apply* family.
//
// Native evidence (shipping RVAs):
//   ApplyBrightness        0x174C900: `rax=[GEngine]; edx=[rcx+0x188] (Brightness); [rax+0x904]=edx; ret`
//                           -> GEngine->DisplayGamma = Brightness (sdk_schema UEngine@0x904 DisplayGamma).
//   ApplyVSync             0x174E870: FindConsoleVariable("r.VSync", true) -> Set("1"/"0", 0x7000000)
//                           (0x7000000 = ECVF_SetByCommandline; bVSync@0x28).
//   ApplyScoreboardMethod  0x86AFF0: `ret 0` (empty; ICF-shared with SaveGameData 0x86AFF0).
//   ApplyTextChat          0x86AFF0: `ret 0` (empty).
// The remaining Apply* bodies (0x174C8A0..0x174E960) write engine cvars / UGameUserSettings quality
// fields via a generic helper 0x1745110 = FindConsoleVariable(name)->Set("%d", ECVF_SetByGameSetting=0x2000000)
// (and 0x17451B0 for the bool form) -- next round; their declarations+stubs are bp-a's PBCoreRecompOptionSurface.
#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "Engine/Engine.h"
#include "HAL/IConsoleManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompOptionsApply, Log, All);

int32 GPBRecompApplyBrightnessCalls = 0;
int32 GPBRecompApplyVSyncCalls = 0;
int32 GPBRecompApplyScoreboardCalls = 0;
int32 GPBRecompApplyTextChatCalls = 0;

// bp-a's PBCoreRecompOptionSurface.cpp trace (kept in sync so BP-side smoke assertions see the Apply trace)
extern int32 GPBCoreRecompOptionApplyCalls;
extern FString GPBCoreRecompLastOptionApplyName;
static void PBRecompApplyTrace(const TCHAR* Name)
{
	++GPBCoreRecompOptionApplyCalls;
	GPBCoreRecompLastOptionApplyName = Name;
}

// native 0x174C900
void UProjectBoundaryUserSettings::ApplyBrightness()
{
	++GPBRecompApplyBrightnessCalls;
	PBRecompApplyTrace(TEXT("Brightness"));
	if (GEngine)
	{
		GEngine->DisplayGamma = Brightness;
	}
}

// native 0x174E870: GConsoleManager->FindConsoleVariable("r.VSync", true)->Set(bVSync ? "1" : "0", ECVF_SetByCommandline)
void UProjectBoundaryUserSettings::ApplyVSync()
{
	++GPBRecompApplyVSyncCalls;
	PBRecompApplyTrace(TEXT("VSync"));
	if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.VSync"), true))
	{
		CVar->Set(bVSync ? TEXT("1") : TEXT("0"), ECVF_SetByCommandline);
	}
}

// native 0x86AFF0: `ret 0` (empty)
void UProjectBoundaryUserSettings::ApplyScoreboardMethod()
{
	++GPBRecompApplyScoreboardCalls;
	PBRecompApplyTrace(TEXT("ScoreboardMethod"));
}

// native 0x86AFF0: `ret 0` (empty)
void UProjectBoundaryUserSettings::ApplyTextChat()
{
	++GPBRecompApplyTextChatCalls;
	PBRecompApplyTrace(TEXT("TextChat"));
}

// ---- selftest (called from PBRecompSmokeCommandlet.cpp, -world) ----
bool PBRecompNativeOptionsApplySelfTest(UWorld* W, FString& Out)
{
	(void)W;
	int32 Tested = 0;
	int32 Failed = 0;
	auto Check = [&](const TCHAR* Name, bool bOK)
	{
		++Tested;
		if (!bOK)
		{
			++Failed;
			Out += FString::Printf(TEXT("FAIL native-round35 %s\n"), Name);
		}
	};

	UProjectBoundaryUserSettings* S = NewObject<UProjectBoundaryUserSettings>(GetTransientPackage());
	if (S)
	{
		// ApplyBrightness -> GEngine->DisplayGamma
		if (GEngine)
		{
			const float SavedGamma = GEngine->DisplayGamma;
			S->Brightness = 2.25f;
			const int32 B0 = GPBRecompApplyBrightnessCalls;
			S->ApplyBrightness();
			Check(TEXT("UProjectBoundaryUserSettings::ApplyBrightness"),
				GPBRecompApplyBrightnessCalls == B0 + 1 && GEngine->DisplayGamma == 2.25f);
			GEngine->DisplayGamma = SavedGamma;
		}
		else
		{
			Check(TEXT("UProjectBoundaryUserSettings::ApplyBrightness (no GEngine)"), false);
		}

		// ApplyVSync -> r.VSync console variable
		if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.VSync"), true))
		{
			const int32 Old = CVar->GetInt();
			const int32 V0 = GPBRecompApplyVSyncCalls;
			S->bVSync = true;
			S->ApplyVSync();
			const bool bOn = (CVar->GetInt() != 0);
			S->bVSync = false;
			S->ApplyVSync();
			const bool bOff = (CVar->GetInt() == 0);
			Check(TEXT("UProjectBoundaryUserSettings::ApplyVSync"), V0 + 2 == GPBRecompApplyVSyncCalls && bOn && bOff);
			CVar->Set(Old, ECVF_SetByCode);
		}
		else
		{
			Out += TEXT("WORLD native-round35 ApplyVSync skipped (r.VSync cvar not registered)\n");
		}

		// ApplyScoreboardMethod / ApplyTextChat: native `ret 0` empties (port records the call)
		const int32 SC0 = GPBRecompApplyScoreboardCalls, TC0 = GPBRecompApplyTextChatCalls;
		S->ApplyScoreboardMethod();
		S->ApplyTextChat();
		Check(TEXT("UProjectBoundaryUserSettings::ApplyScoreboardMethod"), GPBRecompApplyScoreboardCalls == SC0 + 1);
		Check(TEXT("UProjectBoundaryUserSettings::ApplyTextChat"), GPBRecompApplyTextChatCalls == TC0 + 1);
	}
	else
	{
		Check(TEXT("UProjectBoundaryUserSettings NewObject"), false);
	}

	Out += FString::Printf(TEXT("WORLD native-round35 options-apply tested=%d failed=%d (want failed 0)\n"), Tested, Failed);
	return Failed == 0;
}
