// E-stage: placeholder implementations for native methods omitted by PBGenerated.h (Tutorials port).
// F deep-water stage: added UPBSettingWidget / UPBPromptManager / UPBOptions / UPBSoundManager /
// UPBCustomizeUIManager / UPBMainMenuManager surfaces used by the newly ported BP classes.
#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/LocalPlayer.h"
#include "TimerManager.h"
#include "Framework/Application/SlateApplication.h"
#include "Framework/Application/NavigationConfig.h"
#include "InputCoreTypes.h"
#include "Components/InputComponent.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompNativeExt, Log, All);

// smoke-visible call records (extern'd by PBRecompSmokeCommandlet.cpp)
int32 GPBRecompSoundUISoundCalls = 0;
FName GPBRecompLastUISoundID;
int32 GPBRecompGameMusicCalls = 0;
FName GPBRecompLastMusicID;
int32 GPBRecompPBOptionsResetCalls = 0;
int32 GPBRecompPopUpCalls = 0;
FText GPBRecompLastPopUpTitle;
int32 GPBRecompExitTutorialPopUpCalls = 0;
int32 GPBRecompOnConfirmCalls = 0;
bool GPBRecompLastOnConfirm = false;
int32 GPBRecompSetNormalNavCalls = 0;
int32 GPBRecompStartKillCameraCalls = 0;
float GPBRecompLastStartKillCameraDelay = 0.0f;
int32 GPBRecompSettingTrySaveCalls = 0;

// round 24 (fname report): the four FName globals live in the .data BSS tail and are written at
// startup by _initterm thunks (FName ctor from a wide literal), so they were unreadable on disk.
// Resolved names:
//   TrySave   -> "K2_ShowSaveConfirmPage"  (global 0x145C889D0)
//   TryBack   -> "K2_TryBack"              (global 0x145C889E0)
//   TryReset  -> "K2_ShowResetConfirmPage" (global 0x145C889A8)
//   UpdateMemberIcons -> "K2_UpdateMemberIcons" (global 0x145C8C530)
// Shipping tail: UObject::FindFunctionChecked(this, FName) -> ProcessEvent(fn, nullptr).
// Recompiled port uses FindFunction + null check: FindFunctionChecked Fatals when the BP event is
// missing, and a bare UPBSettingWidget / UPBWidget has no BP receiver.
static UFunction* PBRecompFindBPFunctionOrLog(UObject* Obj, const TCHAR* Name)
{
	UFunction* Fn = Obj ? Obj->FindFunction(FName(Name)) : nullptr;
	if (!Fn)
	{
		UE_LOG(LogPBRecompNativeExt, Verbose, TEXT("%s: BP event '%s' has no receiver in the recompiled class"),
			Obj ? *Obj->GetClass()->GetName() : TEXT("null"), Name);
	}
	return Fn;
}

void UPBWidget::UpdateMemberIcons()
{
	// native 0x16F9660 -> 0x141898590: ProcessEvent(FindFunctionChecked(FName global 0x145C8C530
	// "K2_UpdateMemberIcons"), nullptr). The shipping receiver is GameEffect_BP_C (not recompiled yet)
	// so on recompiled receivers this is a null-safe no-op; smoke uses a test subclass as receiver.
	if (UFunction* Fn = PBRecompFindBPFunctionOrLog(this, TEXT("K2_UpdateMemberIcons")))
	{
		ProcessEvent(Fn, nullptr);
	}
}

void APBGameMode::UpdateGameServerJoinability(bool bJoinable)
{
	// native: exec thunk 0x17F7500 -> 0x164CB50 = `mov byte ptr [rcx+0x418], dl ; ret`
	// (3 instructions) => just store the bool. Field at 0x418 is not in the dumper schema
	// (hole 0x418..0x430) -> declared as bGameServerJoinable in PBGenerated.h.
	bGameServerJoinable = bJoinable;
}

void UPBSystemLibrary::SetGameData(UObject* WorldContextObject, const FString& Key, const FString& Value)
{
	// TODO(E): native UPBSystemLibrary::SetGameData not reconstructed; game-data store is a no-op.
}

void UPBMainMenuManager::InGameReturnPrevious(UCommonActivatableWidget* CurrentWidget)
{
	// TODO(E): native UPBMainMenuManager::InGameReturnPrevious not reconstructed; navigation back is a no-op.
}

void UPBMainMenuManager::ReturnPrevious(UCommonActivatableWidget* CurrentWidget)
{
	// TODO(E): native UPBMainMenuManager::ReturnPrevious not reconstructed; navigation back is a no-op.
}

// ---- F deep-water stage ----

void UPBSettingWidget::TrySave()
{
	// native 0x16F88E0 (135B, also reached by HandleLeaveOptionList 0x16CDAB0 = jmp):
	//   if (!GEngine->GetEngineSubsystem<UPBOptions>()->HasAnyChanged()) return;
	//   ProcessEvent(FindFunctionChecked("K2_ShowSaveConfirmPage"), nullptr);
	++GPBRecompSettingTrySaveCalls;   // round14 smoke asserts HandleLeaveOptionList -> TrySave
	UPBOptions* Opt = GEngine ? GEngine->GetEngineSubsystem<UPBOptions>() : nullptr;
	if (!Opt || !Opt->HasAnyChanged())
	{
		return;
	}
	if (UFunction* Fn = PBRecompFindBPFunctionOrLog(this, TEXT("K2_ShowSaveConfirmPage")))
	{
		ProcessEvent(Fn, nullptr);
	}
}

void UPBSettingWidget::TryBack()
{
	// native 0x16F8880 -> 0x141861990: ProcessEvent(FindFunctionChecked("K2_TryBack"), nullptr); no gate.
	if (UFunction* Fn = PBRecompFindBPFunctionOrLog(this, TEXT("K2_TryBack")))
	{
		ProcessEvent(Fn, nullptr);
	}
}

void UPBSettingWidget::TryReset()
{
	// native 0x16F88D0 -> 0x141861890: ProcessEvent(FindFunctionChecked("K2_ShowResetConfirmPage"), nullptr).
	if (UFunction* Fn = PBRecompFindBPFunctionOrLog(this, TEXT("K2_ShowResetConfirmPage")))
	{
		ProcessEvent(Fn, nullptr);
	}
}

bool UPBOptions::HasAnyChanged()
{
	// native 0x169A980: walk SettingOptionMap (TMap<FName, UPBSettingOption*>) and return true if any
	// option has bIsDirty (native offset 0x65; use the field name in the recompiled layout).
	for (const TPair<FName, UPBSettingOption*>& It : SettingOptionMap)
	{
		if (It.Value && It.Value->bIsDirty)
		{
			return true;
		}
	}
	return false;
}

void UPBSettingWidget::HandleLeaveOptionList()
{
	// native 0x16CDAB0 = `jmp 0x1416F88E0` — the very same body as TrySave, so it IS TrySave.
	TrySave();
}

void UPBSettingWidget::CheckNeedToSave(const FScriptDelegate& InHoldEvent)
{
	// TODO(F): native UPBSettingWidget::CheckNeedToSave not reconstructed; the save-hold callback is dropped.
}

// ---- native round 27 (popup report): UPBPromptManager data plane (Phase 1 of 3) ----
//
// Native skeleton shared by ExitTutorialPopUp (0x1712280) and PopUp (0x172A560):
//   build the 0x58B entry (Title@+8, Description@+0x20, TArray<Option*>@+0x38, TDelegate OnExit@+0x48;
//   Option = {FText@0, TDelegate@0x18}) -> PromptEntries(this+0x40).Insert(entry, 0)
//   -> if (this+0x50 == 0 && Cast<ULocalPlayer>(GetOuter()):
//        Mgr = LP->GetSubsystem<PBMainMenuManager>()   [GetSubsystemInternal(LP+0xd8, class)]
//        if (Mgr) { ShowPrompt(Mgr, &Entries.Last()); this+0x50 = 1; } }
// ShowPrompt 0x14172CE20: if (Mgr->MainMenuLayout @0x190) { AddWidget(PromptStack @Layout+0x298,
//   ActivatablePromptWidgetClass @Mgr+0x198); if (Cast<PBPopUpWidget>(W)) apply data -> ProcessEvent("K2_RefreshPopUp"); }
//   (this+0x50 is set whenever Mgr != null, even when no layout/widget exists.)
// Phase 1 implemented here: entries + InPromptOptionClick(+0x30) + manager resolution + bPromptShown(+0x50)
// + the option-click dispatch (0x141702AF0). Phase 2 (AddWidget -> apply -> K2_RefreshPopUp) needs
// UUMG_Prompt_C + Slate and is NOT reconstructed (headless cannot reach it; documented boundary).
static UPBMainMenuManager* PBRecompPromptGetManager(UPBPromptManager* Self)
{
	if (!Self)
	{
		return nullptr;
	}
	ULocalPlayer* LP = Cast<ULocalPlayer>(Self->GetOuter());   // [this+0x20] OuterPrivate
	if (!LP)
	{
		return nullptr;
	}
	return LP->GetSubsystem<UPBMainMenuManager>();              // native GetSubsystemInternal(LP+0xd8, class)
}

static void PBRecompPromptTryShow(UPBPromptManager* Self)
{
	UPBMainMenuManager* Mgr = PBRecompPromptGetManager(Self);
	if (!Mgr)
	{
		return;
	}
	// native ShowPrompt reads Mgr->MainMenuLayout (+0x190) and ActivatablePromptWidgetClass (+0x198).
	// PBGenerated's UPBMainMenuManager layout is shifted (SDK fields missing) -> read the native offsets.
	UPBMainMenuLayout* Layout = *reinterpret_cast<UPBMainMenuLayout**>(reinterpret_cast<uint8*>(Mgr) + 0x190);
	UClass* WidgetClass = *reinterpret_cast<UClass**>(reinterpret_cast<uint8*>(Mgr) + 0x198);
	if (Layout && WidgetClass)
	{
		// Phase 2 boundary: PromptStack = Layout+0x298 -> AddWidget(WidgetClass) -> Cast<PBPopUpWidget> ->
		// apply Title/Description/Options/Delegates -> ProcessEvent("K2_RefreshPopUp"). Not reconstructed.
		UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBPromptManager: layout present; widget-side show not reconstructed (Phase 2 boundary)"));
	}
	Self->bPromptShown = true;   // native: set whenever Mgr != null (even without layout/widget)
}

// native 0x141702AF0 (PopUp option lambda capture {index, manager}):
//   obj = TWeakObjectPtr::Get(this+0x30); fn = FindFunction(obj, *(FName*)(this+0x38));
//   ProcessEvent(obj, fn, &index).  Exposed (non-static) so smoke can drive the index dispatch.
void PBRecompPromptInvokeOption(UPBPromptManager* PM, int32 Index)
{
	if (!PM || PM->InPromptOptionClick.GetFunctionName().IsNone())
	{
		return;
	}
	if (UObject* Obj = PM->InPromptOptionClick.GetUObject())
	{
		if (UFunction* Fn = Obj->FindFunction(PM->InPromptOptionClick.GetFunctionName()))
		{
			int32 Idx = Index;
			Obj->ProcessEvent(Fn, &Idx);
		}
	}
}

void UPBPromptManager::PopUp(const FText& MenuTitle, const FText& MenuDescription, const TArray<FText>& OptionTexts, const FScriptDelegate& InClick)
{
	// native 0x172A560 (real body reached from exec thunk 0x185A330 tail call).
	++GPBRecompPopUpCalls;   // keep the smoke-visible record
	GPBRecompLastPopUpTitle = MenuTitle;
	// NB: the header names this parameter InPromptOptionClick, which would shadow the member (C4458 as error) -> InClick.
	this->InPromptOptionClick = InClick;   // native: this+0x30 <- 4th arg (FScriptDelegate, 16B)

	FPBRecompPromptEntry E;
	E.Title = MenuTitle;
	E.Description = MenuDescription;
	for (int32 i = 0; i < OptionTexts.Num(); ++i)
	{
		FPBRecompPromptOption O;
		O.Text = OptionTexts[i];
		O.OnClick = TDelegate<void()>::CreateLambda([this, i]() { PBRecompPromptInvokeOption(this, i); });
		E.Options.Add(O);
	}
	E.OnExit = TDelegate<void(class UWidget*)>::CreateLambda([this](class UWidget* W)
	{
		// native 0x141711510 -> 0x14170B510 (OnPromptClosed): remove widget from Menu/Prompt stack, then
		// if entries remain arm timer 0x1436562C0 (unidentified). Phase 3 boundary: not reconstructed.
		(void)W;
	});

	PromptEntries.Insert(E, 0);   // native: TArray<Entry>::Insert(entry, 0)
	if (!bPromptShown)
	{
		PBRecompPromptTryShow(this);
	}
}

void UPBPromptManager::ExitTutorialPopUp()
{
	// native 0x1712280: hard-coded NSLOCTEXT("PopUpPage", ...) texts; option order is LEAVE TUTORIAL then CANCEL.
	++GPBRecompExitTutorialPopUpCalls;   // keep the smoke-visible record
	FPBRecompPromptEntry E;
	E.Title = NSLOCTEXT("PopUpPage", "MENU", "MENU");
	E.Description = NSLOCTEXT("PopUpPage", "YOU ARE IN TUTORIAL", "YOU ARE IN TUTORIAL");
	{
		FPBRecompPromptOption O;
		O.Text = NSLOCTEXT("PopUpPage", "LEAVE TUTORIAL", "LEAVE TUTORIAL");
		O.OnClick = TDelegate<void()>::CreateLambda([this]()
		{
			// native 0x141711620 -> APBPlayerController-related 0x1415AE4B0 (leave-tutorial action; unidentified).
			// Phase 3 boundary: not reconstructed.
		});
		E.Options.Add(O);
	}
	{
		FPBRecompPromptOption O;
		O.Text = NSLOCTEXT("PopUpPage", "CANCEL", "CANCEL");
		O.OnClick = TDelegate<void()>::CreateLambda([this]()
		{
			// native 0x141711700 -> APBPlayerController::CloseExitTutorial (0x15A9280). Phase 3 boundary.
		});
		E.Options.Add(O);
	}
	E.OnExit = TDelegate<void(class UWidget*)>::CreateLambda([this](class UWidget* W)
	{
		// native 0x141711480 -> 0x14170B510 + CloseExitTutorial. Phase 3 boundary: not reconstructed.
		(void)W;
	});

	PromptEntries.Insert(E, 0);
	if (!bPromptShown)
	{
		PBRecompPromptTryShow(this);
	}
}

void APBPlayerController::OnConfirm(bool bConfirm)
{
	// native 0x1842B50 (exec thunk) -> 0x1415B7250 (body ~0x1C6B; funclet 0x15B7280 is the same function).
	//   0x1415B7267..0x1415B7350: if (Queue.Num()>0) E = Queue.Last(); Queue.RemoveAt(Num-1,1,true)
	//   0x1415B7355..0x1415B73B6: Callback.ExecuteIfBound(bConfirm)
	//   0x1415B73BD..0x1415B73EA: if (Queue.Num()>0) ProcessEvent(this, "NotifyOnConfirmMessageShowUp", &Queue.Last())
	//   (the decompiler "HasSelectedRole"/"GetActiveCameraComponent" names were false: they are FName!=None
	//    and FWeakObjectPtr::Get inside TDelegate::ExecuteIfBound.)
	// Keep the call counters: smoke round12 asserts OnConfirmFromUI(true) -> +1 and LastOnConfirm==true.
	++GPBRecompOnConfirmCalls;
	GPBRecompLastOnConfirm = bConfirm;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("APBPlayerController::OnConfirm(%d) queue=%d"), bConfirm ? 1 : 0, ConfirmInfoQueue.Num());

	if (ConfirmInfoQueue.Num() <= 0)
	{
		return;
	}

	// LIFO pop of the last FConfirmInfo (copy ctor / RemoveAt semantics).
	FConfirmInfo Info = ConfirmInfoQueue.Last();
	ConfirmInfoQueue.RemoveAt(ConfirmInfoQueue.Num() - 1, 1, true);

	// TDelegate::ExecuteIfBound(bConfirm): name != None -> obj=weak.Get() -> obj->FindFunction(name)
	// -> ProcessEvent(fn, &bConfirm). (native calls FindFunction then FindFunctionChecked; a single
	// FindFunction + ProcessEvent is equivalent and null-safe in the recompiled build.)
	if (!Info.Callback.GetFunctionName().IsNone())
	{
		if (UObject* Target = Info.Callback.GetUObject())
		{
			if (UFunction* Fn = Target->FindFunction(Info.Callback.GetFunctionName()))
			{
				Target->ProcessEvent(Fn, &bConfirm);
			}
		}
	}

	// Queue still has pending entries -> re-show the new top via the PC's BP event
	// (FindFunctionChecked("NotifyOnConfirmMessageShowUp") + ProcessEvent(this, fn, &Next)).
	if (ConfirmInfoQueue.Num() > 0)
	{
		FConfirmInfo Next = ConfirmInfoQueue.Last();
		if (UFunction* Fn = FindFunction(FName(TEXT("NotifyOnConfirmMessageShowUp"))))
		{
			ProcessEvent(Fn, &Next);
		}
	}
}

// ---- native round 25 (killcam report): SetNormalNavigationConfig + StartKillCamera ----

// native 0x15C2570 (785B): 8 x TMap<FKey, EUINavigation>::Add on
//   FSlateApplication::Get().GetNavigationConfig()->KeyEventRules.
// Shipping: FSlateApplication::CurrentApplication (global 0x145D74488) -> NavigationConfig TSharedRef
// (@+0x4A8, controller @+0x4B0) -> FNavigationConfig::KeyEventRules @+0x58.
// FKey globals (resolved from the _initterm ASCII-literal thunks) and values:
//   Left->Left(0), Gamepad_DPad_Left->Left, Right->Right(1), Gamepad_DPad_Right->Right,
//   Up->Up(2), Gamepad_DPad_Up->Up, Down->Down(3), Gamepad_DPad_Down->Down
// = exactly FNavigationConfig's constructor defaults (NavigationConfig.cpp); the mirror
// SetOptionsNavigationConfig (0x15C2890) removes the 4 horizontal ones, so this restores "normal".
void PBRecompApplyNormalNavRules(FNavigationConfig& Nav)
{
	TMap<FKey, EUINavigation>& Rules = Nav.KeyEventRules;
	Rules.Add(EKeys::Left,               EUINavigation::Left);
	Rules.Add(EKeys::Gamepad_DPad_Left,  EUINavigation::Left);
	Rules.Add(EKeys::Right,              EUINavigation::Right);
	Rules.Add(EKeys::Gamepad_DPad_Right, EUINavigation::Right);
	Rules.Add(EKeys::Up,                 EUINavigation::Up);
	Rules.Add(EKeys::Gamepad_DPad_Up,    EUINavigation::Up);
	Rules.Add(EKeys::Down,               EUINavigation::Down);
	Rules.Add(EKeys::Gamepad_DPad_Down,  EUINavigation::Down);
}

void APBPlayerController::SetNormalNavigationConfig()
{
	// KEEP: smoke asserts GPBRecompSetNormalNavCalls (warmup=no increment; ShowSelectWeaponWidget +1).
	++GPBRecompSetNormalNavCalls;

	// native derefs CurrentApplication without a null check; headless commandlets have no Slate.
	if (!FSlateApplication::IsInitialized())
	{
		return;
	}
	TSharedRef<FNavigationConfig> Nav = FSlateApplication::Get().GetNavigationConfig();
	PBRecompApplyNormalNavRules(*Nav);
}

// StartKillCamera native body: 0x15C55E0..0x15C57D4 (500B, five .pdata chunks). NOTE: the Ghidra
// decompile file FUN_15c55e0.cpp spills into the next unrelated function at 0x15C57E0 — ignore that.
//   if (bKillCameraStarted[0x6B8]) return;
//   TM = GetWorld()->GetTimerManager(); if (TM.IsTimerActive(handle[0x6C0])) return;
//   if (Delay > 0) TM.SetTimer(handle, TFunction{[this]{Body}}, Delay, loop=false, FirstDelay=-1.0f);
//   else Body();
// Body (0x15A0050, 255B): flag=1; StartKillCamLocation(0x6A0) := Pawn ? Pawn->GetActorLocation()
//   : PlayerCameraManager->GetCameraLocation(); if (!KillCamFocusActor[0x698]) Z += 600.0f;
//   if (MyPBHUD[0x5A8]) MyPBHUD->ProcessEvent("K2_StartKillCamera");
//   ProcessEvent("NotifyStartKillCamera");  (FName globals resolved via fname map)
static void PBRecompKillCameraTimer(APBPlayerController* PC)
{
	if (!PC)
	{
		return;
	}
	PC->bKillCameraStarted = true;

	FVector Loc = FVector::ZeroVector;
	if (APawn* P = PC->GetPawn())                 // AController::Pawn @0x250
	{
		Loc = P->GetActorLocation();              // Root @0x130 -> ComponentToWorld.Translation @0x1D0
	}
	else if (PC->PlayerCameraManager)             // @0x2B8; native derefs without a check
	{
		Loc = PC->PlayerCameraManager->GetCameraLocation();   // vtable+0x718
	}
	PC->StartKillCamLocation = Loc;               // @0x6A0

	if (PC->KillCamFocusActor == nullptr)         // @0x698
	{
		PC->StartKillCamLocation.Z += 600.0f;     // 0x14437E128
	}

	if (PC->MyPBHUD)                              // @0x5A8
	{
		if (UFunction* Fn = PBRecompFindBPFunctionOrLog(PC->MyPBHUD, TEXT("K2_StartKillCamera")))
		{
			PC->MyPBHUD->ProcessEvent(Fn, nullptr);
		}
	}
	if (UFunction* Fn = PBRecompFindBPFunctionOrLog(PC, TEXT("NotifyStartKillCamera")))
	{
		PC->ProcessEvent(Fn, nullptr);
	}
}

void APBPlayerController::StartKillCamera(float DelayTime)
{
	// smoke-visible call record (kept)
	++GPBRecompStartKillCameraCalls;
	GPBRecompLastStartKillCameraDelay = DelayTime;

	if (bKillCameraStarted)                       // 0x15C5603: cmp byte [rcx+0x6B8],0 ; jne return
	{
		return;
	}
	UWorld* KillWorld = GetWorld();
	if (!KillWorld)
	{
		return;                                   // native derefs GetWorld() unchecked; guard for headless
	}
	FTimerManager& TM = KillWorld->GetTimerManager();
	if (TM.IsTimerActive(KillCameraTimerHandle))  // 0x143651F10 FindTimer + Status != Paused(2)
	{
		return;
	}

	if (DelayTime > 0.0f)
	{
		// 0x1436562C0 InternalSetTimer(handle, delegate, Rate=Delay, bLoop=0, FirstDelay=-1.0f @0x1441E1B54)
		TM.SetTimer(KillCameraTimerHandle,
			TFunction<void()>([this]() { PBRecompKillCameraTimer(this); }),
			DelayTime, /*bLoop*/ false, /*FirstDelay*/ -1.0f);
	}
	else
	{
		// 0x15C5686..0x15C56A7: invoker thunk 0x1415A5D10 -> body 0x15A0050, executed immediately
		PBRecompKillCameraTimer(this);
	}
}

UPBUserWidget* APBPlayerController::GetOnDeathWidget()
{
	// native 0x15B0EA0: `add rcx,0x7b4 ; jmp 0x141BE1AA0` and 0x141BE1AA0 = TWeakObjectPtr::Get
	// (object index/serial table lookup). SDK field at offset 0x7b4 = OptionWidget,
	// TWeakObjectPtr<UPBUserWidget>. => return OptionWidget.Get().
	return OptionWidget.Get();
}

void APBPlayerController::SaveGameData()
{
	// native 0x86AFF0 = **`ret 0`** (single instruction): this build's SaveGameData is an empty
	// no-op. Kept empty to match the shipping binary (no placeholder log anymore).
}

void APBPlayerController::UnBindGameInputComponetKey()
{
	// native 0x15C9C30 (25B, FUN_15c9c30): walk InputComponent's action bindings backwards and
	// remove those whose ActionName equals the FName literal whose string is at rdata 0x144979ff0.
	// That address points at the inline "Scoreboard" string (next: RotationRate/OpenFeedback/...).
	// The decompiled field layout matches UE4.27 FInputActionBinding: +2 = bPaired bit, +4 = FName.
	UInputComponent* IC = InputComponent;
	if (!IC)
	{
		return;
	}
	static const FName ScoreboardActionName(TEXT("Scoreboard"));
	for (int32 i = IC->GetNumActionBindings() - 1; i >= 0; --i)
	{
		if (IC->GetActionBinding(i).GetActionName() == ScoreboardActionName)
		{
			IC->RemoveActionBinding(i);
		}
	}
}

EInputDevice UPBOptions::GetCurrentActivateInputDevice(bool bOnlyGamepad)
{
	// native 0x16971D0 (16B, not in .pdata/src_index — disassembled via capstone):
	//   test dl,dl ; je ret_field ; cmp byte [rcx+0x40],0 ; mov al,2 ; je ret_2 ; ret_field: movzx eax,[rcx+0x40] ; ret
	// => bOnlyGamepad && CurrentInputDevice == Keyboard(0) -> XboxController(2); else CurrentInputDevice.
	// CurrentInputDevice = SDK field at offset 0x40 (EInputDevice) — matches [rcx+0x40].
	if (bOnlyGamepad && CurrentInputDevice == EInputDevice::Keyboard)
	{
		return EInputDevice::XboxController;
	}
	return CurrentInputDevice;
}

TArray<FKey> UPBOptions::GetKeysOfInput(FName Input, float AxisScale, bool bUseSpecificDevice, EInputDevice SpecificInputDevice)
{
	// TODO(F): native input rebind tables not reconstructed; empty key list.
	return TArray<FKey>();
}

void UPBOptions::ResetGameUserSettings(FName OptionName, EPBOptionsTypes Type)
{
	// TODO(F): native reset not reconstructed; records the call for smoke evidence.
	++GPBRecompPBOptionsResetCalls;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBOptions::ResetGameUserSettings '%s' type=%d (placeholder)"), *OptionName.ToString(), (int32)Type);
}

void UPBOptions::ResetInputKey(EInputDevice InputDevice, FName InputName)
{
	// TODO(F): native reset not reconstructed; records the call for smoke evidence.
	++GPBRecompPBOptionsResetCalls;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBOptions::ResetInputKey dev=%d '%s' (placeholder)"), (int32)InputDevice, *InputName.ToString());
}

void UPBSoundManager::ClearAllSoundsAndVoices()
{
	// TODO(F): audio backend absent; record-only.
	++GPBRecompSoundUISoundCalls; // any clearing counts as a sound-manager call
}

void UPBSoundManager::ContinueToPlayCurrentBGMusic()
{
	// native 0x1751040 (jmp target): [0x104]=[0xfc](FadeInVolume); [0x108]=[0x100](FadeInSpeed);
	// flags byte 0x10c = (flags & 0xfe) | 2  (clear bit0, set bit1).
	CurrentBGMusicFadeVolume = FadeInVolume;
	CurrentBGMusicFadeSpeed = FadeInSpeed;
	BGMusicFadeFlags = (BGMusicFadeFlags & 0xfe) | 2;
}

void UPBSoundManager::PauseCurrentBGMusic()
{
	// native 0x1771F60: flags byte 0x10c |= 3; [0x104]=[0xf4](FadeOutVolume); [0x108]=[0xf8](FadeOutSpeed).
	BGMusicFadeFlags |= 3;
	CurrentBGMusicFadeVolume = FadeOutVolume;
	CurrentBGMusicFadeSpeed = FadeOutSpeed;
}

void UPBSoundManager::StopCurrentBGMusic()
{
	// TODO(F): audio backend absent; record-only.
}

void UPBSoundManager::StopInGameSoundByEventGroup(FName InEventGroup)
{
	// TODO(F): audio backend absent; record-only.
}

void UPBSoundManager::TriggerEvent_CharacterSound2D(const FName InSoundEventID)
{
	// TODO(F): audio backend absent; record-only.
}

void UPBSoundManager::TriggerEvent_CharacterSoundAttached(const FName InSoundEventID, USceneComponent* AttachComponent, float VolumeMultiplier, float PitchMultiplier)
{
	// TODO(F): audio backend absent; record-only.
}

void UPBSoundManager::TriggerEvent_GameMusic(FName InMusicID)
{
	++GPBRecompGameMusicCalls;
	GPBRecompLastMusicID = InMusicID;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBSoundManager::TriggerEvent_GameMusic '%s' (record-only, no audio backend)"), *InMusicID.ToString());
}

void UPBSoundManager::TriggerEvent_InGameSoundAtLocation(const FName InSoundEventID, FName InEventGroup, const FVector& InLocation)
{
	// TODO(F): audio backend absent; record-only.
}

void UPBSoundManager::TriggerEvent_InGameSoundAttached(const FName InSoundEventID, FName InEventGroup, USceneComponent* AttachComponent, EAttachLocation::Type LocationType)
{
	// TODO(F): audio backend absent; record-only.
}

void UPBSoundManager::TriggerEvent_UISound(const FName InSoundEventID)
{
	++GPBRecompSoundUISoundCalls;
	GPBRecompLastUISoundID = InSoundEventID;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBSoundManager::TriggerEvent_UISound '%s' (record-only, no audio backend)"), *InSoundEventID.ToString());
}

void UPBSoundManager::TriggerOtherSoundEvent(FName InSoundEventID)
{
	// TODO(F): audio backend absent; record-only.
}

void UPBSoundManager::TriggerRoleSoundEvent(FName InSoundEventID, EPBRole InRoleType, APBCharacter* InSpeaker)
{
	// TODO(F): audio backend absent; record-only.
}

void UPBCustomizeUIManager::ExitRange(float ExitRangeLevelDelayTime)
{
	// TODO(F): native UPBCustomizeUIManager::ExitRange not reconstructed; placeholder.
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBCustomizeUIManager::ExitRange %.2f (placeholder)"), ExitRangeLevelDelayTime);
}

void UPBMainMenuManager::PushInGameMenu(TSubclassOf<UCommonActivatableWidget> ActivatableWidgetClass)
{
	// native: exec thunk 0x1823340 -> 0x172CDF0 = `rcx=[this+0x190] ; jmp 0x1416A5040`
	//   -> `rcx=[rcx+0x290] ; jmp 0x141686A60` = UCommonActivatableWidgetContainerBase::AddWidget(class).
	// SDK: +0x190 = MainMenuLayout (UPBMainMenuLayout*), +0x290 = InGameMenuStack (UCommonActivatableWidgetStack).
	// (PBGenerated types InGameMenuStack as UObject* — generator simplification.)
	if (MainMenuLayout)
	{
		if (UCommonActivatableWidgetStack* Stack = Cast<UCommonActivatableWidgetStack>(MainMenuLayout->InGameMenuStack))
		{
			Stack->AddWidget(ActivatableWidgetClass);
		}
	}
}

// ---- F deep-water stage round 3 (HitTargetFeedbackFork dependencies) ----

APBWeapon* APBCharacter::GetCurrentWeapon() const
{
	// native 0x17BA810 (exec thunk body): `mov rax,[rcx+0x18a8] ; mov [r8],rax`
	// => return CurrentWeapon (0x18a8 in the SDK schema).
	return CurrentWeapon;
}

float APBCharacter::GetAimingRatio() const
{
	// native 0x1562D50 (from GetAimingRatio exec thunk 0x17BA340):
	//   al = CurrentHandsState(0x1881) - 5 ; if (al <= 2 && CurrentWeapon(0x18a8)) return *(float*)(CurrentWeapon+0x15d0) ; else 0
	// states 5..7 = UndeployingWeapon / DeployedWeapon / DeployingWeapon.
	if ((uint8)CurrentHandsState >= 5 && (uint8)CurrentHandsState <= 7 && CurrentWeapon)
	{
		return CurrentWeapon->AimingRatio;   // field @0x15d0 in native, added to PBGenerated APBWeapon
	}
	return 0.0f;
}

float APBCharacter::GetAirTightness() const
{
	// native 0x17BA400 (exec thunk body): if (DamageNormalComponent(0x1648))
	//   return *(float*)(DNC + 0x140)  (0x140 = UPBDamageNormalComponent::AirTightness)
	// else return 80.0f (rodata 0x14496ecf8); no call to UPBDamageNormalComponent::GetAirTightness.
	if (DamageNormalComponent)
	{
		return DamageNormalComponent->AirTightness;
	}
	return 80.0f;
}

float APBCharacter::GetMaxAirTightness() const
{
	// native 0x17BAD50 (exec thunk body):
	//   if (!DamageNormalComponent(0x1648)) return 80.0f;
	//   rax = *(float**)(DNC + 0x160); xmm1 = *rax; return max(xmm1, 0)
	if (!DamageNormalComponent)
	{
		return 80.0f;
	}
	const float* MaxPtr = DamageNormalComponent->MaxAirTightnessPtr;
	if (!MaxPtr)
	{
		return 0.0f;   // native derefs without null check; guard added for safety
	}
	return FMath::Max(*MaxPtr, 0.0f);
}

float APBCharacter::GetAirTightnessPercentage() const
{
	// native 0x17BA440 (exec thunk body):
	//   if (!DamageNormalComponent(0x1648)) return 1.0f;
	//   else return *(float*)(DNC + 0x168) * *(float*)(DNC + 0x140)   (0x140 = AirTightness)
	if (!DamageNormalComponent)
	{
		return 1.0f;
	}
	return DamageNormalComponent->AirTightnessPercentageFactor * DamageNormalComponent->AirTightness;
}

float UPBDamageNormalComponent::GetAirTightness() const
{
	// TODO(F): native damage model not reconstructed.
	return 0.0f;
}

float UPBDamageNormalComponent::GetMaxAirTightness() const
{
	// TODO(F): native damage model not reconstructed.
	return 0.0f;
}

UPBWeaponPartManager* APBWeapon::GetWeaponPartMgr() const
{
	// native 0x1887B20 (exec thunk body): mov rax,[rcx+0x1630]; mov [r8],rax -> return field @0x1630
	// (0x1630 absent from our generated APBWeapon skeleton -> added as WeaponPartMgr in PBGenerated.h).
	return WeaponPartMgr;
}

TMap<EPBPartSlotType, UPartDataHolderComponent*> UPBWeaponPartManager::GetWeaponSlotPartMap(const APBWeapon* InWeapon)
{
	// native 0x15F4260 (thunk 0x188E360; symbol native_rva 0x1BAE710 is a TLS guard decoy):
	//   TMap::Find(this+0x30 = WeaponSlotMap, InWeapon)  [stride 0x60: key@0, hash-next@0x58]
	//   -> hit : copy of element+8 = FWeaponSlotPartInfo::TypePartMap (TMap copy, FUN_140b3c940)
	//   -> miss: copy of the all-zero default TMap @0x1459b1160  => empty map
	// Return by value: TMap copy semantics match the native copy of the entry's map.
	const FWeaponSlotPartInfo* Found = WeaponSlotMap.Find(const_cast<APBWeapon*>(InWeapon));
	if (!Found)
	{
		return TMap<EPBPartSlotType, UPartDataHolderComponent*>();
	}
	return Found->TypePartMap;
}

UMeshComponent* UPartDataHolderComponent::GetPartMesh1P() const
{
	// native 0x1797910 (exec thunk body): mov rax,[rcx+0x1ed0]; mov [r8],rax
	// 0x1ed0 = UPartDataHolderComponent::PartMesh1P (SDK schema: class UMeshComponent; our generated field is UObject*).
	return Cast<UMeshComponent>(PartMesh1P);
}

bool UBlueprintFunctions::GetScreenPositionFromWorldLocation(UObject* WorldContextObject, const FVector& WorldLocation, FVector2D& ScreenPosition)
{
	// TODO(F): PB projection helper not reconstructed; reports off-screen so the hit fork keeps its fallback layout.
	(void)WorldContextObject; (void)WorldLocation;
	ScreenPosition = FVector2D::ZeroVector;
	return false;
}

UGESAsyncAction_ListenForGameplayEvent* UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(UObject* WorldContextObject, const FGameplayTag& EventName, bool bOnlyTriggerOnce)
{
	// TODO(F): gameplay-event backend absent; null return keeps the BP guard path faithful.
	(void)WorldContextObject; (void)EventName; (void)bOnlyTriggerOnce;
	return nullptr;
}

void UGESAsyncAction_ListenForGameplayEvent::Activate()
{
	// TODO(F): gameplay-event backend absent; no-op.
}

bool UGESAsyncAction_ListenForGameplayEvent::GetPayload(int32& OutPayload)
{
	OutPayload = 0;
	return false;
}

// ---- F deep-water stage round 4 (PlayerController_BP dependencies) ----

int32 GPBRecompPBOptionsFloatSetCalls = 0;
FName GPBRecompLastFloatOptionName;
float GPBRecompLastFloatOptionValue = 0.0f;

APBCharacter* APBPlayerController::GetPBCharacter() const
{
	// native exec thunk body 0xCA5070: `mov rax,[rcx+0x5b0]; mov [r8],rax`
	// -> return PBCharacter (SDK schema offset 0x5b0, APBCharacter*). No null-check, no cast.
	return PBCharacter;
}

bool APBCharacter::IsInCharacterLifeStatus(EPBCharacterLifeStatus InStatus) const
{
	// native: exec thunk 0x17BB830 -> 0x156B8F0 = `cmp byte ptr [rcx+0x20e0], dl ; sete al ; ret`
	// 0x20e0 = APBCharacter::CharacterLifeStatus (SDK schema, EPBCharacterLifeStatus)
	return CharacterLifeStatus == InStatus;
}

float UPBOptions::GetFloatOption(FName OptionName)
{
	// native thunk 0x1834250 -> 0x1697650: rcx = [this+0x270] (PBGameUserSettings, schema off 624);
	// null -> 0.0f; else tail-call 0x175C640 = 39-branch FName(ANSI literal) chain returning the
	// matching float field (offsets 0x124..0x1bc = the 39 contiguous float props of
	// UProjectBoundaryUserSettings); unknown name -> 0.0f.
	// NB: the BP callers pass "MouseSpeed"/"MouseADSSpeed" which are NOT in this 39-name table (the
	// shipping binary also returns 0 for them) — do not "fix" the names here.
	UProjectBoundaryUserSettings* S = PBGameUserSettings;
	if (!S)
	{
		return 0.0f;
	}
#define PB_GET_FLOAT_OPTION(FIELD) if (OptionName == FName(TEXT(#FIELD))) { return S->FIELD; }
	PB_GET_FLOAT_OPTION(MouseSensitivity)
	PB_GET_FLOAT_OPTION(MouseHorizontalSensitivity)
	PB_GET_FLOAT_OPTION(MouseVerticalSensitivity)
	PB_GET_FLOAT_OPTION(MouseSensitivityADS)
	PB_GET_FLOAT_OPTION(MouseHorizontalSensitivityADS)
	PB_GET_FLOAT_OPTION(MouseVerticalSensitivityADS)
	PB_GET_FLOAT_OPTION(GamepadSpeed)
	PB_GET_FLOAT_OPTION(GamepadSpeedX)
	PB_GET_FLOAT_OPTION(GamepadSpeedY)
	PB_GET_FLOAT_OPTION(GamepadADSSpeed)
	PB_GET_FLOAT_OPTION(GamepadADSSpeedX)
	PB_GET_FLOAT_OPTION(GamepadADSSpeedY)
	PB_GET_FLOAT_OPTION(MotionSpeed)
	PB_GET_FLOAT_OPTION(MotionSpeedX)
	PB_GET_FLOAT_OPTION(MotionSpeedY)
	PB_GET_FLOAT_OPTION(MotionADSSpeed)
	PB_GET_FLOAT_OPTION(MotionADSSpeedX)
	PB_GET_FLOAT_OPTION(MotionADSSpeedY)
	PB_GET_FLOAT_OPTION(LeftDeadZone)
	PB_GET_FLOAT_OPTION(RightDeadZone)
	PB_GET_FLOAT_OPTION(MainVolumn)
	PB_GET_FLOAT_OPTION(MusicVolumn)
	PB_GET_FLOAT_OPTION(ConversationVolumn)
	PB_GET_FLOAT_OPTION(EffectVolumn)
	PB_GET_FLOAT_OPTION(VoiceChatVolume)
	PB_GET_FLOAT_OPTION(Brightness)
	PB_GET_FLOAT_OPTION(FOV)
	PB_GET_FLOAT_OPTION(IMAGEENHANCE)
	PB_GET_FLOAT_OPTION(GunFunnel_Red)
	PB_GET_FLOAT_OPTION(GunFunnel_Green)
	PB_GET_FLOAT_OPTION(GunFunnel_Blue)
	PB_GET_FLOAT_OPTION(GunFunnel_LineWidth)
	PB_GET_FLOAT_OPTION(GunFunnel_Length)
	PB_GET_FLOAT_OPTION(HotLine_Red)
	PB_GET_FLOAT_OPTION(HotLine_Green)
	PB_GET_FLOAT_OPTION(HotLine_Blue)
	PB_GET_FLOAT_OPTION(HotLine_Length)
	PB_GET_FLOAT_OPTION(HotLine_LineWidth)
	PB_GET_FLOAT_OPTION(HDRBrightness)
#undef PB_GET_FLOAT_OPTION
	return 0.0f;
}

void UPBOptions::SetFloatOption(FName OptionName, float Value)
{
	// TODO(F): native options store not reconstructed; records the call for smoke evidence.
	++GPBRecompPBOptionsFloatSetCalls;
	GPBRecompLastFloatOptionName = OptionName;
	GPBRecompLastFloatOptionValue = Value;
}

void UPBSoundManager::StopFlushingKeysWhenLostFocus(const UObject* WorldContextObject, bool NewStop)
{
	// TODO(F): input flushing backend absent; no-op.
	(void)WorldContextObject; (void)NewStop;
}

void UBlueprintFunctions::SetLayerVisibility(const UObject* WorldContextObject, APlayerController* Player, EWidgetContainerType Type, ESlateVisibility InVisibility)
{
	// TODO(F): PB viewport layer stack not reconstructed; no-op.
	(void)WorldContextObject; (void)Player; (void)Type; (void)InVisibility;
}

void UPBOptions::SaveOptions()
{
	// TODO(F): native options persistence not reconstructed; no-op.
}

void UPBGameViewportClient::SetLayerVisibility(const UObject* WorldContextObject, APlayerController* Player, EWidgetContainerType Type, ESlateVisibility InVisibility)
{
	// TODO(F): PB viewport layer stack not reconstructed; no-op.
	(void)WorldContextObject; (void)Player; (void)Type; (void)InVisibility;
}

void UPBMainMenuWidget::BackLastFocus()
{
	// TODO(F): native focus-history restore not reconstructed; no-op.
}

void UPBMainMenuWidget::ToShow()
{
	// TODO(F): native menu-widget show animation not reconstructed; no-op.
}
