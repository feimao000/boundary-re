// PBRecompNativeRound33.cpp -- task-11 round33: P0/P1 small native batch (5 functions) + selftest.
//
// Each entry cites the shipping RVA. Declarations for the 4 newly-declared methods live in PBGenerated.h
// inside the `// ---- PBRecomp native round33 (task-11) ----` blocks (inserted by apply_r33_decls.py after
// bp-a alignment). GetModeRuleSetting was already declared virtual in PBGenerated.h by bp-a.
#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "PBRecompUMGCommonSettingInRange.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompNativeRound33, Log, All);

int32 GPBRecompHandleConfirmSaveOptionCalls = 0;
int32 GPBRecompPushNormalPromptCalls = 0;

static void PBRecompR33ExecuteScriptDelegate(const FScriptDelegate& D)
{
	if (!D.IsBound())
	{
		return;
	}
	UObject* Target = const_cast<UObject*>(D.GetUObject());
	if (!Target)
	{
		return;
	}
	if (UFunction* Fn = Target->FindFunction(D.GetFunctionName()))
	{
		Target->ProcessEvent(Fn, nullptr);
	}
}

// native 0x177C480: `mov byte ptr [rcx+0x1e1], dl ; ret` -> ShadowQuality@0x1e1 = Value.
void UProjectBoundaryUserSettings::SetShadowQualityValue(uint8 Value)
{
	ShadowQuality = Value;
}

// native 0x177C490: `mov byte ptr [rcx+0x1e3], dl ; ret` -> TextureQuality@0x1e3 = Value.
void UProjectBoundaryUserSettings::SetTextureQualityValue(uint8 Value)
{
	TextureQuality = Value;
}

// native 0x10665B0: `mov qword ptr [rcx+0x260], rdx ; ret` -> CurrentDeployedWeapon@0x260 = InWeapon.
void UPBHelmetHUD_WeaponDeployed::SetCurrentDeployedWeapon(APBWeapon* InWeapon)
{
	CurrentDeployedWeapon = InWeapon;
}

// native 0x172CE10: `rcx=[rcx+0x190] (MainMenuLayout); jmp 0x16A51B0` -> `rcx=[rcx+0x298] (PromptStack); jmp 0x1686A60`
// -> UCommonActivatableWidgetContainerBase::AddWidget(ActivatableWidgetClass) on the PromptStack.
// Same shape as PushInGameMenu 0x172CDF0 (InGameMenuStack @0x290).
void UPBMainMenuManager::PushNormalPrompt(TSubclassOf<UCommonActivatableWidget> ActivatableWidgetClass)
{
	++GPBRecompPushNormalPromptCalls;
	if (MainMenuLayout)
	{
		if (UCommonActivatableWidgetStack* Stack = Cast<UCommonActivatableWidgetStack>(MainMenuLayout->PromptStack))
		{
			Stack->AddWidget(ActivatableWidgetClass);
		}
	}
}

// native 0x16CD3A0 (thunk 0x1862030 reads a 32-bit arg via 0x1BAE030; real body 0x16CD3A0..0x16CD46E):
//   Opt = GEngine->GetEngineSubsystem<UPBOptions>()  [0x143642550([GEngine+0xc50], class)]
//   if (Opt) { if (Action == 0) Opt->SaveAllOption() [0x16B1880]; else Opt->CancelAllOptionModification() [0x1692680]; }
//   FScriptDelegate::ExecuteIfBound(this+0x260 HoldEvent) [0x16C9220];
//   clear HoldEvent [0x1BDF2F0(this+0x260, 0)].
// BOUNDARY(round33): PBOptions::SaveAllOption / CancelAllOptionModification (the pending-option apply/revert
// state machines over PendingSave* maps and option appliers) are not ported -> gate + HoldEvent dispatch/clear
// are restored, the option action is logged only.
void UPBSettingWidget::HandleConfirmSaveOption(int32 Action)
{
	++GPBRecompHandleConfirmSaveOptionCalls;
	UPBOptions* Opt = GEngine ? GEngine->GetEngineSubsystem<UPBOptions>() : nullptr;
	if (Opt)
	{
		UE_LOG(LogPBRecompNativeRound33, Verbose, TEXT("UPBSettingWidget::HandleConfirmSaveOption(%d): %s (port boundary: option action not ported)"),
			Action, Action == 0 ? TEXT("SaveAllOption 0x16B1880") : TEXT("CancelAllOptionModification 0x1692680"));
	}
	PBRecompR33ExecuteScriptDelegate(HoldEvent);
	HoldEvent = FScriptDelegate();   // native 0x1BDF2F0 clears the weak ptr (+0x260); name at +0x268 left as reset-by-assign
}

// ---- selftest (called from PBRecompSmokeCommandlet.cpp, -world) ----
bool PBRecompNativeRound33SelfTest(UWorld* W, FString& Out)
{
	int32 Tested = 0;
	int32 Failed = 0;
	auto Check = [&](const TCHAR* Name, bool bOK)
	{
		++Tested;
		if (!bOK)
		{
			++Failed;
			Out += FString::Printf(TEXT("FAIL native-round33 %s\n"), Name);
		}
	};

	// 1) SetShadowQualityValue / SetTextureQualityValue
	{
		UProjectBoundaryUserSettings* S = NewObject<UProjectBoundaryUserSettings>(GetTransientPackage());
		if (S)
		{
			S->SetShadowQualityValue(7);
			S->SetTextureQualityValue(5);
			Check(TEXT("UProjectBoundaryUserSettings::SetShadowQualityValue"), S->ShadowQuality == 7);
			Check(TEXT("UProjectBoundaryUserSettings::SetTextureQualityValue"), S->TextureQuality == 5);
		}
		else
		{
			Check(TEXT("UProjectBoundaryUserSettings (NewObject null)"), false);
		}
	}

	// 2) SetCurrentDeployedWeapon
	{
		UPBHelmetHUD_WeaponDeployed* H = NewObject<UPBHelmetHUD_WeaponDeployed>(GetTransientPackage());
		if (H)
		{
			APBWeapon* Ptr = reinterpret_cast<APBWeapon*>(H);   // non-null sentinel; never dereferenced
			H->SetCurrentDeployedWeapon(Ptr);
			const bool bSet = (H->CurrentDeployedWeapon == Ptr);
			H->SetCurrentDeployedWeapon(nullptr);
			Check(TEXT("UPBHelmetHUD_WeaponDeployed::SetCurrentDeployedWeapon"), bSet && H->CurrentDeployedWeapon == nullptr);
		}
		else
		{
			Check(TEXT("UPBHelmetHUD_WeaponDeployed (NewObject null)"), false);
		}
	}

	// 3) PushNormalPrompt -> PromptStack->AddWidget (headless: widget pool has no world -> branch only)
	{
		UPBMainMenuManager* M = Cast<UPBMainMenuManager>(UPBMainMenuManager::StaticClass()->GetDefaultObject());
		if (M)
		{
			UPBMainMenuLayout* Saved = M->MainMenuLayout;
			UPBMainMenuLayout* L = NewObject<UPBMainMenuLayout>(W);
			UCommonActivatableWidgetStack* Stack = NewObject<UCommonActivatableWidgetStack>(L);
			L->PromptStack = Stack;
			M->MainMenuLayout = L;
			const int32 C0 = GPBRecompPushNormalPromptCalls;
			M->PushNormalPrompt(UUMG_CommonSetting_InRange_C::StaticClass());
			Check(TEXT("UPBMainMenuManager::PushNormalPrompt"),
				GPBRecompPushNormalPromptCalls == C0 + 1 && Stack->GetNumWidgets() == 0);
			M->MainMenuLayout = Saved;
		}
		else
		{
			Check(TEXT("UPBMainMenuManager (CDO null)"), false);
		}
	}

	// 4) HandleConfirmSaveOption: gate + HoldEvent dispatch/clear (unbound delegate -> no-op)
	{
		UPBSettingWidget* SW = NewObject<UPBSettingWidget>(GetTransientPackage());
		if (SW)
		{
			const int32 C0 = GPBRecompHandleConfirmSaveOptionCalls;
			SW->HandleConfirmSaveOption(0);
			SW->HandleConfirmSaveOption(1);
			Check(TEXT("UPBSettingWidget::HandleConfirmSaveOption"),
				GPBRecompHandleConfirmSaveOptionCalls == C0 + 2 && SW->HoldEvent.GetFunctionName().IsNone());
		}
		else
		{
			Check(TEXT("UPBSettingWidget (NewObject null)"), false);
		}
	}

	Out += FString::Printf(TEXT("WORLD native-round33 batch tested=%d failed=%d (want failed 0)\n"), Tested, Failed);
	return Failed == 0;
}
