// PBRecompNativeRound34.cpp -- task-11 round34: compare4 + FVector getters (multi_read) + options family (4).
//
// Each entry cites the shipping RVA. PBGenerated.h round34 blocks (apply_r34_decls.py) hold the plain
// fields + method declarations; the fields mirror the native offsets noted below (the port layout is not
// offset compatible, so code always uses the named port fields).
#include "CoreMinimal.h"
#include "PBGenerated.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/GameUserSettings.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompNativeRound34, Log, All);

// option-chain helpers from PBRecompNativeOptions.cpp (generated from the binary FName->field chains)
extern uint8 PBRecompGetEnumSetting(UProjectBoundaryUserSettings* S, FName N);
extern void PBRecompSetBoolSetting(UProjectBoundaryUserSettings* S, FName N, bool V);

// ---------------- compare4 (APBCharacter) ----------------
// 0x17BB540: cmp byte[rcx+0x1240],2 (SurfaceCatchingStatus) && cmp byte[rcx+0x11e0],5 (CurrentCaughtData.CaughtObjectType == DestructibleMesh)
bool APBCharacter::IsCatchedDestructibleMesh()
{
	return (int32)SurfaceCatchingStatus == 2
		&& (int32)CurrentCaughtData.CaughtObjectType == (int32)ECatchedObjectType::DestructibleMesh;
}

// 0x17BB580: SurfaceCatchingStatus == 2 && (byte[0x11e0]-1)&0xfb == 0  -> CaughtObjectType is Static(1) or DestructibleMesh(5)
bool APBCharacter::IsCatchedStatic()
{
	const int32 T = (int32)CurrentCaughtData.CaughtObjectType;
	return (int32)SurfaceCatchingStatus == 2
		&& (T == (int32)ECatchedObjectType::Static || T == (int32)ECatchedObjectType::DestructibleMesh);
}

// 0x17BB5C0: SurfaceCatchingStatus == 2 && CaughtObjectType == Static(1)
bool APBCharacter::IsCatchedStaticMesh()
{
	return (int32)SurfaceCatchingStatus == 2
		&& (int32)CurrentCaughtData.CaughtObjectType == (int32)ECatchedObjectType::Static;
}

// 0x17BBA80: SurfaceCatchingStatus == 2 && CaughtObjectType == AnimProp(2)
bool APBCharacter::IsMoveRelatively()
{
	return (int32)SurfaceCatchingStatus == 2
		&& (int32)CurrentCaughtData.CaughtObjectType == (int32)ECatchedObjectType::AnimProp;
}

// ---------------- FVector getters (multi_read: movsd [r8] + mov [r8+8]) ----------------
// 0x17BA540: FVector at this+0xc04 (AnimSimulateMovementInput)
FVector APBCharacter::GetAnimSimulateMovementInput() const
{
	return AnimSimulateMovementInput;
}
// 0x17BA570: FVector at this+0xb50 (sdk_schema name GamepadRotateInput)
FVector APBCharacter::GetAxisInput() const
{
	return GamepadRotateInput;
}
// 0x17BA5A0: FVector at this+0xb5c (sdk_schema AxisInputToController)
FVector APBCharacter::GetAxisInputToController() const
{
	return AxisInputToController;
}
// 0x17BADC0: FVector at this+0xbf8 (MovementInput)
FVector APBCharacter::GetMovementInput() const
{
	return MovementInput;
}
// 0x17BB070: FVector at this+0xb0c (WallAttachPoint)
FVector APBCharacter::GetWallAttachPoint() const
{
	return WallAttachPoint;
}
// 0x17BB0A0: FVector at this+0xb24 (WallAttachRotation)
FVector APBCharacter::GetWallAttachRotation() const
{
	return WallAttachRotation;
}
// 0x1826F10: FVector at APBMarker+0x264
FVector APBMarker::GetLastLocation() const
{
	return LastLocation;
}
// 0x1872740: FVector at UPBSpringComponent+0x160
FVector UPBSpringComponent::GetPivotLocation() const
{
	return PivotLocation;
}
// 0x18874F0: FVector at APBWeapon+0x3b8
FVector APBWeapon::GetAimToAlignSocketOffset() const
{
	return AimToAlignSocketOffset;
}

// ---------------- options family ----------------
// 0x175FAF0: rdx=[this+0x68] (Parent); if (!rdx) return this; rax=[rdx+0x68]; while (rax) { rdx=rax; rax=[rax+0x68]; } return rdx;
UPBSettingOption* UPBSettingOption::GetRootParent()
{
	UPBSettingOption* Root = this;
	while (Root && Root->Parent)
	{
		Root = Root->Parent;
	}
	return Root;
}

// 0x189B2E0 -> 0x175C030: same 29-branch enum getter chain as UPBOptions::GetEnumOption (settings->field by FName).
uint8 UProjectBoundaryUserSettings::GetEnumUserSetting(FName OptionName)
{
	return PBRecompGetEnumSetting(this, OptionName);
}

// 0x189B420 -> 0x175F220: G = UGameUserSettings::GetGameUserSettings() [0x1432821A0]; if (!G) null;
// if (G->IsA(UProjectBoundaryUserSettings) [0x14189A410 = StaticClass]) return (UProjectBoundaryUserSettings*)G; else null.
// PORT ADAPTATION: this port's UProjectBoundaryUserSettings derives from UObject (not UGameUserSettings), so the
// engine singleton never IsA it; when the native cast fails fall back to UPBOptions->PBGameUserSettings (the live
// instance used by Get/SetFloatOption etc.) so recompiled option UI gets a usable object.
UProjectBoundaryUserSettings* UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings()
{
	if (GEngine)
	{
		if (UGameUserSettings* G = UGameUserSettings::GetGameUserSettings())
		{
			if (UProjectBoundaryUserSettings* P = Cast<UProjectBoundaryUserSettings>(G))
			{
				return P;
			}
		}
		if (UPBOptions* Opt = GEngine->GetEngineSubsystem<UPBOptions>())
		{
			if (!Opt->PBGameUserSettings)
			{
				// PORT ADAPTATION (round35): commandlet/world smoke has no engine UGameUserSettings instance;
				// lazily create the settings object that Get/Set*Option + Apply* read via Opt->PBGameUserSettings.
				Opt->PBGameUserSettings = NewObject<UProjectBoundaryUserSettings>(GetTransientPackage(), NAME_None, RF_Transient);
			}
			return Opt->PBGameUserSettings;
		}
	}
	return nullptr;
}

// 0x177CEA0 (thunk 0x17A83C0, bool arg via 0x1BADA00):
//   S = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings() [via 0x1432821A0+0x14189A410];
//   if (S) SetBool chain 0x177DAF0(S, this->OptionName@0x28, InValue);
//   then 0x174F230: Opt=EngineSubsystem<UPBOptions>(); 0x1692350(Opt, OptionName) -> per-option TMap@0x200 entry.
// BOUNDARY(round34): TMap<FName, ...> at UPBOptions+0x200 (per-option apply/notify) is not in the dumper schema and
// empty in the port -> the notify is a no-op (logged); the actual bool value write is restored.
void UPBBoolSettingOption::SetUserSetting(bool InValue)
{
	if (UProjectBoundaryUserSettings* S = UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings())
	{
		PBRecompSetBoolSetting(S, OptionName, InValue);
	}
	if (UPBOptions* Opt = GEngine ? GEngine->GetEngineSubsystem<UPBOptions>() : nullptr)
	{
		UE_LOG(LogPBRecompNativeRound34, Verbose, TEXT("UPBBoolSettingOption::SetUserSetting '%s'=%d (port boundary: per-option map@0x200 notify not modelled)"),
			*OptionName.ToString(), InValue ? 1 : 0);
	}
}

// ---- selftest (called from PBRecompSmokeCommandlet.cpp, -world) ----
bool PBRecompNativeRound34SelfTest(UWorld* W, FString& Out)
{
	int32 Tested = 0;
	int32 Failed = 0;
	auto Check = [&](const TCHAR* Name, bool bOK)
	{
		++Tested;
		if (!bOK)
		{
			++Failed;
			Out += FString::Printf(TEXT("FAIL native-round34 %s\n"), Name);
		}
	};

	// ---------- APBCharacter: compare4 + 6 FVector getters ----------
	if (APBCharacter* C = W ? W->SpawnActor<APBCharacter>() : nullptr)
	{
		// compare4 truth table
		C->CurrentCaughtData.CaughtObjectType = ECatchedObjectType::DestructibleMesh;
		C->SurfaceCatchingStatus = static_cast<ESurfaceCatchingStatus>(2);
		Check(TEXT("APBCharacter::IsCatchedDestructibleMesh"),
			C->IsCatchedDestructibleMesh() && C->IsCatchedStatic() && !C->IsCatchedStaticMesh() && !C->IsMoveRelatively());

		C->CurrentCaughtData.CaughtObjectType = ECatchedObjectType::Static;
		Check(TEXT("APBCharacter::IsCatchedStaticMesh"),
			C->IsCatchedStaticMesh() && C->IsCatchedStatic() && !C->IsCatchedDestructibleMesh() && !C->IsMoveRelatively());

		C->CurrentCaughtData.CaughtObjectType = ECatchedObjectType::AnimProp;
		Check(TEXT("APBCharacter::IsMoveRelatively"), C->IsMoveRelatively() && !C->IsCatchedStatic() && !C->IsCatchedStaticMesh());

		C->CurrentCaughtData.CaughtObjectType = ECatchedObjectType::PhysicsProp;
		Check(TEXT("APBCharacter::compare4 (PhysicsProp none)"),
			!C->IsCatchedDestructibleMesh() && !C->IsCatchedStatic() && !C->IsCatchedStaticMesh() && !C->IsMoveRelatively());

		C->CurrentCaughtData.CaughtObjectType = ECatchedObjectType::DestructibleMesh;
		C->SurfaceCatchingStatus = static_cast<ESurfaceCatchingStatus>(0);
		Check(TEXT("APBCharacter::compare4 (status gate)"),
			!C->IsCatchedDestructibleMesh() && !C->IsCatchedStatic() && !C->IsCatchedStaticMesh() && !C->IsMoveRelatively());

		// FVector getters (6 on APBCharacter)
		C->AnimSimulateMovementInput = FVector(1.f, 2.f, 3.f);
		C->GamepadRotateInput = FVector(4.f, 5.f, 6.f);
		C->AxisInputToController = FVector(7.f, 8.f, 9.f);
		C->MovementInput = FVector(-1.f, -2.f, -3.f);
		C->WallAttachPoint = FVector(0.5f, 1.5f, 2.5f);
		C->WallAttachRotation = FVector(10.f, 20.f, 30.f);
		Check(TEXT("APBCharacter::GetAnimSimulateMovementInput"), C->GetAnimSimulateMovementInput() == FVector(1.f, 2.f, 3.f));
		Check(TEXT("APBCharacter::GetAxisInput"), C->GetAxisInput() == FVector(4.f, 5.f, 6.f));
		Check(TEXT("APBCharacter::GetAxisInputToController"), C->GetAxisInputToController() == FVector(7.f, 8.f, 9.f));
		Check(TEXT("APBCharacter::GetMovementInput"), C->GetMovementInput() == FVector(-1.f, -2.f, -3.f));
		Check(TEXT("APBCharacter::GetWallAttachPoint"), C->GetWallAttachPoint() == FVector(0.5f, 1.5f, 2.5f));
		Check(TEXT("APBCharacter::GetWallAttachRotation"), C->GetWallAttachRotation() == FVector(10.f, 20.f, 30.f));
		C->Destroy();
	}
	else
	{
		Check(TEXT("APBCharacter spawn"), false);
	}

	// ---------- APBMarker::GetLastLocation ----------
	if (APBMarker* M = W ? W->SpawnActor<APBMarker>() : nullptr)
	{
		M->LastLocation = FVector(11.f, 12.f, 13.f);
		Check(TEXT("APBMarker::GetLastLocation"), M->GetLastLocation() == FVector(11.f, 12.f, 13.f));
		M->Destroy();
	}
	else
	{
		Check(TEXT("APBMarker spawn"), false);
	}

	// ---------- UPBSpringComponent::GetPivotLocation ----------
	if (UPBSpringComponent* SP = NewObject<UPBSpringComponent>(GetTransientPackage()))
	{
		SP->PivotLocation = FVector(21.f, 22.f, 23.f);
		Check(TEXT("UPBSpringComponent::GetPivotLocation"), SP->GetPivotLocation() == FVector(21.f, 22.f, 23.f));
	}
	else
	{
		Check(TEXT("UPBSpringComponent NewObject"), false);
	}

	// ---------- APBWeapon::GetAimToAlignSocketOffset ----------
	if (APBWeapon* WP = W ? W->SpawnActor<APBWeapon>() : nullptr)
	{
		WP->AimToAlignSocketOffset = FVector(31.f, 32.f, 33.f);
		Check(TEXT("APBWeapon::GetAimToAlignSocketOffset"), WP->GetAimToAlignSocketOffset() == FVector(31.f, 32.f, 33.f));
		WP->Destroy();
	}
	else
	{
		Check(TEXT("APBWeapon spawn"), false);
	}

	// ---------- UPBSettingOption::GetRootParent ----------
	{
		UPBSettingOption* Root = NewObject<UPBSettingOption>(GetTransientPackage());
		UPBSettingOption* Mid = NewObject<UPBSettingOption>(GetTransientPackage());
		UPBSettingOption* Leaf = NewObject<UPBSettingOption>(GetTransientPackage());
		Mid->Parent = Root;
		Leaf->Parent = Mid;
		Check(TEXT("UPBSettingOption::GetRootParent"),
			Leaf->GetRootParent() == Root && Mid->GetRootParent() == Root && Root->GetRootParent() == Root);
	}

	// ---------- UProjectBoundaryUserSettings::GetEnumUserSetting / GetProjectBoundaryUserSettings ----------
	UPBOptions* Opt = GEngine ? GEngine->GetEngineSubsystem<UPBOptions>() : nullptr;
	{
		UProjectBoundaryUserSettings* S = NewObject<UProjectBoundaryUserSettings>(GetTransientPackage());
		UProjectBoundaryUserSettings* SavedS = Opt ? Opt->PBGameUserSettings : nullptr;
		if (Opt) Opt->PBGameUserSettings = S;
		if (S)
		{
			S->AntiAliasing = 3;
			S->ShadowQuality = 2;
			Check(TEXT("UProjectBoundaryUserSettings::GetEnumUserSetting"),
				S->GetEnumUserSetting(FName(TEXT("AntiAliasing"))) == 3 && S->GetEnumUserSetting(FName(TEXT("ShadowQuality"))) == 2
				&& S->GetEnumUserSetting(FName(TEXT("Nope"))) == 0);
			Check(TEXT("UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings"),
				UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings() == S);

			// ---------- UPBBoolSettingOption::SetUserSetting ----------
			UPBBoolSettingOption* BO = NewObject<UPBBoolSettingOption>(GetTransientPackage());
			BO->OptionName = FName(TEXT("InvertY"));
			BO->SetUserSetting(true);
			const bool bTrue = S->InvertY;
			BO->SetUserSetting(false);
			Check(TEXT("UPBBoolSettingOption::SetUserSetting"), bTrue && !S->InvertY);
		}
		else
		{
			Check(TEXT("UProjectBoundaryUserSettings NewObject"), false);
		}
		if (Opt) Opt->PBGameUserSettings = SavedS;
	}

	Out += FString::Printf(TEXT("WORLD native-round34 batch tested=%d failed=%d (want failed 0)\n"), Tested, Failed);
	return Failed == 0;
}
