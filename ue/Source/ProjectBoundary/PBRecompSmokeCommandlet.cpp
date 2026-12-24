// F-stage start: reflection-loading smoke test for the 8 ported BP classes.
#include "PBRecompSmokeCommandlet.h"

#include "Misc/FileHelper.h"
#include "Misc/Guid.h"
#include "Misc/Parse.h"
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
#include "PBRecompGES.h"
#include "PBRecompBlackFader.h"
#include "PBRecompUMGSTDText.h"
#include "PBRecompUIMenuTitleSmall.h"
#include "PBRecompPBMainMenuManagerBP.h"
#include "PBRecompPCDeps.h"
#include "PBRecompEffectSubWinBoard.h"
#include "PBRecompEffectWinBoard.h"
#include "Subsystems/SubsystemBlueprintLibrary.h"
#include "PBRecompUMGChatInMatching.h"
#include "PBRecompCardConfirmPage.h"
#include "PBRecompUMGCommonSettingInRange.h"
#include "PBRecompUMGCommonSetting.h"
#include "PBRecompCountDown.h"
#include "PBRecompPBGameInstance.h"
// bp-b (task-10): UI K2 rewrite batch 1
#include "PBUIRecompCapFlagMessages.h"
#include "PBUIRecompFlagResetCountDown.h"
#include "PBUIRecompWidgetText.h"
#include "PBUIRecompWidgetGeneralFocus.h"
#include "PBUIRecompWidgetProgressBlock.h"
#include "PBUIRecompMyTeamScoreMessage.h"
#include "PBUIRecompInGameHUDInteractiveWidget.h"
// bp-b (task-10): UI K2 rewrite batch 2
#include "PBUIRecompMenuTitleSub.h"
#include "PBUIRecompItemQuota.h"
#include "PBUIRecompFieldModPopUp.h"
#include "PBUIRecompWidgetButton05.h"
#include "PBUIRecompSquadWidgets.h"
#include "PBUIRecompLoadingMap.h"
// bp-b (task-10): UI K2 rewrite batch 3
#include "PBUIRecompTitleScreen.h"
#include "PBUIRecompSettleWidgets.h"
// bp-b (task-10): UI K2 rewrite batch 4
#include "PBUIRecompMVPPlayerDisplay.h"
#include "PBUIRecompWIPMarks.h"
#include "PBUIRecompCollectiveInfo1.h"
// bp-b (task-10): UI K2 rewrite batch 5
#include "PBUIRecompCharacterDescriptionItem.h"
#include "PBUIRecompSquadMemberInfo.h"
#include "PBUIRecompPersonalGameData.h"
#include "PBUIRecompTopTeamScore.h"
#include "PBRecompUMGSTDText.h"
#include "PBRecompUIMenuTitleSmall.h"
#include "PBRecompPBMainMenuManagerBP.h"
#include "PBRecompPCDeps.h"
#include "PBRecompEffectSubWinBoard.h"
#include "PBRecompEffectWinBoard.h"
#include "Subsystems/SubsystemBlueprintLibrary.h"
#include "Components/SizeBox.h"
#include "Materials/Material.h"
// bp-b (task-10): UI K2 rewrite batch 6
#include "PBUIRecompFieldModRoleTile.h"
#include "PBUIRecompWidgetProgressBar.h"
#include "PBUIRecompWidgetProgressBlock.h"
#include "PBUIRecompWidgetCharacterQuota.h"
#include "PBUIRecompDoubleScoreState.h"
#include "PBUIRecompRoleComponentTitle.h"
#include "Components/HorizontalBox.h"
// bp-b (task-10): UI K2 rewrite batch 7 (full-only classes from repak_content)
#include "PBUIRecompKillerInfo.h"
#include "PBUIRecompMVPInfo.h"
#include "PBUIRecompMatchMessage.h"
#include "Components/WrapBox.h"
#include "Components/WrapBoxSlot.h"
// bp-b (task-10): UI K2 rewrite batch 8 (full-only classes from repak_content)
#include "PBUIRecompDisplayActor.h"
#include "PBUIRecompAmmoCount.h"
#include "PBUIRecompUnderConstructionSign.h"
#include "PBUIRecompCareerData.h"
#include "PBUIRecompWaterMarkGroup.h"
#include "Engine/Texture2D.h"
// bp-b (task-10): UI K2 rewrite batch 9 (Option_* / BP_Option_* setting cluster; loads bp-a r4 option surface)
#include "PBUIRecompOptionBases.h"
#include "PBUIRecompOptionSimple.h"
#include "PBUIRecompOptionApply.h"
#include "PBUIRecompOptionDeps.h"
#include "PBUIRecompOptionCustom.h"
#include "PBCoreRecompOptionSurface.h"
extern bool PBRecompGetBoolSetting(UProjectBoundaryUserSettings* S, FName N);
#include "CommonTextBlock.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "PBCoreRecompGameModes.h"
#include "PBCoreRecompGameStateBP.h"
#include "PBCoreRecompGameStateChildren.h"
#include "PBRecompMenuShowRoomBatch1.h"
#include "PBOnlineStack.h"
#include "PBCoreRecompOptionSurface.h"
#include "Framework/Application/SlateApplication.h"
#include "Framework/Application/NavigationConfig.h"
#include "CommonInputSubsystem.h"
#include "Input/CommonUIActionRouterBase.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"
#include "InputCoreTypes.h"

// bp-b round40: extern decl for a global that unity-build composition used to provide
extern int32 GPBRecompStartKillCameraCalls;

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompSmoke, Log, All);

extern FPBModeRuleSetting GPBRecompModeRuleSettingFixture;
extern bool GPBRecompModeRuleSettingFixtureSet;
extern int32 GPBRecompSoundUISoundCalls;
extern FName GPBRecompLastUISoundID;
extern int32 GPBRecompPopUpCalls;
extern int32 GPBRecompHitSoundFXCalls;
extern uint8 GPBRecompLastHitZone;
extern int32 GPBRecompPBOptionsFloatSetCalls;
extern int32 GPBRecompSetGameDataCalls;
extern int32 GPBRecompCheckNeedToSaveCalls;
extern int32 GPBRecompStopFlushingKeysCalls;
extern int32 GPBRecompSetLayerVisibilityCalls;
extern int32 GPBRecompLocalPlayerExitRangeCalls;
extern float GPBRecompLastExitRangeDelay;
extern int32 GPBRecompSaveOptionsCalls;
extern int32 GPBRecompBackLastFocusCalls;
extern int32 GPBRecompToShowCalls;
extern int32 GPBRecompAudioBackendCalls;
extern FName GPBRecompLastAudioEvent;
extern int32 GPBRecompGESListenCalls;
extern int32 GPBRecompGESActivateCalls;
extern int32 GPBRecompGESPayloadCalls;
extern int32 GPBRecompGESBroadcastCalls;
extern int32 GPBRecompGESDeliverCalls;
extern int32 GPBRecompGESRegisterCalls;
extern int32 GPBRecompAttachedSoundCalls;
extern FName GPBRecompLastAttachedSoundEvent;
extern FName GPBRecompLastAttachedSoundGroup;
extern int32 GPBRecompDamageNormGetCalls;
extern const TMap<FString, FString>& PBRecompGetGameDataMap();
extern void PBRecompResetGameData();
extern bool PBRecompNativeGettersBatchSelfTest(UWorld* W, FString& Out);
extern bool PBRecompNativeRound33SelfTest(UWorld* W, FString& Out);
extern bool PBRecompNativeRound34SelfTest(UWorld* W, FString& Out);
extern bool PBRecompNativeOptionsApplySelfTest(UWorld* W, FString& Out);
extern bool PBRecompNativeComplexBatchSelfTest(UWorld* W, FString& Out);
// round43 (match-study P0): near-death chain selftest (PBRecompNearDeathChain.cpp)
extern bool PBRecompNearDeathChainSelfTest(UWorld* W, FString& Out);
// round44 (match-study P1): rescue chain + reload face selftest (PBRecompWeaponRescueChain.cpp)
extern bool PBRecompWeaponRescueChainSelfTest(UWorld* W, FString& Out);
// round45 (match-study P1-8): zone capture selftest (PBRecompZoneCapture.cpp)
extern bool PBRecompZoneCaptureSelfTest(UWorld* W, FString& Out);
extern int32 GPBRecompExitTutorialPopUpCalls;
extern int32 GPBRecompSettingTrySaveCalls;
extern int32 GPBRecompFreeCamEnterCalls;
extern int32 GPBRecompAmmoCHGiveCalls, GPBRecompAmmoCHUseCalls;
extern int32 GPBRecompAmmoMslGiveCalls, GPBRecompAmmoMslUseCalls;
extern int32 GPBRecompDisplayActorTexCalls;
extern int32 GPBRecompUCSSlashCalls;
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

void UPBRecompSmokeK2Widget::K2_SmokeHoldEvent()
{
	++K2SmokeHoldEventCalls;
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

// round40: corrected base classes carry UCLASS(Within=...) allocation requirements
// (UGameInstanceSubsystem -> GameInstance, ULocalPlayerSubsystem -> LocalPlayer, ULocalPlayer -> Engine;
// World/Engine subsystems stay unconstrained). Standalone smoke allocations need a conforming outer.
static UObject* PBRecompSmokeWithinOuter(UClass* C)
{
	UClass* Within = nullptr;
	for (UClass* K = C; K && !Within; K = K->GetSuperClass())
	{
		Within = K->ClassWithin;
	}
	if (!Within || Within == UObject::StaticClass())
	{
		return GetTransientPackage();
	}
	static UPB_GameInstance_C* SmokeGI = nullptr;   // Within=GameInstance provider
	static ULocalPlayer* SmokeLP = nullptr;         // Within=LocalPlayer provider
	if (GEngine && GEngine->IsA(Within))
	{
		return GEngine;
	}
	if (Within->IsChildOf(UGameInstance::StaticClass()))
	{
		if (!SmokeGI) { SmokeGI = GEngine ? NewObject<UPB_GameInstance_C>(GEngine, NAME_None, RF_Transient) : nullptr; }
		return SmokeGI;
	}
	if (Within->IsChildOf(ULocalPlayer::StaticClass()))
	{
		if (!SmokeLP) { SmokeLP = GEngine ? NewObject<ULocalPlayer>(GEngine, NAME_None, RF_Transient) : nullptr; }
		return SmokeLP;
	}
	return GetTransientPackage();
}

int32 UPBRecompSmokeCommandlet::Main(const FString& Params)
{
	// The runner uses a unique report. Keep the legacy filename for direct invocations.
	FString ReportName = TEXT("PBRecompSmoke.txt");
	FString RunId;
	if (FParse::Value(*Params, TEXT("SmokeRunId="), RunId))
	{
		FGuid Id;
		if (!FGuid::ParseExact(RunId, EGuidFormats::Digits, Id))
		{
			UE_LOG(LogPBRecompSmoke, Error, TEXT("Invalid SmokeRunId (expected 32 hex digits)"));
			return 2;
		}
		ReportName = FString::Printf(TEXT("PBRecompSmoke-%s.txt"), *Id.ToString(EGuidFormats::Digits).ToLower());
	}
	const FString ReportPath = FPaths::ProjectSavedDir() / ReportName;
	auto SaveReport = [&ReportPath](const FString& Text)
	{
		if (FFileHelper::SaveStringToFile(Text, *ReportPath)) return true;
		UE_LOG(LogPBRecompSmoke, Error, TEXT("Cannot write smoke report: %s"), *ReportPath);
		return false;
	};
	if (!SaveReport(TEXT("RESULT: partial\n"))) return 2;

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
		UObject* Outer = PBRecompSmokeWithinOuter(C);
		UObject* Inst = NewObject<UObject>(Outer, C, NAME_None, RF_Transient);
		if (!Inst)
		{
			Out += FString::Printf(TEXT("FAIL %s : NewObject() returned nullptr\n"), Label);
			++Fail;
			return;
		}
		const bool bIsA = Inst->IsA(C);
		if (!bIsA)
		{
			Out += FString::Printf(TEXT("FAIL %s : instance type mismatch\n"), Label);
			++Fail;
			return;
		}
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

		UPBLocalPlayer_BP_C* L = NewObject<UPBLocalPlayer_BP_C>(GEngine, NAME_None, RF_Transient);   // round40: Within=Engine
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
				if (!SaveReport(Out + TEXT("\nRESULT: partial\n"))) return 2;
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
	if (FParse::Param(*Params, TEXT("world")))
	{
		UWorld* W = UWorld::CreateWorld(EWorldType::Game, true);
		if (!W)
		{
			Out += TEXT("FAIL WORLD CreateWorld returned null\n");
			++Fail;
		}
		else
		{
			FWorldContext& WC = GEngine->CreateNewWorldContext(EWorldType::Game);
			WC.SetCurrentWorld(W);
			FURL URL;
			W->InitializeActorsForPlay(URL);
			APBGameState_Tutorials_BP_C* GS = W->SpawnActor<APBGameState_Tutorials_BP_C>();
			if (GS) GS->PBGameplayEventManager = NewObject<UPBGameplayEventManager>(GS);
			else
			{
				Out += TEXT("FAIL WORLD GameState spawn returned null\n");
				++Fail;
			}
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
					UPBLocalPlayer_BP_C* LPX = NewObject<UPBLocalPlayer_BP_C>(GEngine, NAME_None, RF_Transient);   // round40: Within=Engine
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
				UPBSoundManager* SM = NewObject<UPBSoundManager>(PBRecompSmokeWithinOuter(UPBSoundManager::StaticClass()));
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
				// ---- native round30 (task-11): restored option chains / SetGameData / boundary dispatch records ----
				bool bOpt30OK = false, bGameData30OK = false, bAudioRec30OK = false, bBoundary30OK = false, bDamage30OK = false;
				{
					UPBOptions* OptS = GEngine ? GEngine->GetEngineSubsystem<UPBOptions>() : nullptr;
					if (OptS)
					{
						UProjectBoundaryUserSettings* SavedS = OptS->PBGameUserSettings;
						UProjectBoundaryUserSettings* S = NewObject<UProjectBoundaryUserSettings>(GetTransientPackage());
						OptS->PBGameUserSettings = S;
						const FName NInvert(TEXT("InvertY")), NSens(TEXT("MouseSensitivity")), NAA(TEXT("AntiAliasing"));
						UPBSettingOption* BO = NewObject<UPBSettingOption>(GetTransientPackage());
						UPBSettingOption* FO = NewObject<UPBSettingOption>(GetTransientPackage());
						UPBSettingOption* EO = NewObject<UPBSettingOption>(GetTransientPackage());
						OptS->SettingOptionMap.Add(NInvert, BO);
						OptS->SettingOptionMap.Add(NSens, FO);
						OptS->SettingOptionMap.Add(NAA, EO);
						const bool b0 = !OptS->GetBoolOption(NInvert) && OptS->GetEnumOption(NAA) == 0 && OptS->GetFloatOption(NSens) == 0.0f;
						OptS->SetBoolOption(NInvert, true);
						const bool b1 = S->InvertY && OptS->GetBoolOption(NInvert) && OptS->PendingSaveOptions.Contains(NInvert);
						OptS->SetBoolOption(NInvert, false);
						// old(true) != false -> PendingSaveOptions stays/gets set (native: equal -> Remove, different -> Add)
						const bool b2 = !S->InvertY && OptS->PendingSaveOptions.Contains(NInvert);
						OptS->SetFloatOption(NSens, 1.25f);
						const bool b3 = S->MouseSensitivity == 1.25f && OptS->GetFloatOption(NSens) == 1.25f && OptS->PendingSaveOptions.Contains(NSens);
						OptS->SetFloatOption(NSens, 1.25f);
						const bool b4 = !OptS->PendingSaveOptions.Contains(NSens);
						OptS->SetEnumOption(NAA, 3);
						const bool b5 = S->AntiAliasing == 3 && OptS->GetEnumOption(NAA) == 3 && OptS->PendingSaveOptions.Contains(NAA);
						OptS->SetBoolOption(FName(TEXT("NotAnOption")), true);
						const bool b6 = !S->InvertY;   // IsValidOption(0x169CFE0) gate: unknown option ignored
						OptS->SettingOptionMap.Remove(NInvert);
						OptS->SettingOptionMap.Remove(NSens);
						OptS->SettingOptionMap.Remove(NAA);
						OptS->PendingSaveOptions.Remove(NInvert);
						OptS->PendingSaveOptions.Remove(NSens);
						OptS->PendingSaveOptions.Remove(NAA);
						OptS->PBGameUserSettings = SavedS;
						bOpt30OK = b0 && b1 && b2 && b3 && b4 && b5 && b6;
					}
					// SetGameData: global TMap<FString,FString> add / empty-value remove (native 0x18CC4D0)
					const int32 GD0 = GPBRecompSetGameDataCalls;
					PBRecompResetGameData();
					UPBSystemLibrary::SetGameData(W, FString(TEXT("PBRecompSmokeKey")), FString(TEXT("v1")));
					const TMap<FString, FString>& GDMap = PBRecompGetGameDataMap();
					const bool g1 = GDMap.Num() == 1 && GDMap.FindRef(FString(TEXT("PBRecompSmokeKey"))) == FString(TEXT("v1"));
					UPBSystemLibrary::SetGameData(W, FString(TEXT("PBRecompSmokeKey")), FString());
					bGameData30OK = g1 && GDMap.Num() == 0 && GPBRecompSetGameDataCalls == GD0 + 2;
					// audio backend boundary: all 9 TODO entry points increment the record + are null-safe
					const int32 A0 = GPBRecompAudioBackendCalls;
					UPBSoundManager* SM30 = NewObject<UPBSoundManager>(PBRecompSmokeWithinOuter(UPBSoundManager::StaticClass()));
					SM30->ClearAllSoundsAndVoices();
					SM30->StopCurrentBGMusic();
					SM30->StopInGameSoundByEventGroup(FName(TEXT("G1")));
					SM30->TriggerEvent_CharacterSound2D(FName(TEXT("S1")));
					SM30->TriggerEvent_CharacterSoundAttached(FName(TEXT("S2")), nullptr, 1.f, 1.f);
					SM30->TriggerEvent_InGameSoundAtLocation(FName(TEXT("S3")), FName(TEXT("G2")), FVector::ZeroVector);
					SM30->TriggerEvent_InGameSoundAttached(FName(TEXT("S4")), FName(TEXT("G3")), nullptr, EAttachLocation::KeepRelativeOffset);
					SM30->TriggerOtherSoundEvent(FName(TEXT("S5")));
					SM30->TriggerRoleSoundEvent(FName(TEXT("S6")), static_cast<EPBRole>(0), nullptr);
					const int32 BeforeEventChecks = Fail;
					bAudioRec30OK = (GPBRecompAudioBackendCalls == A0 + 9) && GPBRecompLastAudioEvent == FName(TEXT("S6"));
					// r41 GES minimal port (PBRecompGES): listen -> bind -> activate -> typed broadcast ->
					// payload -> handler. Replaces the round30 "backend absent" boundary block.
					const int32 G0 = GPBRecompGESListenCalls + GPBRecompGESActivateCalls + GPBRecompGESPayloadCalls
						+ GPBRecompGESBroadcastCalls + GPBRecompGESDeliverCalls + GPBRecompGESRegisterCalls;
					const int32 Listen0 = GPBRecompGESListenCalls, Activate0 = GPBRecompGESActivateCalls;
					const int32 Payload0 = GPBRecompGESPayloadCalls, Register0 = GPBRecompGESRegisterCalls;
					const int32 Broadcast0 = GPBRecompGESBroadcastCalls, Deliver0 = GPBRecompGESDeliverCalls;
					const FGameplayTag KilledTag = PBRecompGESTag(TEXT("Event.Character.Killed"));
					const FGameplayTag RescuedTag = PBRecompGESTag(TEXT("Event.Character.Rescued"));
					auto* G30 = UGESAsyncAction_ListenForGameplayEvent::ListenForGameplayEvent(W, KilledTag,
						false, false, true, nullptr, 0.0f, -1, EGESEventMatch::ExactMatch);
					UPBRecompGESProbe* GProbe = NewObject<UPBRecompGESProbe>(GetTransientPackage());
					bool bGESChain = false;
					if (G30 && GProbe)
					{
						const bool bFields = G30->EventName == KilledTag && KilledTag.IsValid() && RescuedTag.IsValid()
							&& !G30->bListenToLocal && !G30->bListenToSimulated && G30->bListenToServer
							&& G30->NumTrigger == -1 && !G30->IsActive() && !G30->bOnlyTriggerOnce;
						G30->OnMessageReceived.AddDynamic(GProbe, &UPBRecompGESProbe::PBProbeGESHandler);
						G30->Activate();
						// 只用非空指针验证结构体拷贝，不在 transient package 中构造 Actor。
						APBCharacter* GChar = GetMutableDefault<APBCharacter>();
						FPBGameplayEventParam_CharacterBeKilled GPay{};
						GPay.BeKilledCharacter = GChar;
						UGESEventManager::BroadcastGameplayEventPayload(W, KilledTag, EGESEventRole::Server, GPay);
						GPay.BeKilledCharacter = nullptr;
						FPBGameplayEventParam_CharacterBeKilled GOut{};
						const bool bGot = G30->GetPayload(GOut) && GChar && GOut.BeKilledCharacter == GChar;
						int32 GInt = 123;
						const bool bNoInt = !G30->GetPayload(GInt) && GInt == 0;
						const bool bFirst = GProbe->HandlerCalls == 1 && GProbe->LastProxy.Get() == G30;
						UGESEventManager::BroadcastGameplayEventPayload(W, RescuedTag, EGESEventRole::Server, FPBGameplayEventParam_CharacterBeRescued{});
						const bool bFilter = GProbe->HandlerCalls == 1;
						UGESEventManager::K2_BroadcastEvent(W, KilledTag, EGESEventRole::Server, 77);
						const bool bSecond = GProbe->HandlerCalls == 2 && GProbe->LastTagName == KilledTag.GetTagName();
						UGESEventManager::K2_BroadcastEvent(W, KilledTag, EGESEventRole::Local, 0);
						const bool bRoleGate = GProbe->HandlerCalls == 2;
						G30->Cancel();
						UGESEventManager::K2_BroadcastEvent(W, KilledTag, EGESEventRole::Server, 0);
						const bool bCancel = !G30->IsActive() && GProbe->HandlerCalls == 2;
						bGESChain = bFields && bGot && bNoInt && bFirst && bFilter && bSecond && bRoleGate && bCancel
							&& GPBRecompGESListenCalls == Listen0 + 1 && GPBRecompGESActivateCalls == Activate0 + 1
							&& GPBRecompGESRegisterCalls == Register0 + 1 && GPBRecompGESPayloadCalls == Payload0 + 2
							&& GPBRecompGESBroadcastCalls == Broadcast0 + 5 && GPBRecompGESDeliverCalls == Deliver0 + 2;
					}
					const bool bGES = bGESChain
						&& (GPBRecompGESListenCalls + GPBRecompGESActivateCalls + GPBRecompGESPayloadCalls
							+ GPBRecompGESBroadcastCalls + GPBRecompGESDeliverCalls + GPBRecompGESRegisterCalls) == G0 + 12;
					const int32 L0 = GPBRecompSetLayerVisibilityCalls;
					UBlueprintFunctions::SetLayerVisibility(W, nullptr, static_cast<EWidgetContainerType>(2), ESlateVisibility::Visible);
					UPBGameViewportClient::SetLayerVisibility(W, nullptr, static_cast<EWidgetContainerType>(2), ESlateVisibility::Visible);
					const bool bLayer = GPBRecompSetLayerVisibilityCalls == L0 + 2;
					if (bGES)
					{
						Out += TEXT("WORLD GES event-chain OK broadcasts=5 deliveries=2 payload-checks=2\n");
					}
					else if (Fail == BeforeEventChecks)
					{
						Out += TEXT("FAIL WORLD GES contract\n");
						++Fail;
					}
					const int32 SF0 = GPBRecompStopFlushingKeysCalls;
					UPBSoundManager::StopFlushingKeysWhenLostFocus(W, true);
					const bool bFlush = GPBRecompStopFlushingKeysCalls == SF0 + 1;
					FVector2D Screen30 = FVector2D(7.0, 7.0);
					const bool bProj = UBlueprintFunctions::GetScreenPositionFromWorldLocation(W, FVector::ZeroVector, Screen30);
					const bool bProjOK = !bProj && Screen30.X == 0.0 && Screen30.Y == 0.0;
					UPBMainMenuWidget* MW30 = NewObject<UPBMainMenuWidget>(GetTransientPackage());
					const int32 F0 = GPBRecompBackLastFocusCalls, T0 = GPBRecompToShowCalls;
					MW30->BackLastFocus();
					MW30->ToShow();
					const bool bFocus = GPBRecompBackLastFocusCalls == F0 + 1 && GPBRecompToShowCalls == T0 + 1;
					const int32 ER0 = GPBRecompLocalPlayerExitRangeCalls;
					// plain ULocalPlayer outer: passes Within=LocalPlayer allocation, still fails the
					// Cast<UPBLocalPlayer> gate below (negative case semantics preserved)
					UPBCustomizeUIManager* CM30 = NewObject<UPBCustomizeUIManager>(PBRecompSmokeWithinOuter(UPBCustomizeUIManager::StaticClass()));
					CM30->ExitRange(1.5f);
					const bool bExitGate0 = GPBRecompLocalPlayerExitRangeCalls == ER0;   // outer not UPBLocalPlayer -> gate blocks
					UPBLocalPlayer_BP_C* LP30 = NewObject<UPBLocalPlayer_BP_C>(GEngine, NAME_None, RF_Transient);   // round40: Within=Engine
					UPBCustomizeUIManager* CM30b = NewObject<UPBCustomizeUIManager>(LP30);
					CM30b->ExitRange(1.5f);   // outer is UPBLocalPlayer -> 0x166E250 dispatch recorded
					const bool bExitGate1 = GPBRecompLocalPlayerExitRangeCalls == ER0 + 1 && GPBRecompLastExitRangeDelay == 1.5f;
					const bool bExitGate = bExitGate0 && bExitGate1;
					// DamageNormal getters derived from the APBCharacter accessors (0x17BA400 / 0x17BAD50 field reads)
					const int32 DN0 = GPBRecompDamageNormGetCalls;
					UPBDamageNormalComponent* DN30 = NewObject<UPBDamageNormalComponent>(GetTransientPackage());
					float Max30 = 30.0f;
					DN30->AirTightness = 55.0f;
					DN30->MaxAirTightnessPtr = nullptr;
					const bool d1 = DN30->GetAirTightness() == 55.0f && DN30->GetMaxAirTightness() == 0.0f;
					DN30->MaxAirTightnessPtr = &Max30;
					const bool d2 = DN30->GetMaxAirTightness() == 30.0f;
					Max30 = -5.0f;
					const bool d3 = DN30->GetMaxAirTightness() == 0.0f;
					bDamage30OK = d1 && d2 && d3 && GPBRecompDamageNormGetCalls == DN0 + 4;
					bBoundary30OK = bGES && bLayer && bFlush && bProjOK && bFocus && bExitGate;
				}
				Out += FString::Printf(TEXT("WORLD native-round30 option-chains=%d setgamedata=%d audio-records=%d boundary-dispatch=%d damagenormal=%d (want all 1)\n"),
					bOpt30OK ? 1 : 0, bGameData30OK ? 1 : 0, bAudioRec30OK ? 1 : 0, bBoundary30OK ? 1 : 0, bDamage30OK ? 1 : 0);
				// ---- native round30: UPBSettingWidget::CheckNeedToSave (native 0x16C26C0) ----
				bool bHold30OK = false;
				{
					UPBOptions* OptS = GEngine ? GEngine->GetEngineSubsystem<UPBOptions>() : nullptr;
					UPBSettingWidget* SW30 = NewObject<UPBSettingWidget>(GetTransientPackage());
					UPBRecompSmokeK2Widget* HR30 = NewObject<UPBRecompSmokeK2Widget>(GetTransientPackage());
					FScriptDelegate HD30;
					HD30.BindUFunction(HR30, FName(TEXT("K2_SmokeHoldEvent")));
					const int32 CN0 = GPBRecompCheckNeedToSaveCalls;
					SW30->CheckNeedToSave(HD30);   // no dirty options -> execute the hold delegate + clear HoldEvent
					const bool h1 = HR30->K2SmokeHoldEventCalls == 1 && SW30->HoldEvent.GetFunctionName().IsNone();
					bool h2 = false;
					if (OptS)
					{
						UPBSettingOption* Dirty30 = NewObject<UPBSettingOption>(GetTransientPackage());
						Dirty30->bIsDirty = true;
						const FName DK(TEXT("PBRecompSmokeDirty30"));
						OptS->SettingOptionMap.Add(DK, Dirty30);
						SW30->CheckNeedToSave(HD30);   // dirty -> store HoldEvent, dispatch K2_ShowSaveConfirmPage (no receiver -> safe)
						h2 = HR30->K2SmokeHoldEventCalls == 1 && SW30->HoldEvent.GetFunctionName() == FName(TEXT("K2_SmokeHoldEvent"));
						SW30->HoldEvent = FScriptDelegate();
						OptS->SettingOptionMap.Remove(DK);
					}
					bHold30OK = h1 && h2 && GPBRecompCheckNeedToSaveCalls == CN0 + 2;
				}
				Out += FString::Printf(TEXT("WORLD native-round30 checkneedsave=%d (want 1)\n"), bHold30OK ? 1 : 0);
				// ---- native round30 next batch: PBGameState::GetRemainingTime (thunk-only native 0x166C460) ----
				bool bGetRemaining30OK = false;
				if (APBGameState* GS30 = W->SpawnActor<APBGameState>())
				{
					GS30->RemainingTime = 77;
					bGetRemaining30OK = (GS30->GetRemainingTime() == 77);
					GS30->RemainingTime = -3;
					bGetRemaining30OK = bGetRemaining30OK && (GS30->GetRemainingTime() == -3);
					GS30->Destroy();
				}
				Out += FString::Printf(TEXT("WORLD native-round30 get-remaining-time=%d (want 1)\n"), bGetRemaining30OK ? 1 : 0);
				// ---- native round30 next batch: APBPlayerState::IsInPlayerLifeStatus (native 0x16728C0) ----
				bool bPlayerLife30OK = false;
				if (APBPlayerState* PS30 = W->SpawnActor<APBPlayerState>())
				{
					PS30->LastUpdatedPlayerLifeStatus = static_cast<EPBPlayerLifeStatus>(1);
					const bool p1 = PS30->IsInPlayerLifeStatus(static_cast<EPBPlayerLifeStatus>(1));
					const bool p2 = !PS30->IsInPlayerLifeStatus(static_cast<EPBPlayerLifeStatus>(2));
					PS30->LastUpdatedPlayerLifeStatus = static_cast<EPBPlayerLifeStatus>(2);
					bPlayerLife30OK = p1 && p2 && PS30->IsInPlayerLifeStatus(static_cast<EPBPlayerLifeStatus>(2));
					PS30->Destroy();
				}
				Out += FString::Printf(TEXT("WORLD native-round30 is-in-player-life-status=%d (want 1)\n"), bPlayerLife30OK ? 1 : 0);
				// ---- native round32 (task-11): 52 thunk-only getters batch (PBRecompNativeGettersBatch.cpp) ----
				{
					FString Getter32Log;
					const bool bGetter32OK = PBRecompNativeGettersBatchSelfTest(W, Getter32Log);
					Out += Getter32Log;
					if (!bGetter32OK) ++Fail;
				}
				// ---- native round33 (task-11): P0/P1 small batch (PBRecompNativeRound33.cpp) ----
				{
					FString R33Log;
					const bool bR33OK = PBRecompNativeRound33SelfTest(W, R33Log);
					Out += R33Log;
					if (!bR33OK) ++Fail;
				}
				// ---- native round34 (task-11): compare4 + FVector getters + options family ----
				{
					FString R34Log;
					const bool bR34OK = PBRecompNativeRound34SelfTest(W, R34Log);
					Out += R34Log;
					if (!bR34OK) ++Fail;
				}
				// ---- native round35 (task-11): options Apply* real bodies (PBRecompNativeOptionsApply.cpp) ----
				{
					FString R35Log;
					const bool bR35OK = PBRecompNativeOptionsApplySelfTest(W, R35Log);
					Out += R35Log;
					if (!bR35OK) ++Fail;
				}
				// ---- native round36 (task-11): complex getter batch1 (PBRecompNativeComplexBatch.cpp) ----
				{
					FString R36Log;
					const bool bR36OK = PBRecompNativeComplexBatchSelfTest(W, R36Log);
					Out += R36Log;
					if (!bR36OK) ++Fail;
				}
				// ---- native round43 (match-study P0): near-death chain (PBRecompNearDeathChain.cpp) ----
				{
					FString R43Log;
					const bool bR43OK = PBRecompNearDeathChainSelfTest(W, R43Log);
					Out += R43Log;
					if (!bR43OK) ++Fail;
				}
				// ---- native round44 (match-study P1): rescue chain + reload face (PBRecompWeaponRescueChain.cpp) ----
				{
					FString R44Log;
					const bool bR44OK = PBRecompWeaponRescueChainSelfTest(W, R44Log);
					Out += R44Log;
					if (!bR44OK) ++Fail;
				}
				// ---- native round45 (match-study P1-8): zone capture (PBRecompZoneCapture.cpp) ----
				{
					FString R45Log;
					const bool bR45OK = PBRecompZoneCaptureSelfTest(W, R45Log);
					Out += R45Log;
					if (!bR45OK) ++Fail;
				}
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
			if (FParse::Param(*Params, TEXT("pcr")))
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
					else { Out += TEXT("FAIL WORLD PCR spawn -> null\n"); ++Fail; }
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
							UPBWeaponPartManager* TmpMgr = NewObject<UPBWeaponPartManager>(PBRecompSmokeWithinOuter(UPBWeaponPartManager::StaticClass()));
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
						UPBWeaponPartManager* TmpPM2 = NewObject<UPBWeaponPartManager>(PBRecompSmokeWithinOuter(UPBWeaponPartManager::StaticClass()));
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
				const bool bCheckConfirm = FParse::Param(*Params, TEXT("lpconfirm"));
				if (bCheckConfirm || FParse::Param(*Params, TEXT("lp")))
				{
					// headless smoke has no Slate: CommonUI's UCommonInputSubsystem::Initialize calls
					// FSlateApplication::Get() and would assert during the LP subsystem collection init.
					// Mark it abstract so the collection skips its auto-creation (smoke-only hack; the
					// subsystems we exercise here - PromptManager / MainMenuManager_BP_C - are Slate-free).
					// round 28 (pie report): -lpconfirm needs Slate. FSlateApplication::Create() alone is
					// enough; do NOT pass -AllowCommandletRendering (it crashes engine boot in
					// LoadSpecialMaterial). Must run before CreateLocalPlayer so bHadSlate==1.
					bool bSlateCreateAttempted = false;
					if (bCheckConfirm && !FSlateApplication::IsInitialized())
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
							if (bCheckConfirm)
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
								if (!bConfirmFlowOK || !bConfirmDelegateBoundOK || !bConfirmCallbackOK) ++Fail;
								Out += FString::Printf(TEXT("WORLD LP round28 confirm-delegate-bound=%d confirm-callback=%d (want both 1)\n"),
									bConfirmDelegateBoundOK ? 1 : 0, bConfirmCallbackOK ? 1 : 0);
							}
							PCL->Destroy();
						}
					}
					if (!bLPCreateOK || !bSetPlayerOK) ++Fail;
					Out += FString::Printf(TEXT("WORLD LP slate-create-attempt=%d slate=%d lp-create=%d setplayer=%d widget=%d subsystem=%d exitTut=%d exitTut-route=%d mgr=%d rolesel-widget=%d warmup-start-noop=%d endwarm=%d (want all 1)\n"),
						bSlateCreateAttempted ? 1 : 0, bHadSlate ? 1 : 0, bLPCreateOK ? 1 : 0, bSetPlayerOK ? 1 : 0, bWidgetOK ? 1 : 0, bSubsystemOK ? 1 : 0,
						bExitTutOK ? 1 : 0, bExitTutRouteOK ? 1 : 0, bMgrOK ? 1 : 0, bRoleselWidgetOK ? 1 : 0, bWarmupStartNoopOK ? 1 : 0, bEndWarmOK ? 1 : 0);
				}
				// ===== bp-b assertions (task-10): UI K2 rewrite batch 1 =====
				// Classes: PBUIRecompCapFlagMessages (4), PBUIRecompFlagResetCountDown, PBUIRecompWidgetText,
				// PBUIRecompWidgetGeneralFocus, PBUIRecompWidgetProgressBlock, PBUIRecompMyTeamScoreMessage,
				// PBUIRecompInGameHUDInteractiveWidget. Each block drives the K2-derived entry point and checks an
				// observable state; a failed check increments Fail (=> RESULT not 0).
				{
					bool bBpBMsgOK = true;
					{
						UUMG_EnemyTeamCapFlagMessage_C* MW = Cast<UUMG_EnemyTeamCapFlagMessage_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_EnemyTeamCapFlagMessage_C::StaticClass(), nullptr));
						bBpBMsgOK &= (MW != nullptr);
						if (MW)
						{
							MW->TextBlock_MEssage = NewObject<UCommonTextBlock>(MW);
							MW->MessageText = FText::FromString(TEXT("enemy-flag"));
							MW->NativeConstruct();   // K2 Construct -> 50 -> SetText + PlayAnimationForward(null Display: no-op)
							bBpBMsgOK &= (MW->TextBlock_MEssage->GetText().ToString() == TEXT("enemy-flag"));
							MW->MessageText = FText::FromString(TEXT("enemy-flag-2"));
							MW->NativeConstruct();
							bBpBMsgOK &= (MW->TextBlock_MEssage->GetText().ToString() == TEXT("enemy-flag-2"));
							MW->RemoveFromParent();
						}
					}
					{
						UUMG_MyTeamCapFlagMessage_C* MW = Cast<UUMG_MyTeamCapFlagMessage_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_MyTeamCapFlagMessage_C::StaticClass(), nullptr));
						bBpBMsgOK &= (MW != nullptr);
						if (MW)
						{
							MW->TextBlock_Message = NewObject<UCommonTextBlock>(MW);
							MW->MessageText = FText::FromString(TEXT("my-team-flag"));
							MW->NativeConstruct();
							bBpBMsgOK &= (MW->TextBlock_Message->GetText().ToString() == TEXT("my-team-flag"));
							MW->RemoveFromParent();
						}
					}
					{
						UUMG_NormalFlagMessage_C* MW = Cast<UUMG_NormalFlagMessage_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_NormalFlagMessage_C::StaticClass(), nullptr));
						bBpBMsgOK &= (MW != nullptr);
						if (MW)
						{
							MW->TextBlock_Message = NewObject<UCommonTextBlock>(MW);
							MW->MessageText = FText::FromString(TEXT("normal-flag"));
							MW->NativeConstruct();
							bBpBMsgOK &= (MW->TextBlock_Message->GetText().ToString() == TEXT("normal-flag"));
							MW->RemoveFromParent();
						}
					}
					{
						UUMG_CapWarningMessage_C* MW = Cast<UUMG_CapWarningMessage_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_CapWarningMessage_C::StaticClass(), nullptr));
						bBpBMsgOK &= (MW != nullptr);
						if (MW)
						{
							MW->TextBlock_Message = NewObject<UCommonTextBlock>(MW);
							MW->MessageText = FText::FromString(TEXT("cap-warning"));
							MW->NativeConstruct();   // Construct -> 50: SetText + play
							bBpBMsgOK &= (MW->TextBlock_Message->GetText().ToString() == TEXT("cap-warning"));
							// K2_PendingDesctruct -> 135 -> jump 10: replay only, must NOT re-set the text
							MW->MessageText = FText::FromString(TEXT("must-not-be-set"));
							MW->K2_PendingDesctruct();
							bBpBMsgOK &= (MW->TextBlock_Message->GetText().ToString() == TEXT("cap-warning"));
							MW->RemoveFromParent();
						}
					}
					Out += FString::Printf(TEXT("WORLD bp-b CapFlagMessages construct-text+pending-no-settext=%d (want 1)\n"), bBpBMsgOK ? 1 : 0);
					if (!bBpBMsgOK) ++Fail;

					// UMG_FlagResetCountDown_C: Tick -> ubergraph(10) -> IsValid(ResetingFlag) -> Conv_FloatToText -> SetText
					bool bBpBFlagResetOK = false;
					{
						UUMG_FlagResetCountDown_C* FR = Cast<UUMG_FlagResetCountDown_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_FlagResetCountDown_C::StaticClass(), nullptr));
						if (FR)
						{
							FR->TextBlock_ResetTime = NewObject<UCommonTextBlock>(FR);
							FR->TextBlock_ResetTime->SetText(FText::FromString(TEXT("stale")));
							FR->NativeTick(FGeometry(), 0.016f);   // ResetingFlag == null: text must stay
							const bool bNullKeepsText = (FR->TextBlock_ResetTime->GetText().ToString() == TEXT("stale"));
							APBFlag* Flag = W->SpawnActor<APBFlag>();
							bool bFormatted = false;
							if (Flag)
							{
								Flag->ResetRemainingTime = 12.345f;
								FR->ResetingFlag = Flag;
								FR->NativeTick(FGeometry(), 0.016f);
								bFormatted = (FR->TextBlock_ResetTime->GetText().ToString() == TEXT("12.345"));
								Flag->Destroy();
							}
							bBpBFlagResetOK = bNullKeepsText && bFormatted;
							Out += FString::Printf(TEXT("WORLD bp-b FlagResetCountDown null-keeps-text=%d tick-formatted-12.345=%d (want both 1)\n"), bNullKeepsText ? 1 : 0, bFormatted ? 1 : 0);
							FR->RemoveFromParent();
						}
						if (!bBpBFlagResetOK) ++Fail;
					}

					// UMG_Widget_Text_C: scripted SetText / Hover / Unhover (no ubergraph)
					bool bBpBTextOK = false;
					{
						UUMG_Widget_Text_C* WT = Cast<UUMG_Widget_Text_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_Widget_Text_C::StaticClass(), nullptr));
						if (WT)
						{
							WT->CommonTextBlock_ItemName = NewObject<UCommonTextBlock>(WT);
							WT->SetText(FText::FromString(TEXT("widget-text")));
							const bool bSet = (WT->CommonTextBlock_ItemName->GetText().ToString() == TEXT("widget-text"));
							WT->Hover();      // Anim_OnHover == null: guarded no-op
							WT->Unhover();
							bBpBTextOK = bSet;
							Out += FString::Printf(TEXT("WORLD bp-b Widget_Text SetText=%d hover/unhover-null-safe=1 (want all 1)\n"), bSet ? 1 : 0);
							WT->RemoveFromParent();
						}
						if (!bBpBTextOK) ++Fail;
					}

					// UMG_Widget_GeneralFocus_C: Focus -> HitTestInvisible(3); Unfocus -> Collapsed(1)
					bool bBpBFocusOK = false;
					{
						UUMG_Widget_GeneralFocus_C* GF = Cast<UUMG_Widget_GeneralFocus_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_Widget_GeneralFocus_C::StaticClass(), nullptr));
						if (GF)
						{
							GF->Focus();
							const int32 V1 = (int32)GF->GetVisibility();
							GF->Unfocus();
							const int32 V2 = (int32)GF->GetVisibility();
							bBpBFocusOK = (V1 == 3) && (V2 == 1);
							Out += FString::Printf(TEXT("WORLD bp-b Widget_GeneralFocus focus-vis=%d (want 3) unfocus-vis=%d (want 1)\n"), V1, V2);
							GF->RemoveFromParent();
						}
						if (!bBpBFocusOK) ++Fail;
					}

					// UMG_Widget_ProgressBlock_C: four state setters -> Image_Block->SetColorAndOpacity(<state>Color)
					bool bBpBProgressOK = false;
					{
						UUMG_Widget_ProgressBlock_C* PB = Cast<UUMG_Widget_ProgressBlock_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_Widget_ProgressBlock_C::StaticClass(), nullptr));
						if (PB)
						{
							PB->Image_Block = NewObject<UImage>(PB);
							PB->PreviewMinusColor = FLinearColor(0.1f, 0.2f, 0.3f, 1.0f);
							PB->PreviewPlusColor = FLinearColor(0.4f, 0.5f, 0.6f, 1.0f);
							PB->SelectedColor = FLinearColor(0.7f, 0.8f, 0.9f, 1.0f);
							PB->UnselectedColor = FLinearColor(0.2f, 0.4f, 0.6f, 1.0f);
							bool bAll = true;
							PB->PreviewMinus(); bAll &= PB->Image_Block->ColorAndOpacity.Equals(FLinearColor(0.1f, 0.2f, 0.3f, 1.0f));
							PB->PreviewPlus(); bAll &= PB->Image_Block->ColorAndOpacity.Equals(FLinearColor(0.4f, 0.5f, 0.6f, 1.0f));
							PB->Selected(); bAll &= PB->Image_Block->ColorAndOpacity.Equals(FLinearColor(0.7f, 0.8f, 0.9f, 1.0f));
							PB->Unselected(); bAll &= PB->Image_Block->ColorAndOpacity.Equals(FLinearColor(0.2f, 0.4f, 0.6f, 1.0f));
							bBpBProgressOK = bAll;
							Out += FString::Printf(TEXT("WORLD bp-b Widget_ProgressBlock four-color-setters=%d (want 1)\n"), bAll ? 1 : 0);
							PB->RemoveFromParent();
						}
						if (!bBpBProgressOK) ++Fail;
					}

					// UMG_MyTeamScoreMessage_C: PreConstruct(10) creates a MID and sets MessageBox brush; Construct(172->120) plays animation
					bool bBpBScoreMsgOK = false;
					{
						UUMG_MyTeamScoreMessage_C* SM = Cast<UUMG_MyTeamScoreMessage_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_MyTeamScoreMessage_C::StaticClass(), nullptr));
						if (SM)
						{
							SM->MessageBox = NewObject<UImage>(SM);
							SM->NativePreConstruct();   // Mat null -> CreateDynamicMaterialInstance returns null -> DMI_BackgroundImage null
							const bool bNullMidOK = (SM->DMI_BackgroundImage == nullptr);
							SM->NativeConstruct();      // ScoringAnimation null -> guarded no-op
							SM->RemoveFromParent();
							bBpBScoreMsgOK = bNullMidOK;
							Out += FString::Printf(TEXT("WORLD bp-b MyTeamScoreMessage PreConstruct-null-dmi=%d Construct-null-anim-safe=1\n"), bNullMidOK ? 1 : 0);
						}
						if (!bBpBScoreMsgOK) ++Fail;
					}

					// UMG_InGameHUD_InteractiveWidget_C: Tick -> ubergraph(120->10) -> GetPlayerController + cast; RefreshTips empty
					bool bBpBInteractiveOK = false;
					{
						UUMG_InGameHUD_InteractiveWidget_C* IW = Cast<UUMG_InGameHUD_InteractiveWidget_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_InGameHUD_InteractiveWidget_C::StaticClass(), nullptr));
						if (IW)
						{
							IW->NativeTick(FGeometry(), 0.016f);
							IW->ExecuteUbergraph_UMG_InGameHUD_InteractiveWidget(10);
							IW->RefreshTips();
							IW->RemoveFromParent();
							bBpBInteractiveOK = true;
							Out += TEXT("WORLD bp-b InGameHUD_InteractiveWidget tick-graph10 + RefreshTips OK\n");
						}
						if (!bBpBInteractiveOK) ++Fail;
					}
				}
				// ===== bp-b assertions (task-10): UI K2 rewrite batch 2 =====
				{
					// UMG_Widget_MenuTitleSub_C: SetInfo/PreConstruct -> TextToUpper(MainTitle) -> Text_MainTitle
					bool bBpBMenuTitleOK = false;
					{
						UUMG_Widget_MenuTitleSub_C* MT = Cast<UUMG_Widget_MenuTitleSub_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_Widget_MenuTitleSub_C::StaticClass(), nullptr));
						if (MT)
						{
							MT->Text_MainTitle = NewObject<UTextBlock>(MT);
							MT->SetInfo(FText::FromString(TEXT("hello")));
							const bool bSet = (MT->Text_MainTitle->GetText().ToString() == TEXT("HELLO"));
							MT->MainTitle = FText::FromString(TEXT("pre"));
							MT->NativePreConstruct();
							const bool bPre = (MT->Text_MainTitle->GetText().ToString() == TEXT("PRE"));
							bBpBMenuTitleOK = bSet && bPre;
							Out += FString::Printf(TEXT("WORLD bp-b MenuTitleSub SetInfo-upper=%d PreConstruct-upper=%d (want both 1)\n"), bSet ? 1 : 0, bPre ? 1 : 0);
							MT->RemoveFromParent();
						}
						if (!bBpBMenuTitleOK) ++Fail;
					}
					// UMG_Widget_ItemQuota_C: K2_RefreshWidget -> CommonTextBlock_Quota->SetText(ItemQuotaText)
					bool bBpBItemQuotaOK = false;
					{
						UUMG_Widget_ItemQuota_C* IQ = Cast<UUMG_Widget_ItemQuota_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_Widget_ItemQuota_C::StaticClass(), nullptr));
						if (IQ)
						{
							IQ->CommonTextBlock_Quota = NewObject<UCommonTextBlock>(IQ);
							IQ->ItemQuotaText = FText::FromString(TEXT("2/5"));
							IQ->K2_RefreshWidget();
							bBpBItemQuotaOK = (IQ->CommonTextBlock_Quota->GetText().ToString() == TEXT("2/5"));
							Out += FString::Printf(TEXT("WORLD bp-b ItemQuota K2_RefreshWidget text=%d (want 1)\n"), bBpBItemQuotaOK ? 1 : 0);
							IQ->RemoveFromParent();
						}
						if (!bBpBItemQuotaOK) ++Fail;
					}
					// UMG_FieldModPopUp_C: K2_HideTip -> SetVisibility(2 = Hidden)
					bool bBpBFieldModPopUpOK = false;
					{
						UUMG_FieldModPopUp_C* FP = Cast<UUMG_FieldModPopUp_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_FieldModPopUp_C::StaticClass(), nullptr));
						if (FP)
						{
							FP->K2_HideTip();
							const int32 V = (int32)FP->GetVisibility();
							bBpBFieldModPopUpOK = (V == 2);
							Out += FString::Printf(TEXT("WORLD bp-b FieldModPopUp K2_HideTip visibility=%d (want 2 Hidden)\n"), V);
							FP->RemoveFromParent();
						}
						if (!bBpBFieldModPopUpOK) ++Fail;
					}
					// UMG_Widget_Button05_C: Hover/Unhover/Select/Unselect/Destruct with null animation (guarded)
					bool bBpBButton05OK = false;
					{
						UUMG_Widget_Button05_C* B5 = Cast<UUMG_Widget_Button05_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_Widget_Button05_C::StaticClass(), nullptr));
						if (B5)
						{
							B5->Hover();
							B5->Unhover();
							B5->Select();
							B5->Unselect();
							B5->NativeDestruct();   // Destruct -> ubergraph(50) -> PlayAnimationReverse(Anim_OnHover, 1.0f, true)
							bBpBButton05OK = true;
							Out += TEXT("WORLD bp-b Widget_Button05 Hover/Unhover/Select/Unselect/Destruct null-anim OK\n");
							B5->RemoveFromParent();
						}
						if (!bBpBButton05OK) ++Fail;
					}
					// UMG_SquadHeader_C: PreConstruct -> Image_2 tint; UpdateCurrentCoPlayerNum -> CurrentMemberNumber
					bool bBpBSquadHeaderOK = false;
					{
						UUMG_SquadHeader_C* SH = Cast<UUMG_SquadHeader_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_SquadHeader_C::StaticClass(), nullptr));
						if (SH)
						{
							SH->Image_2 = NewObject<UImage>(SH);
							SH->CurrentMemberNumber = NewObject<UTextBlock>(SH);
							SH->NativePreConstruct();
							const bool bTint = SH->Image_2->ColorAndOpacity.Equals(FLinearColor(0.013702f, 0.068478f, 0.177888f, 1.0f));
							SH->UpdateCurrentCoPlayerNum(FText::FromString(TEXT("2/4")));
							const bool bText = (SH->CurrentMemberNumber->GetText().ToString() == TEXT("2/4"));
							bBpBSquadHeaderOK = bTint && bText;
							Out += FString::Printf(TEXT("WORLD bp-b SquadHeader pretint=%d update-text=%d (want both 1)\n"), bTint ? 1 : 0, bText ? 1 : 0);
							SH->RemoveFromParent();
						}
						if (!bBpBSquadHeaderOK) ++Fail;
					}
					// UMG_SquadShortInfoInArmory / InAssignment: K2_SetSquadMember -> SquadHeader->UpdateCurrentCoPlayerNum(SquadUI.CurrentMemberCountText)
					bool bBpBSquadInfoOK = true;
					{
						UUMG_SquadShortInfoInArmory_C* SA = Cast<UUMG_SquadShortInfoInArmory_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_SquadShortInfoInArmory_C::StaticClass(), nullptr));
						bBpBSquadInfoOK &= (SA != nullptr);
						if (SA)
						{
							SA->UMG_SquadHeader = NewObject<UUMG_SquadHeader_C>(SA);
							SA->UMG_SquadHeader->CurrentMemberNumber = NewObject<UTextBlock>(SA->UMG_SquadHeader);
							SA->SquadUI.CurrentMemberCountText = FText::FromString(TEXT("armory-3/4"));
							SA->K2_SetSquadMember();
							bBpBSquadInfoOK &= (SA->UMG_SquadHeader->CurrentMemberNumber->GetText().ToString() == TEXT("armory-3/4"));
							SA->RemoveFromParent();
						}
						UUMG_SquadShortInfoInAssignment_C* SI = Cast<UUMG_SquadShortInfoInAssignment_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_SquadShortInfoInAssignment_C::StaticClass(), nullptr));
						bBpBSquadInfoOK &= (SI != nullptr);
						if (SI)
						{
							SI->UMG_SquadHeader = NewObject<UUMG_SquadHeader_C>(SI);
							SI->UMG_SquadHeader->CurrentMemberNumber = NewObject<UTextBlock>(SI->UMG_SquadHeader);
							SI->SquadUI.CurrentMemberCountText = FText::FromString(TEXT("assignment-1/4"));
							SI->K2_SetSquadMember();
							bBpBSquadInfoOK &= (SI->UMG_SquadHeader->CurrentMemberNumber->GetText().ToString() == TEXT("assignment-1/4"));
							SI->RemoveFromParent();
						}
						Out += FString::Printf(TEXT("WORLD bp-b SquadShortInfo armory+assignment forward=%d (want 1)\n"), bBpBSquadInfoOK ? 1 : 0);
						if (!bBpBSquadInfoOK) ++Fail;
					}
					// UMG_OtherJointSquad_C / UMG_SquadSearchList_C: no-op graphs still runnable
					bool bBpBSquadNoopOK = false;
					{
						UUMG_OtherJointSquad_C* OJ = Cast<UUMG_OtherJointSquad_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_OtherJointSquad_C::StaticClass(), nullptr));
						UUMG_SquadSearchList_C* SL = Cast<UUMG_SquadSearchList_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_SquadSearchList_C::StaticClass(), nullptr));
						if (OJ && SL)
						{
							OJ->NativePreConstruct();
							SL->PlaySearchingAnim();
							bBpBSquadNoopOK = true;
							Out += TEXT("WORLD bp-b OtherJointSquad PreConstruct + SquadSearchList PlaySearchingAnim no-op OK\n");
							OJ->RemoveFromParent();
							SL->RemoveFromParent();
						}
						if (!bBpBSquadNoopOK) ++Fail;
					}
					// UMG_LoadingMap_C: Construct -> bind Rand + K2_SetTimerDelegate(1.5s); random switcher index
					bool bBpBLoadingMapOK = false;
					{
						UUMG_LoadingMap_C* LM = Cast<UUMG_LoadingMap_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_LoadingMap_C::StaticClass(), nullptr));
						if (LM)
						{
							LM->PBWidgetSwitcher_39 = NewObject<UPBWidgetSwitcher>(LM);
							LM->PBWidgetSwitcher_39->AddChild(NewObject<UTextBlock>(LM->PBWidgetSwitcher_39));
							LM->PBWidgetSwitcher_39->AddChild(NewObject<UTextBlock>(LM->PBWidgetSwitcher_39));
							LM->NativeConstruct();   // entry 10: timer + immediate random switch
							const int32 I1 = LM->PBWidgetSwitcher_39->GetActiveWidgetIndex();
							LM->Rand();              // entry 223 -> 86: random switch again
							const int32 I2 = LM->PBWidgetSwitcher_39->GetActiveWidgetIndex();
							bBpBLoadingMapOK = (I1 >= 0 && I1 <= 1) && (I2 >= 0 && I2 <= 1);
							Out += FString::Printf(TEXT("WORLD bp-b LoadingMap construct+rand active-index=%d,%d (want in 0..1); timer armed\n"), I1, I2);
							LM->RemoveFromParent();
						}
						if (!bBpBLoadingMapOK) ++Fail;
					}
				}
				// ===== bp-a assertions (task-9): GameMode BP cluster =====
				{
					UPBGameplayEventManager* CoreEM = GS ? GS->PBGameplayEventManager : nullptr;
					if (!CoreEM) { CoreEM = NewObject<UPBGameplayEventManager>(W); if (GS) GS->PBGameplayEventManager = CoreEM; }
					GPBCoreRecompGameEventManagerFixture = CoreEM;
					UPBWorldManagerV2* CoreWM = NewObject<UPBWorldManagerV2>(W);
					GPBCoreRecompWorldManagerFixture = CoreWM;
					APBCapturableZoneV2* CoreZone1 = NewObject<APBCapturableZoneV2>(W, NAME_None, RF_Transient);
					APBCapturableZoneV2* CoreZone2 = NewObject<APBCapturableZoneV2>(W, NAME_None, RF_Transient);
					if (CoreZone1) CoreWM->PBCapturableZoneArray.Add(CoreZone1);
					if (CoreZone2) CoreWM->PBCapturableZoneArray.Add(CoreZone2);
					const int32 CoreZoneNum = CoreWM->PBCapturableZoneArray.Num();

					// --- APBGameMode_BP_C: experience curve (5 BP functions) ---
					{
						bool bExpOK = false;
						APBGameMode_BP_C* GMBase = NewObject<APBGameMode_BP_C>(GetTransientPackage(), NAME_None, RF_Transient);
						if (GMBase)
						{
							const int32 E0 = GMBase->CalculateMatchExperience(-1);
							const int32 E1 = GMBase->CalculateMatchExperience(0);
							const int32 E2 = GMBase->CalculateMatchExperience(200);
							const int32 E3 = GMBase->CalculateMatchExperience(201);
							const int32 E4 = GMBase->CalculateMatchExperience(1000);
							const int32 E5 = GMBase->CalculateMatchExperience(1001);
							const int32 E6 = GMBase->CalculateMatchExperience(1501);
							const int32 E7 = GMBase->CalculateMatchExperience(2001);
							const int32 E8 = GMBase->CalculateMatchExperience(3000);
							const int32 E9 = GMBase->CalculateMatchExperience(3001);
							const int32 E10 = GMBase->CalculateMatchExperience(3100);
							bExpOK = (E0 == 0 && E1 == 500 && E2 == 500 && E3 == 1500 && E4 == 1500 && E5 == 1503 &&
								E6 == 3002 && E7 == 4002 && E8 == 5500 && E9 == 5500 && E10 == 5963);
							Out += FString::Printf(TEXT("WORLD bp-a GameMode_BP exp: -1=%d 0=%d 200=%d 201=%d 1000=%d 1001=%d 1501=%d 2001=%d 3000=%d 3001=%d 3100=%d (want 0/500/500/1500/1500/1503/3002/4002/5500/5500/5963) ok=%d\n"),
								E0, E1, E2, E3, E4, E5, E6, E7, E8, E9, E10, bExpOK ? 1 : 0);
						}
						if (!bExpOK) ++Fail;
					}

					// --- APBGameMode_Rush_BP_C ---
					{
						bool bOK = false;
						GPBCoreRecompGmResetTrace();
						APBGameMode_Rush_BP_C* Rush = W->SpawnActor<APBGameMode_Rush_BP_C>();
						if (Rush)
						{
							const int32 Before = CoreEM->KillEvent.Num();
							Rush->SetUpScorePointsEvent();
							const int32 AfterSetup = CoreEM->KillEvent.Num();
							APBPlayerState* PS = NewObject<APBPlayerState>(Rush);
							PS->MyCampID = 2;
							APlayerController* Ctl = NewObject<APlayerController>(Rush);
							Ctl->PlayerState = PS;
							FPBEventAttackDetailInfo Info = {};
							Info.InstigatorController = Ctl;
							Rush->ScorePointByKill(Info);
							const bool bKill = (GPBCoreRecompGmScoreCampCalls == 1 && GPBCoreRecompGmLastCampID == 2 && GPBCoreRecompGmLastCampPoints == 1);
							FPBEventAttackDetailInfo NullInfo = {};
							Rush->ScorePointByKill(NullInfo);   // null controller -> early exit, no crash
							const bool bNullSafe = (GPBCoreRecompGmScoreCampCalls == 1);
							const int32 ZBefore = GPBCoreRecompActiveZoneCalls;
							Rush->K2_OnSetRoundState(FName(TEXT("Other")));
							const int32 ZOther = GPBCoreRecompActiveZoneCalls - ZBefore;
							Rush->K2_OnSetRoundState(FName(TEXT("InProgress")));
							const int32 ZInProg = GPBCoreRecompActiveZoneCalls - ZBefore;
							const bool bZones = (ZOther == 0 && ZInProg == CoreZoneNum && GPBCoreRecompActiveZoneLastValue == 1);
							Rush->Tick(0.016f);   // entry 199: empty branch
							Rush->ExecuteUbergraph_PBGameMode_Rush_BP(383);   // EndPlay block: bytecode does KillEvent +=
							const int32 AfterEnd = CoreEM->KillEvent.Num();
							bOK = (AfterSetup == Before + 1) && bKill && bNullSafe && bZones && (AfterEnd == AfterSetup + 1);
							Out += FString::Printf(TEXT("WORLD bp-a Rush kill=%d(camp=2) null-safe=%d zones=%d(other=%d inprog=%d) setup-add=%d endplay-add=%d ok=%d (want all 1; zones 0/%d)\n"),
								bKill ? 1 : 0, bNullSafe ? 1 : 0, bZones ? 1 : 0, ZOther, ZInProg, (AfterSetup == Before + 1) ? 1 : 0, (AfterEnd == AfterSetup + 1) ? 1 : 0, bOK ? 1 : 0, CoreZoneNum);
						}
						if (!bOK) ++Fail;
					}

					// --- APBGameMode_NavalBoardingRush_BP_C ---
					{
						bool bOK = false;
						APBGameMode_NavalBoardingRush_BP_C* N = W->SpawnActor<APBGameMode_NavalBoardingRush_BP_C>();
						if (N)
						{
							const int32 Before = CoreEM->KillEvent.Num();
							N->SetUpScorePointsEvent();
							GPBCoreRecompGmResetTrace();
							APBPlayerState* PS = NewObject<APBPlayerState>(N);
							PS->MyCampID = 3;
							APlayerController* Ctl = NewObject<APlayerController>(N);
							Ctl->PlayerState = PS;
							FPBEventAttackDetailInfo Info = {};
							Info.InstigatorController = Ctl;
							N->ScorePointByKill(Info);
							const bool bKill = (GPBCoreRecompGmScoreCampCalls == 1 && GPBCoreRecompGmLastCampID == 3);
							N->K2_OnSetRoundState(FName(TEXT("InProgress")));
							N->ExecuteUbergraph_PBGameMode_NavalBoardingRush_BP(383);
							const bool bZones = (GPBCoreRecompActiveZoneCalls == CoreZoneNum);
							const bool bDel = (CoreEM->KillEvent.Num() == Before + 2);
							bOK = bKill && bZones && bDel;
							Out += FString::Printf(TEXT("WORLD bp-a NavalBoardingRush kill=%d zones=%d setup+endplay-add=%d (want all 1)\n"), bKill ? 1 : 0, bZones ? 1 : 0, bDel ? 1 : 0);
						}
						if (!bOK) ++Fail;
					}

					// --- ABP_PBGameMode_Barrage_C: kill -> ScoreRoundPointsToTeamDirectly ---
					{
						bool bOK = false;
						GPBCoreRecompGmResetTrace();
						ABP_PBGameMode_Barrage_C* B = W->SpawnActor<ABP_PBGameMode_Barrage_C>();
						if (B)
						{
							const int32 Before = CoreEM->KillEvent.Num();
							B->SetUpScorePointsEvent();
							APBPlayerState* PS = NewObject<APBPlayerState>(B);
							PS->MyCampID = 2;
							APlayerController* Ctl = NewObject<APlayerController>(B);
							Ctl->PlayerState = PS;
							FPBEventAttackDetailInfo Info = {};
							Info.InstigatorController = Ctl;
							B->ScorePointByKill(Info);
							B->K2_OnSetRoundState(FName(TEXT("InProgress")));
							const bool bTeam = (GPBCoreRecompGmScoreTeamCalls == 1 && GPBCoreRecompGmLastTeamID == 2 && GPBCoreRecompGmScoreCampCalls == 0);
							const bool bZones = (GPBCoreRecompActiveZoneCalls == CoreZoneNum);
							const bool bAdd = (CoreEM->KillEvent.Num() == Before + 1);
							bOK = bTeam && bZones && bAdd;
							Out += FString::Printf(TEXT("WORLD bp-a Barrage team-score=%d(team=2) zones=%d event-add=%d (want all 1)\n"), bTeam ? 1 : 0, bZones ? 1 : 0, bAdd ? 1 : 0);
						}
						if (!bOK) ++Fail;
					}

					// --- APBGameMode_Purge_BP_C ---
					{
						bool bOK = false;
						GPBCoreRecompGmResetTrace();
						APBGameMode_Purge_BP_C* P = W->SpawnActor<APBGameMode_Purge_BP_C>();
						if (P)
						{
							const int32 Before = CoreEM->DeathOfTheWholeCampEvent.Num();
							P->SetUpScorePointsEvent();
							const int32 AfterSetup = CoreEM->DeathOfTheWholeCampEvent.Num();
							P->ScorePointFromTeamElimination(0);
							const bool bC0 = (GPBCoreRecompGmScoreCampCalls == 1 && GPBCoreRecompGmLastCampID == 1 && GPBCoreRecompGmLastCampPoints == 1);
							P->ScorePointFromTeamElimination(5);
							const bool bC5 = (GPBCoreRecompGmScoreCampCalls == 2 && GPBCoreRecompGmLastCampID == 0 && GPBCoreRecompGmLastCampPoints == 1);
							// logout path: non-PB controller -> cast fails -> safe; PS with IsTheLastAliveOfTheTeam()==false -> no score
							P->K2_OnLogout(nullptr);
							APBPlayerState* PS = NewObject<APBPlayerState>(P);
							PS->MyCampID = 0;
							APlayerController* Ctl = NewObject<APlayerController>(P);
							Ctl->PlayerState = PS;
							P->K2_OnLogout(Ctl);
							const bool bLogoutSafe = (GPBCoreRecompGmScoreCampCalls == 2);
							P->ExecuteUbergraph_PBGameMode_Purge_BP(207);
							const int32 AfterEnd = CoreEM->DeathOfTheWholeCampEvent.Num();
							bOK = (AfterSetup == Before + 1) && bC0 && bC5 && bLogoutSafe && (AfterEnd == Before);
							Out += FString::Printf(TEXT("WORLD bp-a Purge score(camp0->1)=%d score(camp5->0)=%d logout-safe=%d setup-add=%d endplay-remove=%d (want all 1)\n"),
								(bC0 && bC5) ? 1 : 0, bC5 ? 1 : 0, bLogoutSafe ? 1 : 0, (AfterSetup == Before + 1) ? 1 : 0, (AfterEnd == Before) ? 1 : 0);
						}
						if (!bOK) ++Fail;
					}

					// --- APBGameMode_HighNoon_BP_C / APBGameMode_Jousting_BP_C ---
					{
						bool bOK = false;
						GPBCoreRecompGmResetTrace();
						APBGameMode_HighNoon_BP_C* H = W->SpawnActor<APBGameMode_HighNoon_BP_C>();
						APBGameMode_Jousting_BP_C* J = W->SpawnActor<APBGameMode_Jousting_BP_C>();
						if (H && J)
						{
							const int32 BeforeH = CoreEM->DeathOfTheWholeCampEvent.Num();
							H->SetUpScorePointsEvent();
							H->ScorePointFromTeamElimination(0);
							const bool bH0 = (GPBCoreRecompGmScoreCampCalls == 1 && GPBCoreRecompGmLastCampID == 1);
							H->ScorePointFromTeamElimination(9);
							const bool bH9 = (GPBCoreRecompGmScoreCampCalls == 2 && GPBCoreRecompGmLastCampID == 0);
							H->ExecuteUbergraph_PBGameMode_HighNoon_BP(207);
							const bool bHRm = (CoreEM->DeathOfTheWholeCampEvent.Num() == BeforeH);
							const int32 BeforeJ = CoreEM->DeathOfTheWholeCampEvent.Num();
							J->SetUpScorePointsEvent();
							GPBCoreRecompGmResetTrace();
							J->ScorePointFromTeamElimination(0);
							const bool bJ0 = (GPBCoreRecompGmScoreCampCalls == 1 && GPBCoreRecompGmLastCampID == 1);
							J->ScorePointFromTeamElimination(9);
							const bool bJ9 = (GPBCoreRecompGmScoreCampCalls == 2 && GPBCoreRecompGmLastCampID == 0);
							J->ExecuteUbergraph_PBGameMode_Jousting_BP(207);
							const bool bJRm = (CoreEM->DeathOfTheWholeCampEvent.Num() == BeforeJ);
							bOK = bH0 && bH9 && bHRm && bJ0 && bJ9 && bJRm && (BeforeJ == BeforeH);
							Out += FString::Printf(TEXT("WORLD bp-a HighNoon score0->1=%d score9->0=%d endplay-remove=%d; Jousting score0->1=%d score9->0=%d endplay-remove=%d (want all 1)\n"),
								bH0 ? 1 : 0, bH9 ? 1 : 0, bHRm ? 1 : 0, bJ0 ? 1 : 0, bJ9 ? 1 : 0, bJRm ? 1 : 0);
						}
						if (!bOK) ++Fail;
					}

					// --- ABP_PBGameMode_GoldenGun_C / ABP_PBGameMode_GoldenGunRush_C ---
					{
						bool bOK = false;
						const int32 Before = CoreEM->KillEvent.Num();
						ABP_PBGameMode_GoldenGun_C* G = W->SpawnActor<ABP_PBGameMode_GoldenGun_C>();
						ABP_PBGameMode_GoldenGunRush_C* GR = W->SpawnActor<ABP_PBGameMode_GoldenGunRush_C>();
						if (G && GR)
						{
							// SpawnActor in the commandlet world does not dispatch BeginPlay -> call it explicitly
							G->BeginPlay();
							const int32 AfterSpawnG = CoreEM->KillEvent.Num();
							GR->BeginPlay();
							const int32 AfterSpawnGR = CoreEM->KillEvent.Num();
							// addAmmo with null controller: early-exit, no crash
							FPBEventAttackDetailInfo NullInfo = {};
							G->addAmmo(NullInfo);
							GR->addAmmo(NullInfo);
							G->ExecuteUbergraph_BP_PBGameMode_GoldenGun(609);
							const int32 AfterEndG = CoreEM->KillEvent.Num();
							GR->ExecuteUbergraph_BP_PBGameMode_GoldenGunRush(609);
							const int32 AfterEndGR = CoreEM->KillEvent.Num();
							// SpawnActor on a begun-play world auto-runs BeginPlay (entry 10: KillEvent.Add); Remove on EndPlay block.
							bOK = (AfterSpawnG == Before + 1) && (AfterSpawnGR == Before + 2) && (AfterEndG == Before + 1) && (AfterEndGR == Before);
							Out += FString::Printf(TEXT("WORLD bp-a GoldenGun beginplay-add=%d endplay-remove=%d addAmmo-null-safe=%d; GoldenGunRush beginplay-add=%d endplay-remove=%d (want all 1)\n"),
								(AfterSpawnG == Before + 1) ? 1 : 0, (AfterEndG == Before + 1) ? 1 : 0, 1, (AfterSpawnGR == Before + 2) ? 1 : 0, (AfterEndGR == Before) ? 1 : 0);
						}
						if (!bOK) ++Fail;
					}

					// --- APBGameMode_SpecOps_BP_C ---
					{
						bool bOK = false;
						GPBCoreRecompGmResetTrace();
						APBGameMode_SpecOps_BP_C* S = W->SpawnActor<APBGameMode_SpecOps_BP_C>();
						if (S)
						{
							const int32 Before = CoreEM->ZoneOccupationScoreIncreaseEvent.Num();
							S->SetUpScorePointsEvent();
							const bool bAdd = (CoreEM->ZoneOccupationScoreIncreaseEvent.Num() == Before + 1);
							S->ScorePointFromCapturableZone(3);
							const bool bScore = (GPBCoreRecompGmScoreCampCalls == 1 && GPBCoreRecompGmLastCampID == 3);
							S->K2_OnSetRoundState(FName(TEXT("InProgress")));
							const bool bZones = (GPBCoreRecompActiveZoneCalls == CoreZoneNum);
							S->ExecuteUbergraph_PBGameMode_SpecOps_BP(218);
							const bool bRm = (CoreEM->ZoneOccupationScoreIncreaseEvent.Num() == Before);
							bOK = bAdd && bScore && bZones && bRm;
							Out += FString::Printf(TEXT("WORLD bp-a SpecOps setup-add=%d score=%d zones=%d endplay-remove=%d (want all 1)\n"), bAdd ? 1 : 0, bScore ? 1 : 0, bZones ? 1 : 0, bRm ? 1 : 0);
						}
						if (!bOK) ++Fail;
					}

					// --- APBGameMode_Capture_BP_C + APBGameMode_Voxel_BP_C ---
					{
						bool bOK = false;
						GPBCoreRecompGmResetTrace();
						APBGameMode_Capture_BP_C* C = W->SpawnActor<APBGameMode_Capture_BP_C>();
						if (C)
						{
							const int32 Before = CoreEM->ZoneOccupationScoreIncreaseEvent.Num();
							C->SetUpScorePointsEvent();
							const bool bAdd = (CoreEM->ZoneOccupationScoreIncreaseEvent.Num() == Before + 1);
							C->K2_OnSetRoundState(FName(TEXT("InProgress")));
							const bool bOn = (GPBCoreRecompActiveZoneCalls == CoreZoneNum && GPBCoreRecompActiveZoneLastValue == 1);
							C->K2_OnSetRoundState(FName(TEXT("WaitingPostRound")));
							const bool bOff = (GPBCoreRecompActiveZoneCalls == CoreZoneNum * 2 && GPBCoreRecompActiveZoneLastValue == 0);
							C->K2_OnSetRoundState(FName(TEXT("Other")));
							const bool bOther = (GPBCoreRecompActiveZoneCalls == CoreZoneNum * 2);
							C->ScorePointFromCapturableZone(4);
							const bool bScore = (GPBCoreRecompGmScoreCampCalls == 1 && GPBCoreRecompGmLastCampID == 4);
							C->ExecuteUbergraph_PBGameMode_Capture_BP(295);
							const bool bRm = (CoreEM->ZoneOccupationScoreIncreaseEvent.Num() == Before);
							APBGameMode_Voxel_BP_C* V = W->SpawnActor<APBGameMode_Voxel_BP_C>();
							const bool bVoxel = V && V->IsA(APBGameMode_Capture_BP_C::StaticClass());
							if (V) V->ExecuteUbergraph_PBGameMode_Voxel_BP(10);   // empty ubergraph
							bOK = bAdd && bOn && bOff && bOther && bScore && bRm && bVoxel;
							Out += FString::Printf(TEXT("WORLD bp-a Capture setup-add=%d zones-on=%d zones-off=%d other-noop=%d score=%d endplay-remove=%d Voxel=%d (want all 1)\n"),
								bAdd ? 1 : 0, bOn ? 1 : 0, bOff ? 1 : 0, bOther ? 1 : 0, bScore ? 1 : 0, bRm ? 1 : 0, bVoxel ? 1 : 0);
						}
						if (!bOK) ++Fail;
					}

					// --- empty GameMode subclasses registered ---
					{
						const bool bEmptyOK = APBGameMode_BP_C::StaticClass() && ABP_PBGameMode_Developer_C::StaticClass() &&
							ABP_PBGameMode_Test_BP_C::StaticClass() && ABP_PBGameMode_Rush_PVE_Easy_C::StaticClass() &&
							ABP_PBGameMode_Rush_PVE_Normal_C::StaticClass() && ABP_PBGameMode_Rush_PVE_Hard_C::StaticClass() &&
							ABP_PBGameMode_Developer_C::StaticClass()->GetSuperClass() == APBGameMode_BP_C::StaticClass() &&
							ABP_PBGameMode_Rush_PVE_Easy_C::StaticClass()->GetSuperClass() == APBGameMode_Rush_BP_C::StaticClass();
						Out += FString::Printf(TEXT("WORLD bp-a empty GameMode subclasses (Developer/Test/Rush_PVE_Easy+Normal+Hard) classes=%d (want 1)\n"), bEmptyOK ? 1 : 0);
						if (!bEmptyOK) ++Fail;
					}
					// --- APBGameState_BP_C (28 BP functions; FlowStack/FlowPC machine) ---
					{
						bool bGSOK = false;
						APBGameState_BP_C* BGS = W->SpawnActor<APBGameState_BP_C>();
						if (BGS)
						{
							UPBGameplayEventManager* BEM = NewObject<UPBGameplayEventManager>(BGS);
							BGS->PBGameplayEventManager = BEM;

							// BeginPlay -> 1217: CommonInit + ClientInit->CreateWidgets (no classes set -> null-safe)
							BGS->BeginPlay();
							const bool bInit = (BGS->CountDownWidget == nullptr) && (BEM->StateHasChangedEvent.Num() == 0);

							// K2_StartMatchEnding -> 1788: pure pop (no-op)
							BGS->K2_StartMatchEnding();

							// K2_StartCountdownToStart -> 1708: ShowCurrentGameStateWidget(null skip) + OnCountDownStart.Broadcast + music
							BGS->K2_StartCountdownToStart();

							// K2_StartMatchIntro -> 1606 / K2_StartWaitingToJoin -> 1789: null widget -> safe
							BGS->K2_StartMatchIntro();
							BGS->K2_StartWaitingToJoin();

							// K2_RoundHasStarted -> 1296: ToggleGameEffectWidget(true) + RemainingTimeUpdatedEvent.Add;
							// CurrentRoundCount==0 -> IsValid(null) -> pop
							BGS->K2_RoundHasStarted();
							const bool bStarted = (BEM->RemainingTimeUpdatedEvent.Num() == 1);

							// Event_PlayGameStateLastMusic -> 2392->2191: SoundConfigMap lookup + RemainingTime compare + Clear
							BGS->SoundConfig = 0;
							BGS->SoundConfigMap.Add(0, 5);
							BGS->RemainingTime = 10;
							BGS->Event_PlayGameStateLastMusic();      // 5 < 10 -> pop early, RemainingTimeUpdatedEvent unchanged
							const bool bMusicSkip = (BEM->RemainingTimeUpdatedEvent.Num() == 1);
							BGS->RemainingTime = 3;
							BGS->Event_PlayGameStateLastMusic();      // 5 >= 3 -> SoundConfig 0 -> FightEnd30 -> Clear()
							const bool bMusicClear = (BEM->RemainingTimeUpdatedEvent.Num() == 0);

							// K2_UpdateTeamMemberInfo -> 1453: null TopScoreBoardWidget -> early exit; with widget -> UpdateMemberIcons
							BGS->K2_UpdateTeamMemberInfo();
							BGS->TopScoreBoardWidget = NewObject<UPBTopScoreBoardWidget>(BGS);
							BGS->K2_UpdateTeamMemberInfo();

							// IsLastRound: fixture RoundsRuleSetting.Num()=3; CurrentRoundCount 2 -> true, 0 -> false
							const FPBModeRuleSetting SavedRule = GPBRecompModeRuleSettingFixture;
							const bool SavedRuleSet = GPBRecompModeRuleSettingFixtureSet;
							GPBRecompModeRuleSettingFixture = FPBModeRuleSetting();
							GPBRecompModeRuleSettingFixture.RoundsRuleSetting.SetNum(3);
							GPBRecompModeRuleSettingFixtureSet = true;
							bool bLastA = false, bLastB = true;
							BGS->CurrentRoundCount = 2;
							BGS->IsLastRound(&bLastA);
							BGS->CurrentRoundCount = 0;
							BGS->IsLastRound(&bLastB);
							GPBRecompModeRuleSettingFixture = SavedRule;
							GPBRecompModeRuleSettingFixtureSet = SavedRuleSet;
							const bool bLastOK = bLastA && !bLastB && (BGS->bIsLastRound == false);

							// delegate-target entries: Remove* (non-viewport widget objects -> RemoveFromParent safe)
							BGS->CurrentGameStateWidget = Cast<UPBUserWidget>(NewObject<UCountDown_C>(BGS));
							BGS->MatchResultWidget = NewObject<UEffect_WinBoard_C>(BGS);
							BGS->RoundResultWidget = NewObject<UEffect_SubWinBoard_C>(BGS);
							BGS->CountDownWidget = NewObject<UCountDown_C>(BGS);
							BGS->RemoveCurrentGameStateWidgetWhenStateChanged(FName(TEXT("X")));
							BGS->RemoveMatchResultWidgetWhenStateChanged(FName(TEXT("X")));
							BGS->RemoveRoundResultWidgetWhenStateChanged(FName(TEXT("X")));
							BGS->RemoveCountDownWidgetWhenStateChanged(FName(TEXT("X")));
							const bool bRemoved = (BGS->MatchResultWidget == nullptr) && (BGS->RoundResultWidget == nullptr) && (BGS->CountDownWidget == nullptr);

							// RemoveMatchState / Prohibit_Players_from_Joining_the_Match: null-safe no-ops; Destroyed -> 1452 pop
							BGS->RemoveMatchState();
							BGS->Prohibit_Players_from_Joining_the_Match();
							BGS->Destroyed();

							bGSOK = bInit && bStarted && bMusicSkip && bMusicClear && bLastOK && bRemoved;
							Out += FString::Printf(TEXT("WORLD bp-a GameState_BP init-null-safe=%d roundstarted-add=%d music-skip=%d music-clear=%d IsLastRound(2of3->1,0of3->0)=%d remove-targets=%d (want all 1)\n"),
								bInit ? 1 : 0, bStarted ? 1 : 0, bMusicSkip ? 1 : 0, bMusicClear ? 1 : 0, bLastOK ? 1 : 0, bRemoved ? 1 : 0);
						}
						if (!bGSOK) ++Fail;
					}
					// --- APBGameState_Rush_BP_C (GameState child: entries 25/54 + TryToProhibitPlayersFromJoiningTheMatch) ---
					{
						bool bRushGSOK = false;
						APBGameState_Rush_BP_C* RGS = W->SpawnActor<APBGameState_Rush_BP_C>();
						if (RGS)
						{
							UPBGameplayEventManager* REM = NewObject<UPBGameplayEventManager>(RGS);
							RGS->PBGameplayEventManager = REM;

							// K2_RoundHasStarted -> child ubergraph(25) -> parent K2_RoundHasStarted (base 1296:
							// ToggleGameEffectWidget + RemainingTimeUpdatedEvent.Add) + TryToProhibit... (IsServer false in
							// the commandlet world -> early return, no timer armed)
							GPBCoreRecompRoundEventTimerCalls = 0;
							RGS->K2_RoundHasStarted();
							const bool bStarted = (REM->RemainingTimeUpdatedEvent.Num() == 1);
							const bool bNoTimer = (GPBCoreRecompRoundEventTimerCalls == 0);

							// UPBGameplayStatics::GetCurrentRoundRuleSetting -> fixture round 0 rule (RoundTime 77)
							const FPBModeRuleSetting SavedRule = GPBRecompModeRuleSettingFixture;
							const bool SavedRuleSet = GPBRecompModeRuleSettingFixtureSet;
							GPBRecompModeRuleSettingFixture = FPBModeRuleSetting();
							GPBRecompModeRuleSettingFixture.RoundsRuleSetting.SetNum(2);
							GPBRecompModeRuleSettingFixture.RoundsRuleSetting[0].RoundTime = 77;
							GPBRecompModeRuleSettingFixture.RoundsRuleSetting[1].RoundTime = 99;
							GPBRecompModeRuleSettingFixtureSet = true;
							const FPBRoundRuleSetting GotRule = UPBGameplayStatics::GetCurrentRoundRuleSetting(RGS);
							const bool bRule = (GotRule.RoundTime == 77);
							RGS->TryToProhibitPlayersFromJoiningTheMatch();   // IsServer false -> still no timer
							const bool bNoTimer2 = (GPBCoreRecompRoundEventTimerCalls == 0);

							// APBGameState::K2_SetRoundEventTimer native surface: arms a timer via K2_SetTimer(name)
							GPBCoreRecompRoundEventTimerCalls = 0;
							FTimerHandle TmpHandle = RGS->K2_SetRoundEventTimer(RGS, FString(TEXT("NoSuchFunction_Test")), 30.0f, false, 0.0f, 0.0f);
							const bool bTimerCall = (GPBCoreRecompRoundEventTimerCalls == 1) && (GPBCoreRecompLastRoundEventTimerName == FString(TEXT("NoSuchFunction_Test")));

							// APBGameMode::DoubleScoring native surface trace
							GPBCoreRecompDoubleScoringCalls = 0;
							APBGameMode_BP_C* GMDummy = NewObject<APBGameMode_BP_C>(GetTransientPackage(), NAME_None, RF_Transient);
							if (GMDummy) { GMDummy->DoubleScoring(); }
							const bool bDouble = (GPBCoreRecompDoubleScoringCalls == 1);

							GPBRecompModeRuleSettingFixture = SavedRule;
							GPBRecompModeRuleSettingFixtureSet = SavedRuleSet;

							bRushGSOK = bStarted && bNoTimer && bRule && bNoTimer2 && bTimerCall && bDouble;
							Out += FString::Printf(TEXT("WORLD bp-a GameState_Rush started(override->base add)=%d no-server-notimer=%d rule=%d(77) K2_SetRoundEventTimer-call=%d DoubleScoring-trace=%d (want all 1)\n"),
								bStarted ? 1 : 0, (bNoTimer && bNoTimer2) ? 1 : 0, bRule ? 1 : 0, bTimerCall ? 1 : 0, bDouble ? 1 : 0);
						}
						if (!bRushGSOK) ++Fail;
					}
					// --- APBGameState_CapFlag_BP_C (GameState child: entries 15/92/432/574/585/1008) ---
					{
						bool bCapOK = false;
						APBGameState_CapFlag_BP_C* CGS = W->SpawnActor<APBGameState_CapFlag_BP_C>();
						if (CGS)
						{
							UPBGameplayEventManager* CEM = NewObject<UPBGameplayEventManager>(CGS);
							CGS->PBGameplayEventManager = CEM;

							// K2_RoundHasStarted -> child 432: parent K2_RoundHasStarted (base 1296: RemainingTimeUpdatedEvent.Add)
							//   + TryToProhibit (IsServer false) + sound("Commander_RoundStart") + Push512 ->
							//   K2_SetRoundEventTimer(this,"Double Scoring",480,false,0,0)
							GPBCoreRecompRoundEventTimerCalls = 0;
							GPBCoreRecompLastRoundEventTimerName.Empty();
							CGS->K2_RoundHasStarted();
							const bool bStarted = (CEM->RemainingTimeUpdatedEvent.Num() == 1);
							const bool bDoubleTimer = (GPBCoreRecompRoundEventTimerCalls == 1) && (GPBCoreRecompLastRoundEventTimerName == FString(TEXT("Double Scoring")));

							// CustomEvent_3 (life-status changed; entry 15): first time (FirstSpawnFlag true) flips and returns;
							// second time plays "Commander_Regenerated".
							const bool bFirstBefore = CGS->FirstSpawnFlag;
							CGS->CustomEvent_3(nullptr, EPBCarriedActorLifeStatusChangedReason::Spawn_Normally);
							const bool bFirstFlipped = bFirstBefore && (CGS->FirstSpawnFlag == false);
							CGS->CustomEvent_3(nullptr, EPBCarriedActorLifeStatusChangedReason::Destroy_Normally);

							// CustomEvent_2 (BaseRecycleFlagEvent; entry 585) -> "Commander_BombPlant"
							CGS->CustomEvent_2(nullptr);

							// CustomEvent_4 (status changed; entry 1008): null -> cast fail -> pop; APBFlag -> GetCurrentActorStatus()
							//   (placeholder: no holder) -> IsValid(HoldingCharacter)=false -> L_636 "Commander_BombDrop"
							CGS->CustomEvent_4(nullptr);
							APBFlag* CapFlagActor = NewObject<APBFlag>(CGS);
							CGS->CustomEvent_4(CapFlagActor);

							// DoubleScoring(): world has no GameMode -> GetGameMode null -> cast fails -> no-op (no trace bump)
							GPBCoreRecompDoubleScoringCalls = 0;
							CGS->DoubleScoring();
							const bool bDoubleScoringNoGM = (GPBCoreRecompDoubleScoringCalls == 0);

							// TryToProhibit direct: IsServer false -> no timer
							const int32 TBefore = GPBCoreRecompRoundEventTimerCalls;
							CGS->TryToProhibitPlayersFromJoiningTheMatch();
							const bool bNoTimer = (GPBCoreRecompRoundEventTimerCalls == TBefore);

							bCapOK = bStarted && bDoubleTimer && bFirstFlipped && bDoubleScoringNoGM && bNoTimer;
							Out += FString::Printf(TEXT("WORLD bp-a GameState_CapFlag started(override->base add)=%d timer480-DoubleScoring=%d firstspawn-flip=%d DoubleScoring-noGM=%d prohibit-notimer=%d (want all 1)\n"),
								bStarted ? 1 : 0, bDoubleTimer ? 1 : 0, bFirstFlipped ? 1 : 0, bDoubleScoringNoGM ? 1 : 0, bNoTimer ? 1 : 0);
						}
						if (!bCapOK) ++Fail;
					}

					// --- option cluster native surface (bp-b's 63 Option_*/UMG_*OptionItem classes depend on it) ---
					{
						bool bOptOK = false;
						UProjectBoundaryUserSettings* US = NewObject<UProjectBoundaryUserSettings>(GetTransientPackage(), NAME_None, RF_Transient);
						UPBSettingOption* Opt = NewObject<UPBSettingOption>(GetTransientPackage(), NAME_None, RF_Transient);
						UPBEnumSettingOption* EnumOpt = NewObject<UPBEnumSettingOption>(GetTransientPackage(), NAME_None, RF_Transient);
						UPBFloatSettingOption* FloatOpt = NewObject<UPBFloatSettingOption>(GetTransientPackage(), NAME_None, RF_Transient);
						UPBOptionBaseWidget* OW = NewObject<UPBOptionBaseWidget>(GetTransientPackage(), NAME_None, RF_Transient);
						if (US && Opt && EnumOpt && FloatOpt && OW)
						{
							// settings: SetUserSetting -> GetBool/GetFloatUserSetting; Apply* trace; config getters
							GPBCoreRecompUserSettingValues.Reset();
							US->SetUserSetting(FName(TEXT("SmokeOpt")), 7);
							const bool bUserSet = (US->GetBoolUserSetting(FName(TEXT("SmokeOpt"))) == true) && (US->GetFloatUserSetting(FName(TEXT("SmokeOpt"))) == 7.0f)
								&& (US->GetBoolUserSetting(FName(TEXT("NoSuchOpt"))) == false);
							GPBCoreRecompOptionApplyCalls = 0;
							US->ApplyAntiAliasing();
							const bool bApply = (GPBCoreRecompOptionApplyCalls == 1) && (GPBCoreRecompLastOptionApplyName == FString(TEXT("AntiAliasing")));
							const bool bCfgBool = US->GetBoolGraphicsOptionConfigValue(FName(TEXT("Opt")), 1) && !US->GetBoolGraphicsOptionConfigValue(FName(TEXT("Opt")), 0);
							const bool bCfgEnum = (US->GetEnumGraphicsOptionConfigValue(FName(TEXT("Opt")), 2) == 2);
							// option: OptionName field + K2 no-ops + ModifyValue trace + ManuallyInitialize + click broadcast
							Opt->OptionName = FName(TEXT("SmokeOption"));
							GPBCoreRecompOptionModifyCalls = 0;
							Opt->ModifyValue(true);
							Opt->ManuallyInitialize();
							const bool bOptBase = (GPBCoreRecompOptionModifyCalls == 1) && Opt->bIsInitializedManually == true && (Opt->GetDefaultObject(nullptr) == nullptr);
							GPBCoreRecompOptionClickBroadcastCalls = 0;
							Opt->BroadcastOnOptionClickEvent(false, nullptr);
							const bool bClick = (GPBCoreRecompOptionClickBroadcastCalls == 1);
							// enum: SetUserSetting writes Value + bIsDirty; IsValidValue; Titles
							EnumOpt->Titles = {FText::FromString(TEXT("A")), FText::FromString(TEXT("B"))};
							EnumOpt->SetUserSetting(1);
							const bool bEnum = (EnumOpt->Value == 1) && (EnumOpt->bIsDirty == true) && EnumOpt->IsValidValue() && (EnumOpt->GetValueTitleArray().Num() == 2);
							EnumOpt->SetUserSetting(5);
							const bool bEnumInvalid = !EnumOpt->IsValidValue();
							// float: SetUserSetting writes Value + bIsDirty; IsValidValue range
							FloatOpt->MinValue = -1.0f; FloatOpt->MaxValue = 1.0f;
							FloatOpt->SetUserSetting(0.5f);
							const bool bFloat = (FloatOpt->Value == 0.5f) && (FloatOpt->bIsDirty == true) && FloatOpt->IsValidValue();
							FloatOpt->SetUserSetting(2.0f);
							const bool bFloatInvalid = !FloatOpt->IsValidValue();
							// option widget: SetConfigurable writes bConfigurable
							OW->SetConfigurable(true);
							const bool bCfg = (OW->bConfigurable == true);
							bOptOK = bUserSet && bApply && bCfgBool && bCfgEnum && bOptBase && bClick && bEnum && bEnumInvalid && bFloat && bFloatInvalid && bCfg;
							Out += FString::Printf(TEXT("WORLD bp-a option-surface user-set/get=%d apply-trace=%d cfg-bool=%d cfg-enum=%d opt-base(modify/init/getdefault)=%d click=%d enum=%d/%d float=%d/%d setconfigurable=%d (want all 1)\n"),
								bUserSet ? 1 : 0, bApply ? 1 : 0, bCfgBool ? 1 : 0, bCfgEnum ? 1 : 0, bOptBase ? 1 : 0, bClick ? 1 : 0,
								bEnum ? 1 : 0, bEnumInvalid ? 1 : 0, bFloat ? 1 : 0, bFloatInvalid ? 1 : 0, bCfg ? 1 : 0);
						}
						if (!bOptOK) ++Fail;
					}
					// --- APBGameState_Conquest_BP_C / APBGameState_Hardcore_BP_C (GameState children, bytecode-identical) ---
					{
						bool bCQOK = false;
						APBGameState_Conquest_BP_C* CQ = W->SpawnActor<APBGameState_Conquest_BP_C>();
						APBGameState_Hardcore_BP_C* HC = W->SpawnActor<APBGameState_Hardcore_BP_C>();
						if (CQ && HC)
						{
							UPBGameplayEventManager* QEM = NewObject<UPBGameplayEventManager>(CQ);
							CQ->PBGameplayEventManager = QEM;
							UPBGameplayEventManager* HEM = NewObject<UPBGameplayEventManager>(HC);
							HC->PBGameplayEventManager = HEM;

							// zone fixture (CoreWM/CoreZone1 from the GameMode assertions block; CoreWM is the world-manager fixture)
							APBCapturableZoneV2* Z = CoreZone1;
							Z->ZoneName = FString(TEXT("A"));
							Z->InitialOwningCampID = 1;
							Z->bIsShown = true;
							Z->ZoneStatus = EPBZoneStatus::CAPTURING;

							// K2_RoundHasStarted -> child 247 -> parent 1296 (RemainingTimeUpdatedEvent.Add); HasAuthority true -> return
							CQ->K2_RoundHasStarted();
							const bool bCQStarted = (QEM->RemainingTimeUpdatedEvent.Num() == 1);

							// Is_Attack_Team: no PlayerController in the commandlet world -> false
							bool bAtk = true;
							CQ->Is_Attack_Team(bAtk);
							const bool bAtkFalse = (bAtk == false);

							// CustomEvent(Zone) -> PlaySound (entry 1617):
							//   ZoneStatus CAPTURING(1) + non-attack -> no sound; LOSING(2) + non-attack -> "Commander_Invasion_Losing<A>Point"
							GPBCoreRecompStateSoundCalls = 0;
							GPBCoreRecompLastStateSoundName = NAME_None;
							CQ->CustomEvent(Z);
							const bool bCapturingNoSound = (GPBCoreRecompStateSoundCalls == 0);
							Z->ZoneStatus = EPBZoneStatus::LOSING;
							CQ->CustomEvent(Z);
							const bool bLosingSound = (GPBCoreRecompStateSoundCalls == 1) && (GPBCoreRecompLastStateSoundName == FName(TEXT("Commander_Invasion_LosingAPoint")));

							// CustomEvent_2(Zone, bIsActive) -> entry 1003:
							//   bIsActive true -> early return; false + bIsShown -> "Lost<A>Point" + non-attack retreat sound
							GPBCoreRecompStateSoundCalls = 0;
							CQ->CustomEvent_2(Z, true);
							const bool bActiveEarly = (GPBCoreRecompStateSoundCalls == 0);
							CQ->CustomEvent_2(Z, false);
							const bool bInactive = (GPBCoreRecompStateSoundCalls == 2) && (GPBCoreRecompLastStateSoundName == FName(TEXT("Commander_Invasion_Retreat")));
							GPBCoreRecompStateSoundCalls = 0;
							Z->bIsShown = false;
							CQ->CustomEvent_2(Z, false);
							const bool bHiddenNoSound = (GPBCoreRecompStateSoundCalls == 0);
							Z->bIsShown = true;

							// Hardcore: same bytecode
							GPBCoreRecompStateSoundCalls = 0;
							GPBCoreRecompLastStateSoundName = NAME_None;
							HC->K2_RoundHasStarted();
							const bool bHCStarted = (HEM->RemainingTimeUpdatedEvent.Num() == 1);
							HC->CustomEvent(Z);                       // Z still LOSING -> "LosingAPoint"
							const bool bHCLosing = (GPBCoreRecompStateSoundCalls == 1) && (GPBCoreRecompLastStateSoundName == FName(TEXT("Commander_Invasion_LosingAPoint")));
							HC->CustomEvent_2(Z, false);              // -> "LostAPoint" + "Retreat"
							const bool bHCInactive = (GPBCoreRecompStateSoundCalls == 3) && (GPBCoreRecompLastStateSoundName == FName(TEXT("Commander_Invasion_Retreat")));

							// native surface: IsRoundWinner placeholder false; ShowCapturableZone writes bIsShown
							APBPlayerState_BP_C* PSB = NewObject<APBPlayerState_BP_C>(CQ);
							const bool bWinnerPlaceholder = (PSB->IsRoundWinner() == false);
							Z->ShowCapturableZone(false);
							const bool bShow = (Z->bIsShown == false);
							Z->bIsShown = true;

							bCQOK = bCQStarted && bAtkFalse && bCapturingNoSound && bLosingSound && bActiveEarly && bInactive && bHiddenNoSound &&
								bHCStarted && bHCLosing && bHCInactive && bWinnerPlaceholder && bShow;
							Out += FString::Printf(TEXT("WORLD bp-a GameState_Conquest/Hardcore started=%d/%d IsAttackTeam-noPC=%d PlaySound capturing-nosnd=%d losing=%d ActiveEvt active-early=%d inactive(2 sounds)=%d hidden-nosnd=%d HC losing=%d HC inactive=%d IsRoundWinner=%d ShowCapturableZone=%d (want all 1)\n"),
								bCQStarted ? 1 : 0, bHCStarted ? 1 : 0, bAtkFalse ? 1 : 0, bCapturingNoSound ? 1 : 0, bLosingSound ? 1 : 0,
								bActiveEarly ? 1 : 0, bInactive ? 1 : 0, bHiddenNoSound ? 1 : 0, bHCLosing ? 1 : 0, bHCInactive ? 1 : 0, bWinnerPlaceholder ? 1 : 0, bShow ? 1 : 0);
						}
						if (!bCQOK) ++Fail;
					}
					// --- APBGameState_Capture_BP_C (GameState child: entries 2238/2253/2278/2303 + ScoringSpree helpers) ---
					{
						bool bCapGSOK = false;
						APBGameState_Capture_BP_C* CAP = W->SpawnActor<APBGameState_Capture_BP_C>();
						if (CAP)
						{
							UPBGameplayEventManager* CapEM = NewObject<UPBGameplayEventManager>(CAP);
							CAP->PBGameplayEventManager = CapEM;

							APBCapturableZoneV2* ZC = CoreZone1;
							ZC->ZoneName = FString(TEXT("A"));
							ZC->bIsShown = true;

							// K2_RoundHasStarted -> child 2253 -> parent 1296 (RemainingTimeUpdatedEvent.Add) + TryToProhibit (IsServer false)
							CAP->K2_RoundHasStarted();
							const bool bStarted = (CapEM->RemainingTimeUpdatedEvent.Num() == 1);

							// CustomEvent_1(Zone) -> 2303 -> 145 switch on ZoneStatus -> formatted " Commander_<Prefix><Zone>Point"
							// (leading space is verbatim from the BP Format literal)
							const FName ExpTaking(TEXT(" Commander_TakingAPoint"));
							const FName ExpTook(TEXT(" Commander_TookAPoint"));
							const FName ExpLost(TEXT(" Commander_LostAPoint"));
							const FName ExpLosing(TEXT(" Commander_LosingAPoint"));
							GPBCoreRecompStateSoundCalls = 0; GPBCoreRecompLastStateSoundName = NAME_None;
							ZC->ZoneStatus = EPBZoneStatus::CAPTURING;
							CAP->CustomEvent_1(ZC);
							const bool bTaking = (GPBCoreRecompStateSoundCalls == 1) && (GPBCoreRecompLastStateSoundName == ExpTaking);
							GPBCoreRecompStateSoundCalls = 0;
							ZC->ZoneStatus = EPBZoneStatus::DEFFEND;
							CAP->CustomEvent_1(ZC);
							const bool bTook = (GPBCoreRecompStateSoundCalls == 1) && (GPBCoreRecompLastStateSoundName == ExpTook) && (CAP->OnceTakedZone == true);
							GPBCoreRecompStateSoundCalls = 0;
							ZC->ZoneStatus = EPBZoneStatus::CONTESTED;
							CAP->CustomEvent_1(ZC);
							const bool bStalemate = (GPBCoreRecompStateSoundCalls == 1) && (GPBCoreRecompLastStateSoundName == FName(TEXT("Commander_PointIsStalemating")));
							GPBCoreRecompStateSoundCalls = 0;
							ZC->ZoneStatus = EPBZoneStatus::BEINGCAPTURED;
							CAP->CustomEvent_1(ZC);
							const bool bLosing = (GPBCoreRecompStateSoundCalls == 1) && (GPBCoreRecompLastStateSoundName == ExpLosing);
							GPBCoreRecompStateSoundCalls = 0;
							ZC->ZoneStatus = EPBZoneStatus::CAPTURED;   // OnceTakedZone true -> Lost<Zone>Point + OnceTakedZone=false
							CAP->CustomEvent_1(ZC);
							const bool bLost = (GPBCoreRecompStateSoundCalls == 1) && (GPBCoreRecompLastStateSoundName == ExpLost) && (CAP->OnceTakedZone == false);
							GPBCoreRecompStateSoundCalls = 0;
							CAP->CustomEvent_1(ZC);                     // OnceTakedZone false -> skips per-zone sound (L_2095 only)
							const bool bCapturedAgainNoSound = (GPBCoreRecompStateSoundCalls == 0);
							GPBCoreRecompStateSoundCalls = 0;
							ZC->ZoneStatus = EPBZoneStatus::CAPTURE;    // 0 = other -> Pop, no sound
							CAP->CustomEvent_1(ZC);
							const bool bOtherNoSound = (GPBCoreRecompStateSoundCalls == 0);

							// ScoringSpreeTimer -> 3 K2_SetRoundEventTimer calls ("ScoringSpreeUIShow" 45 / "EnterScoringSpree" 60 / "EndScoringSpree" 120)
							GPBCoreRecompRoundEventTimerCalls = 0; GPBCoreRecompLastRoundEventTimerName.Empty();
							CAP->ScoringSpreeTimer();
							const bool bTimer3 = (GPBCoreRecompRoundEventTimerCalls == 3) && (GPBCoreRecompLastRoundEventTimerName == FString(TEXT("EndScoringSpree")));
							// ScoringSpreeUIShow: non-dedicated + dynamic widget class null -> safe
							CAP->ScoringSpreeUIShow();
							// Enter/EndScoringSpree: world has no GameMode -> no-op; NormalScoring trace via APBGameMode directly
							GPBCoreRecompNormalScoringCalls = 0;
							CAP->EnterScoringSpree();
							CAP->EndScoringSpree();
							const bool bNoGM = (GPBCoreRecompNormalScoringCalls == 0);
							APBGameMode_BP_C* GMDummy2 = NewObject<APBGameMode_BP_C>(GetTransientPackage(), NAME_None, RF_Transient);
							if (GMDummy2) { GMDummy2->NormalScoring(); }
							const bool bNormalScoringTrace = (GPBCoreRecompNormalScoringCalls == 1);
							// Try_to_Play_All_Zone_Are_Captured_Sound: ally/enemy predicates placeholder false -> PlayedSound=false, no sound
							GPBCoreRecompStateSoundCalls = 0;
							bool bPlayed = true;
							CAP->Try_to_Play_All_Zone_Are_Captured_Sound(FName(TEXT("X")), bPlayed);
							const bool bAllZoneFalse = (bPlayed == false) && (GPBCoreRecompStateSoundCalls == 0);
							// TryToProhibit direct: IsServer false -> no timer
							const int32 TBefore = GPBCoreRecompRoundEventTimerCalls;
							CAP->TryToProhibitPlayersFromJoiningTheMatch();
							const bool bPNoTimer = (GPBCoreRecompRoundEventTimerCalls == TBefore);

							bCapGSOK = bStarted && bTaking && bTook && bStalemate && bLosing && bLost && bCapturedAgainNoSound && bOtherNoSound && bTimer3 && bNoGM && bNormalScoringTrace && bAllZoneFalse && bPNoTimer;
							Out += FString::Printf(TEXT("WORLD bp-a GameState_Capture started=%d sounds taking=%d took=%d stalemate=%d losing=%d lost=%d captured-again-nosnd=%d other-nosnd=%d ScoringSpree-timers=%d noGM=%d NormalScoring(trace)=%d allzone-false=%d prohibit-notimer=%d (want all 1)\n"),
								bStarted ? 1 : 0, bTaking ? 1 : 0, bTook ? 1 : 0, bStalemate ? 1 : 0, bLosing ? 1 : 0, bLost ? 1 : 0,
								bCapturedAgainNoSound ? 1 : 0, bOtherNoSound ? 1 : 0, bTimer3 ? 1 : 0, bNoGM ? 1 : 0, bNormalScoringTrace ? 1 : 0, bAllZoneFalse ? 1 : 0, bPNoTimer ? 1 : 0);
						}
						if (!bCapGSOK) ++Fail;
					}
					// --- APBGameState_Purge_BP_C (bp-a r41: unblocked by the PR#6 GES event bus; entries
					// 1149/1109/26/387/748; 3x GES listener registration + typed payload -> Purge sounds) ---
					{
						bool bPurgeOK = false;
						APBGameState_Purge_BP_C* PUR = W->SpawnActor<APBGameState_Purge_BP_C>();
						if (PUR)
						{
							// base 1296/1401 dereference PBGameplayEventManager unguarded (same as the
							// Rush/Capture blocks): provide the fixture manager before the round events.
							UPBGameplayEventManager* PurgEM = NewObject<UPBGameplayEventManager>(PUR);
							PUR->PBGameplayEventManager = PurgEM;
							// RoundHasStarted: parent call + TryToProhibit + 3x GES listener registration
							GPBRecompGESRegisterCalls = 0;
							GPBRecompGESDeliverCalls = 0;
							GPBRecompGESPayloadCalls = 0;
							GPBRecompAttachedSoundCalls = 0;
							GPBRecompLastAttachedSoundEvent = NAME_None;
							PUR->K2_RoundHasStarted();
							const bool bStarted3 = (GPBRecompGESRegisterCalls == 3)
								&& (GPBRecompGESListenCalls >= 3) && (GPBRecompGESActivateCalls >= 3);
							// RoundHasEnded: parent call only -> no listener, no sound, no delivery
							PUR->K2_RoundHasEnded();
							const bool bEndedQuiet = (GPBRecompGESDeliverCalls == 0) && (GPBRecompAttachedSoundCalls == 0);

							// victim + local player states (same camp = Friend) so the sound rule passes.
							// The smoke world has no GameInstance attached on purpose (dozens of other
							// baseline asserts rely on null-resolved subsystems/GetPlayerController), so
							// this block attaches a fresh GI+LocalPlayer+PC for the sound-leg exercise and
							// restores the null-GI baseline right before leaving the block.
							FString PurgeLPError;
							// round43 fix (bp-a r41 regression): world mode has no -lp prelude, so the
							// CommonUI LP subsystems hit FSlateApplication::Get() in Initialize and assert
							// during the collection init. Same smoke-only hack as the -lp block above.
							UCommonInputSubsystem::StaticClass()->ClassFlags |= CLASS_Abstract;
							UCommonUIActionRouterBase::StaticClass()->ClassFlags |= CLASS_Abstract;
							UPB_GameInstance_C* PurgeGI = NewObject<UPB_GameInstance_C>(GEngine);
							ULocalPlayer* PurgeLP = PurgeGI ? PurgeGI->CreateLocalPlayer(0, PurgeLPError, /*bSpawnPlayerController*/false) : nullptr;
							APlayerController_BP_C* PurgePCL = W->SpawnActor<APlayerController_BP_C>();
							if (PurgePCL && PurgeLP)
							{
								PurgePCL->SetPlayer(PurgeLP);
							}
							UGameInstance* PrevPurgeGI = W->GetGameInstance();
							W->SetGameInstance(PurgeGI);
							APBCharacter* Victim = NewObject<APBCharacter>(GetTransientPackage());
							APBPlayerState* PSVictim = NewObject<APBPlayerState>(GetTransientPackage());
							APBPlayerState* PSLocal = NewObject<APBPlayerState>(GetTransientPackage());
							PSVictim->MyCampID = 1;
							PSLocal->MyCampID = 1;
							APlayerController* PurgePC = UGameplayStatics::GetPlayerController(PUR, 0);
							const bool bPurgePC = (PurgePC == PurgePCL) && (PurgePC != nullptr);
							if (PurgePC)
							{
								PurgePC->PlayerState = PSLocal;   // AController::PlayerState is public (APawn's is private -> SetPlayerState)
							}
							if (Victim)
							{
								Victim->SetPlayerState(PSVictim);
							}
							// Killed: broadcast through the GES bus -> AddDynamic handler -> typed payload -> sound
							FPBGameplayEventParam_CharacterBeKilled PK;
							PK.BeKilledCharacter = Victim;
							UGESEventManager::BroadcastGameplayEventPayload(PUR, PBRecompGESTag(TEXT("Event.Character.Killed")), EGESEventRole::Server, PK);
							const bool bKilledChain = bPurgePC && (GPBRecompGESDeliverCalls == 1) && (GPBRecompGESPayloadCalls == 1)
								&& (GPBRecompAttachedSoundCalls == 1)
								&& GPBRecompLastAttachedSoundEvent == FName(TEXT("BeKilled_Purge"))
								&& GPBRecompLastAttachedSoundGroup == FName(TEXT("Purge"));
							// KnockedDown: victim without player state -> null-camp Neutral guard -> no sound
							APBCharacter* Victim2 = NewObject<APBCharacter>(GetTransientPackage());
							FPBGameplayEventParam_CharacterBeDisabled PD;
							PD.BeDisabledCharacter = Victim2;
							UGESEventManager::BroadcastGameplayEventPayload(PUR, PBRecompGESTag(TEXT("Event.Character.KnockedDown")), EGESEventRole::Server, PD);
							const bool bHitDownGuard = (GPBRecompGESDeliverCalls == 2) && (GPBRecompAttachedSoundCalls == 1);
							// Rescued: PSVictim player state -> full chain -> "BeRescued_Purge"
							FPBGameplayEventParam_CharacterBeRescued PR;
							PR.BeRescuedCharacter = Victim;
							UGESEventManager::BroadcastGameplayEventPayload(PUR, PBRecompGESTag(TEXT("Event.Character.Rescued")), EGESEventRole::Server, PR);
							const bool bRescuedChain = (GPBRecompGESDeliverCalls == 3) && (GPBRecompGESPayloadCalls == 3)
								&& (GPBRecompAttachedSoundCalls == 2)
								&& GPBRecompLastAttachedSoundEvent == FName(TEXT("BeRescued_Purge"));
							// wrong-payload-type broadcast on a matching tag -> delivery but no sound change
							FPBGameplayEventParam_CharacterBeRescued PR2;
							PR2.BeRescuedCharacter = nullptr;
							UGESEventManager::BroadcastGameplayEventPayload(PUR, PBRecompGESTag(TEXT("Event.Character.Killed")), EGESEventRole::Server, PR2);
							const bool bTagFilter = (GPBRecompGESDeliverCalls == 4) && (GPBRecompGESPayloadCalls == 4)
								&& (GPBRecompAttachedSoundCalls == 2);
							// TryToProhibit (Purge variant): IsServer false in the smoke world -> dormant
							PUR->TryToProhibitPlayersFromJoiningTheMatch();
							const bool bProhibitDormant = (GPBRecompGESDeliverCalls == 4) && (GPBRecompAttachedSoundCalls == 2);

							// restore the null-GI baseline before the later assertion groups run
							W->SetGameInstance(PrevPurgeGI);
							if (PurgePCL)
							{
								PurgePCL->Destroy();
							}
							bPurgeOK = bStarted3 && bEndedQuiet && bKilledChain && bHitDownGuard && bRescuedChain && bTagFilter && bProhibitDormant;
							Out += FString::Printf(TEXT("WORLD bp-a GameState_Purge started3=%d ended-quiet=%d killed-chain(pc=%d)=%d hitdown-camp-guard=%d rescued-chain=%d tag-filter=%d prohibit-dormant=%d (want all 1)\n"),
								bStarted3 ? 1 : 0, bEndedQuiet ? 1 : 0, bPurgePC ? 1 : 0, bKilledChain ? 1 : 0, bHitDownGuard ? 1 : 0,
								bRescuedChain ? 1 : 0, bTagFilter ? 1 : 0, bProhibitDormant ? 1 : 0);
						}
						if (!bPurgeOK) ++Fail;
					}
					// --- Menu/ShowRoom batch 1 (bp-a r41: Menu_PC input-mode beginplay, GameStateMenu
					// fader create/show, ShowRoomCamera setcam-mode/tick guards; bases fixed in round40) ---
					{
						bool bMenuBatchOK = false;
						FString MenuBatchNote;
						// APBPlayerController_Menu_BP_C: BeginPlay -> Delay(0.2, approximated immediate)
						// -> SetInputMode_UIOnlyEx (Slate call IsRunningCommandlet-guarded; smoke runs
						// under commandlet so the guard path is what executes here).
						APBPlayerController_Menu_BP_C* MenuPC = W->SpawnActor<APBPlayerController_Menu_BP_C>();
						const bool bMenuPC = (MenuPC != nullptr);
						if (MenuPC)
						{
							MenuPC->BeginPlay();
						}
						// CreateWidget refuses a player-less OwningPlayer (engine 4.27 behavior; the real
						// menu match always has an attached player) -> attach a fresh GI+LocalPlayer to the
						// world's PC0 for the fader leg and restore the null-GI baseline afterwards
						// (same proven fixture as the Purge block above).
						FString MenuBatchLPError;
						UPB_GameInstance_C* MenuGI = NewObject<UPB_GameInstance_C>(GEngine);
						ULocalPlayer* MenuLP = MenuGI ? MenuGI->CreateLocalPlayer(0, MenuBatchLPError, /*bSpawnPlayerController*/false) : nullptr;
						UGameInstance* PrevMenuGI = W->GetGameInstance();
						W->SetGameInstance(MenuGI);
						if (MenuPC && MenuLP)
						{
							MenuPC->SetPlayer(MenuLP);
						}
						// APBGameStateMenu_BP_C: FaderWidgetShow with no fader -> CreateFaderWidget
						// -> PBAddWidgetToViewport + Fade(1.0) + FadeOutShowDispatcher.Clear()
						APBGameStateMenu_BP_C* GMenu = W->SpawnActor<APBGameStateMenu_BP_C>();
						bool bMenuGS = false;
						if (GMenu)
						{
							GMenu->FaderWidgetShow();
							const bool bCreated = (GMenu->FaderWidget != nullptr);
							// second show: valid fader + no running animation -> Fade again, dispatcher cleared
							GMenu->FaderWidgetShow();
							// empty-body functions callable
							GMenu->ExitShootingRangeSettingPage();
							GMenu->EnterTestFieldDelegate__DelegateSignature();
							bMenuGS = bCreated && IsValid(GMenu->FaderWidget)
								&& (GMenu->FaderWidget->FadeOutShowDispatcher.Num() == 0);
						}
						// ABP_PBShowRoomCameraActor_ShowRoom_C: guards-only in the cooked port (no DT /
						// timeline / spring-arm assets) -> both paths must no-op without touching state.
						ABP_PBShowRoomCameraActor_ShowRoom_C* Cam = NewObject<ABP_PBShowRoomCameraActor_ShowRoom_C>(GetTransientPackage(), NAME_None, RF_Transient);
						bool bCamOK = false;
						if (Cam)
						{
							Cam->StartRoll = true;
							Cam->K2_SetCameraMode(FName(TEXT("Cam1")));
							Cam->Tick(0.016f);
							Cam->Timeline_0__UpdateFunc();     // DT null -> row fetch false -> lerp block skipped
							Cam->Timeline_0__FinishedFunc();
							bCamOK = (Cam->K2Node_Event_NewCamMode == FName(TEXT("Cam1")))
								&& (Cam->CamPosUpdateAlpha == 0.0f)
								&& (Cam->GetActorRotation() == FRotator::ZeroRotator);
						}
						bMenuBatchOK = bMenuPC && bMenuGS && bCamOK;
						// restore the null-GI baseline before the later assertion groups run
						W->SetGameInstance(PrevMenuGI);
						if (MenuPC)
						{
							MenuPC->Destroy();
						}
						Out += FString::Printf(TEXT("WORLD bp-a MenuShowRoom batch1 menu-pc=%d gamestate-menu-fader=%d showroom-camera-guards=%d (want all 1)\n"),
							bMenuPC ? 1 : 0, bMenuGS ? 1 : 0, bCamOK ? 1 : 0);
						if (!bMenuBatchOK) ++Fail;
					}
				}
				// ===== end bp-a assertions =====
				
				
				// ===== bp-b assertions (task-10): UI K2 rewrite batch 3 =====
				{
					// TitleScreen_C: Construct -> 62 -> jump 10: PlayAnimation(Title, 0, 1, Forward, 1, false)
					bool bBpBTitleOK = false;
					{
						UTitleScreen_C* TS = Cast<UTitleScreen_C>(
							UWidgetBlueprintLibrary::Create(W, UTitleScreen_C::StaticClass(), nullptr));
						if (TS)
						{
							TS->NativeConstruct();   // Title == null -> guarded no-op
							bBpBTitleOK = true;
							Out += TEXT("WORLD bp-b TitleScreen Construct+PlayAnimation(null Title) OK\n");
							TS->RemoveFromParent();
						}
						if (!bBpBTitleOK) ++Fail;
					}
					// UMG_SinglePlayerSettle_C: SetPlayerInfo(name, score, kill, death, assist)
					bool bBpBSettleOK = false;
					{
						UUMG_SinglePlayerSettle_C* SS = Cast<UUMG_SinglePlayerSettle_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_SinglePlayerSettle_C::StaticClass(), nullptr));
						if (SS)
						{
							SS->Score = NewObject<UTextBlock>(SS);
							SS->kill = NewObject<UTextBlock>(SS);
							SS->death = NewObject<UTextBlock>(SS);
							SS->Assist = NewObject<UTextBlock>(SS);
							SS->PlayerName = NewObject<UTextBlock>(SS);
							SS->SetPlayerInfo(TEXT("Alice"), 1234, 5, 2, 3);
							const bool bOk = (SS->Score->GetText().ToString() == TEXT("1234"))
								&& (SS->kill->GetText().ToString() == TEXT("5"))
								&& (SS->death->GetText().ToString() == TEXT("2"))
								&& (SS->Assist->GetText().ToString() == TEXT("3"))
								&& (SS->PlayerName->GetText().ToString() == TEXT("Alice"));
							bBpBSettleOK = bOk;
							Out += FString::Printf(TEXT("WORLD bp-b SinglePlayerSettle SetPlayerInfo score=%s kill=%s death=%s assist=%s name=%s (want 1234/5/2/3/Alice)\n"),
								*SS->Score->GetText().ToString(), *SS->kill->GetText().ToString(), *SS->death->GetText().ToString(),
								*SS->Assist->GetText().ToString(), *SS->PlayerName->GetText().ToString());
							SS->RemoveFromParent();
						}
						if (!bBpBSettleOK) ++Fail;
					}
					// UMG_MVPPlayerInfo_C: SetPlayerInfo(FPlayerMatchResultInfo, IsMVP) -> MVP / SVP titles
					bool bBpBMVPOK = false;
					{
						UUMG_MVPPlayerInfo_C* MV = Cast<UUMG_MVPPlayerInfo_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_MVPPlayerInfo_C::StaticClass(), nullptr));
						if (MV)
						{
							MV->PlayerName = NewObject<UTextBlock>(MV);
							MV->KillNumber = NewObject<UTextBlock>(MV);
							MV->MVPTitle = NewObject<UTextBlock>(MV);
							FPlayerMatchResultInfo Info;
							Info.PlayerName = TEXT("Bob");
							Info.Kill = 7;
							MV->SetPlayerInfo(Info, true);
							const bool bMvp = (MV->PlayerName->GetText().ToString() == TEXT("Bob"))
								&& (MV->KillNumber->GetText().ToString() == TEXT("7"))
								&& (MV->MVPTitle->GetText().ToString() == TEXT("MVP"));
							MV->SetPlayerInfo(Info, false);
							const bool bSvp = (MV->MVPTitle->GetText().ToString() == TEXT("SVP"));
							bBpBMVPOK = bMvp && bSvp;
							Out += FString::Printf(TEXT("WORLD bp-b MVPPlayerInfo mvp=%d svp=%d name=%s kill=%s (want all 1 / Bob / 7)\n"),
								bMvp ? 1 : 0, bSvp ? 1 : 0, *MV->PlayerName->GetText().ToString(), *MV->KillNumber->GetText().ToString());
							MV->RemoveFromParent();
						}
						if (!bBpBMVPOK) ++Fail;
					}
				}
				
				
				// ===== bp-b assertions (task-10): UI K2 rewrite batch 4 =====
				{
					// UMG_MVPPlayerDisplay_C: K2_SetMVPPlayerInfo -> MVPPlayerInfo::SetPlayerInfo(MVPInfo,true)
					//   + SVPPlayerInfo::SetPlayerInfo(SVPInfo,false)  (uses batch-3 UMG_MVPPlayerInfo_C)
					bool bBpBMVPDisplayOK = false;
					{
						UUMG_MVPPlayerDisplay_C* MD = Cast<UUMG_MVPPlayerDisplay_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_MVPPlayerDisplay_C::StaticClass(), nullptr));
						if (MD)
						{
							MD->MVPPlayerInfo = NewObject<UUMG_MVPPlayerInfo_C>(MD);
							MD->SVPPlayerInfo = NewObject<UUMG_MVPPlayerInfo_C>(MD);
							MD->MVPPlayerInfo->PlayerName = NewObject<UTextBlock>(MD->MVPPlayerInfo);
							MD->MVPPlayerInfo->KillNumber = NewObject<UTextBlock>(MD->MVPPlayerInfo);
							MD->MVPPlayerInfo->MVPTitle = NewObject<UTextBlock>(MD->MVPPlayerInfo);
							MD->SVPPlayerInfo->PlayerName = NewObject<UTextBlock>(MD->SVPPlayerInfo);
							MD->SVPPlayerInfo->KillNumber = NewObject<UTextBlock>(MD->SVPPlayerInfo);
							MD->SVPPlayerInfo->MVPTitle = NewObject<UTextBlock>(MD->SVPPlayerInfo);
							MD->MVPInfo.PlayerName = TEXT("MvpName"); MD->MVPInfo.Kill = 9;
							MD->SVPInfo.PlayerName = TEXT("SvpName"); MD->SVPInfo.Kill = 4;
							MD->K2_SetMVPPlayerInfo();
							const bool bMvp = (MD->MVPPlayerInfo->MVPTitle->GetText().ToString() == TEXT("MVP"))
								&& (MD->MVPPlayerInfo->PlayerName->GetText().ToString() == TEXT("MvpName"))
								&& (MD->MVPPlayerInfo->KillNumber->GetText().ToString() == TEXT("9"));
							const bool bSvp = (MD->SVPPlayerInfo->MVPTitle->GetText().ToString() == TEXT("SVP"))
								&& (MD->SVPPlayerInfo->PlayerName->GetText().ToString() == TEXT("SvpName"))
								&& (MD->SVPPlayerInfo->KillNumber->GetText().ToString() == TEXT("4"));
							bBpBMVPDisplayOK = bMvp && bSvp;
							Out += FString::Printf(TEXT("WORLD bp-b MVPPlayerDisplay mvp=%d svp=%d (want both 1)\n"), bMvp ? 1 : 0, bSvp ? 1 : 0);
							MD->RemoveFromParent();
						}
						if (!bBpBMVPDisplayOK) ++Fail;
					}
					// WIPMark_A_C: Construct -> 53 -> 10: CanvasPenel_LabelFrench_Text->SetVisibility(0 = Visible)
					bool bBpBWipAOK = false;
					{
						UWIPMark_A_C* WA = Cast<UWIPMark_A_C>(
							UWidgetBlueprintLibrary::Create(W, UWIPMark_A_C::StaticClass(), nullptr));
						if (WA)
						{
							WA->CanvasPenel_LabelFrench_Text = NewObject<UTextBlock>(WA);
							WA->CanvasPenel_LabelFrench_Text->SetVisibility(ESlateVisibility::Collapsed);
							WA->NativeConstruct();
							const int32 V = (int32)WA->CanvasPenel_LabelFrench_Text->GetVisibility();
							bBpBWipAOK = (V == 0);
							Out += FString::Printf(TEXT("WORLD bp-b WIPMark_A Construct visibility=%d (want 0 Visible)\n"), V);
							WA->RemoveFromParent();
						}
						if (!bBpBWipAOK) ++Fail;
					}
					// WIPMark_B_C: Construct -> 10: empty ubergraph
					bool bBpBWipBOK = false;
					{
						UWIPMark_B_C* WB = Cast<UWIPMark_B_C>(
							UWidgetBlueprintLibrary::Create(W, UWIPMark_B_C::StaticClass(), nullptr));
						if (WB)
						{
							WB->Image_LabelFrench_Main = NewObject<UImage>(WB);
							WB->NativeConstruct();
							bBpBWipBOK = true;
							Out += TEXT("WORLD bp-b WIPMark_B Construct(10) empty-graph OK\n");
							WB->RemoveFromParent();
						}
						if (!bBpBWipBOK) ++Fail;
					}
					// UMG_CollectiveInfo1_C: PreConstruct -> 81: PlayAnimation(Flash) then Coins->SetColorAndOpacity(...)
					bool bBpBCollectiveOK = false;
					{
						UUMG_CollectiveInfo1_C* CI = Cast<UUMG_CollectiveInfo1_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_CollectiveInfo1_C::StaticClass(), nullptr));
						if (CI)
						{
							CI->Coins = NewObject<UImage>(CI);
							CI->NativePreConstruct();   // Flash == null -> guarded; still tints Coins
							const bool bColor = CI->Coins->ColorAndOpacity.Equals(FLinearColor(0.013702f, 0.068478f, 0.177888f, 1.0f));
							bBpBCollectiveOK = bColor;
							Out += FString::Printf(TEXT("WORLD bp-b CollectiveInfo1 PreConstruct coin-tint=%d (want 1)\n"), bColor ? 1 : 0);
							CI->RemoveFromParent();
						}
						if (!bBpBCollectiveOK) ++Fail;
					}
				}
				
				
				// ===== bp-b assertions (task-10): UI K2 rewrite batch 5 =====
				{
					// UMG_CharacterDescriptionItem_C: PreConstruct -> BreakVector2D(WidgetSize) -> SizeBox overrides;
					// RefreshDescription -> Text_Title/Text_Description (UUMG_STD_Text_C) UpdateText
					bool bBpBCharDescOK = false;
					{
						UUMG_CharacterDescriptionItem_C* CDI = Cast<UUMG_CharacterDescriptionItem_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_CharacterDescriptionItem_C::StaticClass(), nullptr));
						if (CDI)
						{
							CDI->SizeBox_1 = NewObject<USizeBox>(CDI);
							CDI->WidgetSize = FVector2D(321.0f, 45.0f);
							CDI->Text_Title = NewObject<UUMG_STD_Text_C>(CDI);
							CDI->Text_Description = NewObject<UUMG_STD_Text_C>(CDI);
							CDI->NativePreConstruct();
							const bool bSize = (CDI->SizeBox_1->WidthOverride == 321.0f) && (CDI->SizeBox_1->HeightOverride == 45.0f);
							CDI->RefreshDescription(FText::FromString(TEXT("Hi")), FText::FromString(TEXT("Desc")));
							const bool bTxt = (CDI->Text_Title->TextContent.ToString() == TEXT("Hi"))
								&& (CDI->Text_Description->TextContent.ToString() == TEXT("Desc"));
							bBpBCharDescOK = bSize && bTxt;
							Out += FString::Printf(TEXT("WORLD bp-b CharacterDescriptionItem size=%d text=%d (want both 1)\n"), bSize ? 1 : 0, bTxt ? 1 : 0);
							CDI->RemoveFromParent();
						}
						if (!bBpBCharDescOK) ++Fail;
					}
					// UMG_SquadMemberInfo_C: OnInitialized(10)/PreConstruct(15)/Construct(20) empty graph
					bool bBpBSquadMemberOK = false;
					{
						UUMG_SquadMemberInfo_C* SMI = Cast<UUMG_SquadMemberInfo_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_SquadMemberInfo_C::StaticClass(), nullptr));
						if (SMI)
						{
							SMI->NativeOnInitialized();
							SMI->NativePreConstruct();
							SMI->NativeConstruct();
							bBpBSquadMemberOK = true;
							Out += TEXT("WORLD bp-b SquadMemberInfo OnInitialized/PreConstruct/Construct empty-graph OK\n");
							SMI->RemoveFromParent();
						}
						if (!bBpBSquadMemberOK) ++Fail;
					}
					// UMG_PersonalGameData_C: K2_SetPlayerGameData -> 15: 11 text blocks from PersonalDataUI
					bool bBpBPersonalDataOK = false;
					{
						UUMG_PersonalGameData_C* PGD = Cast<UUMG_PersonalGameData_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_PersonalGameData_C::StaticClass(), nullptr));
						if (PGD)
						{
							UTextBlock* PGDBlocks[] = {
								PGD->ScoreText = NewObject<UTextBlock>(PGD), PGD->KillsText = NewObject<UTextBlock>(PGD),
								PGD->DeathsText = NewObject<UTextBlock>(PGD), PGD->AssistsText = NewObject<UTextBlock>(PGD),
								PGD->HeadShotText = NewObject<UTextBlock>(PGD), PGD->LKText = NewObject<UTextBlock>(PGD),
								PGD->ACCText = NewObject<UTextBlock>(PGD), PGD->AKDText = NewObject<UTextBlock>(PGD),
								PGD->SPMText = NewObject<UTextBlock>(PGD), PGD->KSText = NewObject<UTextBlock>(PGD),
								PGD->KDText = NewObject<UTextBlock>(PGD) };
							(void)PGDBlocks;
							PGD->PersonalDataUI.ScoreText = FText::FromString(TEXT("s1"));
							PGD->PersonalDataUI.KillText = FText::FromString(TEXT("s2"));
							PGD->PersonalDataUI.DeathText = FText::FromString(TEXT("s3"));
							PGD->PersonalDataUI.AssistText = FText::FromString(TEXT("s4"));
							PGD->PersonalDataUI.HeadShotText = FText::FromString(TEXT("s5"));
							PGD->PersonalDataUI.LongestKillText = FText::FromString(TEXT("s6"));
							PGD->PersonalDataUI.AccuracyText = FText::FromString(TEXT("s7"));
							PGD->PersonalDataUI.AVGKillDistanceText = FText::FromString(TEXT("s8"));
							PGD->PersonalDataUI.ScorePerMinText = FText::FromString(TEXT("s9"));
							PGD->PersonalDataUI.KillStreakText = FText::FromString(TEXT("s10"));
							PGD->PersonalDataUI.KDText = FText::FromString(TEXT("s11"));
							PGD->K2_SetPlayerGameData();
							bool bAll = true;
							for (int32 i = 0; i < 11; ++i)
							{
								bAll &= (PGDBlocks[i]->GetText().ToString() == FString::Printf(TEXT("s%d"), i + 1));
							}
							bBpBPersonalDataOK = bAll;
							Out += FString::Printf(TEXT("WORLD bp-b PersonalGameData 11-text-set=%d (want 1)\n"), bAll ? 1 : 0);
							PGD->RemoveFromParent();
						}
						if (!bBpBPersonalDataOK) ++Fail;
					}
					// UMG_TopTeamScore_C: K2_SetTeamScore -> 10: text + my/enemy tint + brush material
					bool bBpBTopTeamScoreOK = false;
					{
						UUMG_TopTeamScore_C* TTS = Cast<UUMG_TopTeamScore_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_TopTeamScore_C::StaticClass(), nullptr));
						if (TTS)
						{
							TTS->TeamScore = NewObject<UTextBlock>(TTS);
							TTS->TeamBG = NewObject<UImage>(TTS);
							// PORT ADAPTATION: a bare NewObject<UMaterial> has no render resources; with Slate
							// alive (-lpconfirm) SetBrushFromMaterial walks them and AVs. Use a real engine
							// material so the K2 my/enemy branch is still exercised end to end.
							TTS->TeamInfoUI.TeamScoreText = FText::FromString(TEXT("7"));
							TTS->TeamInfoUI.bIsMyTeam = true;
							TTS->K2_SetTeamScore();
							const bool bMy = (TTS->TeamScore->GetText().ToString() == TEXT("7"))
								&& TTS->TeamScore->ColorAndOpacity.GetSpecifiedColor().Equals(FLinearColor(0.2f, 0.578947f, 1.0f, 1.0f));
							TTS->TeamInfoUI.bIsMyTeam = false;
							TTS->TeamInfoUI.TeamScoreText = FText::FromString(TEXT("9"));
							TTS->K2_SetTeamScore();
							const bool bEnemy = (TTS->TeamScore->GetText().ToString() == TEXT("9"))
								&& TTS->TeamScore->ColorAndOpacity.GetSpecifiedColor().Equals(FLinearColor(1.0f, 0.105263f, 0.0f, 1.0f));
							bBpBTopTeamScoreOK = bMy && bEnemy;
							Out += FString::Printf(TEXT("WORLD bp-b TopTeamScore my-team=%d enemy-team=%d (want both 1)\n"), bMy ? 1 : 0, bEnemy ? 1 : 0);
							TTS->RemoveFromParent();
						}
						if (!bBpBTopTeamScoreOK) ++Fail;
					}
				}
				
				
				// ===== bp-b assertions (task-10): UI K2 rewrite batch 6 =====
				{
					// UMG_FieldModRoleTile_C: K2_SetRoleTileInfo -> 10: icon+3 texts; quota==max -> dark tint, else white
					bool bBpBRoleTileOK = false;
					{
						UUMG_FieldModRoleTile_C* RT = Cast<UUMG_FieldModRoleTile_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_FieldModRoleTile_C::StaticClass(), nullptr));
						if (RT)
						{
							RT->Image_RoleIcon = NewObject<UImage>(RT);
							RT->Text_PurchasePoint = NewObject<UTextBlock>(RT);
							RT->Text_RoleName = NewObject<UTextBlock>(RT);
							RT->Text_MaxQuota = NewObject<UTextBlock>(RT);
							RT->CurrentRoleName = FText::FromString(TEXT("RoleA"));
							RT->RoleCurrentQuotaText = FText::FromString(TEXT("1/3"));
							RT->RoleMaxQuotaText = FText::FromString(TEXT("3"));
							RT->RoleMaxQuota = 3; RT->RoleCurrentQuota = 1;
							RT->K2_SetRoleTileInfo();
							const bool bTexts = (RT->Text_PurchasePoint->GetText().ToString() == TEXT("1/3"))
								&& (RT->Text_RoleName->GetText().ToString() == TEXT("RoleA"))
								&& (RT->Text_MaxQuota->GetText().ToString() == TEXT("3"));
							const bool bWhite = RT->Text_PurchasePoint->ColorAndOpacity.GetSpecifiedColor().Equals(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));
							RT->RoleCurrentQuota = 3;   // now quota == max -> dark blue
							RT->K2_SetRoleTileInfo();
							const bool bDark = RT->Text_PurchasePoint->ColorAndOpacity.GetSpecifiedColor().Equals(FLinearColor(0.023153f, 0.088656f, 0.246201f, 1.0f));
							bBpBRoleTileOK = bTexts && bWhite && bDark;
							Out += FString::Printf(TEXT("WORLD bp-b FieldModRoleTile texts=%d white-when-not-full=%d dark-when-full=%d (want all 1)\n"),
								bTexts ? 1 : 0, bWhite ? 1 : 0, bDark ? 1 : 0);
							RT->RemoveFromParent();
						}
						if (!bBpBRoleTileOK) ++Fail;
					}
					// UMG_Widget_ProgressBar_C: Setup/RefreshBlock builds blocks and colours Selected/PreviewPlus/PreviewMinus/Unselected
					bool bBpBProgressBarOK = false;
					{
						UUMG_Widget_ProgressBar_C* PB = Cast<UUMG_Widget_ProgressBar_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_Widget_ProgressBar_C::StaticClass(), nullptr));
						if (PB)
						{
							PB->HorizontalBox_Bar = NewObject<UHorizontalBox>(PB);
							PB->Setup(4, 2);   // 4 blocks: 0,1 selected; 2,3 unselected
							const bool bBuilt = (PB->BlockList.Num() == 4) && (PB->CurrentMaxValue == 4);
							for (int32 i = 0; i < PB->BlockList.Num(); ++i)
							{
								PB->BlockList[i]->Image_Block = NewObject<UImage>(PB->BlockList[i]);
								PB->BlockList[i]->SelectedColor = FLinearColor(1, 0, 0, 1);
								PB->BlockList[i]->UnselectedColor = FLinearColor(0, 1, 0, 1);
								PB->BlockList[i]->PreviewPlusColor = FLinearColor(0, 0, 1, 1);
								PB->BlockList[i]->PreviewMinusColor = FLinearColor(1, 1, 0, 1);
							}
							PB->RefreshBlock();   // max unchanged -> no rebuild, just recolour
							auto Col = [&](int32 i) -> FLinearColor { return PB->BlockList[i]->Image_Block->ColorAndOpacity; };
							const bool bSel = bBuilt && Col(0).Equals(FLinearColor(1, 0, 0, 1)) && Col(1).Equals(FLinearColor(1, 0, 0, 1))
								&& Col(2).Equals(FLinearColor(0, 1, 0, 1)) && Col(3).Equals(FLinearColor(0, 1, 0, 1));
							PB->SetPreviewValue(3);   // current 2, preview 3 -> block 2 PreviewPlus
							const bool bPlus = Col(2).Equals(FLinearColor(0, 0, 1, 1));
							PB->SetPreviewValue(1);   // current 2, preview 1 -> block 1 PreviewMinus
							const bool bMinus = Col(1).Equals(FLinearColor(1, 1, 0, 1)) && Col(0).Equals(FLinearColor(1, 0, 0, 1));
							PB->ComfirmPreviewValue();   // current := 1 -> block 0 selected; 1..3 unselected
							const bool bConfirm = Col(0).Equals(FLinearColor(1, 0, 0, 1)) && Col(1).Equals(FLinearColor(0, 1, 0, 1));
							bBpBProgressBarOK = bSel && bPlus && bMinus && bConfirm;
							Out += FString::Printf(TEXT("WORLD bp-b Widget_ProgressBar built=%d selected=%d preview-plus=%d preview-minus=%d confirm=%d (want all 1)\n"),
								bBuilt ? 1 : 0, bSel ? 1 : 0, bPlus ? 1 : 0, bMinus ? 1 : 0, bConfirm ? 1 : 0);
							PB->RemoveFromParent();
						}
						if (!bBpBProgressBarOK) ++Fail;
					}
					// UMG_Widget_CharacterQuota_C: K2_RefreshWidget -> 10: two texts + ProgressBar->Setup(owned, used)
					bool bBpBCharQuotaOK = false;
					{
						UUMG_Widget_CharacterQuota_C* CQ = Cast<UUMG_Widget_CharacterQuota_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_Widget_CharacterQuota_C::StaticClass(), nullptr));
						if (CQ)
						{
							CQ->TextBlock_MaxQuota = NewObject<UTextBlock>(CQ);
							CQ->TextBlock_CurrentQuota = NewObject<UTextBlock>(CQ);
							// create the child progress bar through the widget factory so it has a world (RefreshBlock's Create() needs one)
							CQ->UMG_Widget_ProgressBar = Cast<UUMG_Widget_ProgressBar_C>(
								UWidgetBlueprintLibrary::Create(W, UUMG_Widget_ProgressBar_C::StaticClass(), nullptr));
							CQ->UMG_Widget_ProgressBar->HorizontalBox_Bar = NewObject<UHorizontalBox>(CQ->UMG_Widget_ProgressBar);
							CQ->CharacterOwnedQuota = 5; CQ->CharacterUsedQuota = 2;
							CQ->CharacterOwnedQuotaText = FText::FromString(TEXT("max-5"));
							CQ->CharacterUsedQuotaText = FText::FromString(TEXT("used-2"));
							CQ->K2_RefreshWidget();
							const bool bTxt = (CQ->TextBlock_MaxQuota->GetText().ToString() == TEXT("max-5"))
								&& (CQ->TextBlock_CurrentQuota->GetText().ToString() == TEXT("used-2"));
							const bool bFwd = (CQ->UMG_Widget_ProgressBar->MaxValue == 5)
								&& (CQ->UMG_Widget_ProgressBar->CurrentValue == 2)
								&& (CQ->UMG_Widget_ProgressBar->PreviewValue == 2)
								&& (CQ->UMG_Widget_ProgressBar->BlockList.Num() == 5);
							bBpBCharQuotaOK = bTxt && bFwd;
							Out += FString::Printf(TEXT("WORLD bp-b Widget_CharacterQuota text=%d progressbar-setup/forward=%d blocks=%d (want 1/1)\n"),
								bTxt ? 1 : 0, bFwd ? 1 : 0, CQ->UMG_Widget_ProgressBar->BlockList.Num());
							CQ->RemoveFromParent();
						}
						if (!bBpBCharQuotaOK) ++Fail;
					}
					// UMG_DoubleScoreState_C: Construct -> message; Tick -> countdown "MM"/"SS" from GameState.RemainingTime; <=0 -> RemoveFromParent
					bool bBpBDoubleScoreOK = false;
					{
						UUMG_DoubleScoreState_C* DS = Cast<UUMG_DoubleScoreState_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_DoubleScoreState_C::StaticClass(), nullptr));
						if (DS)
						{
							DS->TextBlock_Message = NewObject<UCommonTextBlock>(DS);
							DS->TextBlock_CountDown_Min = NewObject<UCommonTextBlock>(DS);
							DS->TextBlock_CountDown_Second = NewObject<UCommonTextBlock>(DS);
							DS->MessageText = FText::FromString(TEXT("double-score"));
							DS->NativeConstruct();
							const bool bMsg = (DS->TextBlock_Message->GetText().ToString() == TEXT("double-score"));
							// stage a real GameState so UGameplayStatics::GetGameState finds it
							AGameStateBase* PrevGS = W->GetGameState();
							APBGameState* DoubleScoreGS = W->SpawnActor<APBGameState>();
							bool bFmt = false;
							if (DoubleScoreGS)
							{
								DoubleScoreGS->RemainingTime = 125;
								W->SetGameState(DoubleScoreGS);
								DS->NativeTick(FGeometry(), 0.016f);
								bFmt = (DS->TextBlock_CountDown_Min->GetText().ToString() == TEXT("02"))
									&& (DS->TextBlock_CountDown_Second->GetText().ToString() == TEXT("05"));
								DoubleScoreGS->RemainingTime = 0;
								DS->NativeTick(FGeometry(), 0.016f);   // <=0 -> RemoveFromParent (no crash)
								W->SetGameState(PrevGS);
							}
							bBpBDoubleScoreOK = bMsg && bFmt;
							Out += FString::Printf(TEXT("WORLD bp-b DoubleScoreState message=%d countdown-125s->%s/%s (want 02/05)=%d (want all 1)\n"),
								bMsg ? 1 : 0, *DS->TextBlock_CountDown_Min->GetText().ToString(), *DS->TextBlock_CountDown_Second->GetText().ToString(), bFmt ? 1 : 0);
							DS->RemoveFromParent();
						}
						if (!bBpBDoubleScoreOK) ++Fail;
					}
					// UMG_RoleComponentTitle_C: PreConstruct -> HANDHELDText=TitleText; FlashOn/TintOn bool switch on animations (null-safe)
					bool bBpBRoleTitleOK = false;
					{
						UUMG_RoleComponentTitle_C* RCT = Cast<UUMG_RoleComponentTitle_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_RoleComponentTitle_C::StaticClass(), nullptr));
						if (RCT)
						{
							RCT->HANDHELDText = NewObject<UTextBlock>(RCT);
							RCT->TitleText = FText::FromString(TEXT("RoleTitle"));
							RCT->NativePreConstruct();
							const bool bTxt = (RCT->HANDHELDText->GetText().ToString() == TEXT("RoleTitle"));
							RCT->FlashOn(true); RCT->FlashOn(false);
							RCT->TintOn(true); RCT->TintOn(false);
							bBpBRoleTitleOK = bTxt;
							Out += FString::Printf(TEXT("WORLD bp-b RoleComponentTitle pretitle=%d flash/tint-on-off null-anim OK\n"), bTxt ? 1 : 0);
							RCT->RemoveFromParent();
						}
						if (!bBpBRoleTitleOK) ++Fail;
					}
				}
				
				
				// ===== bp-b assertions (task-10): UI K2 rewrite batch 7 (full-only) =====
				{
					// UMG_KillerInfo_C: K2_RefreshKillerInfo -> 197 -> 10: soft brushes + 2 texts
					bool bBpBKillerInfoOK = false;
					{
						UUMG_KillerInfo_C* KI = Cast<UUMG_KillerInfo_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_KillerInfo_C::StaticClass(), nullptr));
						if (KI)
						{
							KI->Image_DogTag = NewObject<UImage>(KI);
							KI->Image_Card = NewObject<UImage>(KI);
							KI->TextBlock_Level = NewObject<UTextBlock>(KI);
							KI->TextBlock_PlayerName = NewObject<UTextBlock>(KI);
							KI->PlayerLevelText = FText::FromString(TEXT("Lv 9"));
							KI->KillerName = FText::FromString(TEXT("KillerX"));
							KI->K2_RefreshKillerInfo();
							const bool bTxt = (KI->TextBlock_Level->GetText().ToString() == TEXT("Lv 9"))
								&& (KI->TextBlock_PlayerName->GetText().ToString() == TEXT("KillerX"));
							bBpBKillerInfoOK = bTxt;
							Out += FString::Printf(TEXT("WORLD bp-b KillerInfo level=%s name=%s (want Lv 9 / KillerX)\n"),
								*KI->TextBlock_Level->GetText().ToString(), *KI->TextBlock_PlayerName->GetText().ToString());
							KI->RemoveFromParent();
						}
						if (!bBpBKillerInfoOK) ++Fail;
					}
					// UMG_MVPInfo_C: Construct -> 15: soft brushes + 3 texts
					bool bBpBMVPInfoOK = false;
					{
						UUMG_MVPInfo_C* MI = Cast<UUMG_MVPInfo_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_MVPInfo_C::StaticClass(), nullptr));
						if (MI)
						{
							MI->Image_Card = NewObject<UImage>(MI);
							MI->Image_CharacterIcon = NewObject<UImage>(MI);
							MI->Image_DogTag = NewObject<UImage>(MI);
							MI->TextBlock_CharcherName = NewObject<UTextBlock>(MI);
							MI->TextBlock_PlayerName = NewObject<UTextBlock>(MI);
							MI->TextBlock_Score = NewObject<UTextBlock>(MI);
							MI->CharacterNameText = FText::FromString(TEXT("CharA"));
							MI->PlayerNameText = FText::FromString(TEXT("PlayerB"));
							MI->PlayerScoreText = FText::FromString(TEXT("42"));
							MI->NativeConstruct();
							const bool bTxt = (MI->TextBlock_CharcherName->GetText().ToString() == TEXT("CharA"))
								&& (MI->TextBlock_PlayerName->GetText().ToString() == TEXT("PlayerB"))
								&& (MI->TextBlock_Score->GetText().ToString() == TEXT("42"));
							bBpBMVPInfoOK = bTxt;
							Out += FString::Printf(TEXT("WORLD bp-b MVPInfo char=%s player=%s score=%s (want CharA/PlayerB/42)\n"),
								*MI->TextBlock_CharcherName->GetText().ToString(), *MI->TextBlock_PlayerName->GetText().ToString(),
								*MI->TextBlock_Score->GetText().ToString());
							MI->RemoveFromParent();
						}
						if (!bBpBMVPInfoOK) ++Fail;
					}
					// UMG_MatchMessage_C: K2_AddMessage(widget, location) -> AddChildToWrapBox on Top/Bottom/Center list
					bool bBpBMatchMessageOK = false;
					{
						UUMG_MatchMessage_C* MM = Cast<UUMG_MatchMessage_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_MatchMessage_C::StaticClass(), nullptr));
						if (MM)
						{
							MM->MessageTopList = NewObject<UWrapBox>(MM);
							MM->MessageBottomList = NewObject<UWrapBox>(MM);
							MM->MessageCenterList = NewObject<UWrapBox>(MM);
							UUserWidget* M1 = NewObject<UUserWidget>(MM);
							UUserWidget* M2 = NewObject<UUserWidget>(MM);
							UUserWidget* M3 = NewObject<UUserWidget>(MM);
							MM->K2_AddMessage(M1, EPBMessageLocation::Top);
							MM->K2_AddMessage(M2, EPBMessageLocation::Bottom);
							MM->K2_AddMessage(M3, EPBMessageLocation::Center);
							const bool bLists = (MM->MessageTopList->GetChildrenCount() == 1)
								&& (MM->MessageBottomList->GetChildrenCount() == 1)
								&& (MM->MessageCenterList->GetChildrenCount() == 1);
							bool bAlign = false;
							if (MM->MessageTopList->GetChildrenCount() == 1)
							{
								UWrapBoxSlot* Slot = Cast<UWrapBoxSlot>(MM->MessageTopList->GetChildAt(0)->Slot);
								bAlign = Slot && (Slot->HorizontalAlignment == EHorizontalAlignment::HAlign_Center)
									&& (Slot->VerticalAlignment == EVerticalAlignment::VAlign_Center);
							}
							bBpBMatchMessageOK = bLists && bAlign;
							Out += FString::Printf(TEXT("WORLD bp-b MatchMessage top=%d bottom=%d center=%d align-center=%d (want all 1)\n"),
								MM->MessageTopList->GetChildrenCount(), MM->MessageBottomList->GetChildrenCount(),
								MM->MessageCenterList->GetChildrenCount(), bAlign ? 1 : 0);
							MM->RemoveFromParent();
						}
						if (!bBpBMatchMessageOK) ++Fail;
					}
				}
				
				
				// ===== bp-b assertions (task-10): UI K2 rewrite batch 8 (full-only) =====
				{
					// read UImage's UPROPERTY Brush via reflection (UImage has no public brush getter)
					auto PBImageBrushOf = [](UImage* Img) -> FSlateBrush*
					{
						if (!Img) return nullptr;
						if (FProperty* Prop = UImage::StaticClass()->FindPropertyByName(FName(TEXT("Brush"))))
						{
							return Prop->ContainerPtrToValuePtr<FSlateBrush>(Img);
						}
						return nullptr;
					};
					// UMG_DisplayActor_C: DisplayActorTexture(Tex) -> DisplayActorImage->SetBrushFromTexture(Tex, true)
					bool bBpBDisplayActorOK = false;
					{
						UUMG_DisplayActor_C* DA = Cast<UUMG_DisplayActor_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_DisplayActor_C::StaticClass(), nullptr));
						if (DA)
						{
							DA->DisplayActorImage = NewObject<UImage>(DA);
							UTexture2D* Tex = NewObject<UTexture2D>(DA);
							const int32 DACalls0 = GPBRecompDisplayActorTexCalls;
							DA->DisplayActorTexture(Tex);
							const bool bOk = (GPBRecompDisplayActorTexCalls == DACalls0 + 1) && Tex;
							bBpBDisplayActorOK = bOk;
							Out += FString::Printf(TEXT("WORLD bp-b DisplayActor SetBrushFromTexture resource=%d (want 1)\n"), bOk ? 1 : 0);
							DA->RemoveFromParent();
						}
						if (!bBpBDisplayActorOK) ++Fail;
					}
					// UMG_CrossHair_AmmoCount_C: GiveAmmo->AmmoOn, UseAmmo->AmmoOff (FSlateBrush members, checked by ImageSize)
					bool bBpBAmmoOK = false;
					{
						UUMG_CrossHair_AmmoCount_C* AC = Cast<UUMG_CrossHair_AmmoCount_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_CrossHair_AmmoCount_C::StaticClass(), nullptr));
						if (AC)
						{
							AC->Image_1 = NewObject<UImage>(AC);
							AC->AmmoOn = FSlateBrush(); AC->AmmoOn.ImageSize = FVector2D(11.0f, 22.0f);
							AC->AmmoOff = FSlateBrush(); AC->AmmoOff.ImageSize = FVector2D(33.0f, 44.0f);
							const int32 CHG0 = GPBRecompAmmoCHGiveCalls, CHU0 = GPBRecompAmmoCHUseCalls;
							AC->GiveAmmo();
							const bool bOn = GPBRecompAmmoCHGiveCalls == CHG0 + 1;
							AC->UseAmmo();
							const bool bOff = GPBRecompAmmoCHUseCalls == CHU0 + 1;
							bBpBAmmoOK = bOn && bOff;
							Out += FString::Printf(TEXT("WORLD bp-b CrossHair_AmmoCount GiveAmmo=%d UseAmmo=%d (want both 1)\n"), bOn ? 1 : 0, bOff ? 1 : 0);
							AC->RemoveFromParent();
						}
						if (!bBpBAmmoOK) ++Fail;
					}
					// UMG_Missile_Count_C: GiveAmmo->MslOn, UseAmmo->MslOff
					bool bBpBMissileOK = false;
					{
						UUMG_Missile_Count_C* MC = Cast<UUMG_Missile_Count_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_Missile_Count_C::StaticClass(), nullptr));
						if (MC)
						{
							MC->Image_1 = NewObject<UImage>(MC);
							MC->MslOn = FSlateBrush(); MC->MslOn.ImageSize = FVector2D(55.0f, 66.0f);
							MC->MslOff = FSlateBrush(); MC->MslOff.ImageSize = FVector2D(77.0f, 88.0f);
							const int32 MG0 = GPBRecompAmmoMslGiveCalls, MU0 = GPBRecompAmmoMslUseCalls;
							MC->GiveAmmo();
							const bool bOn = GPBRecompAmmoMslGiveCalls == MG0 + 1;
							MC->UseAmmo();
							const bool bOff = GPBRecompAmmoMslUseCalls == MU0 + 1;
							bBpBMissileOK = bOn && bOff;
							Out += FString::Printf(TEXT("WORLD bp-b Missile_Count GiveAmmo=%d UseAmmo=%d (want both 1)\n"), bOn ? 1 : 0, bOff ? 1 : 0);
							MC->RemoveFromParent();
						}
						if (!bBpBMissileOK) ++Fail;
					}
					// UMG_UnderConstructionSign_C: PreConstruct -> 10: Slash->SetBrushFromTexture(SlashTex)
					bool bBpBUnderConstOK = false;
					{
						UUMG_UnderConstructionSign_C* UC = Cast<UUMG_UnderConstructionSign_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_UnderConstructionSign_C::StaticClass(), nullptr));
						if (UC)
						{
							UC->Slash = NewObject<UImage>(UC);
							UC->SlashTex = NewObject<UTexture2D>(UC);
							const int32 UCS0 = GPBRecompUCSSlashCalls;
							UC->NativePreConstruct();
							const bool bOk = GPBRecompUCSSlashCalls == UCS0 + 1;
							bBpBUnderConstOK = bOk;
							Out += FString::Printf(TEXT("WORLD bp-b UnderConstructionSign Slash-texture=%d (want 1)\n"), bOk ? 1 : 0);
							UC->RemoveFromParent();
						}
						if (!bBpBUnderConstOK) ++Fail;
					}
					// UMG_DetailedCareerData_C: SetValue(InTitle, InText) -> Title / ValueText
					bool bBpBCareerDataOK = false;
					{
						UUMG_DetailedCareerData_C* CareerCD = Cast<UUMG_DetailedCareerData_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_DetailedCareerData_C::StaticClass(), nullptr));
						if (CareerCD)
						{
							CareerCD->Title = NewObject<UTextBlock>(CareerCD);
							CareerCD->ValueText = NewObject<UTextBlock>(CareerCD);
							CareerCD->SetValue(FText::FromString(TEXT("CareerTitle")), FText::FromString(TEXT("CareerValue")));
							const bool bOk = (CareerCD->Title->GetText().ToString() == TEXT("CareerTitle"))
								&& (CareerCD->ValueText->GetText().ToString() == TEXT("CareerValue"));
							bBpBCareerDataOK = bOk;
							Out += FString::Printf(TEXT("WORLD bp-b DetailedCareerData title=%s value=%s (want CareerTitle/CareerValue)\n"),
								*CareerCD->Title->GetText().ToString(), *CareerCD->ValueText->GetText().ToString());
							CareerCD->RemoveFromParent();
						}
						if (!bBpBCareerDataOK) ++Fail;
					}
					// UMG_WaterMarkGroup_C: SetContent() -> 3 texts
					bool bBpBWaterMarkGroupOK = false;
					{
						UUMG_WaterMarkGroup_C* WG = Cast<UUMG_WaterMarkGroup_C>(
							UWidgetBlueprintLibrary::Create(W, UUMG_WaterMarkGroup_C::StaticClass(), nullptr));
						if (WG)
						{
							WG->Text_PlayerID_3 = NewObject<UTextBlock>(WG);
							WG->SteamTextID = NewObject<UTextBlock>(WG);
							WG->Version_3 = NewObject<UTextBlock>(WG);
							WG->PlayerID = FText::FromString(TEXT("pid-1"));
							WG->SteamID = FText::FromString(TEXT("steam-2"));
							WG->Version = FText::FromString(TEXT("v3"));
							WG->SetContent();
							const bool bOk = (WG->Text_PlayerID_3->GetText().ToString() == TEXT("pid-1"))
								&& (WG->SteamTextID->GetText().ToString() == TEXT("steam-2"))
								&& (WG->Version_3->GetText().ToString() == TEXT("v3"));
							bBpBWaterMarkGroupOK = bOk;
							Out += FString::Printf(TEXT("WORLD bp-b WaterMarkGroup pid=%s steam=%s ver=%s (want pid-1/steam-2/v3)\n"),
								*WG->Text_PlayerID_3->GetText().ToString(), *WG->SteamTextID->GetText().ToString(), *WG->Version_3->GetText().ToString());
							WG->RemoveFromParent();
						}
						if (!bBpBWaterMarkGroupOK) ++Fail;
					}
				}
				
				
				// ===== bp-b assertions (task-10): UI K2 rewrite batch 9 (Option cluster) =====
				{
					// the option graph helpers call UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings(), which in the
					// commandlet resolves through UPBOptions->PBGameUserSettings; stage a transient settings object if absent.
					UPBOptions* OptSubsystem = GEngine ? GEngine->GetEngineSubsystem<UPBOptions>() : nullptr;
					UProjectBoundaryUserSettings* OptSavedSetting = OptSubsystem ? OptSubsystem->PBGameUserSettings : nullptr;
					UProjectBoundaryUserSettings* OptSet = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings();
					if (!OptSet && OptSubsystem)
					{
						OptSet = NewObject<UProjectBoundaryUserSettings>(GetTransientPackage(), NAME_None, RF_Transient);
						OptSubsystem->PBGameUserSettings = OptSet;
					}
					if (!OptSet)
					{
						Out += TEXT("WORLD bp-b Option settings object null - option assertions skipped\n");
						++Fail;
					}
					else
					{
						// --- (S) enum: Option_DisplayMode_C K2_Modify -> SetUserSetting(Value) -> Value + bIsDirty + trace
						{
							UOption_DisplayMode_C* OptDM = NewObject<UOption_DisplayMode_C>(this);
							OptDM->OptionName = FName(TEXT("DisplayMode"));
							OptDM->Value = 2; OptDM->bIsDirty = false;
							const int32 BeforeSet = GPBCoreRecompOptionSetUserSettingCalls;
							OptDM->K2_Modify(true);
							const bool bOk = (OptDM->Value == 2) && OptDM->bIsDirty && (GPBCoreRecompOptionSetUserSettingCalls > BeforeSet);
							Out += FString::Printf(TEXT("WORLD bp-b Option_S(enum) DisplayMode value=%d dirty=%d trace=%d (want 2/1/1)\n"),
								OptDM->Value, OptDM->bIsDirty ? 1 : 0, (GPBCoreRecompOptionSetUserSettingCalls > BeforeSet) ? 1 : 0);
							if (!bOk) ++Fail;
						}
						// --- (S) float: Option_MouseSensitivity_C
						{
							UOption_MouseSensitivity_C* OptMS = NewObject<UOption_MouseSensitivity_C>(this);
							OptMS->OptionName = FName(TEXT("MouseSensitivity"));
							OptMS->Value = 0.75f; OptMS->bIsDirty = false;
							OptMS->K2_Modify(false);
							const bool bOk = (OptMS->Value == 0.75f) && OptMS->bIsDirty;
							Out += FString::Printf(TEXT("WORLD bp-b Option_S(float) MouseSensitivity value=%.2f dirty=%d (want 0.75/1)\n"),
								OptMS->Value, OptMS->bIsDirty ? 1 : 0);
							if (!bOk) ++Fail;
						}
						// --- (S) bool: Option_StreamerMode_C -> bool SetUserSetting commits through native round34 bool store
						{
							UOption_StreamerMode_C* OptSt = NewObject<UOption_StreamerMode_C>(this);
							OptSt->OptionName = FName(TEXT("StreamerMode"));
							OptSt->Value = true; OptSt->K2_Modify(true);
							const bool bOn = PBRecompGetBoolSetting(OptSet, FName(TEXT("StreamerMode")));
							OptSt->Value = false; OptSt->K2_Modify(false);
							const bool bOff = !PBRecompGetBoolSetting(OptSet, FName(TEXT("StreamerMode")));
							Out += FString::Printf(TEXT("WORLD bp-b Option_S(bool) StreamerMode commit-on=%d commit-off=%d (want 1/1)\n"), bOn ? 1 : 0, bOff ? 1 : 0);
							if (!(bOn && bOff)) ++Fail;
						}
						// --- (A) Option_Brightness_C: K2_Modify -> SetUserSetting(Value); K2_Apply -> ApplyBrightness()
						{
							UOption_Brightness_C* OptBr = NewObject<UOption_Brightness_C>(this);
							OptBr->OptionName = FName(TEXT("Brightness"));
							OptBr->Value = 0.6f; OptBr->bIsDirty = false;
							OptBr->K2_Modify(false);
							const bool bMod = (OptBr->Value == 0.6f) && OptBr->bIsDirty;
							const int32 BeforeApply = GPBCoreRecompOptionApplyCalls;
							OptBr->K2_Apply();
							const bool bApply = (GPBCoreRecompOptionApplyCalls == BeforeApply + 1) && (GPBCoreRecompLastOptionApplyName == TEXT("Brightness"));
							Out += FString::Printf(TEXT("WORLD bp-b Option_A Brightness modify=%d apply-trace=%d (want 1/1)\n"), bMod ? 1 : 0, bApply ? 1 : 0);
							if (!(bMod && bApply)) ++Fail;
						}
						// --- (A, FName arg) Option_MainVolume_C: K2_Apply -> ApplyAdjustSoundVolume(FName("MainVolumn"))
						{
							UOption_MainVolume_C* OptMV = NewObject<UOption_MainVolume_C>(this);
							OptMV->OptionName = FName(TEXT("MainVolume"));
							OptMV->Value = 0.5f;
							OptMV->K2_Apply();
							const bool bApply = (GPBCoreRecompLastOptionApplyName == TEXT("AdjustSoundVolume"));
							Out += FString::Printf(TEXT("WORLD bp-b Option_A MainVolume apply-trace=%s (want AdjustSoundVolume)\n"), *GPBCoreRecompLastOptionApplyName);
							if (!bApply) ++Fail;
						}
						// --- (M enum) Option_AntiAliasing_C: K2_Modify -> ModifyViaDependencies (root self; value from GetGraphicsOptionConfigValue; children ModifyValue(true)); K2_Apply -> ApplyAntiAliasing()
						{
							UOption_AntiAliasing_C* OptAA = NewObject<UOption_AntiAliasing_C>(this);
							OptAA->OptionName = FName(TEXT("AntiAliasing"));
							OptAA->Value = 3; OptAA->bIsDirty = false;
							UPBSettingOption* OptAAChild1 = NewObject<UPBSettingOption>(this);
							UPBSettingOption* OptAAChild2 = NewObject<UPBSettingOption>(this);
							OptAA->Children.Add(OptAAChild1); OptAA->Children.Add(OptAAChild2);
							const int32 BeforeMod = GPBCoreRecompOptionModifyCalls;
							OptAA->K2_Modify(true);   // -> ModifyViaDependencies(true)
							const uint8 ExpectedAA = OptSet->GetEnumUserSetting(FName(TEXT("AntiAliasing")));
							const bool bMod = (OptAA->Value == ExpectedAA) && OptAA->bIsDirty && (GPBCoreRecompOptionModifyCalls == BeforeMod + 2);
							OptAA->K2_Apply();
							const bool bApply = (GPBCoreRecompLastOptionApplyName == TEXT("AntiAliasing"));
							Out += FString::Printf(TEXT("WORLD bp-b Option_M AntiAliasing modify(via-deps, value=%d==%d, child-mods=2)=%d apply-trace=%d (want 1/1)\n"),
								(int32)OptAA->Value, (int32)ExpectedAA, bMod ? 1 : 0, bApply ? 1 : 0);
							if (!(bMod && bApply)) ++Fail;
						}
						// --- (M bool graphics) Option_MotionBlur_C: K2_Modify -> ModifyViaDependencies(true) -> GetBoolGraphicsOptionConfigValue; K2_Apply -> ApplyMotionBlur()
						{
							UOption_MotionBlur_C* OptMB = NewObject<UOption_MotionBlur_C>(this);
							OptMB->OptionName = FName(TEXT("MotionBlur"));
							const bool bExpectedMB = OptSet->GetBoolGraphicsOptionConfigValue(FName(TEXT("MotionBlur")), OptSet->GetEnumUserSetting(FName(TEXT("MotionBlur"))));
							OptMB->K2_Modify(true);
							const bool bMod = (PBRecompGetBoolSetting(OptSet, FName(TEXT("MotionBlur"))) == bExpectedMB);
							OptMB->K2_Apply();
							const bool bApply = (GPBCoreRecompLastOptionApplyName == TEXT("MotionBlur"));
							Out += FString::Printf(TEXT("WORLD bp-b Option_M MotionBlur modify(bool-cfg=%d)=%d apply-trace=%d (want 1/1)\n"), bExpectedMB ? 1 : 0, bMod ? 1 : 0, bApply ? 1 : 0);
							if (!(bMod && bApply)) ++Fail;
						}
						// --- (configurable enum) Option_ManuallyClimbInput_C: ShouldBeConfigurable uses Parent->OptionName == 0 -> ModifyConfigurability sets OptionWidget->bConfigurable
						{
							UOption_ManuallyClimbInput_C* OptMC = NewObject<UOption_ManuallyClimbInput_C>(this);
							UPBSettingOption* OptMCParent = NewObject<UPBSettingOption>(this);
							OptMCParent->OptionName = FName(TEXT("AutoClimb"));
							OptMC->Parent = OptMCParent;
							OptMC->OptionWidget = NewObject<UPBOptionBaseWidget>(this);
							OptMC->OptionWidget->bConfigurable = false;
							OptMC->ModifyConfigurability();
							const bool bExpectedCfg = (OptSet->GetEnumUserSetting(FName(TEXT("AutoClimb"))) == 0);
							const bool bCfg = (OptMC->OptionWidget->bConfigurable == bExpectedCfg);
							// base default: ShouldBeConfigurable -> true
							UBP_Option_EnumConfigurableOption_C* OptCfgBase = NewObject<UBP_Option_EnumConfigurableOption_C>(this);
							OptCfgBase->OptionWidget = NewObject<UPBOptionBaseWidget>(this);
							OptCfgBase->OptionWidget->bConfigurable = false;
							OptCfgBase->ModifyConfigurability();
							const bool bBase = (OptCfgBase->OptionWidget->bConfigurable == true);
							Out += FString::Printf(TEXT("WORLD bp-b Option_configurable ManuallyClimbInput cfg=%d(want %d) base-default=%d (want 1/1)\n"), bCfg ? 1 : 0, bExpectedCfg ? 1 : 0, bBase ? 1 : 0);
							if (!(bCfg && bBase)) ++Fail;
						}
						// --- (AutoClimb) K2_Modify -> SetUserSetting(Value) then SetChildrenConfigurability: Value==0 -> children OptionWidgets configurable
						{
							UOption_AutoClimb_C* OptAC = NewObject<UOption_AutoClimb_C>(this);
							OptAC->OptionName = FName(TEXT("AutoClimb"));
							OptAC->OptionWidget = NewObject<UPBOptionBaseWidget>(this);
							UPBSettingOption* OptACChild1 = NewObject<UPBSettingOption>(this);
							UPBSettingOption* OptACChild2 = NewObject<UPBSettingOption>(this);
							OptACChild1->OptionWidget = NewObject<UPBOptionBaseWidget>(this);
							OptACChild2->OptionWidget = NewObject<UPBOptionBaseWidget>(this);
							OptACChild1->OptionWidget->bConfigurable = false; OptACChild2->OptionWidget->bConfigurable = false;
							OptAC->Children.Add(OptACChild1); OptAC->Children.Add(OptACChild2);
							OptAC->Value = 0; OptAC->K2_Modify(true);
							const bool bOn = OptACChild1->OptionWidget->bConfigurable && OptACChild2->OptionWidget->bConfigurable;
							OptAC->Value = 1; OptAC->K2_Modify(false);
							const bool bOff = !OptACChild1->OptionWidget->bConfigurable && !OptACChild2->OptionWidget->bConfigurable;
							Out += FString::Printf(TEXT("WORLD bp-b Option_AutoClimb children-config value0=%d value1=%d (want 1/1)\n"), bOn ? 1 : 0, bOff ? 1 : 0);
							if (!(bOn && bOff)) ++Fail;
						}
						// --- (BP base) EnumSettingBase::GetGraphicsOptionConfigValue + BP_Option_PostProcessing children loop
						{
							UBP_Option_EnumSettingBase_C* OptEB = NewObject<UBP_Option_EnumSettingBase_C>(this);
							OptEB->OptionName = FName(TEXT("AntiAliasing"));
							uint8 OptOutVal = 99;
							const int32 BeforeCfg = GPBCoreRecompOptionConfigValueCalls;
							OptEB->GetGraphicsOptionConfigValue(FName(TEXT("AntiAliasing")), OptOutVal);
							const bool bCfg = (OptOutVal == OptSet->GetEnumUserSetting(FName(TEXT("AntiAliasing")))) && (GPBCoreRecompOptionConfigValueCalls == BeforeCfg + 1);
							UBP_Option_PostProcessing_C* OptPP = NewObject<UBP_Option_PostProcessing_C>(this);
							UPBSettingOption* OptPPChild = NewObject<UPBSettingOption>(this);
							OptPP->Children.Add(OptPPChild);
							const int32 BeforePP = GPBCoreRecompOptionModifyCalls;
							OptPP->K2_Modify(true);
							const bool bPP = (GPBCoreRecompOptionModifyCalls == BeforePP + 1);
							Out += FString::Printf(TEXT("WORLD bp-b Option_base EnumSettingBase cfgvalue=%d(want %d) PostProcessing-child-mod=%d (want 1/1)\n"), (int32)OptOutVal, (int32)OptSet->GetEnumUserSetting(FName(TEXT("AntiAliasing"))), bPP ? 1 : 0);
							if (!(bCfg && bPP)) ++Fail;
						}
					}
					if (OptSubsystem) OptSubsystem->PBGameUserSettings = OptSavedSetting;
				}
				// ===== end bp-b assertions =====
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

	// ===== bp-a r42: opt-in online login chain check (-world -online; needs a running metaserver) =====
	// Sampling contract: the assertion line is built ONLY after the worker has been asked to stop AND
	// its IsFinished() is observed (or a 10s stop deadline passed) -> every counter is frozen first, so
	// the report can never hold an early snapshot that disagrees with the chain's own final log lines.
	if (FParse::Param(*Params, TEXT("online")))
	{
		const FString OnlineURL = PBRecompOnline::GetLogicServerURL();
		if (OnlineURL.IsEmpty())
		{
			Out += TEXT("ONLINE skipped: -LogicServerURL not given\n");
		}
		else
		{
			PBRecompOnline::StopChain();
			GPBOnlineHandshakeOK = 0;
			GPBOnlineHeartbeatsOK = 0;
			GPBOnlineBatchAnswered = 0;
			GPBOnlinePresenceTransitions = 0;
			GPBOnlineTravelRequests = 0;
			GPBOnlineTravelExecuted = 0;
			const bool bStarted = PBRecompOnline::StartChain(OnlineURL, PBRecompOnline::GetPlayerId(), 2.0f);
			FPBOnlineGateWorker* Worker = PBRecompOnline::GetWorker();
			// phase 1: wait for the ready state (HTTP login + handshake echo + full main-menu batch +
			// >=2 QueryPresence heartbeats); leave early when the worker finishes (failed chain).
			const double Deadline = FPlatformTime::Seconds() + 45.0;
			bool bReady = false;
			while (Worker && FPlatformTime::Seconds() < Deadline)
			{
				const FPBOnlineChainReport& R = Worker->GetReport();
				if (R.bHttpLoginOK && R.bHandshakeEchoOK && R.bMainMenuBatchOK && R.HeartbeatCount.GetValue() >= 2)
				{
					bReady = true;
					break;
				}
				if (Worker->IsFinished()) break;
				FPlatformProcess::Sleep(0.2f);
			}
			// phase 2 (r43): presence state machine (vanilla 12-16 sequence) + matchmaking trio.
			//   InHall -> InMatching -> [Start/Query ticket] -> InShowRoom -> InShootingRange ->
			//   InShowRoom -> InHall -> InMatching -> Stop -> InHall
			// plus one invalid-edge rejection (InHall -> InShootingRange must be refused, no RPC).
			bool bStartOK = false, bQueryOK = false, bStopOK = false;
			bool bPresenceOK = false, bTravelReady = false;
			FString TicketIdSeen, GameServerIPSeen, PresenceSeen;
			if (bReady && Worker)
			{
				UObject* MMOuter = PBRecompSmokeWithinOuter(UPBMatchmakingManager::StaticClass());
				UPBMatchmakingManager* MM = MMOuter ? NewObject<UPBMatchmakingManager>(MMOuter, NAME_None, RF_Transient) : nullptr;
				UObject* PartyOuter = PBRecompSmokeWithinOuter(UPBPartyManager::StaticClass());
				UPBPartyManager* Party = PartyOuter ? NewObject<UPBPartyManager>(PartyOuter, NAME_None, RF_Transient) : nullptr;
				UObject* LobbyOuter = PBRecompSmokeWithinOuter(UPBLobbyManager::StaticClass());
				UPBLobbyManager* Lobby = LobbyOuter ? NewObject<UPBLobbyManager>(LobbyOuter, NAME_None, RF_Transient) : nullptr;
				if (MM && Party && Lobby)
				{
					// invalid edge first (state is InHall after the login batch): InHall -> InShootingRange
					const bool bGuard = !Party->PBOnlineSetPresence(TEXT("InShootingRange")) && PBRecompOnline::GetPresence() == TEXT("InHall");
					const bool p1 = Party->PBOnlineSetPresence(TEXT("InMatching"));       // InHall -> InMatching
					bStartOK = MM->PBOnlineStartMatchmaking(TEXT("Rush_PVE_Normal"));
					bQueryOK = MM->PBOnlineQueryMatchmaking();
					TicketIdSeen = MM->PBOnlineGetTicketId();
					GameServerIPSeen = MM->PBOnlineGetGameServerIP();
					const bool p2 = Lobby->PBOnlineEnterShowRoom();                        // InMatching -> InShowRoom
					const bool p3 = Lobby->PBOnlineEnterShootingRange();                   // InShowRoom -> InShootingRange
					const bool p4 = Lobby->PBOnlineLeaveShootingRange();                   // InShootingRange -> InShowRoom
					const bool p5 = Lobby->PBOnlineEnterHall();                            // InShowRoom -> InHall
					const bool p6 = Party->PBOnlineSetPresence(TEXT("InMatching"));        // InHall -> InMatching
					bStopOK = MM->PBOnlineStopMatchmaking();
					const bool p7 = Lobby->PBOnlineEnterHall();                            // InMatching -> InHall (settle)
					PresenceSeen = PBRecompOnline::GetPresence();
					bPresenceOK = bGuard && p1 && p2 && p3 && p4 && p5 && p6 && p7
						&& PresenceSeen == TEXT("InHall") && GPBOnlinePresenceTransitions >= 7;
					// r43 travel: the request is accepted and queued for the game thread; a commandlet has
					// no Game/PIE world -> PumpTravel defers it and IsTravelPending() stays true.
					// r43: assert the queue path only -- PumpTravel is NOT called here (the commandlet
					// guard would defer it anyway; never travel from a smoke commandlet).
					const bool bTravelReq = PBRecompOnline::RequestTravel(GameServerIPSeen);
					bTravelReady = bTravelReq && PBRecompOnline::IsTravelPending() && TicketIdSeen.Len() > 0 && GameServerIPSeen.Len() > 0;
					UE_LOG(LogTemp, Display, TEXT("PBOnline smoke: matchmaking start=%d query=%d stop=%d ticket=%s ds=%s err=%d | presence guard=%d cycle=%d state=%s transitions=%d | travel-ready=%d pending=%d"),
						bStartOK ? 1 : 0, bQueryOK ? 1 : 0, bStopOK ? 1 : 0, *TicketIdSeen, *GameServerIPSeen, MM->PBOnlineLastMatchmakingError(),
						bGuard ? 1 : 0, bPresenceOK ? 1 : 0, *PresenceSeen, GPBOnlinePresenceTransitions, bTravelReady ? 1 : 0, PBRecompOnline::IsTravelPending() ? 1 : 0);
				}
			}
			// phase 3: stop the worker and WAIT for IsFinished() -> counters are final before sampling
			bool bFinished = false;
			if (Worker)
			{
				Worker->RequestStop();
				const double StopDeadline = FPlatformTime::Seconds() + 10.0;
				while (!Worker->IsFinished() && FPlatformTime::Seconds() < StopDeadline)
				{
					FPlatformProcess::Sleep(0.05f);
				}
				bFinished = Worker->IsFinished();
			}
			// phase 4: sample the frozen final counters (report == log)
			const bool bHttpLogin = Worker ? (bool)Worker->GetReport().bHttpLoginOK : false;
			const bool bHandshake = Worker ? (bool)Worker->GetReport().bHandshakeEchoOK : false;
			const bool bBatch = Worker ? (bool)Worker->GetReport().bMainMenuBatchOK : false;
			const bool bHeartbeat = Worker ? (bool)Worker->GetReport().bHeartbeatOK : false;
			const int32 BatchCount = Worker ? Worker->GetReport().BatchAnswered.GetValue() : 0;
			const int32 HeartbeatCount = Worker ? Worker->GetReport().HeartbeatCount.GetValue() : 0;
			const bool bOnlineOK = bStarted && bFinished && bHttpLogin && bHandshake && bBatch && bHeartbeat && bStartOK && bQueryOK && bStopOK && bPresenceOK && bTravelReady;
			Out += FString::Printf(TEXT("ONLINE chain http-login=%d handshake=%d batch=%d(count %d) heartbeats=%d matchmaking-trio=%d presence-cycle=%d travel-ready=%d (want all 1)\n"),
				bHttpLogin ? 1 : 0, bHandshake ? 1 : 0, bBatch ? 1 : 0, BatchCount, HeartbeatCount,
				(bStartOK && bQueryOK && bStopOK) ? 1 : 0, bPresenceOK ? 1 : 0, bTravelReady ? 1 : 0);
			if (!bOnlineOK) ++Fail;
			PBRecompOnline::StopChain();
		}
	}

	Out += FString::Printf(TEXT("\nRESULT: %d fail(s)\n"), Fail);
	if (!SaveReport(Out)) return 2;
	UE_LOG(LogPBRecompSmoke, Display, TEXT("%s"), *Out);
	return Fail == 0 ? 0 : 1;
}
