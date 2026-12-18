// F-stage start: reflection-loading smoke test for the 8 ported BP classes.
#include "PBRecompSmokeCommandlet.h"

#include "Misc/FileHelper.h"
#include "Engine/World.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Engine/Engine.h"
#include "Misc/Paths.h"

#include "PBRecompGameModeMenuBP.h"
#include "PBRecompWaitingToRestartProgress.h"
#include "PBRecompKillerInfoShowDemo.h"
#include "PBRecompPBGameStateRangeBP.h"
#include "PBRecompPBGameInstance.h"
#include "PBRecompPBPlayerControllerRangeBP.h"
#include "PBRecompPBLocalPlayerBP.h"
#include "PBRecompPBGameStateTutorialsBP.h"
#include "PBRecompUMGSettingPageBase.h"
#include "PBRecompUMGSettingBase.h"
#include "PBRecompUMGHitTargetFeedbackFork.h"
#include "PBRecompPlayerControllerBP.h"
#include "PBRecompFLPlaySoundFunction.h"
#include "PBRecompBlackFader.h"
#include "PBRecompUMGSTDText.h"
#include "PBRecompUMGChatInMatching.h"
#include "PBRecompCardConfirmPage.h"
#include "PBRecompUMGCommonSettingInRange.h"
#include "PBRecompUMGCommonSetting.h"
#include "PBRecompCountDown.h"
#include "PBRecompPBGameInstance.h"
#include "Framework/Application/SlateApplication.h"
#include "Framework/Application/NavigationConfig.h"
#include "CommonInputSubsystem.h"
#include "Input/CommonUIActionRouterBase.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"
#include "InputCoreTypes.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompSmoke, Log, All);

extern FPBModeRuleSetting GPBRecompModeRuleSettingFixture;
extern bool GPBRecompModeRuleSettingFixtureSet;
extern int32 GPBRecompSoundUISoundCalls;
extern FName GPBRecompLastUISoundID;
extern int32 GPBRecompPopUpCalls;
extern int32 GPBRecompHitSoundFXCalls;
extern uint8 GPBRecompLastHitZone;
extern int32 GPBRecompPBOptionsFloatSetCalls;
extern int32 GPBRecompExitTutorialPopUpCalls;
extern int32 GPBRecompSettingTrySaveCalls;
extern int32 GPBRecompFreeCamEnterCalls;
extern int32 GPBRecompFreeCamLeaveCalls;
extern int32 GPBRecompOnConfirmCalls;
extern bool GPBRecompLastOnConfirm;
extern int32 GPBRecompChangeToSeeMeshCalls;
extern bool GPBRecompLastChangeToSeeMesh;
extern int32 GPBRecompSetNormalNavCalls;
extern int32 GPBRecompPCAimSensClearUpCalls;
extern int32 GPBRecompPCAimSensClearDownCalls;
extern int32 GPBRecompPCCloseOptionCalls;
extern int32 GPBRecompPCHandleVoxelCalls;
extern bool GPBRecompPCHandleVoxelLastAdd;
extern void PBRecompApplyNormalNavRules(FNavigationConfig& Nav);
extern void PBRecompPromptInvokeOption(UPBPromptManager* PM, int32 Index);

UPBRecompSmokeCommandlet::UPBRecompSmokeCommandlet()
{
	IsClient = false;
	IsServer = false;
	IsEditor = true;
	LogToConsole = true;
}

void UPBRecompSmokeK2Widget::K2_UpdateMemberIcons()
{
	++K2UpdateMemberIconsCalls;
}

void APBRecompSmokeKillCamHUD::K2_StartKillCamera()
{
	++K2StartKillCameraCalls;
}

void UPBRecompSmokeConfirmReceiver::K2_SmokeConfirm(bool bConfirm)
{
	++Calls;
	Last = bConfirm;
}

void APBRecompSmokeConfirmPC::NotifyOnConfirmMessageShowUp(const FConfirmInfo& Info)
{
	++ShowCalls;
	LastShow = Info;
}

void UPBRecompSmokePromptReceiver::K2_SmokePromptOption(int32 Index)
{
	++Calls;
	LastIndex = Index;
}

int32 UPBRecompSmokeCommandlet::Main(const FString& Params)
{
	FString Out;
	int32 Fail = 0;

	auto Check = [&](const TCHAR* Label, UClass* C)
	{
		if (!C)
		{
			Out += FString::Printf(TEXT("FAIL %s : StaticClass() == nullptr\n"), Label);
			++Fail;
			return;
		}
		UObject* CDO = C->GetDefaultObject();
		if (!CDO)
		{
			Out += FString::Printf(TEXT("FAIL %s : GetDefaultObject() == nullptr\n"), Label);
			++Fail;
			return;
		}
		UObject* Inst = NewObject<UObject>(GetTransientPackage(), C, NAME_None, RF_Transient);
		if (!Inst)
		{
			Out += FString::Printf(TEXT("FAIL %s : NewObject() returned nullptr\n"), Label);
			++Fail;
			return;
		}
		const bool bIsA = Inst->IsA(C);
		Out += FString::Printf(TEXT("OK   %s : class=%s cdo=%s instance=%s isA=%d super=%s\n"),
			Label, *C->GetName(), *CDO->GetName(), *Inst->GetName(), bIsA ? 1 : 0,
			C->GetSuperClass() ? *C->GetSuperClass()->GetName() : TEXT("null"));
	};

	Check(TEXT("PBGameMode_Menu_BP"), APBGameMode_Menu_BP_C::StaticClass());
	Check(TEXT("WaitingToRestartProgress"), UWaitingToRestartProgress_C::StaticClass());
	Check(TEXT("KillerInfoShowDemo"), UKillerInfoShowDemo_C::StaticClass());
	Check(TEXT("PBGameState_Range_BP"), APBGameState_Range_BP_C::StaticClass());
	Check(TEXT("PB_GameInstance"), UPB_GameInstance_C::StaticClass());
	Check(TEXT("PBPlayerController_Range_BP"), APBPlayerController_Range_BP_C::StaticClass());
	Check(TEXT("PBLocalPlayer_BP"), UPBLocalPlayer_BP_C::StaticClass());
	Check(TEXT("PBGameState_Tutorials_BP"), APBGameState_Tutorials_BP_C::StaticClass());

	// ---- function-level smoke: call ubergraph entries that safely early-return on null state ----
	{
		APBGameMode_Menu_BP_C* O = NewObject<APBGameMode_Menu_BP_C>(GetTransientPackage(), NAME_None, RF_Transient);
		O->ExecuteUbergraph_PBGameMode_Menu_BP(255);
		Out += TEXT("CALL OK PBGameMode_Menu_BP::ExecuteUbergraph(255)\n");

		UKillerInfoShowDemo_C* K = NewObject<UKillerInfoShowDemo_C>(GetTransientPackage(), NAME_None, RF_Transient);
		K->ExecuteUbergraph_KillerInfoShowDemo(10);
		K->UMG_STD_Text = NewObject<UUMG_STD_Text_C>(K);
		K->UpdateContent(nullptr);
		Out += FString::Printf(TEXT("CALL STD_Text content-has-value=%d\n"), K->UMG_STD_Text->TextContent.IsEmpty() ? 0 : 1);
		K->UMG_STD_Text->UpdateText(NSLOCTEXT("PBRecomp", "KillerName", "killer name"), true);
		Out += FString::Printf(TEXT("CALL STD_Text UpdateText(upper) -> has-value=%d upper-ok=%d\n"), K->UMG_STD_Text->TextContent.IsEmpty() ? 0 : 1, K->UMG_STD_Text->TextContent.ToString().Equals(TEXT("KILLER NAME")) ? 1 : 0);
		Out += TEXT("CALL OK KillerInfoShowDemo::ExecuteUbergraph(10), UpdateContent(nullptr)\n");

		UPBLocalPlayer_BP_C* L = NewObject<UPBLocalPlayer_BP_C>(GetTransientPackage(), NAME_None, RF_Transient);
		L->ExecuteUbergraph_PBLocalPlayer_BP(1115);
		L->ExecuteUbergraph_PBLocalPlayer_BP(838);
		Out += TEXT("CALL OK PBLocalPlayer_BP::ExecuteUbergraph(1115), (838)\n");

		UWaitingToRestartProgress_C* W = NewObject<UWaitingToRestartProgress_C>(GetTransientPackage(), NAME_None, RF_Transient);
		W->ExecuteUbergraph_WaitingToRestartProgress(189);
		W->ExecuteUbergraph_WaitingToRestartProgress(699);
		Out += TEXT("CALL OK WaitingToRestartProgress::ExecuteUbergraph(189), (699)\n");

		APBGameState_Tutorials_BP_C* T = NewObject<APBGameState_Tutorials_BP_C>(GetTransientPackage(), NAME_None, RF_Transient);
		T->ExecuteUbergraph_PBGameState_Tutorials_BP(1140);
		T->ExecuteUbergraph_PBGameState_Tutorials_BP(2163);
		T->ExecuteUbergraph_PBGameState_Tutorials_BP(2164);
		T->ExecuteUbergraph_PBGameState_Tutorials_BP(2398);
		T->ExecuteUbergraph_PBGameState_Tutorials_BP(2449);
		T->ExecuteUbergraph_PBGameState_Tutorials_BP(2500);
		Out += TEXT("CALL OK PBGameState_Tutorials_BP::ExecuteUbergraph(1140),(2163),(2164),(2398),(2449),(2500)\n");

		if (Params.Contains(TEXT("trials")))
		{
			// TRIAL: remaining Tutorials entries, each on a fresh object; save after each call
			const int32 TrialEntries[] = { 1000, 1256, 2112, 2236, 2251, 2353, 2368, 2383, 2551, 2587, 2592, 2597 };
			for (int32 E : TrialEntries)
			{
				APBGameState_Tutorials_BP_C* TT = NewObject<APBGameState_Tutorials_BP_C>(GetTransientPackage(), NAME_None, RF_Transient);
				TT->ExecuteUbergraph_PBGameState_Tutorials_BP(E);
				Out += FString::Printf(TEXT("TRIAL OK PBGameState_Tutorials_BP::ExecuteUbergraph(%d)\n"), E);
				FFileHelper::SaveStringToFile(Out + TEXT("\nRESULT: partial\n"), *(FPaths::ProjectSavedDir() / TEXT("PBRecompSmoke.txt")));
			}
		}
	}

	// single-entry trial mode: -trialentry=N (own process per entry; a crash then only loses that entry)
	int32 OnlyEntry = 0;
	if (FParse::Value(*Params, TEXT("trialentry="), OnlyEntry))
	{
		APBGameState_Tutorials_BP_C* TT = NewObject<APBGameState_Tutorials_BP_C>(GetTransientPackage(), NAME_None, RF_Transient);
		TT->ExecuteUbergraph_PBGameState_Tutorials_BP(OnlyEntry);
		Out += FString::Printf(TEXT("TRIAL OK PBGameState_Tutorials_BP::ExecuteUbergraph(%d)\n"), OnlyEntry);
	}

	// -world mode: create a real UWorld and spawn the ported Tutorials GameState, so GetWorld()/GetGameState are valid
	if (Params.Contains(TEXT("world")))
	{
		UWorld* W = UWorld::CreateWorld(EWorldType::Game, true);
		if (W)
		{
			FWorldContext& WC = GEngine->CreateNewWorldContext(EWorldType::Game);
			WC.SetCurrentWorld(W);
			FURL URL;
			W->InitializeActorsForPlay(URL);
			APBGameState_Tutorials_BP_C* GS = W->SpawnActor<APBGameState_Tutorials_BP_C>();
			if (GS) GS->PBGameplayEventManager = NewObject<UPBGameplayEventManager>(GS);
			Out += FString::Printf(TEXT("WORLD spawned %s world=%s\n"), GS ? *GS->GetName() : TEXT("null"), (GS && GS->GetWorld()) ? *GS->GetWorld()->GetName() : TEXT("null"));
			W->BeginPlay();
			Out += TEXT("WORLD BeginPlay done\n");
			if (GS)
			{
				GS->ExecuteUbergraph_PBGameState_Tutorials_BP(2164);
				Out += TEXT("WORLD ubergraph(2164) OK\n");
				GS->ExecuteUbergraph_PBGameState_Tutorials_BP(2236);
				Out += TEXT("WORLD ubergraph(2236) OK\n");
				GS->ExecuteUbergraph_PBGameState_Tutorials_BP(2112);
				Out += TEXT("WORLD ubergraph(2112) OK\n");
				GS->ExecuteUbergraph_PBGameState_Tutorials_BP(2551);
				Out += TEXT("WORLD ubergraph(2551) OK\n");
				GS->ExecuteUbergraph_PBGameState_Tutorials_BP(2587);
				Out += TEXT("WORLD ubergraph(2587) OK\n");
				GS->ExecuteUbergraph_PBGameState_Tutorials_BP(2597);
				Out += TEXT("WORLD ubergraph(2597) OK\n");
				// synthetic fixture: fill RoundsRuleSetting so entry 1256's RoundsRuleSetting[CurrentRoundCount] is in range
				GPBRecompModeRuleSettingFixture = FPBModeRuleSetting();
				GPBRecompModeRuleSettingFixture.RoundsRuleSetting.SetNum(1);
				GPBRecompModeRuleSettingFixture.RoundsRuleSetting[0].RoundTime = 120;
				GPBRecompModeRuleSettingFixtureSet = true;
				GS->ExecuteUbergraph_PBGameState_Tutorials_BP(1256);
				Out += TEXT("WORLD ubergraph(1256) OK (synthetic rule fixture)\n");
				GPBRecompModeRuleSettingFixtureSet = false;
				APBGameState_Range_BP_C* RG = W->SpawnActor<APBGameState_Range_BP_C>();
				if (RG)
				{
					RG->ExecuteUbergraph_PBGameState_Range_BP(99);
					Out += TEXT("WORLD Range(99) OK\n");
					RG->ExecuteUbergraph_PBGameState_Range_BP(176);
					Out += TEXT("WORLD Range(176) OK\n");
				}
				// outer = GEngine (like the real engine's CreateGameInstance): CreateLocalPlayer does
				// Cast<UEngine>(GetOuter()), a transient-package outer would check-fail
				UPB_GameInstance_C* GI = NewObject<UPB_GameInstance_C>(GEngine);
				GI->ExecuteUbergraph_PB_GameInstance(300);
				Out += TEXT("WORLD GameInstance(300) OK\n");
				UBlackFader_C* BF = (UBlackFader_C*)UWidgetBlueprintLibrary::Create(W, UBlackFader_C::StaticClass(), nullptr);
				if (BF)
				{
					BF->Fade(1.0f);
					BF->Fade_In();
					BF->Fade_Out();
					BF->CustomEvent_0();
					BF->RemoveFromParent();
					Out += TEXT("WORLD BlackFader Fade/Fade_In/Fade_Out/CustomEvent_0 OK\n");
				}
				else { Out += TEXT("WORLD BlackFader Create -> null\n"); }
				UUMG_Chat_InMatching_C* CH = (UUMG_Chat_InMatching_C*)UWidgetBlueprintLibrary::Create(W, UUMG_Chat_InMatching_C::StaticClass(), nullptr);
				if (CH)
				{
					CH->OnStateNameChange(FName(TEXT("InGameMenu")));
					int32 v1 = (int32)CH->GetVisibility();
					CH->OnStateNameChange(FName(TEXT("SomethingElse")));
					int32 v2 = (int32)CH->GetVisibility();
					CH->RemoveFromParent();
					Out += FString::Printf(TEXT("WORLD Chat OnStateNameChange: InGameMenu->%d (want 1 Collapsed), Other->%d (want 4 SelfHitTest)\n"), v1, v2);
				}
				else { Out += TEXT("WORLD Chat Create -> null\n"); }
				UCard_ConfirmPage_C* CP = (UCard_ConfirmPage_C*)UWidgetBlueprintLibrary::Create(W, UCard_ConfirmPage_C::StaticClass(), nullptr);
				if (CP)
				{
					UPBLocalPlayer_BP_C* LPX = NewObject<UPBLocalPlayer_BP_C>(GetTransientPackage(), NAME_None, RF_Transient);
					FScriptDelegate D; D.BindUFunction(LPX, FName(TEXT("OnConfirmFromUI")));
					CP->Set_Info(NSLOCTEXT("PBRecomp","T","Title"), NSLOCTEXT("PBRecomp","D","Desc"), NSLOCTEXT("PBRecomp","Y","Yes"), NSLOCTEXT("PBRecomp","N","No"), false, true, true, D);
					CP->Confirm(true);
					int32 vis = (int32)CP->GetVisibility();
					Out += FString::Printf(TEXT("WORLD ConfirmPage Confirm(true): callback-bYes=%d (want 1), visibility=%d (want 1 Hidden)\n"), LPX->K2Node_CustomEvent_bYes ? 1 : 0, vis);
					CP->RemoveFromParent();
				}
				else { Out += TEXT("WORLD ConfirmPage Create -> null\n"); }
				UUMG_CommonSetting_InRange_C* CS = (UUMG_CommonSetting_InRange_C*)UWidgetBlueprintLibrary::Create(W, UUMG_CommonSetting_InRange_C::StaticClass(), nullptr);
				if (CS)
				{
					CS->OnShowControllerButtonSetting(true);
					int32 v1 = (int32)CS->GetVisibility();
					CS->OnShowControllerButtonSetting(false);
					int32 v2 = (int32)CS->GetVisibility();
					CS->BP_OnActivated();   // runs show + InitializeSwitcher + RestoreFocus + SetGameData chain (SettingBase stubs)
					CS->RemoveFromParent();
					Out += FString::Printf(TEXT("WORLD CSIR OnShowControllerButtonSetting: true->%d (want 1 Collapsed), false->%d (want 0 Visible); BP_OnActivated OK\n"), v1, v2);
				}
				else { Out += TEXT("WORLD CSIR Create -> null\n"); }
				UUMG_CommonSetting_C* CSM = (UUMG_CommonSetting_C*)UWidgetBlueprintLibrary::Create(W, UUMG_CommonSetting_C::StaticClass(), nullptr);
				if (CSM)
				{
					CSM->BP_OnActivated();
					CSM->K2_HandleSave();     // TrySave branch
					CSM->K2_HandleExit();     // CheckNeedToSave(ReturnPrevious) branch
					CSM->ReturnPrevious();    // arms 0.2s timer -> ReturnToPreviousEvent (MainMenuManager stubs)
					CSM->RemoveFromParent();
					Out += TEXT("WORLD CS Main BP_OnActivated/HandleSave/HandleExit/ReturnPrevious OK\n");
				}
				else { Out += TEXT("WORLD CS Main Create -> null\n"); }
				UCountDown_C* CD = (UCountDown_C*)UWidgetBlueprintLibrary::Create(W, UCountDown_C::StaticClass(), nullptr);
				if (CD)
				{
					CD->MyTeamNum = 3; CD->OtherTeamNum = 1;
					// wire a real text block so SetText is observable (previously null -> false negative)
					CD->TextBlock_VS = NewObject<UTextBlock>(CD);
					CD->ShowVS();
					FText VS = FText();
					if (CD->TextBlock_VS) VS = CD->TextBlock_VS->GetText();
					// Format substitution proven when both team numbers appear (VS arg may show as
					// <MISSING STRING TABLE ENTRY> without the game's localization data)
					const FString VSStr = VS.ToString();
					const bool bHasVS = VSStr.Contains(TEXT("3")) && VSStr.Contains(TEXT("1"));
					CD->ExecuteUbergraph_CountDown(2034); // countdown text update region (GS null-safe)
					CD->CommanderSoundEvent();
					CD->RemoveFromParent();
					Out += FString::Printf(TEXT("WORLD CountDown ShowVS text-has-3=%d (got '%s'), ubergraph(2034)+CommanderSoundEvent OK\n"), bHasVS ? 1 : 0, *VS.ToString());
				}
				else { Out += TEXT("WORLD CountDown Create -> null\n"); }
			// ---- F deep-water round 2: settings pages / menu title / sound FL / managers ----
			{
				UUMG_SettingBase_C* SB = (UUMG_SettingBase_C*)UWidgetBlueprintLibrary::Create(W, UUMG_SettingBase_C::StaticClass(), nullptr);
				UUMG_SettingPageBase_C* PG = (UUMG_SettingPageBase_C*)UWidgetBlueprintLibrary::Create(W, UUMG_SettingPageBase_C::StaticClass(), nullptr);
				if (SB)
				{
					const int32 Popups0 = GPBRecompPopUpCalls;
					SB->InitializeSwitcher();        // empty in the BP
					SB->K2_TryBack();               // OnTryBackEvent.Broadcast (no listeners)
					SB->K2_ShowResetConfirmPage();  // -> ShowResetConfirmPage (subsystem null-safe)
					SB->K2_ShowSaveConfirmPage();
					SB->HandleResetConfirm(0);      // -> ResetOption (MainSwitcher null-guard)
					SB->K2_SwitchPageTab(true);     // MainSwitcher null-guard
					bool bContains = true;
					SB->IsContainsKey(FName(TEXT("Back")), FKey(FName(TEXT("Escape"))), bContains);
					// drive RestoreFocus with a real switcher + one page (index 0 -> MouseKeyboard)
					SB->MainSwitcher = NewObject<UPBAdvancedSwitcher>(SB);
					if (PG)
					{
						SB->MainSwitcher->AddChild(PG);
						SB->UMG_SettingMouseKeyboard = PG;
						SB->MainSwitcher->SetActiveWidgetIndex(0);
						SB->RestoreFocus();         // case 0 -> PG->InitializeFocus (SubPagePanel null-guard)
						PG->BP_OnActivated();       // FocusOptionWidget null -> SetFocus()
						PG->SelectedSubPageCard(1); // SubPagePanel null-guard, SubPageIndex -> 1
						PG->ResetOptionBySwitcher(nullptr);
					}
					SB->RemoveFromParent();
					Out += FString::Printf(TEXT("WORLD SettingBase TryBack/ConfirmPages/HandleResetConfirm/SwitchPageTab/IsContainsKey(no-contains=%d)/RestoreFocus OK; popup-calls=%d (subsystem null => unchanged, want %d)\n"), bContains ? 0 : 1, GPBRecompPopUpCalls - Popups0, 0);
				}
				else { Out += TEXT("WORLD SettingBase Create -> null\n"); }
				if (PG) PG->RemoveFromParent();
				UUI_MenuTitle_Small_C* MT = (UUI_MenuTitle_Small_C*)UWidgetBlueprintLibrary::Create(W, UUI_MenuTitle_Small_C::StaticClass(), nullptr);
				if (MT)
				{
					MT->Title = NewObject<UTextBlock>(MT);
					MT->SetTitle(NSLOCTEXT("PBRecomp", "MenuTitleLower", "abc"));
					const bool bUpper = MT->Title->GetText().ToString().Equals(TEXT("ABC"));
					MT->SetCountBox(true, 2, 5);
					const bool bCountOK = (MT->IsHaveCountBox && MT->CurrentNum == 2 && MT->MaxNum == 5);
					MT->ShowInPanel();
					MT->ShowOutPanel();
					const int32 Vis = (int32)MT->GetVisibility(); // ShowOutPanel -> Hidden (2)
					MT->RemoveFromParent();
					Out += FString::Printf(TEXT("WORLD MenuTitle SetTitle-upper=%d SetCountBox-ok=%d ShowOutPanel-vis=%d (want 2)\n"), bUpper ? 1 : 0, bCountOK ? 1 : 0, Vis);
				}
				else { Out += TEXT("WORLD MenuTitle Create -> null\n"); }
				// FL sound wrappers: no GameInstance subsystem registered -> null-safe skips
				UFL_PlaySoundFunction_C::TriggerEventUISound(FName(TEXT("UI_NullCtx")), W);
				UFL_PlaySoundFunction_C::StopCurrentBGMusic(W);
				UFL_PlaySoundFunction_C::ClearAllSoundsAndVoices(W);
				// direct manager call -> record-only counters prove the wiring
				const int32 Calls0 = GPBRecompSoundUISoundCalls;
				UPBSoundManager* SM = NewObject<UPBSoundManager>(GetTransientPackage());
				SM->TriggerEvent_UISound(FName(TEXT("UI_Smoke")));
				const bool bUISoundOK = (GPBRecompSoundUISoundCalls == Calls0 + 1) && GPBRecompLastUISoundID == FName(TEXT("UI_Smoke"));
				// native round13: ContinueToPlayCurrentBGMusic / PauseCurrentBGMusic fade-state ops (native 0x1751040 / 0x1771F60)
				bool bBgMusicFadeOK = false;
				{
					SM->FadeInVolume = 0.5f; SM->FadeInSpeed = 2.0f;
					SM->FadeOutVolume = 0.25f; SM->FadeOutSpeed = 4.0f;
					SM->BGMusicFadeFlags = 1;
					SM->ContinueToPlayCurrentBGMusic();
					const bool b1 = (SM->CurrentBGMusicFadeVolume == 0.5f) && (SM->CurrentBGMusicFadeSpeed == 2.0f) && (SM->BGMusicFadeFlags == 2);
					SM->PauseCurrentBGMusic();
					const bool b2 = (SM->CurrentBGMusicFadeVolume == 0.25f) && (SM->CurrentBGMusicFadeSpeed == 4.0f) && (SM->BGMusicFadeFlags == 3);
					bBgMusicFadeOK = b1 && b2;
				}
				Out += FString::Printf(TEXT("WORLD native-round13 bgmusic-fade-continue-pause=%d (want 1)\n"), bBgMusicFadeOK ? 1 : 0);
				// native round14: HandleLeaveOptionList (0x16CDAB0) == jmp TrySave body (0x16F88E0)
				bool bLeaveOptionOK = false;
				{
					UPBSettingWidget* TmpSetting = NewObject<UPBSettingWidget>(GetTransientPackage());
					const int32 TrySave0 = GPBRecompSettingTrySaveCalls;
					TmpSetting->HandleLeaveOptionList();
					bLeaveOptionOK = (GPBRecompSettingTrySaveCalls == TrySave0 + 1);
				}
				Out += FString::Printf(TEXT("WORLD native-round14 handle-leave-option->TrySave=%d (want 1)\n"), bLeaveOptionOK ? 1 : 0);
				// managers: getters null-safe, ExitRange/PushInGameMenu placeholders callable
				// (MainMenuManager is a ULocalPlayerSubsystem - NewObject outside a LocalPlayer
				//  asserts, so the stateless calls run on the CDO)
				UPBMainMenuManager_BP_C* MM = (UPBMainMenuManager_BP_C*)UPBMainMenuManager_BP_C::StaticClass()->GetDefaultObject();
				UCommonActivatableWidget* Top = nullptr;
				MM->GetTopPromptWidget(Top);
				UPBCustomizeUIManager_BP_C* CM = (UPBCustomizeUIManager_BP_C*)UPBCustomizeUIManager_BP_C::StaticClass()->GetDefaultObject();
				CM->ExitRange(1.0f);
				MM->PushInGameMenu(UUMG_CommonSetting_InRange_C::StaticClass());
				// native round6: PushInGameMenu -> MainMenuLayout->InGameMenuStack->AddWidget(class)
				// Headless boundary: a NewObject'ed stack's GeneratedWidgetsPool has no world ->
				// GetOrCreateInstance returns null, so the widget list stays empty. Only the branch
				// (cast to stack OK, call executes without crash) is checked here.
				{
					UPBMainMenuLayout* FakeLayout = NewObject<UPBMainMenuLayout>(W);
					UCommonActivatableWidgetStack* FakeStack = NewObject<UCommonActivatableWidgetStack>(FakeLayout);
					FakeLayout->InGameMenuStack = FakeStack;
					UPBMainMenuLayout* SavedLayout = MM->MainMenuLayout;
					MM->MainMenuLayout = FakeLayout;
					MM->PushInGameMenu(UUMG_CommonSetting_InRange_C::StaticClass());
					Out += FString::Printf(TEXT("WORLD native-round6 push-in-game stack-cast=%d num=%d (headless widget-pool null -> AddWidget returns null, documented boundary)\n"),
						(Cast<UCommonActivatableWidgetStack>(FakeLayout->InGameMenuStack) == FakeStack) ? 1 : 0, FakeStack->GetNumWidgets());
					MM->MainMenuLayout = SavedLayout;
				}
				Out += FString::Printf(TEXT("WORLD FL-Sound null-subsystem skips OK; direct SM TriggerEvent_UISound recorded=%d (want 1); MenuMgr GetTopPromptWidget null=%d; Customize ExitRange + PushInGameMenu OK\n"), bUISoundOK ? 1 : 0, Top == nullptr ? 1 : 0);
				// native round7: UpdateGameServerJoinability(bool) native 0x164CB50 = mov byte [rcx+0x418], dl ; ret
				bool bJoinableOK = false;
				if (APBGameMode* SmokeGM = W->SpawnActor<APBGameMode>())
				{
					SmokeGM->UpdateGameServerJoinability(true);
					const bool bTrue = SmokeGM->bGameServerJoinable;
					SmokeGM->UpdateGameServerJoinability(false);
					bJoinableOK = bTrue && !SmokeGM->bGameServerJoinable;
					SmokeGM->Destroy();
				}
				Out += FString::Printf(TEXT("WORLD native-round7 update-gameserver-joinability=%d (want 1)\n"), bJoinableOK ? 1 : 0);
			}
			// ---- F deep-water round 3: hit-target feedback fork ----
			{
				UUMG_InGameUI_HitTargetFeedbackFork_C* HF = (UUMG_InGameUI_HitTargetFeedbackFork_C*)UWidgetBlueprintLibrary::Create(W, UUMG_InGameUI_HitTargetFeedbackFork_C::StaticClass(), nullptr);
				if (HF)
				{
					const int32 Calls0 = GPBRecompHitSoundFXCalls;
					HF->HitTargetHandle(25.0f, false, false, false); // plain hit -> HitEnemy + zone-0 sound
					bool bPlainOK = (GPBRecompHitSoundFXCalls == Calls0 + 1) && GPBRecompLastHitZone == 0;
					HF->HitTargetHandle(50.0f, true, false, false);  // kill shot -> KillEnemy + zone-1 sound (timer never fires before exit)
					bool bKillOK = (GPBRecompHitSoundFXCalls == Calls0 + 2) && GPBRecompLastHitZone == 1;
					HF->HitArmot();                                   // zone 13 armor branch
					bool bArmorOK = (GPBRecompHitSoundFXCalls == Calls0 + 3) && GPBRecompLastHitZone == 13;
					// UpdateHitForkMaterialSize without material -> early return (null guard)
					HF->UpdateHitDamageTemp(25.0f);
					bool bDamageOK = (HF->CurrentDamage == 0.25f);
					FPBEventAttackDetailInfo Info = {}; // zero-init: VictimObject must be null (stack garbage crashed Cast at 0x28)
					HF->Hit_Target_Handle(Info);                      // VictimObject null -> no branch taken
					HF->RemoveFromParent();
					Out += FString::Printf(TEXT("WORLD HitFork HitTargetHandle zone0=%d zone1=%d armor13=%d damage-mult=%d (want 0.25) Hit_Target_Handle(null-victim) OK\n"),
						bPlainOK ? 1 : 0, bKillOK ? 1 : 0, bArmorOK ? 1 : 0, bDamageOK ? 1 : 0);
				}
				else { Out += TEXT("WORLD HitFork Create -> null\n"); }
			}
			if (Params.Contains(TEXT("pcr")))
				{
					APBPlayerController_Range_BP_C* PCRX = W->SpawnActor<APBPlayerController_Range_BP_C>();
					if (PCRX)
					{
						// without a LocalPlayer the subsystem lookups resolve null and are guarded;
						// control flow 213 -> 232 -> L_10 -> 248 and 208 -> L_82 -> 248 still runs.
						PCRX->K2_InputKeyToExitRange();  // 213
						PCRX->K2_ToggleSettingPanel();    // 208
						PCRX->PBPlayerController_Range_BP_AutoGenFunc();
						Out += FString::Printf(TEXT("WORLD PCR 213/208/AutoGenFunc OK isExitingRange=%d\n"), PCRX->IsExitingRange ? 1 : 0);
						PCRX->Destroy();
					}
					else { Out += TEXT("WORLD PCR spawn -> null\n"); }
				}
			// ---- F deep-water round 4: PlayerController_BP ----
			{
				APlayerController_BP_C* PCB = W->SpawnActor<APlayerController_BP_C>();
				if (PCB)
				{
					bool DisplayOut = false;
					PCB->IsGamePlaying(DisplayOut);               // GS null-safe; no RemainingTime -> false
					const bool bPlayingOK = (DisplayOut == false);
					bool ResultOut = true;
					const bool bOption = PCB->IsShowGameOption(ResultOut); // InGameOption null -> false
					const bool bOptionOK = (bOption == false && ResultOut == false);
					FVector TargetPoint(ForceInit);
					PCB->GetKillCameraTargetPoint(TargetPoint);   // KillCamFocusActor null -> location path
					const bool bTargetOK = TargetPoint.Equals(FVector::ZeroVector); // KillCamFocusLocation default zero
					PCB->CanShowFader();                          // menu GS null -> early return
					PCB->ClearScreenFX();                         // not local controller in this world -> early return
					PCB->EnableOutlineWithFocuesCharacter();      // bIsInDyingCameraState -> true; focus null
					const bool bOutlineOK = PCB->bIsInDyingCameraState;
					PCB->DisableOutlineWithFocuseCharacter();     // -> false
					const bool bOutlineOK2 = (PCB->bIsInDyingCameraState == false);
					// round 10: ubergraph routing for the kill-camera / third-person cluster
					PCB->NotifyStartKillCamera();                 // -> [7300] EnableOutlineWithFocuesCharacter
					const bool bStartKillOK = PCB->bIsInDyingCameraState;
					PCB->NotifyUpdateKillCamera(0.016f);          // -> [7344] BP_UpdateKillCamera; AllyCam/FOVMap null-safe
					PCB->NotifyStopKillCamera();                  // -> [7315] BP_NotifyStopKillCamera + DisableOutline
					const bool bStopKillOK = (PCB->bIsInDyingCameraState == false);
					PCB->K2_StartThirdPersonCamera();             // -> [7395] StartControlledPawnThridPersonCamera
					const bool bStartTPOK = PCB->bFocusingControlledCharacter;
					PCB->K2_StopThirdPersonCamera();              // -> [7368] BP_NotifyStopThreePersonCamera
					// round 11: feedback / observer / scoreboard cluster
					PCB->bShowScoreboard = true;
					PCB->OnScoreBoardDestruct();                  // -> [7478] bShowScoreboard := false
					const bool bScoreboardDestructOK = (PCB->bShowScoreboard == false);
					const int32 ExitT0 = GPBRecompExitTutorialPopUpCalls;
					UPBPromptManager* PromptCdo = (UPBPromptManager*)UPBPromptManager::StaticClass()->GetDefaultObject();
					if (PromptCdo) PromptCdo->ExitTutorialPopUp(); // real data-plane impl (round27); outer is not a LocalPlayer -> no show
					const bool bPromptExitOK = (GPBRecompExitTutorialPopUpCalls == ExitT0 + 1);
					// round 27 (popup): CDO path — entry queued at index 0, manager lookup fails (outer != ULocalPlayer) -> bPromptShown stays false
					const bool bPromptCdoOK = PromptCdo && (PromptCdo->PromptEntries.Num() == 1) && !PromptCdo->bPromptShown
						&& (PromptCdo->PromptEntries[0].Title.ToString() == TEXT("MENU"))
						&& (PromptCdo->PromptEntries[0].Options.Num() == 2);
					Out += FString::Printf(TEXT("WORLD native-round27 exitTut-cdo-queue=%d cdo-shown=%d (want 1/0)\n"),
						bPromptCdoOK ? 1 : 0, (PromptCdo && PromptCdo->bPromptShown) ? 1 : 0);
					PCB->K2_OpenFeedback();                       // subsystem null -> guarded PushInGameMenu
					PCB->K2_OpenExitTutorial();                   // subsystem null -> guarded ExitTutorialPopUp
					PCB->K2_EnterObserverState();                 // null-safe sound wrapper + ClearScreenFX
					PCB->K2_ExitObserverState();
					// round 12: confirm-page / free-cam multicast cluster
					AFreeCamChar_C* FC = W->SpawnActor<AFreeCamChar_C>();
					bool bFreeCamOK = false;
					if (FC)
					{
						PCB->FreeCamChar = FC;
						const int32 FCEnter0 = GPBRecompFreeCamEnterCalls;
						const int32 FCLeave0 = GPBRecompFreeCamLeaveCalls;
						PCB->SwitchPossessMultiCast(true);
						const bool bEnterOK = (GPBRecompFreeCamEnterCalls == FCEnter0 + 1);
						PCB->SwitchPossessMultiCast(false);
						const bool bLeaveOK = (GPBRecompFreeCamLeaveCalls == FCLeave0 + 1);
						bFreeCamOK = bEnterOK && bLeaveOK;
					}
					const int32 OnConfirm0 = GPBRecompOnConfirmCalls;
					PCB->OnConfirmFromUI(true);
					const bool bOnConfirmOK = (GPBRecompOnConfirmCalls == OnConfirm0 + 1) && GPBRecompLastOnConfirm;
					// round 13: tick / clear-interface entries
					const bool bTickLocal = PCB->IsLocalController();
					PCB->Tick(0.016f);                            // -> case 6235 (IsLocalController gate)
					PCB->NotifyClearInterface();                  // -> case 5534 (GetPlayerController(0) null-guard in smoke)
					Out += FString::Printf(TEXT("WORLD PC_BP round13 tick-local=%d tick/clearinterface calls OK\n"), bTickLocal ? 1 : 0);
					// round 14 (shift-model revision in round 18): first-time / close-option / warmup entries
					PCB->bWaitToStart = false;
					PCB->NotifyFirstTimeInGame();                 // FinalBattleBoard null -> only bWaitToStart=true survives
					const bool bFirstTimeOK = (PCB->bWaitToStart == true);
					APBCharacter_BP_C* SmokeChar = W->SpawnActor<APBCharacter_BP_C>();
					if (SmokeChar) PCB->Possess(SmokeChar);        // needed by the round-15 LaunchFreeCam check
					bool bCloseOptionOK = false;
					{
						const int32 CloseOpt0 = GPBRecompPCCloseOptionCalls;
						PCB->CloseOptionMenu();                   // -> [5709] CloseWideget.Broadcast()
						bCloseOptionOK = (GPBRecompPCCloseOptionCalls == CloseOpt0 + 1);
					}
					const int32 Nav0 = GPBRecompSetNormalNavCalls;
					PCB->bWarmupEnd = false;
					PCB->NotifyStartWarmUp();                     // -> 5894 empty flow ([5862] popexec)
					const bool bWarmUpStartOK = (PCB->bWarmupEnd == false) && (GPBRecompSetNormalNavCalls == Nav0);
					PCB->NotifyEndWarmUp();                       // -> 5895 bWarmupEnd := true ([5863])
					const bool bWarmUpOK = (PCB->bWarmupEnd == true) && (GPBRecompSetNormalNavCalls == Nav0);
					Out += FString::Printf(TEXT("WORLD PC_BP round14 firsttime=%d closeoption-bcast=%d warmup-start-noop=%d warmup-end=%d (want 1)\n"),
						bFirstTimeOK ? 1 : 0, bCloseOptionOK ? 1 : 0, bWarmUpStartOK ? 1 : 0, bWarmUpOK ? 1 : 0);
					// native round8: GetAimingRatio (native 0x1562D50): state in {5,6,7} && CurrentWeapon -> weapon->AimingRatio else 0
					bool bAimingRatioOK = false;
					{
						APBWeapon* SmokeWeapon = W->SpawnActor<APBWeapon>();
						if (SmokeWeapon)
						{
							SmokeWeapon->AimingRatio = 0.37f;
							const EPBHandsState SavedState = SmokeChar->CurrentHandsState;
							APBWeapon* SavedWeapon = SmokeChar->CurrentWeapon;
							SmokeChar->CurrentWeapon = SmokeWeapon;
							SmokeChar->CurrentHandsState = EPBHandsState::DeployedWeapon;
							const float r1 = SmokeChar->GetAimingRatio();
							SmokeChar->CurrentHandsState = EPBHandsState::EmptyHand;
							const float r2 = SmokeChar->GetAimingRatio();
							SmokeChar->CurrentWeapon = nullptr;
							SmokeChar->CurrentHandsState = EPBHandsState::DeployedWeapon;
							const float r3 = SmokeChar->GetAimingRatio();
							SmokeChar->CurrentHandsState = SavedState;
							SmokeChar->CurrentWeapon = SavedWeapon;
							bAimingRatioOK = FMath::IsNearlyEqual(r1, 0.37f) && (r2 == 0.f) && (r3 == 0.f);
							SmokeWeapon->Destroy();
						}
					}
					Out += FString::Printf(TEXT("WORLD native-round8 aiming-ratio=%d (want 1)\n"), bAimingRatioOK ? 1 : 0);
					// native round9: GetCurrentWeapon (0x17BA810) + GetAirTightness (0x17BA400, null -> 80)
					bool bWeaponGetterOK = false;
					bool bAirTightOK = false;
					{
						APBWeapon* SavedW = SmokeChar->CurrentWeapon;
						APBWeapon* TmpW = W->SpawnActor<APBWeapon>();
						if (TmpW)
						{
							SmokeChar->CurrentWeapon = TmpW;
							bWeaponGetterOK = (SmokeChar->GetCurrentWeapon() == TmpW);
							SmokeChar->CurrentWeapon = nullptr;
							bWeaponGetterOK = bWeaponGetterOK && (SmokeChar->GetCurrentWeapon() == nullptr);
							SmokeChar->CurrentWeapon = SavedW;
							TmpW->Destroy();
						}
					}
					{
						UPBDamageNormalComponent* SavedDNC = SmokeChar->DamageNormalComponent;
						UPBDamageNormalComponent* TmpDNC = NewObject<UPBDamageNormalComponent>(SmokeChar);
						TmpDNC->AirTightness = 42.5f;
						SmokeChar->DamageNormalComponent = TmpDNC;
						const float At1 = SmokeChar->GetAirTightness();
						SmokeChar->DamageNormalComponent = nullptr;
						const float At2 = SmokeChar->GetAirTightness();
						SmokeChar->DamageNormalComponent = SavedDNC;
						bAirTightOK = FMath::IsNearlyEqual(At1, 42.5f) && FMath::IsNearlyEqual(At2, 80.0f);
					}
					Out += FString::Printf(TEXT("WORLD native-round9 currentweapon=%d airtightness=%d (want 1)\n"), bWeaponGetterOK ? 1 : 0, bAirTightOK ? 1 : 0);
					// native round10: GetMaxAirTightness (0x17BAD50) + GetAirTightnessPercentage (0x17BA440)
					bool bMaxAirOK = false, bAirPctOK = false;
					{
						UPBDamageNormalComponent* SavedDNC = SmokeChar->DamageNormalComponent;
						UPBDamageNormalComponent* TmpDNC = NewObject<UPBDamageNormalComponent>(SmokeChar);
						float MaxVal = 35.5f;
						float NegVal = -3.0f;
						TmpDNC->AirTightness = 40.0f;
						TmpDNC->AirTightnessPercentageFactor = 0.5f;
						TmpDNC->MaxAirTightnessPtr = &MaxVal;
						SmokeChar->DamageNormalComponent = TmpDNC;
						const float M1 = SmokeChar->GetMaxAirTightness();
						TmpDNC->MaxAirTightnessPtr = &NegVal;
						const float M2 = SmokeChar->GetMaxAirTightness();
						const float P1 = SmokeChar->GetAirTightnessPercentage();
						SmokeChar->DamageNormalComponent = nullptr;
						const float M3 = SmokeChar->GetMaxAirTightness();
						const float P2 = SmokeChar->GetAirTightnessPercentage();
						SmokeChar->DamageNormalComponent = SavedDNC;
						bMaxAirOK = (M1 == 35.5f) && (M2 == 0.0f) && (M3 == 80.0f);
						bAirPctOK = FMath::IsNearlyEqual(P1, 20.0f) && FMath::IsNearlyEqual(P2, 1.0f);
					}
					Out += FString::Printf(TEXT("WORLD native-round10 max-airtightness=%d airtightness-percentage=%d (want 1)\n"), bMaxAirOK ? 1 : 0, bAirPctOK ? 1 : 0);
					// native round11: GetWeaponPartMgr (0x1887B20 -> field 0x1630) + GetPartMesh1P (0x1797910 -> field 0x1ed0)
					bool bPartMgrOK = false, bPartMeshOK = false;
					{
						APBWeapon* TmpW2 = W->SpawnActor<APBWeapon>();
						if (TmpW2)
						{
							UPBWeaponPartManager* TmpMgr = NewObject<UPBWeaponPartManager>(TmpW2);
							TmpW2->WeaponPartMgr = TmpMgr;
							bPartMgrOK = (TmpW2->GetWeaponPartMgr() == TmpMgr);
							TmpW2->WeaponPartMgr = nullptr;
							bPartMgrOK = bPartMgrOK && (TmpW2->GetWeaponPartMgr() == nullptr);
							TmpW2->Destroy();
						}
					}
					{
						UPartDataHolderComponent* TmpHolder = NewObject<UPartDataHolderComponent>(GetTransientPackage());
						UStaticMeshComponent* TmpMesh = NewObject<UStaticMeshComponent>(TmpHolder);
						TmpHolder->PartMesh1P = TmpMesh;
						bPartMeshOK = (TmpHolder->GetPartMesh1P() == TmpMesh);
						TmpHolder->PartMesh1P = nullptr;
						bPartMeshOK = bPartMeshOK && (TmpHolder->GetPartMesh1P() == nullptr);
					}
					Out += FString::Printf(TEXT("WORLD native-round11 getweaponpartmgr=%d getpartmesh1p=%d (want 1)\n"), bPartMgrOK ? 1 : 0, bPartMeshOK ? 1 : 0);
					// native round12: GetPBCharacter (thunk 0xCA5070: mov rax,[rcx+0x5b0]) -> field PBCharacter
					bool bGetPBCharOK = false;
					{
						APBCharacter* SavedPBC = PCB->PBCharacter;
						APBCharacter_BP_C* TmpChar = W->SpawnActor<APBCharacter_BP_C>();
						if (TmpChar)
						{
							PCB->PBCharacter = TmpChar;
							bGetPBCharOK = (PCB->GetPBCharacter() == TmpChar);
							PCB->PBCharacter = nullptr;
							bGetPBCharOK = bGetPBCharOK && (PCB->GetPBCharacter() == nullptr);
							PCB->PBCharacter = SavedPBC;
							TmpChar->Destroy();
						}
					}
					Out += FString::Printf(TEXT("WORLD native-round12 getpbcharacter=%d (want 1)\n"), bGetPBCharOK ? 1 : 0);
					// native round16: IsInCharacterLifeStatus (0x156B8F0: cmp byte [rcx+0x20e0], dl) -> CharacterLifeStatus == InStatus
					// NB: APBCharacter_BP_C has its own BP-level override (PCDeps, still placeholder) — test on the native base class.
					bool bLifeStatusOK = false;
					if (APBCharacter* BaseChar = W->SpawnActor<APBCharacter>())
					{
						BaseChar->CharacterLifeStatus = EPBCharacterLifeStatus::Dead;
						const bool b1 = BaseChar->IsInCharacterLifeStatus(EPBCharacterLifeStatus::Dead);
						const bool b2 = BaseChar->IsInCharacterLifeStatus(EPBCharacterLifeStatus::Alive);
						bLifeStatusOK = b1 && !b2;
						BaseChar->Destroy();
					}
					Out += FString::Printf(TEXT("WORLD native-round16 is-in-character-life-status=%d (want 1)\n"), bLifeStatusOK ? 1 : 0);
					// native round24 (misc report): GetWeaponSlotPartMap (thunk 0x188E360 -> 0x15F4260;
					// native_rva 0x1BAE710 is a TLS guard) = WeaponSlotMap.Find(weapon) -> copy of TypePartMap.
					bool bSlotMapOK = false;
					{
						UPBWeaponPartManager* TmpPM2 = NewObject<UPBWeaponPartManager>(GetTransientPackage());
						APBWeapon* TmpW3 = W->SpawnActor<APBWeapon>();
						APBWeapon* TmpOtherW = W->SpawnActor<APBWeapon>();
						UPartDataHolderComponent* TmpHolder2 = NewObject<UPartDataHolderComponent>(TmpPM2);
						if (TmpPM2 && TmpW3 && TmpOtherW && TmpHolder2)
						{
							FWeaponSlotPartInfo Info;
							Info.TypePartMap.Add((EPBPartSlotType)6, TmpHolder2);
							TmpPM2->WeaponSlotMap.Add(TmpW3, Info);
							const TMap<EPBPartSlotType, UPartDataHolderComponent*> Got = TmpPM2->GetWeaponSlotPartMap(TmpW3);
							const UPartDataHolderComponent* const* Hit = Got.Find((EPBPartSlotType)6);
							const bool bHit = (Got.Num() == 1) && Hit && (*Hit == TmpHolder2);
							const bool bMiss = (TmpPM2->GetWeaponSlotPartMap(TmpOtherW).Num() == 0);
							const bool bNull = (TmpPM2->GetWeaponSlotPartMap(nullptr).Num() == 0);
							bSlotMapOK = bHit && bMiss && bNull;
						}
						if (TmpW3) TmpW3->Destroy();
						if (TmpOtherW) TmpOtherW->Destroy();
					}
					Out += FString::Printf(TEXT("WORLD native-round24 get-weapon-slot-part-map=%d (want 1)\n"), bSlotMapOK ? 1 : 0);
					// native round24 (misc report): GetFloatOption (thunk 0x1834250 -> 0x1697650 -> 0x175C640)
					//   [this+0x270] null -> 0.0f; else 39-branch FName chain over UProjectBoundaryUserSettings.
					bool bFloatOptOK = false;
					if (UPBOptions* Opt2 = (UPBOptions*)GEngine->GetEngineSubsystemBase(UPBOptions::StaticClass()))
					{
						UProjectBoundaryUserSettings* SavedGS = Opt2->PBGameUserSettings;
						Opt2->PBGameUserSettings = nullptr;
						bFloatOptOK = (Opt2->GetFloatOption(FName(TEXT("MouseSensitivity"))) == 0.0f);
						UProjectBoundaryUserSettings* TmpGS = NewObject<UProjectBoundaryUserSettings>(Opt2);
						if (TmpGS)
						{
							TmpGS->MouseSensitivity = 1.25f;
							TmpGS->FOV = 95.0f;
							TmpGS->HDRBrightness = 0.375f;
							TmpGS->GunFunnel_LineWidth = 2.5f;
							Opt2->PBGameUserSettings = TmpGS;
							bFloatOptOK = bFloatOptOK
								&& FMath::IsNearlyEqual(Opt2->GetFloatOption(FName(TEXT("MouseSensitivity"))), 1.25f)
								&& FMath::IsNearlyEqual(Opt2->GetFloatOption(FName(TEXT("FOV"))), 95.0f)
								&& FMath::IsNearlyEqual(Opt2->GetFloatOption(FName(TEXT("HDRBrightness"))), 0.375f)
								&& FMath::IsNearlyEqual(Opt2->GetFloatOption(FName(TEXT("GunFunnel_LineWidth"))), 2.5f)
								&& Opt2->GetFloatOption(FName(TEXT("NoSuchOption"))) == 0.0f;
							Opt2->PBGameUserSettings = nullptr;
							bFloatOptOK = bFloatOptOK && (Opt2->GetFloatOption(FName(TEXT("MouseSensitivity"))) == 0.0f);
							Opt2->PBGameUserSettings = SavedGS;
						}
						else
						{
							Opt2->PBGameUserSettings = SavedGS;
						}
					}
					Out += FString::Printf(TEXT("WORLD native-round24 get-float-option=%d (want 1)\n"), bFloatOptOK ? 1 : 0);
					// round 15: LaunchFreeCam possess toggle (pawn is currently SmokeChar)
					bool bFreeCamLaunchOK = false;
					if (SmokeChar && PCB->GetPawn() == SmokeChar)
					{
						PCB->FreeCamChar = nullptr;
						PCB->OriginalPlayerCharacter = nullptr;
						PCB->LaunchFreeCam();                     // -> [2791] spawn FreeCamChar + Possess it
						const bool bLaunch1 = (PCB->OriginalPlayerCharacter == SmokeChar) && (PCB->FreeCamChar != nullptr) && (PCB->GetPawn() == PCB->FreeCamChar);
						PCB->LaunchFreeCam();                     // pawn is FreeCamChar -> Possess(OriginalPlayerCharacter)
						const bool bLaunch2 = (PCB->GetPawn() == SmokeChar);
						bFreeCamLaunchOK = bLaunch1 && bLaunch2;
					}
					Out += FString::Printf(TEXT("WORLD PC_BP round15 launchfreecam=%d (want 1)\n"), bFreeCamLaunchOK ? 1 : 0);
					// round 16: HasInput flag setters
					PCB->HasInput = false;
					PCB->ServerHasInput();                        // -> 6312 HasInput := true
					const bool bHasInputOK = (PCB->HasInput == true);
					PCB->ServerHaveNoInput();                     // -> 6324 HasInput := false
					const bool bHaveNoInputOK = (PCB->HasInput == false);
					Out += FString::Printf(TEXT("WORLD PC_BP round16 hasinput=%d havenoinput=%d (want 1)\n"),
						bHasInputOK ? 1 : 0, bHaveNoInputOK ? 1 : 0);
					// round 17: aim-sensitivity input action release handlers (K2_ClearTimer)
					const int32 AimUp0 = GPBRecompPCAimSensClearUpCalls;
					const int32 AimDown0 = GPBRecompPCAimSensClearDownCalls;
					PCB->InpActEvt_AddAimSensitivity_K2Node_InputActionEvent();    // -> 7638 clear "SetADSSensitivityUp"
					PCB->InpActEvt_ReduceAimSensitivity_K2Node_InputActionEvent(); // -> 7481 clear "SetADSSensitivityDown"
					const bool bAimSensOK = (GPBRecompPCAimSensClearUpCalls == AimUp0 + 1) && (GPBRecompPCAimSensClearDownCalls == AimDown0 + 1);
					Out += FString::Printf(TEXT("WORLD PC_BP round17 aimsens-clear up=%d down=%d ok=%d (want 1/1/1)\n"),
						(GPBRecompPCAimSensClearUpCalls - AimUp0), (GPBRecompPCAimSensClearDownCalls - AimDown0), bAimSensOK ? 1 : 0);
					// round 19: shift-model entries (5907/5912/7298/7335)
					const int32 See1 = GPBRecompChangeToSeeMeshCalls;
					PCB->K2_OnMVPShowStop_Experiment();            // -> [5875] jump 5761 -> [5729] ChangeToSeeMesh(false)
					const bool bMVPStopOK = (GPBRecompChangeToSeeMeshCalls == See1 + 1) && (GPBRecompLastChangeToSeeMesh == false);
					PCB->bWaitToStart = false;
					const int32 Nav1 = GPBRecompSetNormalNavCalls;
					PCB->ShowSelectWeaponWidget();                 // -> [5880] push 5922; jump 5602 -> [5570] flow -> [5890] SetNormalNavigationConfig
					const bool bShowSelectOK = (GPBRecompSetNormalNavCalls == Nav1 + 1) && (PCB->bWaitToStart == true);
					PCB->K2_CloseScoreBoardForKeyboard();          // -> [1973] PBOptions device gate; BattleMatchInfor null -> no UI change
					PCB->K2_OpenInGameSelectRole();                // -> [1901] local subsystem (null in smoke) -> guarded PushInGameMenu
					Out += FString::Printf(TEXT("WORLD PC_BP round19 mvpstop=%d showselect=%d closeboard/inroleselect-called OK\n"),
						bMVPStopOK ? 1 : 0, bShowSelectOK ? 1 : 0);
					// round 20: replicated-possess / voxel-ready / client-restart teardown
					PCB->K2_PawnReplicatedUnpossess();             // -> [7420] ClearScreenFX
					PCB->K2_PawnReplicatedPossess();               // -> [7560] empty flow
					PCB->ServerVoxelReady();                       // -> [7435] empty flow
					bool bRestartOK = false;
					ABP_CameraActorDeath_C* DeathCam = W->SpawnActor<ABP_CameraActorDeath_C>();
					if (DeathCam)
					{
						PCB->DeathCameraActor = DeathCam;
						PCB->K2_ControllerClientRestart();         // -> [7561] jump 2439 teardown -> ClearScreenFX
						bRestartOK = !IsValid(PCB->DeathCameraActor); // K2_DestroyActor marks pending-kill immediately
					}
					Out += FString::Printf(TEXT("WORLD PC_BP round20 unpossess/possess/voxelready OK clientrestart-destroy=%d (want 1)\n"), bRestartOK ? 1 : 0);
					// round 21: the last 11 entries
					PCB->VoxelSize = 7.0f;
					const int32 Voxel0 = GPBRecompPCHandleVoxelCalls;
					PCB->InpActEvt_U_K2Node_InputKeyEvent();       // -> 5933 HandleVoxel(true)
					const bool bVoxelAddOK = (GPBRecompPCHandleVoxelCalls == Voxel0 + 1) && GPBRecompPCHandleVoxelLastAdd;
					PCB->InpActEvt_Y_K2Node_InputKeyEvent();       // -> 6230 HandleVoxel(false)
					const bool bVoxelDelOK = (GPBRecompPCHandleVoxelCalls == Voxel0 + 2) && !GPBRecompPCHandleVoxelLastAdd;
					PCB->HasInput = false;
					PCB->LocalInputVector = FVector(1.0f, 0.0f, 0.0f);
					PCB->Event_CheckInput();                       // -> 6336 !HasInput && VSize>0.2 -> HasInput=true
					const bool bCheckInputUpOK = PCB->HasInput;
					PCB->LocalInputVector = FVector::ZeroVector;
					PCB->Event_CheckInput();                       // -> HasInput && VSize<=0.2 -> HasInput=false
					const bool bCheckInputDownOK = !PCB->HasInput;
					PCB->bWaitToStart = true;
					PCB->bWarmupEnd = true;
					PCB->EventOnMatchEnd();                        // -> 5190 match-end: both flags false
					const bool bMatchEndOK = (!PCB->bWaitToStart && !PCB->bWarmupEnd);
					PCB->ExecuteUbergraph_PlayerController_BP(4830); // -> beginplay setup
					const bool bDeathCamOK = IsValid(PCB->DeathCameraActor);
					const bool bMatchBindOK = (PCB->OnMatchEnd.Num() >= 1);
					// SetMouseInput widget intentionally not asserted: BP passes nullptr owner -> CreateWidget(PC)
					// needs a LocalPlayer, which a headless smoke controller has none of (documented boundary).
					const bool bBeginPlayOK = (bDeathCamOK && bMatchBindOK);
					PCB->K2_PressedScoreBoard();                   // -> 7293 null board class -> guarded
					PCB->K2_NotifyBeKilled(nullptr, nullptr, nullptr, EPBHitZone(0), nullptr, nullptr); // -> 7095 validation chain, null-safe
					PCB->K2_OnMVPShowStart_Experiment();           // -> 4720 teardown + beginplay setup
					const bool bMVPStartOK = IsValid(PCB->DeathCameraActor);
					PCB->ExecuteUbergraph_PlayerController_BP(4725); // -> ReceiveEndPlay teardown
					const bool bEndPlayOK = !IsValid(PCB->DeathCameraActor);
					PCB->K2_BeginRoleSelection();                  // -> 4626 SetMouseSensitivity = Create (headless: null, guarded)
					PCB->K2_EndRoleSelection();                    // -> 4627 same block
					const bool bRoleSelOK = !IsValid(PCB->SetMouseSensitivity); // headless expectation, no crash
					Out += FString::Printf(TEXT("WORLD PC_BP round21 voxel=%d/%d checkinput=%d/%d matchend=%d beginplay=%d/%d mvpstart=%d endplay=%d rolesel-nullsafe=%d pressboard/notifykilled-called OK (want all 1)\n"),
						bVoxelAddOK ? 1 : 0, bVoxelDelOK ? 1 : 0, bCheckInputUpOK ? 1 : 0, bCheckInputDownOK ? 1 : 0,
						bMatchEndOK ? 1 : 0, bDeathCamOK ? 1 : 0, bMatchBindOK ? 1 : 0,
						bMVPStartOK ? 1 : 0, bEndPlayOK ? 1 : 0, bRoleSelOK ? 1 : 0);
					PCB->BP_NotifyStopThreePersonCamera();        // GetPBCharacter placeholder null -> guards skip
					TSubclassOf<UUserWidget> BoardOut = nullptr;
					PCB->GetBattleMatchBoardClass(BoardOut);      // GS null-safe
					const int32 sens0 = GPBRecompPBOptionsFloatSetCalls;
					PCB->SetCameraSensitivityUp();                // PBOptions engine subsystem
					const bool bSensOK = (GPBRecompPBOptionsFloatSetCalls == sens0 + 1);
					// native round2: UnBindGameInputComponetKey (native 0x15C9C30) removes exactly the
					// "Scoreboard" action bindings, leaves others alone.
					bool bUnbindScoreboardOK = false;
					{
						UInputComponent* TestIC = NewObject<UInputComponent>(PCB);
						TestIC->AddActionBinding(FInputActionBinding(FName(TEXT("Jump")), IE_Pressed));
						TestIC->AddActionBinding(FInputActionBinding(FName(TEXT("Scoreboard")), IE_Pressed));
						TestIC->AddActionBinding(FInputActionBinding(FName(TEXT("Scoreboard")), IE_Released));
						UInputComponent* SavedIC = PCB->InputComponent;
						PCB->InputComponent = TestIC;
						PCB->UnBindGameInputComponetKey();
						bUnbindScoreboardOK = (TestIC->GetNumActionBindings() == 1)
							&& (TestIC->GetActionBinding(0).GetActionName() == FName(TEXT("Jump")));
						PCB->InputComponent = SavedIC;
					}
					Out += FString::Printf(TEXT("WORLD PC_BP native-round2 unbind-Scoreboard=%d (want 1)\n"), bUnbindScoreboardOK ? 1 : 0);
					// native round3: GetCurrentActivateInputDevice(bOnlyGamepad) native 0x16971D0
					bool bDeviceOK = false;
					if (UPBOptions* Opt = (UPBOptions*)GEngine->GetEngineSubsystemBase(UPBOptions::StaticClass()))
					{
						const EInputDevice SavedDev = Opt->CurrentInputDevice;
						Opt->CurrentInputDevice = EInputDevice::Keyboard;
						const bool bKbFalse = (Opt->GetCurrentActivateInputDevice(false) == EInputDevice::Keyboard);
						const bool bKbTrue = (Opt->GetCurrentActivateInputDevice(true) == EInputDevice::XboxController);
						Opt->CurrentInputDevice = EInputDevice::DualShock4;
						const bool bDsTrue = (Opt->GetCurrentActivateInputDevice(true) == EInputDevice::DualShock4);
						const bool bDsFalse = (Opt->GetCurrentActivateInputDevice(false) == EInputDevice::DualShock4);
						Opt->CurrentInputDevice = SavedDev;
						bDeviceOK = bKbFalse && bKbTrue && bDsTrue && bDsFalse;
					}
					Out += FString::Printf(TEXT("WORLD PC_BP native-round3 device-fallback=%d (want 1)\n"), bDeviceOK ? 1 : 0);
					// native round5: GetOnDeathWidget returns OptionWidget (TWeakObjectPtr @0x7b4).Get()
					bool bOnDeathWidgetOK = false;
					{
						UPBUserWidget* FakeDeathWidget = NewObject<UPBUserWidget>(PCB);
						PCB->OptionWidget = FakeDeathWidget;
						bOnDeathWidgetOK = (PCB->GetOnDeathWidget() == FakeDeathWidget);
						PCB->OptionWidget = nullptr;
						bOnDeathWidgetOK = bOnDeathWidgetOK && (PCB->GetOnDeathWidget() == nullptr);
					}
					Out += FString::Printf(TEXT("WORLD PC_BP native-round5 getondeathwidget=%d (want 1)\n"), bOnDeathWidgetOK ? 1 : 0);
					// ---- native round 25 (killcam report): StartKillCamera 0x15C55E0 + SetNormalNavigationConfig 0x15C2570 ----
					bool bKillCamImmediateOK = false, bKillCamTimerOK = false, bKillCamEventOK = false;
					{
						// immediate body (Delay<=0) on the native base class: no Pawn/PCM -> zero + 600
						if (APBPlayerController* KillPC = W->SpawnActor<APBPlayerController>())
						{
							KillPC->bKillCameraStarted = false;
							KillPC->KillCamFocusActor = nullptr;
							KillPC->KillCameraTimerHandle.Invalidate();
							KillPC->StartKillCamLocation = FVector(1.0f, 2.0f, 3.0f);
							const int32 KC0 = GPBRecompStartKillCameraCalls;
							KillPC->StartKillCamera(0.0f);
							bKillCamImmediateOK = (KillPC->bKillCameraStarted == true)
								&& KillPC->StartKillCamLocation.Equals(FVector(0.0f, 0.0f, 600.0f))
								&& !KillPC->KillCameraTimerHandle.IsValid()
								&& (GPBRecompStartKillCameraCalls == KC0 + 1);
							KillPC->Destroy();
						}
						// timer branch (Delay>0): handle valid + active + rate 0.5, flag still false;
						// a second StartKillCamera while active early-returns (handle/rate unchanged)
						if (APBPlayerController* KillPC2 = W->SpawnActor<APBPlayerController>())
						{
							KillPC2->bKillCameraStarted = false;
							KillPC2->KillCamFocusActor = nullptr;
							KillPC2->KillCameraTimerHandle.Invalidate();
							KillPC2->StartKillCamera(0.5f);
							FTimerManager& KTM = W->GetTimerManager();
							FTimerHandle H1 = KillPC2->KillCameraTimerHandle;
							bKillCamTimerOK = H1.IsValid()
								&& KTM.IsTimerActive(H1)
								&& FMath::IsNearlyEqual(KTM.GetTimerRate(H1), 0.5f)
								&& (KillPC2->bKillCameraStarted == false);
							KillPC2->StartKillCamera(1.0f);
							bKillCamTimerOK = bKillCamTimerOK && (KillPC2->KillCameraTimerHandle == H1)
								&& FMath::IsNearlyEqual(KTM.GetTimerRate(H1), 0.5f);
							KTM.ClearTimer(H1);
							KillPC2->Destroy();
						}
					}
					{
						// BP event end-to-end on the BP controller: StartKillCamera(0) -> body -> HUD K2 receiver
						// + NotifyStartKillCamera UFUNCTION -> ubergraph 7340 -> bIsInDyingCameraState = true.
						APBRecompSmokeKillCamHUD* Hud = W->SpawnActor<APBRecompSmokeKillCamHUD>();
						APBHUD* SavedHUD = PCB->MyPBHUD;
						PCB->bKillCameraStarted = false;
						PCB->KillCamFocusActor = nullptr;
						PCB->KillCameraTimerHandle.Invalidate();
						PCB->bIsInDyingCameraState = false;
						PCB->MyPBHUD = Hud;
						PCB->StartKillCamera(0.0f);
						bKillCamEventOK = (PCB->bKillCameraStarted == true)
							&& (PCB->bIsInDyingCameraState == true)
							&& (Hud != nullptr) && (Hud->K2StartKillCameraCalls == 1);
						PCB->MyPBHUD = SavedHUD;
						if (Hud) Hud->Destroy();
						PCB->NotifyStopKillCamera();      // ubergraph 7355 -> bIsInDyingCameraState = false (restore)
						bKillCamEventOK = bKillCamEventOK && (PCB->bIsInDyingCameraState == false);
					}
					Out += FString::Printf(TEXT("WORLD PC_BP native-round25 startkillcam-immediate=%d timer-armed=%d event-dispatch=%d (want 1/1/1)\n"),
						bKillCamImmediateOK ? 1 : 0, bKillCamTimerOK ? 1 : 0, bKillCamEventOK ? 1 : 0);
					// native round25: SetNormalNavigationConfig — Slate guard + 8-rule helper (headless has no Slate)
					bool bSetNormalNavGuardOK = false, bSetNormalNavRulesOK = false;
					{
						const int32 Nav2 = GPBRecompSetNormalNavCalls;
						PCB->SetNormalNavigationConfig();     // counts, then Slate guard returns (no Slate in commandlet)
						bSetNormalNavGuardOK = (GPBRecompSetNormalNavCalls == Nav2 + 1);
						TSharedRef<FNavigationConfig> Cfg = MakeShared<FNavigationConfig>();
						Cfg->KeyEventRules.Remove(EKeys::Left);
						Cfg->KeyEventRules.Remove(EKeys::Gamepad_DPad_Left);
						Cfg->KeyEventRules.Remove(EKeys::Right);
						Cfg->KeyEventRules.Remove(EKeys::Gamepad_DPad_Right);
						const bool bRemoved = (Cfg->KeyEventRules.Num() == 4);
						PBRecompApplyNormalNavRules(*Cfg);
						auto Rule = [&Cfg](const FKey& K) -> int32 { const EUINavigation* V = Cfg->KeyEventRules.Find(K); return V ? (int32)*V : -1; };
						bSetNormalNavRulesOK = bRemoved && (Cfg->KeyEventRules.Num() == 8)
							&& Rule(EKeys::Left) == 0 && Rule(EKeys::Gamepad_DPad_Left) == 0
							&& Rule(EKeys::Right) == 1 && Rule(EKeys::Gamepad_DPad_Right) == 1
							&& Rule(EKeys::Up) == 2 && Rule(EKeys::Gamepad_DPad_Up) == 2
							&& Rule(EKeys::Down) == 3 && Rule(EKeys::Gamepad_DPad_Down) == 3;
					}
					Out += FString::Printf(TEXT("WORLD PC_BP native-round25 setnormalnav-guard=%d setnormalnav-rules=%d (want 1/1)\n"),
						bSetNormalNavGuardOK ? 1 : 0, bSetNormalNavRulesOK ? 1 : 0);
					// ---- native round 26 (onconfirm report): OnConfirm 0x1415B7250: LIFO queue -> Callback -> tail event ----
					bool bOnConfirmEmptyOK = false, bOnConfirmLifoOK = false, bOnConfirmSecondOK = false, bOnConfirmUnboundOK = false;
					{
						if (APBRecompSmokeConfirmPC* TestPC = W->SpawnActor<APBRecompSmokeConfirmPC>())
						{
							// empty queue: only the counters (round12's OnConfirmFromUI(true) path relies on this)
							const int32 OC0 = GPBRecompOnConfirmCalls;
							TestPC->OnConfirm(true);
							bOnConfirmEmptyOK = (TestPC->ConfirmInfoQueue.Num() == 0) && (TestPC->ShowCalls == 0)
								&& (GPBRecompOnConfirmCalls == OC0 + 1) && (GPBRecompLastOnConfirm == true);
							UPBRecompSmokeConfirmReceiver* RA = NewObject<UPBRecompSmokeConfirmReceiver>(GetTransientPackage());
							UPBRecompSmokeConfirmReceiver* RB = NewObject<UPBRecompSmokeConfirmReceiver>(GetTransientPackage());
							FConfirmInfo A;
							A.Title = FText::FromString(TEXT("A"));
							A.Callback.BindUFunction(RA, FName(TEXT("K2_SmokeConfirm")));
							FConfirmInfo B = A;
							B.Title = FText::FromString(TEXT("B"));
							B.Callback.BindUFunction(RB, FName(TEXT("K2_SmokeConfirm")));
							TestPC->ConfirmInfoQueue.Add(A);
							TestPC->ConfirmInfoQueue.Add(B);
							TestPC->OnConfirm(false);   // LIFO: pop B -> RB(false); queue still has A -> tail event shows A
							bOnConfirmLifoOK = (RB->Calls == 1) && (RB->Last == false) && (RA->Calls == 0)
								&& (TestPC->ConfirmInfoQueue.Num() == 1)
								&& (TestPC->ShowCalls == 1) && (TestPC->LastShow.Title.ToString() == TEXT("A"));
							TestPC->OnConfirm(true);    // pop A -> RA(true); queue empty -> no second tail event
							bOnConfirmSecondOK = (RA->Calls == 1) && (RA->Last == true) && (RB->Calls == 1)
								&& (TestPC->ConfirmInfoQueue.Num() == 0) && (TestPC->ShowCalls == 1)
								&& (GPBRecompLastOnConfirm == true);
							// unbound callback: pops, skips dispatch, no crash
							FConfirmInfo C;
							C.Title = FText::FromString(TEXT("C"));
							TestPC->ConfirmInfoQueue.Add(C);
							TestPC->OnConfirm(false);
							bOnConfirmUnboundOK = (TestPC->ConfirmInfoQueue.Num() == 0) && (GPBRecompLastOnConfirm == false);
							TestPC->Destroy();
						}
					}
					Out += FString::Printf(TEXT("WORLD PC_BP native-round26 onconfirm-empty=%d lifo-callback-tail=%d second=%d unbound=%d (want all 1)\n"),
						bOnConfirmEmptyOK ? 1 : 0, bOnConfirmLifoOK ? 1 : 0, bOnConfirmSecondOK ? 1 : 0, bOnConfirmUnboundOK ? 1 : 0);
					PCB->Destroy();
					Out += FString::Printf(TEXT("WORLD PC_BP IsGamePlaying=%d IsShowGameOption=%d KillCamTarget-zero=%d outline-toggle=%d/%d killcam-cluster=%d/%d startTP=%d scoreboard-destruct=%d prompt-exit-record=%d freecam-multicast=%d onconfirm-route=%d sensitivity-record=%d (want 1) StopThreePerson+GetBattleMatchBoard OK\n"),
						bPlayingOK ? 1 : 0, bOptionOK ? 1 : 0, bTargetOK ? 1 : 0, bOutlineOK ? 1 : 0, bOutlineOK2 ? 1 : 0,
						bStartKillOK ? 1 : 0, bStopKillOK ? 1 : 0, bStartTPOK ? 1 : 0, bScoreboardDestructOK ? 1 : 0, bPromptExitOK ? 1 : 0,
						bFreeCamOK ? 1 : 0, bOnConfirmOK ? 1 : 0, bSensOK ? 1 : 0);
				}
				else { Out += TEXT("WORLD PC_BP spawn -> null\n"); }
			}
				// ---- F deep-water round 22: real LocalPlayer chain (-lp opt-in) ----
				// Creates a real ULocalPlayer on the smoke GameInstance (auto-instantiates every
				// ULocalPlayerSubsystem subclass), binds it to a fresh PC, and re-runs the paths that
				// need a LocalPlayer: CreateWidget(PC) and GetLocalPlayerSubsystem resolution.
				if (Params.Contains(TEXT("lp")))
				{
					// headless smoke has no Slate: CommonUI's UCommonInputSubsystem::Initialize calls
					// FSlateApplication::Get() and would assert during the LP subsystem collection init.
					// Mark it abstract so the collection skips its auto-creation (smoke-only hack; the
					// subsystems we exercise here - PromptManager / MainMenuManager_BP_C - are Slate-free).
					// round 28 (pie report): -lpconfirm needs Slate. FSlateApplication::Create() alone is
					// enough; do NOT pass -AllowCommandletRendering (it crashes engine boot in
					// LoadSpecialMaterial). Must run before CreateLocalPlayer so bHadSlate==1.
					bool bSlateCreateAttempted = false;
					if (Params.Contains(TEXT("lpconfirm")) && !FSlateApplication::IsInitialized())
					{
						FSlateApplication::Create();
						bSlateCreateAttempted = true;
					}
					const bool bHadSlate = FSlateApplication::IsInitialized();
					// headless smoke has no Slate: the two CommonUI LP subsystems touch FSlateApplication in
					// Initialize (FSlateApplication::Get() -> assert). Mark them abstract so the collection
					// skips auto-creation (smoke-only hack; our target subsystems are Slate-free).
					UCommonInputSubsystem::StaticClass()->ClassFlags |= CLASS_Abstract;
					UCommonUIActionRouterBase::StaticClass()->ClassFlags |= CLASS_Abstract;
					APlayerController_BP_C* PCL = W->SpawnActor<APlayerController_BP_C>();
					bool bLPCreateOK = false, bSetPlayerOK = false, bWidgetOK = false, bSubsystemOK = false;
					bool bExitTutOK = false, bRoleselWidgetOK = false, bWarmupStartNoopOK = false, bEndWarmOK = false;
					bool bExitTutRouteOK = false, bMgrOK = false;
					FString LPError;
					if (PCL)
					{
						ULocalPlayer* LP = GI->CreateLocalPlayer(0, LPError, /*bSpawnPlayerController*/false);
						bLPCreateOK = (LP != nullptr);
						if (LP)
						{
							PCL->SetPlayer(LP);
							bSetPlayerOK = (PCL->Player == LP);
							// CreateWidget(PC) needs PC->Player != null -> now succeeds
							USetMouseInput_C* Wdg = Cast<USetMouseInput_C>(
								UWidgetBlueprintLibrary::Create(PCL, USetMouseInput_C::StaticClass(), PCL));
							bWidgetOK = (Wdg != nullptr);
							// real local-player subsystem resolution (MainMenuManager_BP_C / PromptManager auto-created)
							UPBPromptManager* PM = Cast<UPBPromptManager>(
								USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(PCL, UPBPromptManager::StaticClass()));
							bSubsystemOK = (PM != nullptr);
							const int32 ExitT1 = GPBRecompExitTutorialPopUpCalls;
							const int32 Entries0 = PM ? PM->PromptEntries.Num() : -1;
							if (PM)
							{
								PM->ExitTutorialPopUp();
							}
							bExitTutOK = (GPBRecompExitTutorialPopUpCalls == ExitT1 + 1);
							// round 27 (popup): ExitTutorialPopUp data plane — entry queued at index 0 with the native texts,
							// manager resolved via LP -> GetSubsystem<PBMainMenuManager>() -> bPromptShown = true.
							bool bExitTutDataOK = false;
							if (PM && PM->PromptEntries.Num() == Entries0 + 1 && PM->PromptEntries.Num() >= 1)
							{
								const FPBRecompPromptEntry& ET = PM->PromptEntries[0];
								bExitTutDataOK = (ET.Title.ToString() == TEXT("MENU"))
									&& (ET.Description.ToString() == TEXT("YOU ARE IN TUTORIAL"))
									&& (ET.Options.Num() == 2)
									&& (ET.Options[0].Text.ToString() == TEXT("LEAVE TUTORIAL"))
									&& (ET.Options[1].Text.ToString() == TEXT("CANCEL"))
									&& (ET.Options[0].OnClick.IsBound()) && (ET.Options[1].OnClick.IsBound())
									&& (ET.OnExit.IsBound()) && PM->bPromptShown;
							}
							// 4626/4627 mapping on the real chain: BeginRoleSelection -> SetMouseSensitivity widget non-null
							PCL->K2_BeginRoleSelection();
							bRoleselWidgetOK = (PCL->SetMouseSensitivity != nullptr);
							// 5894/5895 on the real chain
							PCL->bWarmupEnd = false;
							PCL->NotifyStartWarmUp();
							bWarmupStartNoopOK = (PCL->bWarmupEnd == false);
							PCL->NotifyEndWarmUp();
							bEndWarmOK = PCL->bWarmupEnd;
							// round 23: the PC ubergraph route through the real local-player subsystem
							const int32 ExitT2 = GPBRecompExitTutorialPopUpCalls;
							PCL->K2_OpenExitTutorial();                // -> 7513 -> GetLocalPlayerSubsystem(PCL, PBPromptManager) -> ExitTutorialPopUp
							bExitTutRouteOK = (GPBRecompExitTutorialPopUpCalls == ExitT2 + 1);
							const bool bExitTutQueue2OK = PM && (PM->PromptEntries.Num() == Entries0 + 2)
								&& (PM->PromptEntries[0].Title.ToString() == TEXT("MENU"));
							UPBMainMenuManager_BP_C* Mgr = Cast<UPBMainMenuManager_BP_C>(
								USubsystemBlueprintLibrary::GetLocalPlayerSubsystem(PCL, UPBMainMenuManager_BP_C::StaticClass()));
							bMgrOK = (Mgr != nullptr);
							// round 27 (popup): PopUp data plane + option-index dispatch (native 0x141702AF0)
							bool bPopUpDataOK = false, bPopUpClickOK = false;
							if (PM)
							{
								UPBRecompSmokePromptReceiver* Recv = NewObject<UPBRecompSmokePromptReceiver>(GetTransientPackage());
								TArray<FText> Opts2;
								Opts2.Add(FText::FromString(TEXT("A")));
								Opts2.Add(FText::FromString(TEXT("B")));
								FScriptDelegate Del;
								Del.BindUFunction(Recv, FName(TEXT("K2_SmokePromptOption")));
								const int32 N0 = PM->PromptEntries.Num();
								const int32 C0 = GPBRecompPopUpCalls;
								PM->PopUp(FText::FromString(TEXT("T")), FText::FromString(TEXT("D")), Opts2, Del);
								const FPBRecompPromptEntry& LE = PM->PromptEntries[0];
								bPopUpDataOK = (PM->PromptEntries.Num() == N0 + 1)
									&& (LE.Title.ToString() == TEXT("T")) && (LE.Description.ToString() == TEXT("D"))
									&& (LE.Options.Num() == 2)
									&& (LE.Options[0].Text.ToString() == TEXT("A")) && (LE.Options[1].Text.ToString() == TEXT("B"))
									&& (GPBRecompPopUpCalls == C0 + 1)
									&& (PM->InPromptOptionClick.GetFunctionName() == FName(TEXT("K2_SmokePromptOption")))
									&& (PM->InPromptOptionClick.GetUObject() == Recv);
								LE.Options[1].OnClick.ExecuteIfBound();   // -> PBRecompPromptInvokeOption(PM, 1) -> ProcessEvent(index=1)
								bPopUpClickOK = (Recv->Calls == 1) && (Recv->LastIndex == 1);
							}
							Out += FString::Printf(TEXT("WORLD LP round27 exitTut-data=%d exitTut-queue2=%d popup-data=%d popup-click=%d (want all 1)\n"),
								bExitTutDataOK ? 1 : 0, bExitTutQueue2OK ? 1 : 0, bPopUpDataOK ? 1 : 0, bPopUpClickOK ? 1 : 0);
							// ---- round 24: FName globals resolved -> TryReset/TrySave/TryBack/UpdateMemberIcons real impls ----
							bool bFnameNamesOK = false, bTryResetOK = false, bTrySaveGatedOK = false, bTrySaveDirtyOK = false;
							bool bUpdateIconsOK = false, bUpdateIconsNoReceiverOK = false;
							if (UUMG_SettingBase_C* SB2 = Cast<UUMG_SettingBase_C>(
									UWidgetBlueprintLibrary::Create(PCL, UUMG_SettingBase_C::StaticClass(), PCL)))
							{
								bFnameNamesOK = SB2->FindFunction(FName(TEXT("K2_TryBack"))) != nullptr
									&& SB2->FindFunction(FName(TEXT("K2_ShowSaveConfirmPage"))) != nullptr
									&& SB2->FindFunction(FName(TEXT("K2_ShowResetConfirmPage"))) != nullptr;
								const int32 Pop0 = GPBRecompPopUpCalls;
								SB2->TryReset();   // -> K2_ShowResetConfirmPage -> ShowResetConfirmPage -> PromptManager PopUp
								bTryResetOK = (GPBRecompPopUpCalls == Pop0 + 1);
								SB2->TryBack();    // -> K2_TryBack -> BroadcastOnTryBackEvent (no listeners)
								UPBOptions* Opt = (UPBOptions*)GEngine->GetEngineSubsystemBase(UPBOptions::StaticClass());
								if (Opt)
								{
									const int32 Pop1 = GPBRecompPopUpCalls;
									SB2->TrySave();   // HasAnyChanged()==false -> gate blocks ProcessEvent
									bTrySaveGatedOK = (GPBRecompPopUpCalls == Pop1);
									UPBSettingOption* DirtyOpt = NewObject<UPBSettingOption>(Opt);
									DirtyOpt->bIsDirty = true;
									const FName SmokeKey(TEXT("PBRecompSmokeDirty"));
									Opt->SettingOptionMap.Add(SmokeKey, DirtyOpt);
									const int32 Pop2 = GPBRecompPopUpCalls;
									SB2->TrySave();   // dirty -> K2_ShowSaveConfirmPage -> ShowSaveConfirmPage -> PopUp
									bTrySaveDirtyOK = (GPBRecompPopUpCalls == Pop2 + 1);
									Opt->SettingOptionMap.Remove(SmokeKey);
								}
								SB2->RemoveFromParent();
							}
							{
								// UpdateMemberIcons: no recompiled class defines K2_UpdateMemberIcons yet; the smoke-only
								// subclass (UPBRecompSmokeK2Widget) is the receiver proving FindFunction -> ProcessEvent.
								UPBRecompSmokeK2Widget* K2W = NewObject<UPBRecompSmokeK2Widget>(GetTransientPackage());
								K2W->UpdateMemberIcons();
								bUpdateIconsOK = (K2W->K2UpdateMemberIconsCalls == 1);
								UPBTopScoreBoardWidget* NoRcv = NewObject<UPBTopScoreBoardWidget>(GetTransientPackage());
								NoRcv->UpdateMemberIcons();   // no K2_UpdateMemberIcons -> null-safe no-op
								bUpdateIconsNoReceiverOK = true;
							}
							Out += FString::Printf(TEXT("WORLD LP round24 fname-names=%d tryreset=%d tryback=1 trysave-gated=%d trysave-dirty=%d updateicons=%d updateicons-noreceiver=%d (want all 1)\n"),
								bFnameNamesOK ? 1 : 0, bTryResetOK ? 1 : 0, bTrySaveGatedOK ? 1 : 0, bTrySaveDirtyOK ? 1 : 0,
								bUpdateIconsOK ? 1 : 0, bUpdateIconsNoReceiverOK ? 1 : 0);
							// round 23/28: 6624 ConfirmPage flow (-lpconfirm opt-in). round 23 failed at
							// AddToViewport->Construct->HasFocusedDescendants->FSlateApplication::Get() because no
							// Slate existed; round 28 creates FSlateApplication at the top of this -lp block.
							if (Params.Contains(TEXT("lpconfirm")))
							{
								PCL->ConfirmPage = nullptr;               // let 6624 create it: Create(this, Card_ConfirmPage_C, GetPlayerController(this,0))
								FConfirmInfo CI;
								CI.Title = FText::FromString(TEXT("smoke-title"));
								CI.Description = FText::FromString(TEXT("smoke-desc"));
								CI.ConfirmButtonText = FText::FromString(TEXT("yes"));
								CI.CancleButtonText = FText::FromString(TEXT("no"));
								CI.bOnlyYesButton = false;
								CI.bBackgroundToNo = false;
								CI.bShouldHanleFocus = false;
								PCL->NotifyOnConfirmMessageShowUp(CI);    // -> 6624: Create -> IsInViewport -> AddToViewport(0) -> Set_Info
								const bool bConfirmFlowOK = (PCL->ConfirmPage != nullptr) && (PCL->ConfirmPage->Ret_bool_.Num() >= 1);
								Out += FString::Printf(TEXT("WORLD LP round23 confirmflow=%d (want 1)\n"), bConfirmFlowOK ? 1 : 0);
								// round 28 (pie report round23b): Set_Info bound a delegate, and clicking "yes" reaches
								// OnConfirm via Confirm(true) -> BroadcastRetBool -> PC::OnConfirmFromUI(true) -> OnConfirm(true).
								// (IsInViewport/GetCachedWidget are NOT asserted: no GameViewport in a commandlet -> 0 expected.)
								const bool bConfirmDelegateBoundOK = (PCL->ConfirmPage != nullptr)
									&& (PCL->ConfirmPage->Ret_bool_.Num() == 1) && PCL->ConfirmPage->Ret_bool_[0].IsBound();
								const int32 OCBefore = GPBRecompOnConfirmCalls;
								if (PCL->ConfirmPage) { PCL->ConfirmPage->OnYesClicked(); }
								const bool bConfirmCallbackOK = (GPBRecompOnConfirmCalls == OCBefore + 1) && GPBRecompLastOnConfirm;
								Out += FString::Printf(TEXT("WORLD LP round28 confirm-delegate-bound=%d confirm-callback=%d (want both 1)\n"),
									bConfirmDelegateBoundOK ? 1 : 0, bConfirmCallbackOK ? 1 : 0);
							}
							PCL->Destroy();
						}
					}
					Out += FString::Printf(TEXT("WORLD LP slate-create-attempt=%d slate=%d lp-create=%d setplayer=%d widget=%d subsystem=%d exitTut=%d exitTut-route=%d mgr=%d rolesel-widget=%d warmup-start-noop=%d endwarm=%d (want all 1)\n"),
						bSlateCreateAttempted ? 1 : 0, bHadSlate ? 1 : 0, bLPCreateOK ? 1 : 0, bSetPlayerOK ? 1 : 0, bWidgetOK ? 1 : 0, bSubsystemOK ? 1 : 0,
						bExitTutOK ? 1 : 0, bExitTutRouteOK ? 1 : 0, bMgrOK ? 1 : 0, bRoleselWidgetOK ? 1 : 0, bWarmupStartNoopOK ? 1 : 0, bEndWarmOK ? 1 : 0);
				}
				W->SetGameInstance(GI);
				if (Params.Contains(TEXT("gi295")))
				{
					GI->ExecuteUbergraph_PB_GameInstance(295);
					Out += TEXT("WORLD GameInstance(295) OK\n");
				}
			}
			GEngine->DestroyWorldContext(W);
			W->DestroyWorld(true);
		}
	}

	Out += FString::Printf(TEXT("\nRESULT: %d fail(s)\n"), Fail);
	FFileHelper::SaveStringToFile(Out, *(FPaths::ProjectSavedDir() / TEXT("PBRecompSmoke.txt")));
	UE_LOG(LogPBRecompSmoke, Display, TEXT("%s"), *Out);
	return Fail == 0 ? 0 : 1;
}
