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
#include "Engine/GameInstance.h"
#include "Engine/GameViewportClient.h"
#include "Kismet/GameplayStatics.h"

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

// ---- native full-restoration round 30 (task-11): smoke-visible records for the remaining-placeholder cleanup ----
int32 GPBRecompSetGameDataCalls = 0;
TMap<FString, FString> GPBRecompGameDataMap;
int32 GPBRecompCheckNeedToSaveCalls = 0;
int32 GPBRecompStopFlushingKeysCalls = 0;
int32 GPBRecompSetLayerVisibilityCalls = 0;
int32 GPBRecompLocalPlayerExitRangeCalls = 0;
float GPBRecompLastExitRangeDelay = 0.0f;
int32 GPBRecompSaveOptionsCalls = 0;
int32 GPBRecompBackLastFocusCalls = 0;
int32 GPBRecompToShowCalls = 0;
int32 GPBRecompAudioBackendCalls = 0;
FName GPBRecompLastAudioEvent;
int32 GPBRecompGESListenCalls = 0;
int32 GPBRecompGESActivateCalls = 0;
int32 GPBRecompGESPayloadCalls = 0;
int32 GPBRecompDamageNormGetCalls = 0;

const TMap<FString, FString>& PBRecompGetGameDataMap() { return GPBRecompGameDataMap; }
void PBRecompResetGameData() { GPBRecompGameDataMap.Reset(); }

// FScriptDelegate::ExecuteIfBound (native 0x16C9220): name != None -> weak.Get() -> FindFunction -> ProcessEvent.
static void PBRecompExecuteScriptDelegate(const FScriptDelegate& D, void* Params = nullptr)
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
		Target->ProcessEvent(Fn, Params);
	}
}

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
	// native thunk 0x1878490 -> body 0x1792BB0 = `mov rcx,rdx ; mov rdx,r8 ; jmp 0x1418CC4D0`.
	// 0x18CC4D0 operates on a process-global TMap<FString,FString> @0x145A02230:
	//   Value non-empty -> FindOrAdd(Key).Value = Value;  Value empty -> Remove(Key).
	// WorldContextObject is unused by the native (the thunk just forwards Key/Value).
	++GPBRecompSetGameDataCalls;
	if (Value.IsEmpty())
	{
		GPBRecompGameDataMap.Remove(Key);
	}
	else
	{
		GPBRecompGameDataMap.Add(Key, Value);
	}
	UE_LOG(LogPBRecompNativeExt, Verbose, TEXT("PBSystemLibrary::SetGameData '%s'='%s' (global map size=%d)"), *Key, *Value, GPBRecompGameDataMap.Num());
}

void UPBMainMenuManager::InGameReturnPrevious(UCommonActivatableWidget* CurrentWidget)
{
	// native thunk 0x1822FB0 -> 0x1717AB0: `rcx=[rcx+0x190]; jmp 0x14169AD10`.
	// 0x169AD10: stack = layout->InGameMenuStack (@0x290); if (CommonActivatableWidgetContainerBase::GetActiveWidget
	// (stack, 0xD9DB00) == CurrentWidget) -> CurrentWidget->DeactivateWidget() (0xD95C30). Otherwise nothing.
	if (!MainMenuLayout)
	{
		return;
	}
	UCommonActivatableWidgetStack* Stack = Cast<UCommonActivatableWidgetStack>(MainMenuLayout->InGameMenuStack);
	if (Stack && CurrentWidget && Stack->GetActiveWidget() == CurrentWidget)
	{
		CurrentWidget->DeactivateWidget();
	}
}

void UPBMainMenuManager::ReturnPrevious(UCommonActivatableWidget* CurrentWidget)
{
	// native thunk 0x1823800 -> 0x172F8F0: `rcx=[rcx+0x190]; jmp 0x1416B1810`.
	// 0x16B1810: if (MenuStack@0x288->GetActiveWidget(0xD9DB00) == CurrentWidget) RemoveWidget(MenuStack, CurrentWidget)
	//            else if (PromptStack@0x298->GetActiveWidget() == CurrentWidget) RemoveWidget(PromptStack, CurrentWidget).
	// 0xDC6DF0 is the null-checked body of UCommonActivatableWidgetContainerBase::RemoveWidget (thunk 0xDD8FC0).
	if (!MainMenuLayout)
	{
		return;
	}
	if (UCommonActivatableWidgetStack* MenuStack = Cast<UCommonActivatableWidgetStack>(MainMenuLayout->MenuStack))
	{
		if (CurrentWidget && MenuStack->GetActiveWidget() == CurrentWidget)
		{
			MenuStack->RemoveWidget(*CurrentWidget);
			return;
		}
	}
	if (UCommonActivatableWidgetStack* PromptStack = Cast<UCommonActivatableWidgetStack>(MainMenuLayout->PromptStack))
	{
		if (CurrentWidget && PromptStack->GetActiveWidget() == CurrentWidget)
		{
			PromptStack->RemoveWidget(*CurrentWidget);
		}
	}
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
	// native thunk 0x1861ED0 -> 0x16C26C0 (216B):
	//   Opt = GEngine->GetEngineSubsystem<UPBOptions>()   [0x143642550([GEngine+0xc50], UPBOptions::StaticClass)]
	//   if (!Opt || !Opt->HasAnyChanged()) { InHoldEvent.ExecuteIfBound() [0x16C9220]; HoldEvent@0x260 = null; return; }
	//   HoldEvent@0x260 = InHoldEvent;
	//   ProcessEvent(this, FindFunctionChecked(FName global 0x145C889D0 = "K2_ShowSaveConfirmPage"), nullptr) [0x18618D0]
	// Port: FindFunction + null check (recompiled widgets have no BP receiver -> safe no-op; smoke uses UUMG_*).
	++GPBRecompCheckNeedToSaveCalls;
	UPBOptions* Opt = GEngine ? GEngine->GetEngineSubsystem<UPBOptions>() : nullptr;
	if (!Opt || !Opt->HasAnyChanged())
	{
		PBRecompExecuteScriptDelegate(InHoldEvent);
		HoldEvent = FScriptDelegate();   // native clears +0x260 (TWeakObjectPtr) and +0x268 (FName)
		return;
	}
	HoldEvent = InHoldEvent;
	if (UFunction* Fn = PBRecompFindBPFunctionOrLog(this, TEXT("K2_ShowSaveConfirmPage")))
	{
		ProcessEvent(Fn, nullptr);
	}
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
	// native thunk 0x1834620 -> 0x16986B0 (692B, 531-line decompile). Shape:
	//   Device = bUseSpecificDevice ? SpecificInputDevice : CurrentInputDevice(+0x40);
	//   if (Device != Keyboard && (Input == "Accept" || Input == "Back")) return global key list
	//       (0x145d68850 / 0x145d68868; fixed gamepad face-button keys);
	//   Settings = Device==0 ? KeyboardInputSettings(+0x250) : (1|3) ? PS4InputSettings(+0x260) : XBOXInputSettings(+0x258);
	//   Table    = Device==0 ? PCTable(+0x88) : (1|3) ? PS4Table(+0x80) : XBOXTable(+0x78);
	//   then resolves the UDataTable row named by Input, filters rows, and reads key arrays from the
	//   input settings maps (0x141759b90 / 0x141759a00 / 0x141758b30) for the requested AxisScale.
	// BOUNDARY(round30): the port's UPBInputSettings/UPBKeyboardInputSettings/UPBXBOXInputSettings/
	// UPBPS4InputSettings are empty UObjects (dumper dumped no props; base UInputSettings layout and the
	// DT_* input tables / rebound-key maps come from non-extracted data assets). Without the settings
	// data there is nothing to enumerate -> empty list (same observable result as before for the port's
	// never-populated settings objects). Device/Input are logged for evidence.
	UE_LOG(LogPBRecompNativeExt, Verbose, TEXT("PBOptions::GetKeysOfInput(%s, axis=%.2f, specific=%d, dev=%d): port boundary (no input-settings data) -> empty"),
		*Input.ToString(), AxisScale, bUseSpecificDevice ? 1 : 0, (int32)SpecificInputDevice);
	return TArray<FKey>();
}

void UPBOptions::ResetGameUserSettings(FName OptionName, EPBOptionsTypes Type)
{
	// native thunk 0x1835390 -> 0x16B0EE0. Shape (per Type):
	//   Type 1 (bool):  default=0x175A200(settings,name); cur=0x175A470(settings,name);
	//                   if (cur!=default) { SetBoolOption(this,name,default) [0x16B2330]; settings->SetBool; ...; notify 0x1691D20 }
	//                   then PendingSaveBoolOptionMap(+0x278) maintenance (TMap::Remove keyed by name).
	//   Type 3 (float): default=0x175C610(settings,name) [reads +0x40 of a global option-data record];
	//                   cur=0x175C640(settings,name); if (cur!=default) { IsValidOption gate; pending TSet update;
	//                   settings->SetFloat; PendingSaveFloatOptionMap(+0x2c8) clear; notify 0x1691D20; }
	//   Type 4 (enum):  default=0x175BDC0(settings,name); cur=0x175C030(settings,name); analogous.
	//   finally settings->vtable[0x270](settings,0) = UGameUserSettings::ApplySettings(false).
	// BOUNDARY(round30): the default-value getters read the game's option-data singleton
	// (0x141562B30 -> 0x141562F50 -> TMap @+0xbe8; option metadata from non-extracted data assets).
	// The port has no default values for options and no UGameUserSettings base layout, so a real reset
	// would have to invent defaults. Restored call shape (record) and left current values untouched.
	++GPBRecompPBOptionsResetCalls;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBOptions::ResetGameUserSettings '%s' type=%d (port boundary: option default source absent)"), *OptionName.ToString(), (int32)Type);
}

void UPBOptions::ResetInputKey(EInputDevice InputDevice, FName InputName)
{
	// native thunk 0x1835460 -> 0x16B1330 (676B). Shape:
	//   Settings = {0: KeyboardInputSettings(+0x250), 1/3: PS4InputSettings(+0x260), 2/4: XBOXInputSettings(+0x258)};
	//   Row = 0x141688E70(optionData(0x141562B30 -> 0x141562F50(idx 0x3c/0x3d/0x3e)), InputName, &default, 1);
	//   for (key in Row->KeysA(+0x20/Num+0x28)) 0x141779FC0(Settings, key);
	//   for (key in Row->KeysB(+0x30/Num+0x38)) 0x141779FC0(Settings, key);
	//   0x1416A9D20(this)  (refresh/notify).
	// BOUNDARY(round30): 0x141688E70 looks the input row up in the game input-settings data tables
	// (0x141562B30 -> global option/input data singleton, TMap @+0xbe8) and the per-device key maps live in
	// the undumped UPB*InputSettings subclasses -> not present in the port. Record + log only.
	++GPBRecompPBOptionsResetCalls;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBOptions::ResetInputKey dev=%d '%s' (port boundary: input settings data absent)"), (int32)InputDevice, *InputName.ToString());
}

void UPBSoundManager::ClearAllSoundsAndVoices()
{
	// native thunk 0x186CD80 -> 0x1750340 (183B): stops/clears the pooled voices (calls 0x1750400, 0x17506A0,
	// 0x1779E40 over this->AllSounds/voice maps).
	// BOUNDARY(round30): UPBSoundManager's voice pools / audio components are runtime UAudioComponent state
	// created by the game's audio backend (no audio device or SoundEventPool data in the recompiled port).
	++GPBRecompAudioBackendCalls;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBSoundManager::ClearAllSoundsAndVoices (port boundary: no audio backend; callee 0x1750340)"));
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
	// native thunk 0x186D6F0 -> 0x1784810 (375B): stops the current BGMusic UAudioComponent from
	// MusicACMap(+0x98) and resets the fade state.
	// BOUNDARY(round30): fade state on the manager is maintained by Pause/Continue above; the actual
	// UAudioComponent exists only with the game audio backend (port has none).
	++GPBRecompAudioBackendCalls;
}

void UPBSoundManager::StopInGameSoundByEventGroup(FName InEventGroup)
{
	// native thunk 0x186D710 -> 0x1784A10 (309B): looks up InEventGroup in InGameSoundEffectMap(+0x110)
	// and stops the matching UAudioComponent(s).
	// BOUNDARY(round30): map is empty in the port (populated by TriggerEvent_InGameSound* from the
	// non-extracted sound-event data); record + track the group name for evidence.
	++GPBRecompAudioBackendCalls;
	GPBRecompLastAudioEvent = InEventGroup;
}

void UPBSoundManager::TriggerEvent_CharacterSound2D(const FName InSoundEventID)
{
	// native thunk 0x186D900 -> 0x1785390 (52B): resolves the character sound event (0x17432D0) and
	// spawns/plays it 2D via the voice/pool helpers.
	// BOUNDARY(round30): sound-event tables + audio backend absent in the port.
	++GPBRecompAudioBackendCalls;
	GPBRecompLastAudioEvent = InSoundEventID;
}

void UPBSoundManager::TriggerEvent_CharacterSoundAttached(const FName InSoundEventID, USceneComponent* AttachComponent, float VolumeMultiplier, float PitchMultiplier)
{
	// native thunk 0x186D990 -> 0x1785850 (95B): sound event 0x17432D0 + attached UAudioComponent
	// (0x1772740), volume/pitch multipliers, AttachComponent.
	// BOUNDARY(round30): sound-event tables + audio backend absent in the port.
	++GPBRecompAudioBackendCalls;
	GPBRecompLastAudioEvent = InSoundEventID;
}

void UPBSoundManager::TriggerEvent_GameMusic(FName InMusicID)
{
	++GPBRecompGameMusicCalls;
	GPBRecompLastMusicID = InMusicID;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBSoundManager::TriggerEvent_GameMusic '%s' (record-only, no audio backend)"), *InMusicID.ToString());
}

void UPBSoundManager::TriggerEvent_InGameSoundAtLocation(const FName InSoundEventID, FName InEventGroup, const FVector& InLocation)
{
	// native thunk 0x186DB80 -> 0x17865A0 (71B): InGameSoundEffectMap(+0x110) / event lookup 0x1743160,
	// spawns a positioned sound at InLocation under InEventGroup (0x1772A20).
	// BOUNDARY(round30): sound-event tables + audio backend absent in the port.
	++GPBRecompAudioBackendCalls;
	GPBRecompLastAudioEvent = InSoundEventID;
}

void UPBSoundManager::TriggerEvent_InGameSoundAttached(const FName InSoundEventID, FName InEventGroup, USceneComponent* AttachComponent, EAttachLocation::Type LocationType)
{
	// native thunk 0x186DCA0 -> 0x1786BA0 (84B): event lookup 0x1743160, attached component 0x1772F10 with
	// LocationType, registered under InEventGroup in InGameSoundEffectMap(+0x110).
	// BOUNDARY(round30): sound-event tables + audio backend absent in the port.
	++GPBRecompAudioBackendCalls;
	GPBRecompLastAudioEvent = InSoundEventID;
}

void UPBSoundManager::TriggerEvent_UISound(const FName InSoundEventID)
{
	++GPBRecompSoundUISoundCalls;
	GPBRecompLastUISoundID = InSoundEventID;
	UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBSoundManager::TriggerEvent_UISound '%s' (record-only, no audio backend)"), *InSoundEventID.ToString());
}

void UPBSoundManager::TriggerOtherSoundEvent(FName InSoundEventID)
{
	// native thunk 0x186DE90 -> 0x17878C0 (45B): event lookup 0x17469D0 + play helper 0x174C2C0.
	// BOUNDARY(round30): sound-event tables + audio backend absent in the port.
	++GPBRecompAudioBackendCalls;
	GPBRecompLastAudioEvent = InSoundEventID;
}

void UPBSoundManager::TriggerRoleSoundEvent(FName InSoundEventID, EPBRole InRoleType, APBCharacter* InSpeaker)
{
	// native thunk 0x186DF20 -> 0x1787B30 (62B): role/speaker voice event (0x17469D0 + 0x174C2C0, speaker
	// selection by role).
	// BOUNDARY(round30): sound-event tables + audio backend absent in the port.
	++GPBRecompAudioBackendCalls;
	GPBRecompLastAudioEvent = InSoundEventID;
}

void UPBCustomizeUIManager::ExitRange(float ExitRangeLevelDelayTime)
{
	// native thunk 0x17D1B00 -> 0x16C9DE0 (83B):
	//   LP = this->Outer (+0x20);  if (LP && LP->IsA(UPBLocalPlayer) [0x18208D0 = PBLocalPlayer::StaticClass])
	//     -> 0x166E250(LP, ExitRangeLevelDelayTime, 0).
	// 0x166E250 (per-LocalPlayer exit-range dispatcher, same shape as the widget-side 0x15AE450):
	//   delay <= 0: immediate path (0x141685260(LP,&handle,0) -> 0x1415402A0 -> 0x1416F4730 -> 0x141686240(LP,5));
	//   delay > 0 : InternalSetTimer(LP+0x70 handle, callback 0x167CD10, delay).
	// BOUNDARY(round30): the timer/exit-range UI state machine on UPBLocalPlayer (handles at LP+0x70,
	// range level widgets, customise screen) is not ported; the cast gate + call is restored and recorded.
	// (The other same-named native, thunk 0x18424A0 -> 0x15AE450, is the widget-side ExitRange; not this UFunction.)
	if (UPBLocalPlayer* LP = Cast<UPBLocalPlayer>(GetOuter()))
	{
		++GPBRecompLocalPlayerExitRangeCalls;
		GPBRecompLastExitRangeDelay = ExitRangeLevelDelayTime;
		UE_LOG(LogPBRecompNativeExt, Log, TEXT("UPBCustomizeUIManager::ExitRange %.2f -> UPBLocalPlayer %s (port boundary: exit-range state machine not ported)"),
			ExitRangeLevelDelayTime, *LP->GetName());
	}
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
	// native thunk-only 0x17D7040: `mov eax,[rcx+0x140]; mov [r8],eax; ret` -> returns float at this+0x140.
	// The symbols_verified row attributes 0x17D7040 to PBCharacter.GetAirTightness, but that is the
	// FName-collision: 0x17D7040 is ICF-merged with PBFlippingBook::GetItemCount (same read at +0x140);
	// +0x140 is UPBDamageNormalComponent::AirTightness (sdk_schema), and APBCharacter::GetAirTightness is
	// the other thunk 0x17BA400 (DNC ? DNC->AirTightness : 80.0f). So this is the component-side getter.
	++GPBRecompDamageNormGetCalls;
	return AirTightness;
}

float UPBDamageNormalComponent::GetMaxAirTightness() const
{
	// native thunk-only 0x17D7470: `rax=[rcx+0x160]; xmm1=*rax; maxss xmm1,0; movss [r8],xmm1; ret`
	// -> max(*MaxAirTightnessPtr@0x160, 0). (APBCharacter::GetMaxAirTightness is the other thunk 0x17BAD50.)
	++GPBRecompDamageNormGetCalls;
	if (const float* P = MaxAirTightnessPtr)
	{
		return FMath::Max(*P, 0.0f);
	}
	return 0.0f;
}

int32 APBGameState::GetRemainingTime() const
{
	// native thunk-only 0x166C460: `mov eax,[rcx+0x340]; ret` -> RemainingTime@0x340 (sdk_schema APBGameState).
	return RemainingTime;
}

bool APBPlayerState::IsInPlayerLifeStatus(EPBPlayerLifeStatus InStatus) const
{
	// native callee 0x16728C0 (thunk 0x1849900 -> enum-arg helper 0x1B6A4D0, real body 0x16728C0):
	// `cmp byte ptr [rcx+0x3d0], dl ; sete al ; ret` -> LastUpdatedPlayerLifeStatus@0x3d0 == InStatus.
	// (Same shape as APBCharacter::IsInCharacterLifeStatus 0x156B8F0; sdk_schema APBPlayerState 0x3d0.)
	return LastUpdatedPlayerLifeStatus == InStatus;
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
	// native thunk 0x1797A10 -> 0x175FB30 (139B):
	//   PC = UGameplayStatics::GetPlayerController(WorldContext, 0) [0x143282DE0];
	//   CameraManager = PC->PlayerCameraManager [0x1434FB080]; if (!CameraManager || !CameraManager->PCOwner) fail;
	//   builds the FSceneView (vtable 0x2c8), transforms WorldLocation by the view-projection matrix
	//   (0x15A94E0) and maps to viewport pixels using the view rectangle; returns (W > 0).
	//   Failure: ScreenPosition = (0,0) [global 0x145CD80A0], return false.
	// Port: APlayerController::ProjectWorldLocationToScreen is the same algorithm (GetPlayerViewPoint +
	// FSceneView::WorldToPixel, W>0, viewport-relative=false), so use it directly.
	if (WorldContextObject)
	{
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject, 0))
		{
			ScreenPosition = FVector2D::ZeroVector;
			return PC->ProjectWorldLocationToScreen(WorldLocation, ScreenPosition);
		}
	}
	ScreenPosition = FVector2D::ZeroVector;
	return false;
}

UGESAsyncAction_ListenForGameplayEvent* UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(UObject* WorldContextObject, const FGameplayTag& EventName, bool bOnlyTriggerOnce)
{
	// native thunk 0x11B9470 -> 0x11B75B0 (321B): creates the async action (NewObject), stores
	// EventName / bOnlyTriggerOnce and registers it with the GameplayEventSystem event manager
	// (GESEventManager, Kismet-side broadcast 0x11B81E0) for the given WorldContext.
	// BOUNDARY(round30): the GameplayEventSystem plugin manager is not part of the recompiled port
	// (no GESEventManager class exists in PBGenerated.h / Source). Returning nullptr keeps the
	// recompiled BP guards on the dormant path (same as the previous placeholder).
	++GPBRecompGESListenCalls;
	(void)WorldContextObject; (void)EventName; (void)bOnlyTriggerOnce;
	return nullptr;
}

void UGESAsyncAction_ListenForGameplayEvent::Activate()
{
	// No FNameNativePtrPair symbol for Activate (inherited UGameplayTask::Activate from the GES plugin
	// base UUE5CancellableAsyncAction); it would register this proxy with the GES event manager.
	// BOUNDARY(round30): GES backend absent (see ListenForGameplayEvent).
	++GPBRecompGESActivateCalls;
}

bool UGESAsyncAction_ListenForGameplayEvent::GetPayload(int32& OutPayload)
{
	// native: GetPayload is an exec thunk with the body INLINED in 0x11B80E0 (243B; the tbllisted
	// "native_rva" 0x1BB7FA0 is only the TLS guard for the FIntProperty out-param). Outline:
	//   resolve out-parm FProperty/MostRecentPropertyData from the FFrame (+0x30/+0x38);
	//   require [prop.class+0x10]&(1<<0x14) (CPF_OutParm), a stored payload pointer at this+0x40 and a
	//   weak listener at this+0x50 whose Get() equals the property's owner (+0x78); then
	//   FProperty-copy [this+0x40] -> out data (0x1A62130) and return true; otherwise write 0, return false.
	// BOUNDARY(round30): no gameplay event is ever delivered in the port (no GES backend) -> the payload
	// slot is always empty; return false/0 keeps the recompiled BP handlers dormant.
	++GPBRecompGESPayloadCalls;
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

// UPBOptions::SetFloatOption is implemented in PBRecompNativeOptions.cpp (generated FName->field chain).

void UPBSoundManager::StopFlushingKeysWhenLostFocus(const UObject* WorldContextObject, bool NewStop)
{
	// native thunk 0x1799280 -> 0x1784990 (122B):
	//   if (!WorldContextObject) return;
	//   World = WorldContextObject->GetWorld(); GI = World->OwningGameInstance (+0x180);
	//   GVC = GI->GetWorldViewportClient [0x1432821E0: [GI+0x30]=FWorldContext*, [FWorldContext+0x210]=GameViewport];
	//   VC = Cast<UPBGameViewportClient>(GVC); if (VC) byte[VC+0x418] = NewStop.
	// Port: the engine's viewport client is a plain UGameViewportClient (the port has no rendered viewport and
	// UPBGameViewportClient is a UObject, not a UGameViewportClient subclass) -> cast normally fails;
	// the gate + field store are restored for when a port-side UPBGameViewportClient is installed.
	++GPBRecompStopFlushingKeysCalls;
	if (!WorldContextObject)
	{
		return;
	}
	UWorld* W = WorldContextObject->GetWorld();
	UGameInstance* GI = W ? W->GetGameInstance() : nullptr;
	UGameViewportClient* GVC = GI ? GI->GetGameViewportClient() : nullptr;
	if (UPBGameViewportClient* VC = Cast<UPBGameViewportClient>(GVC))
	{
		VC->bStopFlushingKeysWhenLostFocus = NewStop;
	}
}

void UBlueprintFunctions::SetLayerVisibility(const UObject* WorldContextObject, APlayerController* Player, EWidgetContainerType Type, ESlateVisibility InVisibility)
{
	// Both PBGenerated declarations are the same native static (thunk 0x1803FE0 -> 0x1584730, 314B;
	// FName "SetLayerVisibility" has no other native body). See UPBGameViewportClient::SetLayerVisibility.
	UPBGameViewportClient::SetLayerVisibility(WorldContextObject, Player, Type, InVisibility);
}

void UPBOptions::SaveOptions()
{
	// native thunk 0x18355D0 -> 0x16B1EB0: `rcx=[rcx+0x270]; if (!settings) return; rax=[rcx]; edx=0;
	// jmp [rax+0x270]` -> PBGameUserSettings->vtable[0x270](settings, 0).
	// vtable slot 0x270 = UGameUserSettings::ApplySettings(bool bCheckForCommandLineOverrides)
	// (proven by the ApplySettings exec thunk 0x185E800 whose tail is `call [rax+0x270]`; SaveSettings=0x2B0,
	// ResetToCurrentSettings=0x2B8, SetToDefaults=0x2D0, ValidateSettings=0x2A0 likewise mapped).
	// BOUNDARY(round30): the port's UProjectBoundaryUserSettings derives from UObject, not
	// UGameUserSettings, and none of the game's Apply* overrides are ported -> no ApplySettings to call.
	++GPBRecompSaveOptionsCalls;
	if (PBGameUserSettings)
	{
		UE_LOG(LogPBRecompNativeExt, Verbose, TEXT("UPBOptions::SaveOptions -> ApplySettings(false) (port boundary: UGameUserSettings base absent)"));
	}
}

void UPBGameViewportClient::SetLayerVisibility(const UObject* WorldContextObject, APlayerController* Player, EWidgetContainerType Type, ESlateVisibility InVisibility)
{
	// native 0x1584730 (static, thunk 0x1803FE0): if (!WorldContextObject || !Player) return;
	//   World = WorldContextObject->GetWorld(); GVC = get world-context GameViewport [0x1436C7DB0];
	//   VC = Cast<UPBGameViewportClient>(GVC); then
	//   0x142DABB30(&wrapper, InVisibility); Cam = 0x1434FB080(Player); 0x1561A60(VC, &wrapper, Cam, Type, InVisibility)
	//   -> per-layer widget visibility/opacity on the PB viewport client's layer stack.
	// BOUNDARY(round30): 0x1561A60 (385B layer model) operates on UPBGameViewportClient's own layer
	// widgets; the port has no UPBGameViewportClient instance (engine viewport client is UGameViewportClient)
	// and no rendered layer stack -> record + gate restored, layer state not modelled.
	++GPBRecompSetLayerVisibilityCalls;
	if (!WorldContextObject || !Player)
	{
		return;
	}
	UWorld* W = WorldContextObject->GetWorld();
	UGameInstance* GI = W ? W->GetGameInstance() : nullptr;
	UPBGameViewportClient* VC = GI ? Cast<UPBGameViewportClient>(GI->GetGameViewportClient()) : nullptr;
	if (VC)
	{
		UE_LOG(LogPBRecompNativeExt, Verbose, TEXT("UPBGameViewportClient::SetLayerVisibility type=%d vis=%d (port boundary: layer model not ported)"), (int32)Type, (int32)InVisibility);
	}
}

void UPBMainMenuWidget::BackLastFocus()
{
	// native thunk 0x1826730 -> 0x16C1560 (99B + focus chain):
	//   World = GetWorld(); PC = World->[0x1c0]/[0x1c8] weak FirstPlayerController [0x1436C7D90];
	//   require this+0x290 (saved focus widget) && this+0x298 (focus stack) && stack->Num>0;
	//   0x143353EC0(&ctx, PC) -> widget = 0x1430FC850(&ctx) -> FSlateApplication::SetUserFocus
	//   (0x1D1F6B0(FSlateApplication::Get(), widget->Visibility@0xb8, &savedFocus, 2));
	//   on failure fallback 0x1CA92E0(widget+0x1a0, &savedFocus, 2, 0).
	// BOUNDARY(round30): this+0x290/0x298 are UUserWidget focus-restore members not present in the dumper
	// schema (PBGenerated has no such fields), and headless Slate has no user focus; record only.
	++GPBRecompBackLastFocusCalls;
}

void UPBMainMenuWidget::ToShow()
{
	// No FNameNativePtrPair entry / native body exists for ToShow (the dumper lists it as a method, but the
	// shipping binary has no native implementation) -> it is a Blueprint-implemented event on the WBP_*_C
	// main-menu widget. The shipping BP BackMainWidget (PlayerController_BP) reaches it via UFunction
	// dispatch on CSTMWidget. Port: dispatch to the BP receiver if present (safe no-op otherwise).
	++GPBRecompToShowCalls;
	if (UFunction* Fn = PBRecompFindBPFunctionOrLog(this, TEXT("ToShow")))
	{
		ProcessEvent(Fn, nullptr);
	}
}
