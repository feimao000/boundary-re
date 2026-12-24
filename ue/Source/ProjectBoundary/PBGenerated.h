#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GenericTeamAgentInterface.h"
#include "UObject/Object.h"
#include "UObject/WeakObjectPtr.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "Blueprint/UserWidget.h"
#include "Engine/DataAsset.h"
#include "Abilities/GameplayAbility.h"
#include "Abilities/GameplayAbilityTargetTypes.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimNotifies/AnimNotify_PlaySound.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimSequenceBase.h"
#include "BehaviorTree/BTService.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BehaviorTree/Tasks/BTTask_BlueprintBase.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraShakeBase.h"
#include "Camera/PlayerCameraManager.h"
#include "CommonActivatableWidget.h"
#include "CommonActivatableWidgetSwitcher.h"
#include "GameFramework/GameState.h"
#include "CommonButtonBase.h"
#include "CommonRichTextBlock.h"
#include "CommonUserWidget.h"
#include "Components/ArrowComponent.h"
#include "Components/AudioComponent.h"
#include "Components/Border.h"
#include "Components/BoxComponent.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CapsuleComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/HorizontalBox.h"
#include "Components/Image.h"
#include "Components/InputComponent.h"
#include "Components/MeshComponent.h"
#include "Components/NamedSlot.h"
#include "Components/Overlay.h"
#include "Components/PanelWidget.h"
#include "Components/PointLightComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/ProgressBar.h"
#include "Components/RichTextBlockDecorator.h"
#include "Components/SceneComponent.h"
#include "Components/ScrollBox.h"
#include "Components/ShapeComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/Widget.h"
#include "Components/WidgetComponent.h"
#include "Components/WidgetSwitcher.h"
#include "Components/WidgetSwitcherSlot.h"
#include "Containers/UnrealString.h"
#include "Curves/CurveFloat.h"
#include "Curves/CurveLinearColor.h"
#include "Curves/CurveVector.h"
#include "Engine/AssetManager.h"
#include "Engine/CompositeDataTable.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/EngineTypes.h"
#include "Engine/GameEngine.h"
#include "Engine/GameInstance.h"
#include "Engine/LevelStreaming.h"
#include "Engine/LevelStreamingDynamic.h"
#include "Engine/LocalPlayer.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StreamableRenderAsset.h"
#include "Engine/Texture.h"
#include "Engine/Texture2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/CheatManager.h"
#include "GameFramework/Controller.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/ForceFeedbackEffect.h"
#include "GameFramework/GameMode.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/GameUserSettings.h"
#include "GameFramework/HUD.h"
#include "GameFramework/Info.h"
#include "GameFramework/InputSettings.h"
#include "GameFramework/LocalMessage.h"
#include "GameFramework/OnlineReplStructs.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PhysicsVolume.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/SaveGame.h"
#include "GameFramework/SpectatorPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Volume.h"
#include "GameplayTagContainer.h"
#include "Internationalization/Text.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Materials/MaterialInstance.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialParameterCollection.h"
#include "Math/Box.h"
#include "Math/Color.h"
#include "Math/Rotator.h"
#include "Math/Transform.h"
#include "Math/Vector.h"
#include "Math/Vector2D.h"
#include "Misc/DateTime.h"
#include "Navigation/PathFollowingComponent.h"
#include "NiagaraSystem.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Serialization/Archive.h"
#include "Slate/SlateVectorArtData.h"
#include "Sound/SlateSound.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundBase.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundCue.h"
#include "Sound/SoundMix.h"
#include "Sound/SoundNode.h"
#include "Styling/SlateBrush.h"
#include "Styling/SlateColor.h"
#include "Styling/SlateTypes.h"
#include "Styling/SlateWidgetStyle.h"
#include "Styling/SlateWidgetStyleContainerBase.h"
#include "Subsystems/EngineSubsystem.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "Subsystems/WorldSubsystem.h"
#include "UObject/NameTypes.h"
#include "UObject/NoExportTypes.h"
#include "UObject/SoftObjectPath.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

// round40: includes for corrected base classes (assets-line base_mislabel_audit)
#include "AIController.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "CineCameraComponent.h"
#include "CommonGameViewportClient.h"
#include "Engine/TargetPoint.h"
#include "LobbyBeaconClient.h"
#include "LobbyBeaconHost.h"
#include "LobbyBeaconPlayerState.h"
#include "LobbyBeaconState.h"
#include "MatineeCameraShake.h"
#include "OnlineBeaconHost.h"
#include "OnlineSessionClient.h"
#include "ReplicationGraph.h"
#include "SignificanceManager.h"
#include "PBRecompGES.h"
#include "PBGenerated.generated.h"
UENUM()
enum class EAccelerationDir : uint8
{
	None = 0,
	Forward = 1,
	Backward = 2,
	Upward = 3,
	Downward = 4,
	Leftward = 5,
	Rightward = 6,
	MaxDirNum = 7,
	EAccelerationDir_MAX = 8,
};

UENUM()
enum class EAntiAliasingQuality : uint8
{
	None = 0,
	FXAA = 1,
	MSAA = 2,
	TAA = 3,
	EAntiAliasingQuality_MAX = 4,
};

UENUM()
enum class EAttachableTypes : uint8
{
	Base = 0,
	Radar = 1,
	GrenadeLauncher = 2,
	EMPLauncher = 3,
	MissileLauncher = 4,
	DecoyLauncher = 5,
	CraftLauncher = 6,
	RemoteRocketLauncher = 7,
	SmokeGrenadeLauncher = 8,
	SensorLauncher = 9,
	MineLauncher = 10,
	Types_MAX = 11,
	EAttachableTypes_MAX = 12,
};

UENUM()
enum class EBenchmarkResultState : uint8
{
	End = 0,
	Interrupted = 1,
	EBenchmarkResultState_MAX = 2,
};

UENUM()
enum class ECatchedObjectType : uint8
{
	None = 0,
	Static = 1,
	AnimProp = 2,
	PhysicsProp = 3,
	Character = 4,
	DestructibleMesh = 5,
	ECatchedObjectType_MAX = 6,
};

UENUM()
enum class EChallengeClassEnum : uint8
{
	Combat = 0,
	Operation = 1,
	Class = 2,
	Weapon = 3,
	Cover_ops = 4,
	EChallengeClassEnum_MAX = 5,
};

UENUM()
enum class EChallengeLogic : uint8
{
	NONE = 0,
	OR = 1,
	AND = 2,
	EChallengeLogic_MAX = 3,
};

UENUM()
enum class ECharacterStatus : uint8
{
	Idle = 0,
	SlowlyMoving = 1,
	Running = 2,
	Dash = 3,
	Braking = 4,
	Caught = 5,
	StatusMax = 6,
	ECharacterStatus_MAX = 7,
};

UENUM()
enum class EClassRepNodeMapping : uint8
{
	NotRouted = 0,
	RelevantAllConnections = 1,
	Spatialize_Static = 2,
	Spatialize_Dynamic = 3,
	Spatialize_Dormancy = 4,
	EClassRepNodeMapping_MAX = 5,
};

UENUM()
enum class EEMPEffectStatus : uint8
{
	Normal = 0,
	HUDDisabled = 1,
	HalfStagger = 2,
	FullStagger = 3,
	EMPStateMax = 4,
	EEMPEffectStatus_MAX = 5,
};

UENUM()
enum class EEMPStatus : uint8
{
	Standby = 0,
	SafeFlying = 1,
	ExplodableFlying = 2,
	OutOfRange = 3,
	Destroyed = 4,
	EMPStatusMAX = 5,
	EEMPStatus_MAX = 6,
};

UENUM()
enum class EEventLogicRelation : uint8
{
	NONE = 0,
	OR = 1,
	AND = 2,
	EEventLogicRelation_MAX = 3,
};

UENUM()
enum class EGrenadeStatus : uint8
{
	Standby = 0,
	SafeFlying = 1,
	ExplodableFlying = 2,
	OutOfRange = 3,
	Destroyed = 4,
	Status_MAX = 5,
	EGrenadeStatus_MAX = 6,
};

UENUM()
enum class EInputDevice : uint8
{
	Keyboard = 0,
	DualShock4 = 1,
	XboxController = 2,
	DualSense = 3,
	SwitchPro = 4,
	Max = 5,
};

UENUM()
enum class EModifyConfigMethod : uint8
{
	Replace = 0,
	Add = 1,
	Multiply = 2,
	EModifyConfigMethod_MAX = 3,
};

UENUM()
enum class EOnlineMode : uint8
{
	Offline = 0,
	LAN = 1,
	Online = 2,
	EOnlineMode_MAX = 3,
};

UENUM()
enum class EPBAIWeaponType : uint8
{
	FirstWeapon = 0,
	SecondWeapon = 1,
	EPBAIWeaponType_MAX = 2,
};

UENUM()
enum class EPBAcceptInvitationResult : uint8
{
	Succeeded = 0,
	PartyFull = 1,
	NoPermission = 2,
	Failed = 3,
	Max = 4,
};

UENUM()
enum class EPBActivityBaseInfoType : uint8
{
	None = 0,
	Notification = 1,
	NormalActivity = 2,
	Promotion = 3,
	EPBActivityBaseInfoType_MAX = 4,
};

UENUM()
enum class EPBActivityConfigType : uint8
{
	None = 0,
	Quest = 1,
	GameMode = 2,
	Login = 3,
	EPBActivityConfigType_MAX = 4,
};

UENUM()
enum class EPBActivityType : uint8
{
	None = 0,
	Normal = 1,
	Daily = 2,
	Progress = 3,
	DailyLogin = 4,
	CumulativeLogin = 5,
	LimitedTimeLogin = 6,
	EPBActivityType_MAX = 7,
};

UENUM()
enum class EPBActorItemType : uint8
{
	None = 0,
	Weapon = 1,
	MobilityModule = 2,
	Vehicle = 3,
	Radar = 4,
	Launcher = 5,
	Ammo = 6,
	Role = 7,
	EPBActorItemType_MAX = 8,
};

UENUM()
enum class EPBAdultVerifyStatus : uint8
{
	NotNeedVerify = 0,
	NeedVerify = 1,
	AdultVerify = 2,
	UnderageVerify = 3,
	Max = 4,
};

UENUM()
enum class EPBAimMethod : uint8
{
	Toggle = 0,
	Hold = 1,
	Auto = 2,
	EPBAimMethod_MAX = 3,
};

UENUM()
enum class EPBAirLockState : uint8
{
	EMPTY = 0,
	INCREASE = 1,
	RELEASE = 2,
	FULL = 3,
	EPBAirLockState_MAX = 4,
};

UENUM()
enum class EPBAllyIconState : uint8
{
	Self = 0,
	Default = 1,
	Marked = 2,
	Immobilized = 3,
	BeingRescued = 4,
	Death = 5,
	MAX = 6,
};

UENUM()
enum class EPBAnimLinkSlot : uint8
{
	Lefthand = 0,
	Righthand = 1,
	Bothhand = 2,
	EPBAnimLinkSlot_MAX = 3,
};

UENUM()
enum class EPBArmorBreakMode : uint8
{
	BreakDown = 0,
	Continuous = 1,
	Reboot = 2,
	EPBArmorBreakMode_MAX = 3,
};

UENUM()
enum class EPBArmorState : uint8
{
	Normal = 0,
	Reboot = 1,
	BreakDowm = 2,
	EPBArmorState_MAX = 3,
};

UENUM()
enum class EPBBTService_LookingSide : uint8
{
	Default = 0,
	Left = 1,
	Right = 2,
	EPBBTService_MAX = 3,
};

UENUM()
enum class EPBBodyPenetrationType : uint8
{
	F_Penetration = 0,
	H_Penetration = 1,
	No_Penetration = 2,
	EPBBodyPenetrationType_MAX = 3,
};

UENUM()
enum class EPBBotBackfillType : uint8
{
	None = 0,
	FillWholeTeam = 1,
	Fixed = 2,
	EPBBotBackfillType_MAX = 3,
};

UENUM()
enum class EPBBrakingMethod : uint8
{
	Toggle = 0,
	Hold = 1,
	EPBBrakingMethod_MAX = 2,
};

UENUM()
enum class EPBCameraComponentType : uint8
{
	FirstPersonCamera = 0,
	MatchEndingMVPCamera = 1,
	SpectatedCamera = 2,
	UnknownCamera = 3,
	EPBCameraComponentType_MAX = 4,
};

UENUM()
enum class EPBCamp : uint8
{
	Friend = 0,
	Enemy = 1,
	Neutral = 2,
	EPBCamp_MAX = 3,
};

UENUM()
enum class EPBCapturableZoneState : uint8
{
	NONE = 0,
	CAPTURING = 1,
	DEFFEND = 2,
	CONTESTED = 3,
	EPBCapturableZoneState_MAX = 4,
};

UENUM()
enum class EPBCarriedActorLifeStatusChangedReason : uint8
{
	Spawn_Normally = 0,
	Destroy_Normally = 1,
	Destroy_OutOfWorld = 2,
	EPBCarriedActorLifeStatusChangedReason_MAX = 3,
};

UENUM()
enum class EPBCarriedActorState : uint8
{
	Home = 0,
	Held = 1,
	Dropped = 2,
	Delivered = 3,
	EPBCarriedActorState_MAX = 4,
};

UENUM()
enum class EPBCharacterLifeStatus : uint8
{
	Alive = 0,
	KnockedDown = 1,
	Dead = 2,
	EPBCharacterLifeStatus_MAX = 3,
};

UENUM()
enum class EPBCharacterPropertyLevel : uint8
{
	Basic = 0,
	Medium = 1,
	High = 2,
	EPBCharacterPropertyLevel_MAX = 3,
};

UENUM()
enum class EPBCharacterSlotType : uint8
{
	None = 0,
	FirstWeapon = 1,
	SecondWeapon = 2,
	LeftPod = 3,
	RightPod = 4,
	MeleeWeapon = 5,
	Mobility = 6,
	EPBCharacterSlotType_MAX = 7,
};

UENUM()
enum class EPBCharacterSoundEffectType : uint8
{
	None = 0,
	HalfHealth_Breath = 1,
	HalfHealth_HeartBeat = 2,
	AirLeaking = 3,
	ZeroHealth = 4,
	BeHit = 5,
	Move_Normal = 6,
	Move_Fast = 7,
	IdleBreath = 8,
	Dash = 9,
	EMPWarning = 10,
	SystemRebooting = 11,
	ClimbAmb = 12,
	EPBCharacterSoundEffectType_MAX = 13,
};

UENUM()
enum class EPBChatRoomType : uint8
{
	Party = 0,
	MatchTeam = 1,
	MatchAll = 2,
	Max = 3,
};

UENUM()
enum class EPBCondition : uint8
{
	Equal = 0,
	Greater = 1,
	GreaterOrEqual = 2,
	Less = 3,
	LessOrEqual = 4,
	EPBCondition_MAX = 5,
};

UENUM()
enum class EPBCurrencyType : uint8
{
	SpaceCoin = 0,
	BoundaryCoin = 1,
	EPBCurrencyType_MAX = 2,
};

UENUM()
enum class EPBCustomizeLevel : uint8
{
	None = 0,
	Character = 1,
	CharacterSlot = 2,
	CharacterSkinClass = 3,
	Weapon = 4,
	WeaponSuit = 5,
	WeaponSlot = 6,
	WeaponPartSkinClass = 7,
	WeaponPartSpecialSkin = 8,
	EPBCustomizeLevel_MAX = 9,
};

UENUM()
enum class EPBDashState : uint8
{
	DashAcceleration = 0,
	DashConstant = 1,
	DashDeceleration = 2,
	DashFinish = 3,
	MaxNum = 4,
	EPBDashState_MAX = 5,
};

UENUM()
enum class EPBDragScrollType : uint8
{
	CantClickDrag = 0,
	LeftClickDrag = 1,
	RightClickDrag = 2,
	EPBDragScrollType_MAX = 3,
};

UENUM()
enum class EPBEMPType : uint8
{
	WeaknessEMP = 0,
	PowerfulEMP = 1,
	EPBEMPType_MAX = 2,
};

UENUM()
enum class EPBEndGameScrollType : uint8
{
	Start = 0,
	Center = 1,
	End = 2,
	None = 3,
	EPBEndGameScrollType_MAX = 4,
};

UENUM()
enum class EPBEnergyRecoveryMode : uint8
{
	NeverRecover = 0,
	RecoverAlways = 1,
	RecoverWithDelay = 2,
	EPBEnergyRecoveryMode_MAX = 3,
};

UENUM()
enum class EPBEnergySupplyType : uint8
{
	Fuel = 0,
	Air = 1,
	EPBEnergySupplyType_MAX = 2,
};

UENUM()
enum class EPBEquipErrorCode : uint8
{
	NoError = 0,
	HasEquipped = 1,
	IsLocked = 2,
	QuotaNotEnough = 3,
	UnknowError = 4,
	EPBEquipErrorCode_MAX = 5,
};

UENUM()
enum class EPBEventContext : uint8
{
	Client = 0,
	Server = 1,
	EPBEventContext_MAX = 2,
};

UENUM()
enum class EPBEventProgressUpdateWay : uint8
{
	None = 0,
	Override = 1,
	Overlying = 2,
	EPBEventProgressUpdateWay_MAX = 3,
};

UENUM()
enum class EPBEventType : uint8
{
	None = 0,
	LevelUp = 1,
	Login = 2,
	EPBEventType_MAX = 3,
};

UENUM()
enum class EPBFieldModSlotState : uint8
{
	Normal = 0,
	PreOrdering = 1,
	Max = 2,
};

UENUM()
enum class EPBFireModeDisplayType : uint8
{
	Manual = 0,
	Auto = 1,
	Burst = 2,
	Auto_Burst = 3,
	Metal_Storm = 4,
	Semi = 5,
	EPBFireModeDisplayType_MAX = 6,
};

UENUM()
enum class EPBFocusCause : uint8
{
	Mouse = 0,
	Navigation = 1,
	SetDirectly = 2,
	Cleared = 3,
	OtherWidgetLostFocus = 4,
	WindowActivate = 5,
	MAX = 6,
};

UENUM()
enum class EPBGameMode : uint8
{
	Base = 0,
	TeamDeathMatch = 1,
	FreeForAll = 2,
	RushMatch = 3,
	CaptureTheVehicle = 4,
	KOHMatch = 5,
	Elimination = 6,
	Domination = 7,
	Skirmish = 8,
	CSTM = 9,
	Menu = 10,
	TrainingLevel = 11,
	MaxGameModeNum = 12,
	EPBGameMode_MAX = 13,
};

UENUM()
enum class EPBGameResult : uint8
{
	Won = 0,
	Lost = 1,
	Draw = 2,
	Suspend = 3,
	None = 4,
	EPBGameResult_MAX = 5,
};

UENUM()
enum class EPBHandsState : uint8
{
	EmptyHand = 0,
	HoldShield = 1,
	Unarmed = 2,
	EnteringHoldShield = 3,
	ExitingHoldShield = 4,
	UndeployingWeapon = 5,
	DeployedWeapon = 6,
	DeployingWeapon = 7,
	UndeployingLauncherController = 8,
	DeployedLauncherController = 9,
	DeployingLauncherController = 10,
	DroppingWeapon = 11,
	DroppedWeapon = 12,
	GrabbingWeapon = 13,
	StartingReplenish = 14,
	Replenishing = 15,
	StoppingReplenish = 16,
	StartDoingMelee = 17,
	DoingHasTargetMelee = 18,
	DoingNoTargetMelee = 19,
	StartDoingDashMelee = 20,
	DoingHasTargetDashMelee = 21,
	DoingNoTargetDashMelee = 22,
	FixingAirTightness = 23,
	RescuingOther = 24,
	EPBHandsState_MAX = 25,
};

UENUM()
enum class EPBHeatComponentType : uint8
{
	None = 0,
	Weapon = 1,
	Mobility = 2,
	Defense = 3,
	Projectile = 4,
	MechanicalArm = 5,
	EPBHeatComponentType_MAX = 6,
};

UENUM()
enum class EPBHitFeedbackType : uint8
{
	None = 0,
	Stop = 1,
	Reverse = 2,
	EPBHitFeedbackType_MAX = 3,
};

UENUM()
enum class EPBHitZone : uint8
{
	Pelvis = 0,
	Head = 1,
	Face = 2,
	Body = 3,
	Chest = 4,
	Tripe = 5,
	Hip = 6,
	UpperArm = 7,
	ForeArm = 8,
	Hand = 9,
	Thigh = 10,
	Shank = 11,
	Foot = 12,
	Other = 13,
	MAX = 14,
};

UENUM()
enum class EPBHookStatus : uint8
{
	Ready = 0,
	Launching = 1,
	Locked = 2,
	Recycling = 3,
	EPBHookStatus_MAX = 4,
};

UENUM()
enum class EPBHostileIconState : uint8
{
	Marked = 0,
	ConstantlyRecognized = 1,
	Unrecognized = 2,
	Immobilized = 3,
	BeingRescued = 4,
	Death = 5,
	MAX = 6,
};

UENUM()
enum class EPBIndicatorStatus : uint8
{
	None = 0,
	InCircle = 1,
	OnScreenAndOutOfCircle = 2,
	OutOfScreen = 3,
	EPBIndicatorStatus_MAX = 4,
};

UENUM()
enum class EPBInteractState : uint8
{
	None = 0,
	Start = 1,
	Stop = 2,
	Finish = 3,
	EPBInteractState_MAX = 4,
};

UENUM()
enum class EPBInteractionEventType : uint8
{
	None = 0,
	CanPatchSuit = 1,
	PatchingSuit = 2,
	CanSupply = 3,
	Supplying = 4,
	CanPickUpWeapon = 5,
	PickingUpWeapon = 6,
	CanPickUpObject = 7,
	PickedUpObject = 8,
	PickingUpObject = 9,
	CanRescueTeammate = 10,
	RescuingTeammate = 11,
	BeingRescued = 12,
	CanRespawnSelf = 13,
	OpenAirLockHatch = 14,
	CloseAirLockHatch = 15,
	PressurizeAirLock = 16,
	DepressurizeAirLock = 17,
	AttachExpressTransit = 18,
	DetachExpressTransit = 19,
	ExpandThePlatform = 20,
	EPBInteractionEventType_MAX = 21,
};

UENUM()
enum class EPBInventoryFieldModStatus : uint8
{
	Normal = 0,
	PreOrdering = 1,
	Equipping = 2,
	Max = 3,
};

UENUM()
enum class EPBItemGradeType : uint8
{
	None = 0,
	White = 1,
	Green = 2,
	Blue = 3,
	Purple = 4,
	Pink = 5,
	Gold = 6,
	EPBItemGradeType_MAX = 7,
};

UENUM()
enum class EPBItemType : uint8
{
	None = 0,
	Character = 1,
	Weapon = 2,
	WeaponPart = 3,
	Pod = 4,
	Radar = 5,
	Mobility = 6,
	MeleeWeapon = 7,
	Role = 8,
	Vehicle = 9,
	SpaceSuit = 10,
	HeadAccessory = 11,
	ArmBadge = 12,
	WeaponPartSkin = 13,
	CrossHair = 14,
	WeaponOrnament = 15,
	WeaponSuit = 16,
	SkinPainting = 17,
	WeaponSuitePainting = 18,
	WeaponSlotPainting = 19,
	CharacterSuitePainting = 20,
	GameMode = 21,
	SoftCurrency = 22,
	HardCurrency = 23,
	StoreProduct = 24,
	Max = 25,
};

UENUM()
enum class EPBLauncherPosition : uint8
{
	None = 0,
	Left = 1,
	Right = 2,
	EPBLauncherPosition_MAX = 3,
};

UENUM()
enum class EPBLauncherState : uint8
{
	Standby = 0,
	Deploying = 1,
	Undeploying = 2,
	Ready = 3,
	Reloading = 4,
	Handup = 5,
	EPBLauncherState_MAX = 6,
};

UENUM()
enum class EPBLeaderAuthType : uint8
{
	KickOut = 0,
	Promote = 1,
	Max = 2,
};

UENUM()
enum class EPBLoginActivityRewardState : uint8
{
	None = 0,
	Receivable = 1,
	OutOfDate = 2,
	AvailableTomorrow = 3,
	Received = 4,
	EPBLoginActivityRewardState_MAX = 5,
};

UENUM()
enum class EPBLoginActivityType : uint8
{
	None = 0,
	Daily = 1,
	Cumulative = 2,
	LimitedTime = 3,
	EPBLoginActivityType_MAX = 4,
};

UENUM()
enum class EPBLoginState : uint8
{
	AutoLoginVerifying = 0,
	HackLogin = 1,
	InputAccountLoginVerifying = 2,
	AccountInput = 3,
	TooShortAccount = 4,
	IllegalAccount = 5,
	IllegalPassword = 6,
	PasswordError = 7,
	OnLimitedTime = 8,
	OnBanned = 9,
	OfficialOffline = 10,
	SteamServiceError = 11,
	SteamOffline = 12,
	PlayStationNotLoggedIn = 13,
	NeedPlayStationPlus = 14,
	Max = 15,
};

UENUM()
enum class EPBMarkReason : uint8
{
	MarkedByLocal = 0,
	MarkedBySight = 1,
	MarkedByWeaponFire = 2,
	MarkedByHeat = 3,
	EPBMarkReason_MAX = 4,
};

UENUM()
enum class EPBMarkableType : uint8
{
	Character = 0,
	Projectile = 1,
	InteractiveObj = 2,
	VitalObj = 3,
	Max = 4,
};

UENUM()
enum class EPBMarkedStatus : uint8
{
	SensorMark = 0,
	ReconMark = 1,
	VisionMark = 2,
	RadarMark = 3,
	EPBMarkedStatus_MAX = 4,
};

UENUM()
enum class EPBMatchPhase : uint8
{
	EnteringMap = 0,
	WaitingToJoin = 1,
	MatchIntro = 2,
	WaitingToStart_Round = 3,
	RoleSelection_Round = 4,
	CountdownToStart_Round = 5,
	InProgress_Round = 6,
	WaitingPostRound_Round = 7,
	ShowingMatchResult = 8,
	MatchEnding = 9,
	WaitingToEndGame = 10,
	EPBMatchPhase_MAX = 11,
};

UENUM()
enum class EPBMatchmakingState : uint8
{
	Pending = 0,
	CancelingMatchmaking = 1,
	FindingServer = 2,
	JoinSuccess = 3,
	EPBMatchmakingState_MAX = 4,
};

UENUM()
enum class EPBMatchmakingStatus : uint8
{
	None = 0,
	Start = 1,
	StartByLeader = 2,
	ConnectServerFailed = 3,
	StartSearching = 4,
	Complete = 5,
	StopByNetWorkRequestFailed = 6,
	StopByTimeout = 7,
	StopByException = 8,
	StopByMemberBanned = 9,
	StopByUnavailableServer = 10,
	StopByUnavailableGameMode = 11,
	StopByLeader = 12,
	StopBySelf = 13,
	EPBMatchmakingStatus_MAX = 14,
};

UENUM()
enum class EPBMeleeCheckResult : uint8
{
	NoTarget = 0,
	CloseRange = 1,
	BackExecute = 2,
	NeedToDash = 3,
	MAX = 4,
};

UENUM()
enum class EPBMemberStatus : uint8
{
	InSquad = 0,
	Unmanned = 1,
	EPBMemberStatus_MAX = 2,
};

UENUM()
enum class EPBMessageLocation : uint8
{
	Top = 0,
	Bottom = 1,
	Center = 2,
	EPBMessageLocation_MAX = 3,
};

UENUM()
enum class EPBMobilityModule : uint8
{
	NONE = 0,
	BRAKING = 1,
	CATCHING = 2,
	DASH = 3,
	OVERBOOST = 4,
	EPBMobilityModule_MAX = 5,
};

UENUM()
enum class EPBModifyDataMethod_Float : uint8
{
	None = 0,
	Replace = 1,
	Add = 2,
	Multiply = 3,
	EPBModifyDataMethod_MAX = 4,
};

UENUM()
enum class EPBModifyDataMethod_General : uint8
{
	None = 0,
	Replace = 1,
	EPBModifyDataMethod_MAX = 2,
};

UENUM()
enum class EPBModifyDataMethod_Map : uint8
{
	None = 0,
	Replace = 1,
	Append = 2,
	EPBModifyDataMethod_MAX = 3,
};

UENUM()
enum class EPBOnlineState : uint8
{
	Offline = 0,
	PlatformOnline = 1,
	PlatformAway = 2,
	GameOnline = 3,
	Max = 4,
};

UENUM()
enum class EPBOptionsPart : uint8
{
	SettingPart_KeyboardAndMouse = 0,
	SettingPart_Controller = 1,
	SettingPart_Audio = 2,
	SettingPart_Gameplay = 3,
	SettingPart_Graphic = 4,
	SettingPart_MAX = 5,
};

UENUM()
enum class EPBOptionsTypes : uint8
{
	None = 0,
	BoolType = 1,
	IntType = 2,
	FloatType = 3,
	EnumType = 4,
	KeyBind = 5,
	OptionGroup = 6,
	EPBOptionsTypes_MAX = 7,
};

UENUM()
enum class EPBPartSlotType : uint8
{
	UnexistedSlot = 0,
	Muzzle = 1,
	Barrel = 2,
	HandGuard = 3,
	Receiver_Upper = 4,
	Grip = 5,
	Sight_Optical = 6,
	Pointer = 7,
	Sight_Iron = 8,
	AmmoStorageDevice = 9,
	Stock = 10,
	SlotTypeMax = 11,
	ReceiverMain = 12,
	Max = 13,
};

UENUM()
enum class EPBPiercingZone : uint8
{
	None = 0,
	Face = 1,
	Head = 2,
	Chest = 3,
	Tripe = 4,
	Hip = 5,
	UpperArm = 6,
	UpperArmAndChest = 7,
	ForeArm = 8,
	ForeArmAndChest = 9,
	ForeArmAndTripe = 10,
	ForeArmAndHead = 11,
	ForeArmAndFace = 12,
	Hand = 13,
	HandAndChest = 14,
	HandAndTripe = 15,
	HandAndHead = 16,
	HandAndFace = 17,
	Thigh = 18,
	Shank = 19,
	ShankAndThigh = 20,
	Foot = 21,
	FootAndShank = 22,
	FootAndThigh = 23,
	EPBPiercingZone_MAX = 24,
};

UENUM()
enum class EPBPlayListType : uint8
{
	None = 0,
	Overview = 1,
	PVP = 2,
	PVE = 3,
	EPBPlayListType_MAX = 4,
};

UENUM()
enum class EPBPlayerLifeStatus : uint8
{
	Standby = 0,
	Alive = 1,
	HitDown = 2,
	Death = 3,
	EPBPlayerLifeStatus_MAX = 4,
};

UENUM()
enum class EPBPlayerStatus : uint8
{
	InHall = 0,
	InShootingRange = 1,
	InParty = 2,
	InMatching = 3,
	InMatch = 4,
	InShowRoom = 5,
	InTutorial = 6,
	InBenchmark = 7,
	Max = 99,
};

UENUM()
enum class EPBPlayerlistSortBy : uint8
{
	Score = 0,
	Kill = 1,
	Death = 2,
	Assist = 3,
	Ping = 4,
	EPBPlayerlistSortBy_MAX = 5,
};

UENUM()
enum class EPBPoolTag : uint8
{
	DAILYFIX = 0,
	CHARACTERKILL = 1,
	CHARACTERDAMAGE = 2,
	WEAPONKILL = 3,
	WEAPONDAMAGE = 4,
	PODKILL = 5,
	PODDAMAGE = 6,
	MELEEKILL = 7,
	EPBPoolTag_MAX = 8,
};

UENUM()
enum class EPBProductPoolType : uint8
{
	Armory = 0,
	CollectionGrade = 1,
	CustomMain = 2,
	CustomEdge = 3,
	ProGrade = 4,
	EPBProductPoolType_MAX = 5,
};

UENUM()
enum class EPBProgressionBlockType : uint8
{
	None = 0,
	Root = 1,
	Trunk = 2,
	Leaf = 3,
	Branch = 4,
	EPBProgressionBlockType_MAX = 5,
};

UENUM()
enum class EPBProgressionNodeType : uint8
{
	Others = 0,
	Root = 1,
	Level = 2,
	EPBProgressionNodeType_MAX = 3,
};

UENUM()
enum class EPBProgressionOperatorCardStatus : uint8
{
	InProgress = 0,
	MaxLevel = 1,
	EPBProgressionOperatorCardStatus_MAX = 2,
};

UENUM()
enum class EPBProgressionRewardItemStatus : uint8
{
	Locked = 0,
	InProgress = 1,
	Acquired = 2,
	EPBProgressionRewardItemStatus_MAX = 3,
};

UENUM()
enum class EPBProgressionRewardStatus : uint8
{
	Locked = 0,
	InProgress = 1,
	Completed = 2,
	EPBProgressionRewardStatus_MAX = 3,
};

UENUM()
enum class EPBProgressionTreeBranchType : uint8
{
	HorizontalLine = 0,
	VerticalLine = 1,
	TLine = 2,
	UpRightLine = 3,
	DownRightLine = 4,
	Arrow = 5,
	EPBProgressionTreeBranchType_MAX = 6,
};

UENUM()
enum class EPBProgressionType : uint8
{
	None = 0,
	PlayerLevel = 1,
	CharacterLevel = 2,
	WeaponMaster = 3,
	WeaponMain = 4,
	WeaponChallenge = 5,
	EPBProgressionType_MAX = 6,
};

UENUM()
enum class EPBProgressionWeaponItemStatus : uint8
{
	Locked = 0,
	Unlocked = 1,
	EPBProgressionWeaponItemStatus_MAX = 2,
};

UENUM()
enum class EPBQueryPreOrderResult : uint8
{
	CanPreOrder = 0,
	Locking = 1,
	LackOfQuota = 2,
	PreOrderInOtherSlot = 3,
	CantUnloadInventory = 4,
	Max = 5,
};

UENUM()
enum class EPBQuestModule : uint8
{
	Undefined = 0,
	Progression = 1,
	Achievement = 2,
	Task = 3,
	Activity = 4,
	EPBQuestModule_MAX = 5,
};

UENUM()
enum class EPBQuestModuleState : uint8
{
	Unstarted = 0,
	Inprogress = 1,
	Completed = 2,
	EPBQuestModuleState_MAX = 3,
};

UENUM()
enum class EPBQuestType : uint8
{
	None = 0,
	Character = 1,
	Weapon = 2,
	Attack = 3,
	GameMode = 4,
	EPBQuestType_MAX = 5,
};

UENUM()
enum class EPBRayProjectileTypes : uint8
{
	Tracer = 0,
	Ball = 1,
	AP = 2,
	HE = 3,
	EPBRayProjectileTypes_MAX = 4,
};

UENUM()
enum class EPBRealNameVerifyState : uint8
{
	ShowAntiAddiction = 0,
	RealNameInput = 1,
	RealNameVerifying = 2,
	RealNameVerifyFail = 3,
	RealNameVerifySuccessAdult = 4,
	RealNameVerifySuccessMinor = 5,
	RealNameFormatInvaild = 6,
	CreditIDFormatInvaild = 7,
	LoginTimeMinorIllegal = 8,
	TimeOut = 9,
	UnknownCode = 10,
	Max = 11,
};

UENUM()
enum class EPBRole : uint8
{
	Assualt = 0,
	Recon = 1,
	Medic = 2,
	Assassin = 3,
	Tank = 4,
	Sniper = 5,
	MAX = 6,
};

UENUM()
enum class EPBRoleName : uint8
{
	None = 0,
	Vodka = 1,
	Probe = 2,
	Leeway = 3,
	Shielder = 4,
	Spiker = 5,
	Fixer = 6,
	EPBRoleName_MAX = 7,
};

UENUM()
enum class EPBRunMethod : uint8
{
	Toggle = 0,
	Hold = 1,
	EPBRunMethod_MAX = 2,
};

UENUM()
enum class EPBSearchLimitReason : uint8
{
	CanSearchButCheckTeamNum = 0,
	OnlyTeamLeaderCanSearch = 1,
	NowIsSearching = 2,
	EPBSearchLimitReason_MAX = 3,
};

UENUM()
enum class EPBSendInvitationResult : uint8
{
	Succeeded = 0,
	InvitePending = 1,
	AlreadyInParty = 2,
	PartyFull = 3,
	Failed = 4,
	Max = 5,
};

UENUM()
enum class EPBShowRoomCameraLookAtType : uint8
{
	KeepCameraRotation = 0,
	KeepCameraLocation = 1,
	EPBShowRoomCameraLookAtType_MAX = 2,
};

UENUM()
enum class EPBSkinClass : uint8
{
	None = 0,
	Skin = 1,
	Paint = 2,
	Ornaments = 3,
	SpecialSlot = 4,
	SkinPainting = 5,
	EPBSkinClass_MAX = 6,
};

UENUM()
enum class EPBSkinMeshRule : uint8
{
	None = 0,
	Replace = 1,
	Add = 2,
	EPBSkinMeshRule_MAX = 3,
};

UENUM()
enum class EPBSocialType : uint8
{
	Invite = 0,
	Career = 1,
	KickOut = 2,
	Promote = 3,
	Report = 4,
	Max = 5,
};

UENUM()
enum class EPBSortMethodType : uint8
{
	MySelfFirstAndIncreasing = 0,
	MySelfFirstAndDescending = 1,
	OnlyIncreasing = 2,
	OnlyDescending = 3,
	NotSorted = 4,
	EPBSortMethodType_MAX = 5,
};

UENUM()
enum class EPBSoundEventType : uint8
{
	None = 0,
	Commander = 1,
	Suit = 2,
	Self = 3,
	Teammate = 4,
	EPBSoundEventType_MAX = 5,
};

UENUM()
enum class EPBSoundType : uint8
{
	None = 0,
	Master = 1,
	Music = 2,
	Dialog = 3,
	Effect = 4,
	EPBSoundType_MAX = 5,
};

UENUM()
enum class EPBSpectatingMode : uint8
{
	LongShot = 0,
	Normal = 1,
	Indoor = 2,
	Max = 3,
};

UENUM()
enum class EPBSquadType : uint8
{
	MyJointSquad = 0,
	OtherJointSquad = 1,
	NotJointSquad = 2,
	EPBSquadType_MAX = 3,
};

UENUM()
enum class EPBStateInHookUsing : uint8
{
	Normal = 0,
	PrepareToRaiseHand = 1,
	RaiseHandAndStraight = 2,
	RaiseHandAndBeSnapped = 3,
	RaiseHandAndBend = 4,
	EPBStateInHookUsing_MAX = 5,
};

UENUM()
enum class EPBStickLayout : uint8
{
	Default = 0,
	Southpaw = 1,
	Legacy = 2,
	LegacySouthpaw = 3,
	EPBStickLayout_MAX = 4,
};

UENUM()
enum class EPBStoreResponse : uint8
{
	Ok = 0,
	StoreNotFound = 1,
	StoreProductNotFound = 2,
	StoreAlreadyOwnedProduct = 3,
	StoreUnsupportedPaymentMethod = 4,
	StorePurchaseFailedWithNotEnoughCurrency = 5,
	StorePurchaseFailedWithUnlockAssetFailed = 6,
	NetError = 7,
	EPBStoreResponse_MAX = 8,
};

UENUM()
enum class EPBTeam : int8
{
	SolarSysDefences = 0,
	StarExiles = 1,
	TeamNumber = 2,
	Invalid = -1,
	EPBTeam_MAX = 3,
};

UENUM()
enum class EPBTeamMemberState : uint8
{
	Default = 0,
	Marked = 1,
	ConstantlyRecognized = 2,
	Immobilized = 3,
	BeingRescued = 4,
	Death = 5,
	MAX = 6,
};

UENUM()
enum class EPBTeamSelectType : uint8
{
	AllPlayers = 0,
	MyTeam = 1,
	EnemyTeam = 2,
	SpecifyTeam = 3,
	EPBTeamSelectType_MAX = 4,
};

UENUM()
enum class EPBTransformCompType : uint8
{
	Location = 0,
	Rotation = 1,
	LocationAndRotation = 2,
	EPBTransformCompType_MAX = 3,
};

UENUM()
enum class EPBTransformState : uint8
{
	AtStart = 0,
	AtEnd = 1,
	Forward = 2,
	Reverse = 3,
	EPBTransformState_MAX = 4,
};

UENUM()
enum class EPBTreeNodeType : uint8
{
	Root = 0,
	Page = 1,
	Button = 2,
	Interactive = 3,
	Max = 4,
};

UENUM()
enum class EPBVoiceChannel : uint8
{
	SquadChannel = 0,
	MatchTeamChannel = 1,
	EPBVoiceChannel_MAX = 2,
};

UENUM()
enum class EPBWeaponMountedStatus : uint8
{
	Deactivated = 0,
	Deploying = 1,
	Activated = 2,
	Undeploying = 3,
	EPBWeaponMountedStatus_MAX = 4,
};

UENUM()
enum class EPBWeaponState : uint8
{
	Idle = 0,
	Prefire = 1,
	Firing = 2,
	PostFire = 3,
	Equipping = 4,
	Unequipping = 5,
	TacticalReload = 6,
	PreReload = 7,
	PreEmptyReload = 8,
	Reloading = 9,
	EmptyReload = 10,
	PostReload = 11,
	PostEmptyReload = 12,
	Melee = 13,
	HoldOpen = 14,
	Refilling = 15,
	WeaponStateMax = 16,
	EPBWeaponState_MAX = 17,
};

UENUM()
enum class EPBWeaponSubType : uint8
{
	None = 0,
	AR = 1,
	SMG = 2,
	MG = 3,
	SR = 4,
	HG = 5,
	SG = 6,
	DMR = 7,
	EPBWeaponSubType_MAX = 8,
};

UENUM()
enum class EPBZoneStatus : uint8
{
	CAPTURE = 0,
	CAPTURING = 1,
	LOSING = 2,
	DEFFEND = 3,
	CONTESTED = 4,
	CAPTURED = 5,
	BEINGCAPTURED = 6,
	INVALID = 7,
	EPBZoneStatus_MAX = 8,
};

UENUM()
enum class EPrivilegeResults : uint8
{
	Local = 0,
	RequiredPatchAvailable = 1,
	RequiredSystemUpdate = 2,
	AgeRestrictionFailure = 3,
	UserNotFound = 4,
	UserNotLoggedIn = 5,
	GenericFailure = 6,
	AccountTypeFailure = 7,
	NetworkError = 8,
	UnknowError = 9,
	EPrivilegeResults_MAX = 10,
};

UENUM()
enum class EProjectileTypes : uint8
{
	Base = 0,
	Bullet = 1,
	Grenade = 2,
	EMP = 3,
	Missile = 4,
	RemoteRocket = 5,
	SmokeGrenade = 6,
	Sensor = 7,
	Mine = 8,
	SnapshotGrenade = 9,
	TrapGrenade = 10,
	Types_MAX = 11,
	EProjectileTypes_MAX = 12,
};

UENUM()
enum class ERecoilCenterType : uint8
{
	Normal = 0,
	CenterAnyway = 1,
	NeverCenter = 2,
	ERecoilCenterType_MAX = 3,
};

UENUM()
enum class EReloadType : uint8
{
	OneMagazing = 0,
	OneBullet = 1,
	EReloadType_MAX = 2,
};

UENUM()
enum class EShowRoomEquipmentMarkState : uint8
{
	None = 0,
	Primary = 1,
	Secondary = 2,
	LeftPylon = 3,
	RightPylon = 4,
	Locked = 5,
	Max = 6,
};

UENUM()
enum class ESmokeObscuringState : uint8
{
	Shaping = 0,
	Obscuring = 1,
	Fading = 2,
	MAX = 3,
};

UENUM()
enum class ESurfaceCatchingMode : uint8
{
	Disabled = 0,
	VisibleObject = 1,
	ESurfaceCatchingMode_MAX = 2,
};

UENUM()
enum class ESurfaceCatchingStatus : uint8
{
	Detached = 0,
	SnappingToTarget = 1,
	Catched = 2,
	ESurfaceCatchingStatus_MAX = 3,
};

UENUM()
enum class ETeamMessageType : uint8
{
	None = 0,
	BeKicked = 1,
	InviteSuccess = 2,
	FailToSendInvite = 3,
	Refuseinvite = 4,
	NewTeamMember = 5,
	JoinTeam = 6,
	LeaveTeam = 7,
	ChangeLeader = 8,
	SomeoneLeave = 9,
	InviteTimeout = 10,
	Disband = 11,
	ETeamMessageType_MAX = 12,
};

UENUM()
enum class ETouchWallState : uint8
{
	HighReady = 0,
	CloseQuarter = 1,
	CloseQuarterAiming = 2,
	ETouchWallState_MAX = 3,
};

UENUM()
enum class ETriggerCountTypeInCareerData : uint8
{
	None = 0,
	MatchCount = 1,
	KillCount = 2,
	FullLevelCharacterCount = 3,
	ETriggerCountTypeInCareerData_MAX = 4,
};

UENUM()
enum class ETriggerCountTypeInMatchEnd : uint8
{
	None = 0,
	MatchCount = 1,
	KillCount = 2,
	FullLevelCharacterCount = 3,
	ETriggerCountTypeInMatchEnd_MAX = 4,
};

UENUM()
enum class EVoiceChatRecordMode : uint8
{
	PushToTalk = 0,
	Open = 1,
	Disable = 2,
	EVoiceChatRecordMode_MAX = 3,
};

UENUM()
enum class EVoloumeSizeTypeEnum : uint8
{
	Medium = 0,
	Big = 1,
	Huge = 2,
	VoloumeSizeTypeEnum_MAX = 3,
};

UENUM()
enum class EWaveType : uint8
{
	Random = 0,
	SimpleHarmonicVibration = 1,
	MAX = 2,
};

UENUM()
enum class EWidgetContainerType : uint8
{
	HUD = 0,
	Menu = 1,
	InGameMenu = 2,
	Notify = 3,
	Dialog = 4,
	Loading = 5,
	NUM = 6,
	EWidgetContainerType_MAX = 7,
};

USTRUCT()
struct FGESEventParam
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FHitTag
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBDetonatorConfig_Replace
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FWeaponState
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	uint8 bReloadSkippable;   // round44: native FWeaponState entry +0x71 bit0 (GetReloadSkippable 0x15F2B60 reads it on the Reloading=9 entry); field name absent from dumper schema (struct was empty)
};

USTRUCT()
struct FollowAnimPropRotation
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FlagRecordInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 FlagID;
	UPROPERTY(EditAnywhere)
	APlayerState* Holder;
};

USTRUCT()
struct FPBEventAfterMatchInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool MVP;
	UPROPERTY(EditAnywhere)
	int32 WinCount;
	UPROPERTY(EditAnywhere)
	int32 MatchCount;
	UPROPERTY(EditAnywhere)
	int32 KillCount;
	UPROPERTY(EditAnywhere)
	int32 KillCountInMatch;
	UPROPERTY(EditAnywhere)
	EPBGameResult Result;
	UPROPERTY(EditAnywhere)
	FString GameMode;
	UPROPERTY(EditAnywhere)
	TMap<FName, int32> Medals;
	UPROPERTY(EditAnywhere)
	TMap<FName, int32> CharactersLevel;
	UPROPERTY(EditAnywhere)
	int32 PlayerLevel;
};

USTRUCT()
struct FPBValueModifyData_Map
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBModifyDataMethod_Map Method;
};

USTRUCT()
struct FPBValueModifyData_Map_HitZoneDamageModifier : public FPBValueModifyData_Map
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBHitZone, float> NewValue;
};

USTRUCT()
struct FPBValueModifyData_Class
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> NewValue;
	UPROPERTY(EditAnywhere)
	EPBModifyDataMethod_General Method;
};

USTRUCT()
struct FPBValueModifyData_Float
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float NewValue;
	UPROPERTY(EditAnywhere)
	EPBModifyDataMethod_Float Method;
};

USTRUCT()
struct FPBRayProejctileModifyData_NormalDamage
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Map_HitZoneDamageModifier HitZoneDamageModifierMap;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Class DamageType;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Float HitDamage;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Float ArmorDamage;
};

USTRUCT()
struct FPBGameSavedNotificationData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FString> NotificationArray;
};

USTRUCT()
struct FPBAssignedVoiceJoinChannelInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBVoiceChannel JoinChannel;
	UPROPERTY(EditAnywhere)
	FString AssignedChannelName;
	UPROPERTY(EditAnywhere)
	FString JoinChannelCredentials;
};

USTRUCT()
struct FWeaponAnim
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UAnimMontage* Pawn1P;
	UPROPERTY(EditAnywhere)
	UAnimMontage* Pawn3P;
	UPROPERTY(EditAnywhere)
	UAnimMontage* Weapon1P;
	UPROPERTY(EditAnywhere)
	UAnimMontage* Weapon3P;
};

USTRUCT()
struct FPBQuestEventInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName EventID;
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	int32 Requirement;
	UPROPERTY(EditAnywhere)
	int32 CompletedCount;
};

USTRUCT()
struct FPBAIDetectEnemyFilter
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIgnoreObstacle;
	UPROPERTY(EditAnywhere)
	float DetectableDistance;
};

USTRUCT()
struct FPBDataStaticsInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FString, int64> DataStaticsInfo;
};

USTRUCT()
struct FAirTightnessConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MaxAirTightness;
	UPROPERTY(EditAnywhere)
	float AirTightnessRecoverPerSecond;
	UPROPERTY(EditAnywhere)
	float AirTightnessRecoveryRateScale;
	UPROPERTY(EditAnywhere)
	float AirTightnessLeakingRateScale;
	UPROPERTY(EditAnywhere)
	float AirTightnessRecoveryDelay;
};

USTRUCT()
struct FPBPlaylistItemData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText BigTitle;
	UPROPERTY(EditAnywhere)
	FText BigDescription;
	UPROPERTY(EditAnywhere)
	FText Title;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	FText SecondaryDescription;
	UPROPERTY(EditAnywhere)
	UTexture2D* PlotImage;
	UPROPERTY(EditAnywhere)
	UTexture2D* LargePlotImage;
	UPROPERTY(EditAnywhere)
	TArray<FString> GameModes;
	UPROPERTY(EditAnywhere)
	bool bHasFilter;
	UPROPERTY(EditAnywhere)
	bool bIsLive;
	UPROPERTY(EditAnywhere)
	int32 Priority;
	UPROPERTY(EditAnywhere)
	FName ItemName;
	UPROPERTY(EditAnywhere)
	int64 StartTimestamp;
	UPROPERTY(EditAnywhere)
	int64 EndTimestamp;
};

USTRUCT()
struct FLocationAndRotation
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector Location;
	UPROPERTY(EditAnywhere)
	FRotator Rotation;
};

USTRUCT()
struct FWaveConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EWaveType Type;
	UPROPERTY(EditAnywhere)
	FLocationAndRotation LocationAndRotation;
	UPROPERTY(EditAnywhere)
	FVector Rate;
};

USTRUCT()
struct FShakeConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, FWaveConfig> CharStatusMap;
};

USTRUCT()
struct FPBRoundResult
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 RoundWinnerTeamID;
	UPROPERTY(EditAnywhere)
	TArray<int32> TeamRoundScores;
	UPROPERTY(EditAnywhere)
	bool bFinalRound;
};

USTRUCT()
struct FPBEventBaseRow : public FPBTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	FText Description;
};

USTRUCT()
struct FSpreadCurveAndScaler
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UCurveFloat* Curve;
	UPROPERTY(EditAnywhere)
	float Scaler;
};

USTRUCT(BlueprintType)
struct FPBEventAttackDetailInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Damage;
	UPROPERTY(EditAnywhere)
	EPBHitZone HitZone;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> DamageType;
	UPROPERTY(EditAnywhere)
	float Distance;
	UPROPERTY(EditAnywhere)
	AController* InstigatorController;
	UPROPERTY(EditAnywhere)
	APlayerState* InstigatorPlayerState;
	UPROPERTY(EditAnywhere)
	AActor* DamageCauser;
	UPROPERTY(EditAnywhere)
	AController* VictimController;
	UPROPERTY(EditAnywhere)
	APlayerState* VictimPlayerState;
	UPROPERTY(EditAnywhere)
	UObject* VictimObject;
};

USTRUCT()
struct FRewindCharInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector position;
	UPROPERTY(EditAnywhere)
	FRotator Rotation;
};

USTRUCT()
struct FPBRewardItem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ItemId;
	UPROPERTY(EditAnywhere)
	int32 Amount;
};

USTRUCT()
struct FPBLimitedTimeLoginActivityInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString ID;
	UPROPERTY(EditAnywhere)
	TArray<FPBRewardItem> RewardArray;
	UPROPERTY(EditAnywhere)
	bool bUpdated;
	UPROPERTY(EditAnywhere)
	bool bDone;
};

USTRUCT()
struct FPBMatchResult
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 MatchWinnerTeamID;
	UPROPERTY(EditAnywhere)
	TArray<int32> TeamMatchScores;
	UPROPERTY(EditAnywhere)
	APBPlayerState* MVPPBPlayerState;
	UPROPERTY(EditAnywhere)
	TArray<FPBRoundResult> RoundResults;
};

USTRUCT()
struct FPBProductPaymentMethod
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCurrencyType CurrencyType;
	UPROPERTY(EditAnywhere)
	int32 CurrencyAmount;
	UPROPERTY(EditAnywhere)
	float DisCount;
};

USTRUCT()
struct FPBStoreProductInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString ProductID;
	UPROPERTY(EditAnywhere)
	TArray<FPBProductPaymentMethod> PaymentMethodArray;
	UPROPERTY(EditAnywhere)
	bool bIsInArmory;
};

USTRUCT()
struct FPBInventoryNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<EPBCharacterSlotType> CharacterSlots;
	UPROPERTY(EditAnywhere)
	TArray<FName> InventoryItems;
};

USTRUCT()
struct FPBScoreboardStyle
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FSlateBrush ItemBorderBrush;
	UPROPERTY(EditAnywhere)
	FSlateColor KillStatColor;
	UPROPERTY(EditAnywhere)
	FSlateColor DeathStatColor;
	UPROPERTY(EditAnywhere)
	FSlateColor ScoreStatColor;
	UPROPERTY(EditAnywhere)
	FSlateSound PlayerChangeSound;
};

USTRUCT()
struct FPBBeDisabledInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DamageTaken;
	UPROPERTY(EditAnywhere)
	FDamageEvent DamageEvent;
	UPROPERTY(EditAnywhere)
	TWeakObjectPtr<APawn> PawnInstigator;
	UPROPERTY(EditAnywhere)
	TWeakObjectPtr<AActor> DamageCauser;
	UPROPERTY(EditAnywhere)
	uint8 BeDisabledDispatchFlag;   // round43: native byte @struct+0x28 (bit0 gate in OnRep_BeDisabledInfo 0x15BAA30); name absent from dumper schema; struct total 48B matches schema BeDisabledInfo@0x1F8 size 48
};

USTRUCT()
struct FPBGameplayEventParam_PodDeploy : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLauncher* CurrentPod;
	UPROPERTY(EditAnywhere)
	float DeployDuration;
};

USTRUCT()
struct FPBAssignedVoiceLoginInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString AssignedVoiceAccountName;
	UPROPERTY(EditAnywhere)
	FString LoginCredentials;
};

USTRUCT()
struct FPBPostMatchPlayerStatisticData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString UserID;
	UPROPERTY(EditAnywhere)
	FString NickName;
	UPROPERTY(EditAnywhere)
	int32 PlayerScore;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 Assist;
	UPROPERTY(EditAnywhere)
	int32 Death;
	UPROPERTY(EditAnywhere)
	float KD;
	UPROPERTY(EditAnywhere)
	bool bIsMvp;
};

USTRUCT()
struct FPBPostMatchTeamStatisticData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 TeamID;
	UPROPERTY(EditAnywhere)
	int32 Score;
	UPROPERTY(EditAnywhere)
	int32 Result;
	UPROPERTY(EditAnywhere)
	TMap<FString, FPBPostMatchPlayerStatisticData> TeamMembers;
};

USTRUCT()
struct FPBMobilitySlot_GameSaved
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName EquippedID;
};

USTRUCT()
struct FConfirmInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Title;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	FText ConfirmButtonText;
	UPROPERTY(EditAnywhere)
	FText CancleButtonText;
	UPROPERTY(EditAnywhere)
	bool bOnlyYesButton;
	UPROPERTY(EditAnywhere)
	bool bBackgroundToNo;
	UPROPERTY(EditAnywhere)
	bool bShouldHanleFocus;
	// native round26 (onconfirm): SDK FConfirmInfo 0x0064 (0x10) = TDelegate<void(bool bConfirm)> Callback
	// (FWeakObjectPtr Object + FName FunctionName). Dumper header ProjectBoundary_structs.hpp:2658.
	// The recompiled port uses FScriptDelegate (same 16B layout; BindUFunction usage as in CardConfirmPage).
	// Plain member: UHT does not accept FScriptDelegate as a UPROPERTY type (same as the other
	// TArray<FScriptDelegate> members in this file).
	FScriptDelegate Callback;
};

USTRUCT()
struct FPBShieldHoverConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UAnimMontage* DeployAnim;
	UPROPERTY(EditAnywhere)
	float DeployAnimDuration;
	UPROPERTY(EditAnywhere)
	float DeployDelay;
	UPROPERTY(EditAnywhere)
	float MaxHealth;
	UPROPERTY(EditAnywhere)
	float MaxFlyDuration;
};

USTRUCT()
struct FPBGameplayEffectContainerSpec
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FGameplayAbilityTargetDataHandle TargetData;
	UPROPERTY(EditAnywhere)
	TArray<FGameplayEffectSpecHandle> TargetGameplayEffectSpecs;
};

USTRUCT()
struct FPBActivityConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBActivityConfigType Type;
	UPROPERTY(EditAnywhere)
	FDateTime StartTime;
	UPROPERTY(EditAnywhere)
	FDateTime EndTime;
	UPROPERTY(EditAnywhere)
	FString Content;
};

USTRUCT()
struct FVolumeNode
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector Location;
	UPROPERTY(EditAnywhere)
	int32 Radius;
	UPROPERTY(EditAnywhere)
	EVoloumeSizeTypeEnum SizeTypeEnum;
};

USTRUCT()
struct FPBMatchmakingRegionInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString RegionID;
	UPROPERTY(EditAnywhere)
	FString RegionName;
};

USTRUCT()
struct FPBBaseChallengeDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	UClass* ActorClass;
	UPROPERTY(EditAnywhere)
	int32 Weight;
	UPROPERTY(EditAnywhere)
	int32 Level;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TArray<int32> ConditionCounts;
};

USTRUCT()
struct FPBEventTrackingTeamInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 TeamID;
	UPROPERTY(EditAnywhere)
	int32 Score;
	UPROPERTY(EditAnywhere)
	int32 TeamTotalKill;
	UPROPERTY(EditAnywhere)
	TArray<FString> Players;
	UPROPERTY(EditAnywhere)
	int32 GameResult;
};

USTRUCT()
struct FPartMeshData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText DisplayName;
	UPROPERTY(EditAnywhere)
	UStaticMesh* StaticMesh;
	UPROPERTY(EditAnywhere)
	USkeletalMesh* SkeletalMesh;
	UPROPERTY(EditAnywhere)
	bool UsingSkeletalMesh;
	UPROPERTY(EditAnywhere)
	FVector RelativeLocation;
};

USTRUCT()
struct FAnimationData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FWeaponAnim PostFireAnimInADS;
	UPROPERTY(EditAnywhere)
	FWeaponAnim OpeningEquipAnim;
	UPROPERTY(EditAnywhere)
	FWeaponAnim EquipAnim;
	UPROPERTY(EditAnywhere)
	FWeaponAnim UnequipAnim;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponAnim> FireAnimArray;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponAnim> TacticalReloadAnimArray;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponAnim> PreReloadAnimArray;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponAnim> EmptyReloadAnimArray;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponAnim> ReloadAnimArray;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponAnim> ReloadOneBulletAnimArray;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponAnim> PostReloadAnimArray;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponAnim> PreFireAnimArray;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponAnim> PostFireAnimArray;
	UPROPERTY(EditAnywhere)
	UAnimSequence* EquipSequence;
};

USTRUCT()
struct FPBLobbyInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText MapName;
	UPROPERTY(EditAnywhere)
	FText ModeName;
	UPROPERTY(EditAnywhere)
	FText CountDown;
	UPROPERTY(EditAnywhere)
	FText FastStageCountDown;
	UPROPERTY(EditAnywhere)
	bool bFastStage;
	UPROPERTY(EditAnywhere)
	TArray<APBLobbyPlayerState*> Players;
};

USTRUCT()
struct FBottomTipInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FDataTableRowHandle RowHandle;
	UPROPERTY(EditAnywhere)
	FName FunctionName;
	UPROPERTY(EditAnywhere)
	bool bDisplayInActionBar;
	UPROPERTY(EditAnywhere)
	bool bIsPersistent;
	UPROPERTY(EditAnywhere)
	TArray<EPBPlayerStatus> ShowInStatus;
};

USTRUCT()
struct FPBAbilityDetail
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText AbilityName;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> AbilityTexture;
	UPROPERTY(EditAnywhere)
	FText AbilityDescription;
};

USTRUCT()
struct FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText DisplayName;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> LargeTexture;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> MediumTexture;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> SmallTexture;
	UPROPERTY(EditAnywhere)
	EPBItemType ItemType;
};

USTRUCT()
struct FPBCharacterDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText RoleName;
	UPROPERTY(EditAnywhere)
	FText RoleDes;
	UPROPERTY(EditAnywhere)
	FText CharacterDutyText;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> RoleTexture;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UMaterialInstance> Sign;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UMaterialInstance> CharacterAvatar;
	UPROPERTY(EditAnywhere)
	FText ArmorDes;
	UPROPERTY(EditAnywhere)
	FText HealthDes;
	UPROPERTY(EditAnywhere)
	FText MobilityDes;
	UPROPERTY(EditAnywhere)
	TArray<FText> TalentNamesDes;
	UPROPERTY(EditAnywhere)
	TArray<FText> TalentDetailDes;
	UPROPERTY(EditAnywhere)
	TArray<FPBAbilityDetail> AbilityDetailArray;
	UPROPERTY(EditAnywhere)
	EPBCharacterPropertyLevel HealthLevel;
	UPROPERTY(EditAnywhere)
	EPBCharacterPropertyLevel ArmorLevel;
	UPROPERTY(EditAnywhere)
	EPBCharacterPropertyLevel MobilityLevel;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UMaterialInstance> CharacterImage;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> SignImage;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> CharacterPhotoBig;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> CharacterIcon;
};

USTRUCT()
struct FPBCharacterCustomScope
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> WeaponScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> PodScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> MeleeWeaponScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> MobilityScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> SpaceSuitSkinScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> ArmBadgeScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> HeadAccessoryScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> VehicleScope;
};

USTRUCT()
struct FPBCharacterDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBCharacterDescription Description;
	UPROPERTY(EditAnywhere)
	FPBCharacterCustomScope CustomScope;
	UPROPERTY(EditAnywhere)
	int32 OwnedQuota;
	UPROPERTY(EditAnywhere)
	bool bIsBot;
	UPROPERTY(EditAnywhere)
	FName RadarID;
	UPROPERTY(EditAnywhere)
	FName VehicleID;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> RadarClass;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> VehicleClass;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> CharacterClass;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBCharacterDefaultConfig> DefaultConfig;
};

USTRUCT()
struct FPBActivityBaseInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString ID;
	UPROPERTY(EditAnywhere)
	EPBActivityBaseInfoType Type;
	UPROPERTY(EditAnywhere)
	FString Tag;
	UPROPERTY(EditAnywhere)
	FString Platform;
	UPROPERTY(EditAnywhere)
	FString Region;
	UPROPERTY(EditAnywhere)
	FString Version;
	UPROPERTY(EditAnywhere)
	FDateTime StartTime;
	UPROPERTY(EditAnywhere)
	FDateTime EndTime;
	UPROPERTY(EditAnywhere)
	FDateTime PublishTime;
	UPROPERTY(EditAnywhere)
	FString Timezone;
	UPROPERTY(EditAnywhere)
	FString Condition;
	UPROPERTY(EditAnywhere)
	bool bEnable;
};

USTRUCT()
struct FPBActivity
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBActivityBaseInfo BaseInfo;
	UPROPERTY(EditAnywhere)
	TArray<FPBActivityConfig> ConfigArray;
	UPROPERTY(EditAnywhere)
	EPBActivityType Type;
};

USTRUCT()
struct FPBSkinMaterialDetailV1
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UMaterialInstance* MaterialAsset;
	UPROPERTY(EditAnywhere)
	TMap<FName, UTexture2D*> TextureParam;
	UPROPERTY(EditAnywhere)
	TMap<FName, float> FloatParam;
};

USTRUCT()
struct FPBGameplayEventParam_Interaction : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	AActor* Interactor;
	UPROPERTY(EditAnywhere)
	EPBInteractState InteractState;
};

USTRUCT()
struct FPBActivityQuestBaseInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName QuestID;
	UPROPERTY(EditAnywhere)
	TArray<FPBRewardItem> RewardArray;
};

USTRUCT()
struct FPBProgressActivityReward
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRewardItem RewardItemInfo;
	UPROPERTY(EditAnywhere)
	int32 Threshold;
};

USTRUCT()
struct FPBActivityQuest
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString ActivityID;
	UPROPERTY(EditAnywhere)
	EPBActivityType Type;
	UPROPERTY(EditAnywhere)
	TArray<FPBActivityQuestBaseInfo> QuestInfoArray;
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressActivityReward> ProgressActivityRewardArray;
};

USTRUCT()
struct FPBMeleeWeaponNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ID;
	UPROPERTY(EditAnywhere)
	FName SkinID;
};

USTRUCT()
struct FPBProgressionItem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ItemId;
	UPROPERTY(EditAnywhere)
	int32 ItemAmount;
};

USTRUCT()
struct FPBProgressionRow : public FPBTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName QuestID;
	UPROPERTY(EditAnywhere)
	EPBProgressionType Type;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TArray<FName> PreProgressionIDArray;
	UPROPERTY(EditAnywhere)
	bool Inherit;
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressionItem> ItemArray;
};

USTRUCT()
struct FPBPodDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText DisplayNameAbbreviation;
	UPROPERTY(EditAnywhere)
	float DeployTime;
	UPROPERTY(EditAnywhere)
	float ProjectileVelocity;
	UPROPERTY(EditAnywhere)
	float AmmoCapacity;
	UPROPERTY(EditAnywhere)
	float ReloadQuickness;
	UPROPERTY(EditAnywhere)
	float Damage;
	UPROPERTY(EditAnywhere)
	float EffectiveRadius;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> DisplayMesh;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> LeftDisplayMesh;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> RightDisplayMesh;
};

USTRUCT()
struct FPBPodDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBPodDescription Description;
	UPROPERTY(EditAnywhere)
	int32 Quota;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> PodClass;
};

USTRUCT()
struct FVolumeNodeIndex
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 NodeVolumeIndex;
	UPROPERTY(EditAnywhere)
	TArray<int32> ChildrenIndexes;
	UPROPERTY(EditAnywhere)
	TArray<int32> ParentIndexes;
	UPROPERTY(EditAnywhere)
	bool bIsDirty;
};

USTRUCT()
struct FPBSkinInfoForUI : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> Image;
};

USTRUCT()
struct FPBSkinRowV1 : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBSkinInfoForUI SkinInformationForUI;
	UPROPERTY(EditAnywhere)
	FText Description;
};

USTRUCT()
struct FPBArmBadgeSkinRow : public FPBSkinRowV1
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBArmBadgeSkin> SkinInfo;
};

USTRUCT()
struct FPBInventoryItemStatus
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBInventoryFieldModStatus InventoryStatus;
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType InventoryInSlot;
};

USTRUCT()
struct FPBCharacterInventoryStatus
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBInventoryItemStatus> RoleItemMap;
};

USTRUCT()
struct FPBServerEventRow : public FPBEventBaseRow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBEventType Type;
};

USTRUCT()
struct FPBDeathHistoryRecord
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APlayerState* PlayerState;
};

USTRUCT()
struct FPBWeaponProfileData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 Damage;
	UPROPERTY(EditAnywhere)
	float Accuracy;
	UPROPERTY(EditAnywhere)
	int32 HeadShotKill;
	UPROPERTY(EditAnywhere)
	float HeadShotKillRatio;
};

USTRUCT()
struct FPBCharacterProfileData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Level;
	UPROPERTY(EditAnywhere)
	int32 Exp;
	UPROPERTY(EditAnywhere)
	int32 UsageTime;
	UPROPERTY(EditAnywhere)
	int32 TotalScore;
	UPROPERTY(EditAnywhere)
	float AvgScore;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 Death;
	UPROPERTY(EditAnywhere)
	float KD;
	UPROPERTY(EditAnywhere)
	int32 KillInOneLife;
	UPROPERTY(EditAnywhere)
	int32 UsageNumber;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBWeaponProfileData> WeaponData;
};

USTRUCT()
struct FPBActionTeam_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 CurrentPlayersCount;
	UPROPERTY(EditAnywhere)
	FText CurrentPlayersCountText;
	UPROPERTY(EditAnywhere)
	TArray<APBLobbyPlayerState*> Players;
};

USTRUCT()
struct FPBChallengeDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText ChallengeName;
	UPROPERTY(EditAnywhere)
	UClass* ActorClass;
	UPROPERTY(EditAnywhere)
	int32 Exp;
	UPROPERTY(EditAnywhere)
	int32 UnlockPoint;
	UPROPERTY(EditAnywhere)
	int32 ChallengeLevel;
	UPROPERTY(EditAnywhere)
	FText ChallengeGroup;
	UPROPERTY(EditAnywhere)
	EChallengeClassEnum ChallengeClass;
	UPROPERTY(EditAnywhere)
	TArray<FText> DescriptionContainer;
	UPROPERTY(EditAnywhere)
	TMap<FName, int32> DataStatisticsCounts;
};

USTRUCT()
struct FPBLastPostMatchSettlementInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<int32, FPBPostMatchTeamStatisticData> ParticipatingTeams;
	UPROPERTY(EditAnywhere)
	TMap<FName, int32> MedalStatistic;
	UPROPERTY(EditAnywhere)
	FString Mode;
};

USTRUCT()
struct FSpreadData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, FSpreadCurveAndScaler> NormalCharStatusMap;
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, FSpreadCurveAndScaler> TargetingCharStatusMap;
	UPROPERTY(EditAnywhere)
	float NormalCharStatusScaler;
	UPROPERTY(EditAnywhere)
	float TargetingCharStatusScaler;
};

USTRUCT()
struct FPBOperatorSkinRow : public FPBSkinRowV1
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBOperatorSkin_Base> Mesh1PSkinInfo;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBOperatorSkin_Base> Mesh3PSkinInfo;
};

USTRUCT()
struct FPBCarriedActorAttributes
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCarriedActorState ActorState;
	UPROPERTY(EditAnywhere)
	APBCharacter* HoldingCharacter;
	UPROPERTY(EditAnywhere)
	APBPlayerState* HoldingPlayerState;
	UPROPERTY(EditAnywhere)
	int32 HolderCampID;
};

USTRUCT()
struct FPBPersonalData_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 ScoreNumber;
	UPROPERTY(EditAnywhere)
	FText ScoreText;
	UPROPERTY(EditAnywhere)
	int32 KillNumber;
	UPROPERTY(EditAnywhere)
	FText KillText;
	UPROPERTY(EditAnywhere)
	int32 DeathNumber;
	UPROPERTY(EditAnywhere)
	FText DeathText;
	UPROPERTY(EditAnywhere)
	int32 AssistNumber;
	UPROPERTY(EditAnywhere)
	FText AssistText;
	UPROPERTY(EditAnywhere)
	float KDNumber;
	UPROPERTY(EditAnywhere)
	FText KDText;
	UPROPERTY(EditAnywhere)
	int32 HeadShotNumber;
	UPROPERTY(EditAnywhere)
	FText HeadShotText;
	UPROPERTY(EditAnywhere)
	float LongestKillNumber;
	UPROPERTY(EditAnywhere)
	FText LongestKillText;
	UPROPERTY(EditAnywhere)
	float AccuracyNumber;
	UPROPERTY(EditAnywhere)
	FText AccuracyText;
	UPROPERTY(EditAnywhere)
	float AVGKillDistanceNumber;
	UPROPERTY(EditAnywhere)
	FText AVGKillDistanceText;
	UPROPERTY(EditAnywhere)
	float ScorePerMinNumber;
	UPROPERTY(EditAnywhere)
	FText ScorePerMinText;
	UPROPERTY(EditAnywhere)
	int32 KillStreakNumber;
	UPROPERTY(EditAnywhere)
	FText KillStreakText;
};

USTRUCT()
struct FPBDefaultWeaponPartArmory
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ItemId;
	UPROPERTY(EditAnywhere)
	TArray<FName> OwnedItems;
};

USTRUCT()
struct FPBInteractiveObjectInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBInteractionConfig* Interaction;
};

USTRUCT()
struct FPBProfileBaseData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Games;
	UPROPERTY(EditAnywhere)
	int32 Wins;
	UPROPERTY(EditAnywhere)
	int32 Loses;
	UPROPERTY(EditAnywhere)
	float WinRatio;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 Death;
	UPROPERTY(EditAnywhere)
	float KD;
	UPROPERTY(EditAnywhere)
	float Accuracy;
	UPROPERTY(EditAnywhere)
	int32 HeadShotKill;
	UPROPERTY(EditAnywhere)
	float HeadShotKillRatio;
	UPROPERTY(EditAnywhere)
	float BestKDRatio;
	UPROPERTY(EditAnywhere)
	int32 HighestKillStreak;
	UPROPERTY(EditAnywhere)
	int32 LongestKillDistance;
	UPROPERTY(EditAnywhere)
	int32 UsageTime;
	UPROPERTY(EditAnywhere)
	int32 KillInOneLife;
	UPROPERTY(EditAnywhere)
	FName MostUsedOperatorID;
	UPROPERTY(EditAnywhere)
	int32 PlayerLevel;
	UPROPERTY(EditAnywhere)
	int32 PlayerExp;
	UPROPERTY(EditAnywhere)
	int32 LastPlayerLevel;
	UPROPERTY(EditAnywhere)
	int32 LastPlayerExp;
	UPROPERTY(EditAnywhere)
	int32 SpaceCoin;
	UPROPERTY(EditAnywhere)
	TMap<FString, int32> MedalMap;
};

USTRUCT()
struct FPBUserProfileDataInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBProfileBaseData TotalData;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBCharacterProfileData> CharacterData;
};

USTRUCT()
struct FPBLobbyInfo_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText MapName;
	UPROPERTY(EditAnywhere)
	FText ModeName;
	UPROPERTY(EditAnywhere)
	FText CountDown;
	UPROPERTY(EditAnywhere)
	FText FastStageCountDown;
	UPROPERTY(EditAnywhere)
	bool bFastStage;
	UPROPERTY(EditAnywhere)
	TArray<APBLobbyPlayerState*> Players;
};

USTRUCT()
struct FPBDefaultWeaponArmory
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ItemId;
	UPROPERTY(EditAnywhere)
	TArray<FName> OwnedItems;
};

USTRUCT()
struct FPBHitDamageSettlement
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FHitResult HitResult;
	UPROPERTY(EditAnywhere)
	float Damage;
	UPROPERTY(EditAnywhere)
	float DamageScaler;
};

USTRUCT()
struct FPBHitDamageSum
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBHitDamageSettlement> DamageSettlements;
};

USTRUCT()
struct FPBWeaponDamageData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, float> WeaponDamageDataMap;
};

USTRUCT()
struct FPBCharacterDamageData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBWeaponDamageData> CharacterDamageDataMap;
};

USTRUCT()
struct FPBSoundEffect_InGame : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundBase> Sound;
};

USTRUCT()
struct FPBItem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ID;
	UPROPERTY(EditAnywhere)
	int32 Count;
	UPROPERTY(EditAnywhere)
	bool bIsNew;
};

USTRUCT()
struct FPBArmory
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBItem> OwnedItems;
	UPROPERTY(EditAnywhere)
	int32 NewItemCounter;
};

USTRUCT()
struct FPBEnumOptionItem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Title;
	UPROPERTY(EditAnywhere)
	FString Value;
};

USTRUCT()
struct FPBStoreProductDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType ProductGrade;
	UPROPERTY(EditAnywhere)
	EPBItemType ContainItemType;
};

USTRUCT()
struct FPBSkinMaterialDetail
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UMaterialInstance> MaterialAsset;
	UPROPERTY(EditAnywhere)
	TMap<FName, TSoftObjectPtr<UTexture2D>> TextureParam;
	UPROPERTY(EditAnywhere)
	TMap<FName, float> FloatParam;
};

USTRUCT()
struct FPBSkinDetailRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBSkinMeshRule SkinMeshRule;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> StaticMesh;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USkeletalMesh> SkeletalMesh;
	UPROPERTY(EditAnywhere)
	FName MasterPoseSocket;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBSkinMaterialDetail> SlotAndMaterialInfoMap;
	UPROPERTY(EditAnywhere)
	TMap<FName, TSoftObjectPtr<UParticleSystem>> SocketAndEffectInfoMap;
};

USTRUCT()
struct FPBNameArray
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> Array;
};

USTRUCT()
struct FPBWeaponPartNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName WeaponPartID;
	UPROPERTY(EditAnywhere)
	FName WeaponPartSkinID;
	UPROPERTY(EditAnywhere)
	FName WeaponPartSpecialSkinID;
	UPROPERTY(EditAnywhere)
	FName WeaponPartSkinPaintingID;
};

USTRUCT()
struct FPBWeaponNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<EPBPartSlotType> WeaponPartSlotTypeArray;
	UPROPERTY(EditAnywhere)
	TArray<FPBWeaponPartNetworkConfig> WeaponPartConfigs;
	UPROPERTY(EditAnywhere)
	FName OrnamentID;
	UPROPERTY(EditAnywhere)
	FName WeaponID;
	UPROPERTY(EditAnywhere)
	FName WeaponClassID;
};

USTRUCT()
struct FPBItemTagDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FDataTableRowHandle ItemTagDataTableRow;
};

USTRUCT()
struct FPBCharacterSuiteDescription : public FPBItemTagDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
	UPROPERTY(EditAnywhere)
	FName StreamLevelTheme;
};

USTRUCT()
struct FPBAIEnemyInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	AActor* Actor;
	UPROPERTY(EditAnywhere)
	float TargetWeight;
	UPROPERTY(EditAnywhere)
	int32 BeSeenCount;
	UPROPERTY(EditAnywhere)
	int64 BeSensedTimestamp;
	UPROPERTY(EditAnywhere)
	float Distance;
};

USTRUCT()
struct FPBClientRunStatus
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString ID;
	UPROPERTY(EditAnywhere)
	bool isCrashed;
	UPROPERTY(EditAnywhere)
	int64 Timestamp;
	UPROPERTY(EditAnywhere)
	FString Version;
};

USTRUCT()
struct FReloadDurationConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float TacticalReloadDuration;
	UPROPERTY(EditAnywhere)
	float PreReloadDuration;
	UPROPERTY(EditAnywhere)
	float ReloadDuration;
	UPROPERTY(EditAnywhere)
	float PostReloadDuration;
	UPROPERTY(EditAnywhere)
	float PreEmptyReloadDuration;
	UPROPERTY(EditAnywhere)
	float EmptyReloadDuration;
	UPROPERTY(EditAnywhere)
	float PostEmptyReloadDuration;
	UPROPERTY(EditAnywhere)
	float PerBulletReloadDuration;
};

USTRUCT()
struct FReloadConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FReloadDurationConfig ReloadDurationConfig;
	UPROPERTY(EditAnywhere)
	EReloadType ReloadType;
	UPROPERTY(EditAnywhere)
	float EmptyClipReloadDelay;
	UPROPERTY(EditAnywhere)
	int32 RoundNumInChamber;
};

USTRUCT()
struct FPBCharacterSuiteDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBCharacterSuiteDescription Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBSpaceSuitSkinBase> SpaceSuitSkin1P;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBSpaceSuitSkinBase> SpaceSuitSkin3P;
	UPROPERTY(EditAnywhere)
	TArray<FName> SpaceSuitSkinPaintingIDArray;
};

USTRUCT()
struct FPBBoardRank
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString NickName;
	UPROPERTY(EditAnywhere)
	int32 Rank;
};

USTRUCT()
struct FPartDisplayInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText DisplayName;
	UPROPERTY(EditAnywhere)
	FText Discription;
	UPROPERTY(EditAnywhere)
	UTexture2D* Image;
};

USTRUCT()
struct FPBGameplayEffectContainer
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBTargetType> TargetType;
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<UGameplayEffect>> TargetGameplayEffectClasses;
};

USTRUCT()
struct FPBLoginActivityRecord
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRewardItem RewardItemInfo;
	UPROPERTY(EditAnywhere)
	bool bDone;
};

USTRUCT()
struct FPBCumulativeLoginActivityInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString ID;
	UPROPERTY(EditAnywhere)
	TArray<FPBLoginActivityRecord> LoginRecordArray;
	UPROPERTY(EditAnywhere)
	bool bUpdated;
};

USTRUCT()
struct FPBGeneralInventorySlotUI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText EquipItemText;
	UPROPERTY(EditAnywhere)
	FText SlotText;
	UPROPERTY(EditAnywhere)
	FText PreOrderItemText;
	UPROPERTY(EditAnywhere)
	bool bCanExchangeInventory;
	UPROPERTY(EditAnywhere)
	UTexture2D* EquipItemTexture;
};

USTRUCT()
struct FPBDailyLoginActivityInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString ID;
	UPROPERTY(EditAnywhere)
	TArray<FPBLoginActivityRecord> LoginRecordArray;
	UPROPERTY(EditAnywhere)
	TArray<FPBRewardItem> FullAttendanceRewardArray;
	UPROPERTY(EditAnywhere)
	bool bDone;
	UPROPERTY(EditAnywhere)
	int32 CurrentDate;
};

USTRUCT()
struct FPBNotification
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString NotificationID;
	UPROPERTY(EditAnywhere)
	FString Title;
	UPROPERTY(EditAnywhere)
	FString Content;
	UPROPERTY(EditAnywhere)
	UTexture2D* BackgroundTexture;
};

USTRUCT()
struct FMeshPool
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UStaticMesh*> DestructibleMeshPool;
};

USTRUCT()
struct FPBAIRoleBehaviorPair
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FDataTableRowHandle Character;
	UPROPERTY(EditAnywhere)
	UBehaviorTree* BTAsset;
};

USTRUCT()
struct FPBMapName
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString Name;
	UPROPERTY(EditAnywhere)
	FSoftObjectPath Map;
};

USTRUCT()
struct FPBAimingTarget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* Target;
	UPROPERTY(EditAnywhere)
	FName TargetSocket;
};

USTRUCT()
struct FPBAITeamSharedData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBAIEnemyInfo> EnemyInfos;
};

USTRUCT()
struct FPBStateMachineEventRow : public FPBEventBaseRow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<USMInstance> StateMachineClass;
};

USTRUCT()
struct FPlayerMatchResultInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString PlayerName;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 Death;
	UPROPERTY(EditAnywhere)
	int32 Assist;
	UPROPERTY(EditAnywhere)
	int32 Score;
	UPROPERTY(EditAnywhere)
	int32 TeamID;
	UPROPERTY(EditAnywhere)
	bool IsSpectator;
};

USTRUCT()
struct FPBTeamSettleInfo_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPlayerMatchResultInfo> TeamInfo;
	UPROPERTY(EditAnywhere)
	int32 TeamScore;
	UPROPERTY(EditAnywhere)
	int32 TeamID;
	UPROPERTY(EditAnywhere)
	int32 TeamNum;
};

USTRUCT()
struct FPBKillResult
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 AddScore;
	UPROPERTY(EditAnywhere)
	int32 KillingStreakCount;
	UPROPERTY(EditAnywhere)
	float KillDistance;
	UPROPERTY(EditAnywhere)
	EPBHitZone HitZone;
	UPROPERTY(EditAnywhere)
	FString VictimPlayerName;
	UPROPERTY(EditAnywhere)
	TArray<FString> Medal;
	UPROPERTY(EditAnywhere)
	FName ItemId;
};

USTRUCT()
struct FPBSubArmory
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> OwnedItems;
};

USTRUCT()
struct FPBMissileSettingConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float EngineOnTime;
	UPROPERTY(EditAnywhere)
	float TriggerRadius;
	UPROPERTY(EditAnywhere)
	float Velocity;
	UPROPERTY(EditAnywhere)
	float DeviationRange;
	UPROPERTY(EditAnywhere)
	float EngineOnVelocity;
	UPROPERTY(EditAnywhere)
	float EngineOnDeviationRange;
	UPROPERTY(EditAnywhere)
	float EngineOnLifeTime;
};

USTRUCT()
struct FPBDefaultCharacterArmory
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ItemId;
	UPROPERTY(EditAnywhere)
	TArray<FName> OwnedItems;
};

USTRUCT()
struct FPBPartnerItemDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Description;
};

USTRUCT()
struct FPBRawItemTypeRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> RedirectionItemArray;
	UPROPERTY(EditAnywhere)
	EPBItemType Type;
};

USTRUCT()
struct FMeleeAttackData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector OnDashBoxExtent;
	UPROPERTY(EditAnywhere)
	FVector DoingMeleeBoxExtent;
	UPROPERTY(EditAnywhere)
	float OnDashSphereRadius;
	UPROPERTY(EditAnywhere)
	float DoingMeleeSphereRadius;
	UPROPERTY(EditAnywhere)
	float MeleeRange;
	UPROPERTY(EditAnywhere)
	float DoingMeleeSweepRange;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	float OnDashMeleeDuration;
	UPROPERTY(EditAnywhere)
	float DashMeleeDamage;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBDamageType> DamageType;
	UPROPERTY(EditAnywhere)
	float StunDamage;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBDamageType> StunDamageType;
	UPROPERTY(EditAnywhere)
	float DefaultPiercingThicknessCapacity;
	UPROPERTY(EditAnywhere)
	float HeadMeleeModifier;
	UPROPERTY(EditAnywhere)
	float BodyMeleeModifier;
	UPROPERTY(EditAnywhere)
	float PierceFleshThickness;
	UPROPERTY(EditAnywhere)
	float MaxMeleeRotateAnglePerSecond;
	UPROPERTY(EditAnywhere)
	float MeleeRotateDuration;
	UPROPERTY(EditAnywhere)
	float MeleeRotateZeroTolerance;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBImpactEffect> ImpactTemplate;
	UPROPERTY(EditAnywhere)
	FName EventID_HitPawn;
};

USTRUCT()
struct FPBGameSavedProgressionReadData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSet<FName> ProgressionIDSet;
};

USTRUCT()
struct FPBItemTypeRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemType Type;
};

USTRUCT()
struct FPBItemDefinition : public FTableRowBase
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBWeaponSlot_GameSaved
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName EquippedID;
};

USTRUCT()
struct FPBLauncherSlot_GameSaved
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName EquippedID;
	UPROPERTY(EditAnywhere)
	FName SkinSavedID;
};

USTRUCT()
struct FPBAppearance_GameSaved
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName SkinID;
	UPROPERTY(EditAnywhere)
	FName OrnamentID;
	UPROPERTY(EditAnywhere)
	FName SpecialSlotID;
	UPROPERTY(EditAnywhere)
	FName SkinPaintingID;
};

USTRUCT()
struct FPBMeleeWeaponSlot_GameSaved
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBAppearance_GameSaved> MeleeWeaponIDSkinIDMap;
	UPROPERTY(EditAnywhere)
	FName EquippedID;
};

USTRUCT()
struct FPBWeapon_GameSaved
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBAppearance_GameSaved> WeaponPartSkinMap;
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> WeaponPartEquippedMap;
	UPROPERTY(EditAnywhere)
	FName SuitSkin;
	UPROPERTY(EditAnywhere)
	FName SuitPainting;
};

USTRUCT()
struct FPBRole_GameSaved
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBWeaponSlot_GameSaved FirstWeaponSaved;
	UPROPERTY(EditAnywhere)
	FPBWeaponSlot_GameSaved SecondWeaponSaved;
	UPROPERTY(EditAnywhere)
	FPBLauncherSlot_GameSaved LeftPodSaved;
	UPROPERTY(EditAnywhere)
	FPBLauncherSlot_GameSaved RightPodSaved;
	UPROPERTY(EditAnywhere)
	FPBMeleeWeaponSlot_GameSaved MeleeWeaponSaved;
	UPROPERTY(EditAnywhere)
	FPBMobilitySlot_GameSaved MobilitySaved;
	UPROPERTY(EditAnywhere)
	FPBAppearance_GameSaved CharacterSkinSaved;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBWeapon_GameSaved> WeaponDefineData;
};

USTRUCT()
struct FPBGameplayEventParam_DashUseTimesUpdate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBDashModule* OnwerDashModule;
	UPROPERTY(EditAnywhere)
	bool bIsMinus;
};

USTRUCT()
struct FPBBattleBoard_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText MapName;
	UPROPERTY(EditAnywhere)
	FText ModeName;
	UPROPERTY(EditAnywhere)
	FText RemainTime;
	UPROPERTY(EditAnywhere)
	bool bMuteAll;
	UPROPERTY(EditAnywhere)
	bool bMute;
	UPROPERTY(EditAnywhere)
	APBPlayerState* PendingSetMutePlayer;
	UPROPERTY(EditAnywhere)
	int32 TeamNum;
};

USTRUCT()
struct FPBBrakingModuleConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Force;
	UPROPERTY(EditAnywhere)
	float Friction;
	UPROPERTY(EditAnywhere)
	float UsingEnginePerSecond;
	UPROPERTY(EditAnywhere)
	float EnergyConsumeMultiplier_OffsetRecoil;
};

USTRUCT()
struct FPBPlayerLevelIconRow : public FPBTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> LevelIcon;
};

USTRUCT()
struct FPBPlayerLevelExpRow : public FPBTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float RequireEXP;
};

USTRUCT()
struct FTakeHitInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString KilledPlayerName;
	UPROPERTY(EditAnywhere)
	float ActualDamage;
	UPROPERTY(EditAnywhere)
	UClass* DamageTypeClass;
	UPROPERTY(EditAnywhere)
	TWeakObjectPtr<APawn> PawnInstigator;
	UPROPERTY(EditAnywhere)
	TWeakObjectPtr<AActor> DamageCauser;
	UPROPERTY(EditAnywhere)
	TWeakObjectPtr<APlayerState> PlayerStateInstigator;
	UPROPERTY(EditAnywhere)
	int32 DamageEventClassID;
	UPROPERTY(EditAnywhere)
	float KillImpulseFromAmmo;
	UPROPERTY(EditAnywhere)
	uint8 EnsureReplicationByte;
	UPROPERTY(EditAnywhere)
	FDamageEvent GeneralDamageEvent;
	UPROPERTY(EditAnywhere)
	FPointDamageEvent PointDamageEvent;
	UPROPERTY(EditAnywhere)
	FRadialDamageEvent RadialDamageEvent;
};

USTRUCT()
struct FPBMedalDetailsDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText DisplayName;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	UTexture2D* Image;
};

USTRUCT()
struct FPBVehicleMobilityConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float FlyForce;
	UPROPERTY(EditAnywhere)
	float JetForce;
	UPROPERTY(EditAnywhere)
	float DashForce;
	UPROPERTY(EditAnywhere)
	float ClimbForce;
	UPROPERTY(EditAnywhere)
	float FlyForceInEMPEffect;
	UPROPERTY(EditAnywhere)
	float MaxFlySpeed;
	UPROPERTY(EditAnywhere)
	float MaxJetSpeed;
	UPROPERTY(EditAnywhere)
	float ExcludeBrakingDeceleration;
	UPROPERTY(EditAnywhere)
	float ClampMaxSpeedDeceleration;
};

USTRUCT()
struct FPBCharacterLevelExpRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<float> LevelExp;
	UPROPERTY(EditAnywhere)
	int32 InitialLevel;
	UPROPERTY(EditAnywhere)
	int32 MaxLevel;
};

USTRUCT()
struct FPBCatchingConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float SnapForce;
	UPROPERTY(EditAnywhere)
	float MaxSnappingSpeed;
	UPROPERTY(EditAnywhere)
	float SnapAngle;
	UPROPERTY(EditAnywhere)
	float HookSpeed;
	UPROPERTY(EditAnywhere)
	float HookRecyclingSpeed;
	UPROPERTY(EditAnywhere)
	float HookCoolDown;
	UPROPERTY(EditAnywhere)
	float ForcedStopAngle;
	UPROPERTY(EditAnywhere)
	float ForceStopSnapDistance;
	UPROPERTY(EditAnywhere)
	float SnappingStopperDistance;
	UPROPERTY(EditAnywhere)
	float HookLaunchMaxDistance;
	UPROPERTY(EditAnywhere)
	float HookSphereTraceRadius;
};

USTRUCT()
struct FPBGameplayEventParam_CharacterBeKilled : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* BeKilledCharacter;
};

USTRUCT()
struct FPBChallengeData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ChallengeId;
	UPROPERTY(EditAnywhere)
	int32 SlotId;
	UPROPERTY(EditAnywhere)
	TMap<FName, int64> Conditions;
	UPROPERTY(EditAnywhere)
	bool bCompleted;
};

USTRUCT()
struct FPBChallengeCount
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ChallengeId;
	UPROPERTY(EditAnywhere)
	int32 SlotId;
	UPROPERTY(EditAnywhere)
	TArray<FName> ConditionKeys;
	UPROPERTY(EditAnywhere)
	TArray<int64> ConditionValues;
	UPROPERTY(EditAnywhere)
	bool bCompleted;
};

USTRUCT()
struct FPBChallenge_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ChallengeName;
	UPROPERTY(EditAnywhere)
	TMap<FName, int64> ChallengeMap;
};

USTRUCT()
struct FPBMarkableHUDInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector WorldLocation;
};

USTRUCT()
struct FPBWeaponMountedConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DeployTime;
	UPROPERTY(EditAnywhere)
	float UndeployTime;
	UPROPERTY(EditAnywhere)
	float YawLimitDegree;
	UPROPERTY(EditAnywhere)
	float PitchLimitDegree;
	UPROPERTY(EditAnywhere)
	float WeaponLoadCapacity;
};

USTRUCT()
struct FPBAttachableConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName TopSlotSocketName;
	UPROPERTY(EditAnywhere)
	FName LeftSlotSocketName;
	UPROPERTY(EditAnywhere)
	FName RightSlotSocketName;
};

USTRUCT()
struct FPBVehicleConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBAttachableConfig AttachableConfig;
	UPROPERTY(EditAnywhere)
	FPBVehicleMobilityConfig MobilityConfig;
	UPROPERTY(EditAnywhere)
	float Mass;
};

USTRUCT()
struct FPBZeroHealthInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TWeakObjectPtr<AActor> ActorInstigator;
	UPROPERTY(EditAnywhere)
	FDamageEvent DamageEvent;
	UPROPERTY(EditAnywhere)
	EPBHitZone HitZone;
	UPROPERTY(EditAnywhere)
	float BeKilledImpulseFromAmmo;
	UPROPERTY(EditAnywhere)
	EPBCharacterLifeStatus ChangedCharacterLifeStatus;
};

USTRUCT()
struct FShotgunData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 BulletNum;
	UPROPERTY(EditAnywhere)
	float ShotgunRange;
	UPROPERTY(EditAnywhere)
	float SubSpread;
};

USTRUCT()
struct FPBMeleeWeaponDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MeleeDamage;
	UPROPERTY(EditAnywhere)
	float VitalMeleeDamage;
	UPROPERTY(EditAnywhere)
	float DashMeleeDamage;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> DisplayMesh;
};

USTRUCT()
struct FPBCaughtData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	AActor* CaughtObject;
	UPROPERTY(EditAnywhere)
	UActorComponent* CaughtComponent;
	UPROPERTY(EditAnywhere)
	FVector CaughtLocation;
	UPROPERTY(EditAnywhere)
	FVector SurfaceNormal;
	UPROPERTY(EditAnywhere)
	ECatchedObjectType CaughtObjectType;
};

USTRUCT()
struct FAssistAimingConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DragVelocityScale;
	UPROPERTY(EditAnywhere)
	float DragVelocityScalePhase2;
	UPROPERTY(EditAnywhere)
	float AutoTargetingRadius;
	UPROPERTY(EditAnywhere)
	float PreciseZoneRadius;
	UPROPERTY(EditAnywhere)
	float SweetSpotRadius;
	UPROPERTY(EditAnywhere)
	UCurveFloat* SweetSpotInputScalerFloatCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* DragVelocityModifyFloatCurve;
	UPROPERTY(EditAnywhere)
	float EnableAutoTargetDeltaPositionLength;
	UPROPERTY(EditAnywhere)
	bool bEnableAutoTargetWhenMove;
};

USTRUCT()
struct FSightAimOffset : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString SightID;
	UPROPERTY(EditAnywhere)
	FString SightName;
	UPROPERTY(EditAnywhere)
	FVector AR;
	UPROPERTY(EditAnywhere)
	FVector DMR;
	UPROPERTY(EditAnywhere)
	FVector IDW;
	UPROPERTY(EditAnywhere)
	FVector SMG;
	UPROPERTY(EditAnywhere)
	FVector SG;
	UPROPERTY(EditAnywhere)
	FVector MG;
	UPROPERTY(EditAnywhere)
	FVector PSR;
	UPROPERTY(EditAnywhere)
	FVector AMR;
	UPROPERTY(EditAnywhere)
	FVector MSP;
	UPROPERTY(EditAnywhere)
	FVector PCC;
	UPROPERTY(EditAnywhere)
	FVector AK;
	UPROPERTY(EditAnywhere)
	FVector LP;
	UPROPERTY(EditAnywhere)
	FVector PSRF;
	UPROPERTY(EditAnywhere)
	FVector RPK;
	UPROPERTY(EditAnywhere)
	FVector KP9;
	UPROPERTY(EditAnywhere)
	FVector MosinNagant;
	UPROPERTY(EditAnywhere)
	FVector IAR;
	UPROPERTY(EditAnywhere)
	FVector Test;
};

USTRUCT()
struct FBestWeaponInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBWeaponNetworkConfig PartIDInfo;
	UPROPERTY(EditAnywhere)
	UClass* WeaponClass;
	UPROPERTY(EditAnywhere)
	uint64 PartInfo;
	UPROPERTY(EditAnywhere)
	int32 Count;
};

USTRUCT()
struct FPBTPAnimationIKVariable
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float FootTestIsHit;
	UPROPERTY(EditAnywhere)
	FVector FootIKOffet_AfterInterp;
};

USTRUCT()
struct FPBGameplayEventParam_PodAmmoUpdate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLauncher* CurrentPod;
};

USTRUCT()
struct FPBTPAnimationVariable
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bUseingLauncher;
	UPROPERTY(EditAnywhere)
	bool bIsFootOnWall;
	UPROPERTY(EditAnywhere)
	bool bShouldAttach;
	UPROPERTY(EditAnywhere)
	bool bIsCharacterADS;
	UPROPERTY(EditAnywhere)
	float ZUpValue;
	UPROPERTY(EditAnywhere)
	float ZMovementAlpha;
	UPROPERTY(EditAnywhere)
	float YForwardValue;
	UPROPERTY(EditAnywhere)
	float FBMoveValue;
	UPROPERTY(EditAnywhere)
	float CurrentAcc;
	UPROPERTY(EditAnywhere)
	float CurrentAccZ;
	UPROPERTY(EditAnywhere)
	float WalkDirection_FB;
	UPROPERTY(EditAnywhere)
	float WalkSpeed_Interped;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* PawnIdlePose;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* PawnADSPose;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* CQBAiming;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* CQBIdle;
	UPROPERTY(EditAnywhere)
	FVector RotatedRotator;
};

USTRUCT()
struct FPBCharacterNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<EPBSkinClass> SkinClassArray;
	UPROPERTY(EditAnywhere)
	TArray<FName> SkinIDArray;
	UPROPERTY(EditAnywhere)
	FName SkinPaintingID;
};

USTRUCT()
struct FPBLauncherNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ID;
	UPROPERTY(EditAnywhere)
	FName SkinID;
};

USTRUCT()
struct FPBMobilityModuleNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName MobilityModuleID;
};

USTRUCT()
struct FPBRoleNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName CharacterID;
	UPROPERTY(EditAnywhere)
	FPBCharacterNetworkConfig CharacterData;
	UPROPERTY(EditAnywhere)
	FPBWeaponNetworkConfig FirstWeaponPartData;
	UPROPERTY(EditAnywhere)
	FPBWeaponNetworkConfig SecondWeaponPartData;
	UPROPERTY(EditAnywhere)
	FPBMeleeWeaponNetworkConfig MeleeWeaponData;
	UPROPERTY(EditAnywhere)
	FPBLauncherNetworkConfig LeftLauncherData;
	UPROPERTY(EditAnywhere)
	FPBLauncherNetworkConfig RightLauncherData;
	UPROPERTY(EditAnywhere)
	FPBMobilityModuleNetworkConfig MobilityModuleData;
	UPROPERTY(EditAnywhere)
	FPBInventoryNetworkConfig InventoryData;
};

USTRUCT()
struct FPBGameplayEventParam_CharacterKillEnemy : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBEventAttackDetailInfo AttackInfo;
};

USTRUCT()
struct FProjectileWeaponData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBProjectile> ProjectileClass;
	UPROPERTY(EditAnywhere)
	float ProjectileLife;
	UPROPERTY(EditAnywhere)
	int32 ExplosionDamage;
	UPROPERTY(EditAnywhere)
	float ExplosionRadius;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> DamageType;
};

USTRUCT()
struct FPBJetConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> CameraShake;
	UPROPERTY(EditAnywhere)
	float FOVMultiplier;
	UPROPERTY(EditAnywhere)
	float FOVInterpSpeed;
};

USTRUCT()
struct FPBFiringConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float TimeBetweenFire;
	UPROPERTY(EditAnywhere)
	float TimeBetweenBurst;
	UPROPERTY(EditAnywhere)
	float TimeCanRetirggerFire;
	UPROPERTY(EditAnywhere)
	float PostFireDuration;
	UPROPERTY(EditAnywhere)
	int32 BurstCount;
};

USTRUCT()
struct FPBCharacterConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Mass;
};

USTRUCT()
struct FPBEventTrackingCharacterData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName CharacterID;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 HeadKill;
	UPROPERTY(EditAnywhere)
	int32 Death;
	UPROPERTY(EditAnywhere)
	int32 Assists;
	UPROPERTY(EditAnywhere)
	int32 Score;
	UPROPERTY(EditAnywhere)
	int32 Exp;
	UPROPERTY(EditAnywhere)
	int32 UsageTime;
	UPROPERTY(EditAnywhere)
	int32 UsageCount;
	UPROPERTY(EditAnywhere)
	int32 MaxKillInOneLife;
	UPROPERTY(EditAnywhere)
	int32 MaxKillStreak;
};

USTRUCT()
struct FPBMovementConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float TotalMass;
	UPROPERTY(EditAnywhere)
	float MaxFlySpeed;
	UPROPERTY(EditAnywhere)
	float MaxJetSpeed;
	UPROPERTY(EditAnywhere)
	float MaxDashSpeed;
	UPROPERTY(EditAnywhere)
	float MaxSnappingSpeed;
	UPROPERTY(EditAnywhere)
	float MaxFlySpeedInVehicleDown;
	UPROPERTY(EditAnywhere)
	float MaxFlyAcceleration;
	UPROPERTY(EditAnywhere)
	float MaxFlyAccelerationInEMP;
	UPROPERTY(EditAnywhere)
	float MaxJetAcceleration;
	UPROPERTY(EditAnywhere)
	float MaxDashAcceleration;
	UPROPERTY(EditAnywhere)
	float MaxClimbAccleration;
	UPROPERTY(EditAnywhere)
	float MaxSnappingAcceleration;
	UPROPERTY(EditAnywhere)
	float MaxActiveBrakingDeceleration;
	UPROPERTY(EditAnywhere)
	float ClampMaxSpeedDeceleration;
	UPROPERTY(EditAnywhere)
	float ExcludeBrakingDeceleration;
	UPROPERTY(EditAnywhere)
	float ActiveBrakingFriction;
	UPROPERTY(EditAnywhere)
	float DashInterruptSpeed;
};

USTRUCT()
struct FPBControlCapability
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float PostFireDurationScaler;
	UPROPERTY(EditAnywhere)
	float RecoilScaler;
};

USTRUCT()
struct FSurfaceCatching
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> OnCatchCameraShake;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> OnDetachCameraShake;
	UPROPERTY(EditAnywhere)
	UCurveFloat* DetachInputScale;
	UPROPERTY(EditAnywhere)
	UCurveFloat* FeetInputScale;
	UPROPERTY(EditAnywhere)
	UCurveFloat* CrouchInputScale;
	UPROPERTY(EditAnywhere)
	UCurveFloat* CatchedInputScale;
	UPROPERTY(EditAnywhere)
	ESurfaceCatchingMode SurfaceCatchingMode;
	UPROPERTY(EditAnywhere)
	float MoveableDistance;
	UPROPERTY(EditAnywhere)
	float FeetDistance;
	UPROPERTY(EditAnywhere)
	float FeetCatchingAngle;
	UPROPERTY(EditAnywhere)
	float AutoCatchDistance;
	UPROPERTY(EditAnywhere)
	float AutoCatchVelocity;
	UPROPERTY(EditAnywhere)
	float UpdateSurfaceAngle;
	UPROPERTY(EditAnywhere)
	float CatchingDistance;
	UPROPERTY(EditAnywhere)
	float CatchingTraceSphereRadius;
	UPROPERTY(EditAnywhere)
	float CatchingCoolDown;
	UPROPERTY(EditAnywhere)
	float CatchableHintSizeMin;
	UPROPERTY(EditAnywhere)
	float CatchableHintSizeMax;
};

USTRUCT()
struct FSunAndEarth
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float SunIntensity;
	UPROPERTY(EditAnywhere)
	float GlobalLightIntensity;
	UPROPERTY(EditAnywhere)
	UCurveFloat* SunIntensityCurve;
	UPROPERTY(EditAnywhere)
	UCurveLinearColor* SunColorCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* EarthIntensityCurve;
	UPROPERTY(EditAnywhere)
	UCurveLinearColor* EarthColorCurve;
};

USTRUCT()
struct FPBGameplayEventParam_WeaponAmmoUpdate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBWeapon* CurrentDeployedWeapon;
};

USTRUCT()
struct FPBChatStyle
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FEditableTextBoxStyle TextEntryStyle;
	UPROPERTY(EditAnywhere)
	FSlateBrush BackingBrush;
	UPROPERTY(EditAnywhere)
	FSlateColor BoxBorderColor;
	UPROPERTY(EditAnywhere)
	FSlateColor TextColor;
	UPROPERTY(EditAnywhere)
	FSlateSound RxMessgeSound;
	UPROPERTY(EditAnywhere)
	FSlateSound TxMessgeSound;
};

USTRUCT()
struct FPBDifferentSoundBySpeed
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	USoundBase* HighSoundToPlay;
	UPROPERTY(EditAnywhere)
	USoundBase* LowSoundToPlay;
};

USTRUCT()
struct FPBCollisionSoundMap
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBActionMap_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ModeName;
	UPROPERTY(EditAnywhere)
	FText ModeText;
	UPROPERTY(EditAnywhere)
	FName DelegateName;
	UPROPERTY(EditAnywhere)
	FText DelegateText;
	UPROPERTY(EditAnywhere)
	FName MapName;
	UPROPERTY(EditAnywhere)
	FText MapText;
};

USTRUCT()
struct FPBEventTrackingRookieLevelData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString LevelName;
	UPROPERTY(EditAnywhere)
	FString EventName;
	UPROPERTY(EditAnywhere)
	FString completedTaskName;
	UPROPERTY(EditAnywhere)
	int32 Timestamp;
};

USTRUCT()
struct FGameModeSettingDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bAllyDamage;
	UPROPERTY(EditAnywhere)
	bool bTeamChange;
	UPROPERTY(EditAnywhere)
	int32 GameTime;
	UPROPERTY(EditAnywhere)
	int32 PlayerNum;
	UPROPERTY(EditAnywhere)
	int32 RoundNum;
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<UPBMainMenuWidget>> ModeButton;
	UPROPERTY(EditAnywhere)
	FText GameStartTip;
};

USTRUCT()
struct FPBOnlineAchieveDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UClass* ActorClass;
};

USTRUCT()
struct FPBChallengeGroupDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText DisplayName;
	UPROPERTY(EditAnywhere)
	int32 ChallengeWeight;
	UPROPERTY(EditAnywhere)
	EChallengeClassEnum ChallengeClass;
	UPROPERTY(EditAnywhere)
	TArray<FName> LevelIDContainer;
	UPROPERTY(EditAnywhere)
	FName RewardId;
};

USTRUCT()
struct FPBGameplayEventParam_UnMarked : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerState* UnMarkedPlayer;
};

USTRUCT()
struct FPBRadialDamageParams
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FRadialDamageParams RadialConfig;
	UPROPERTY(EditAnywhere)
	TMap<FName, float> PenetrationLevelMap;
};

USTRUCT()
struct FPBGrenadeData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRadialDamageParams RadialDamageParams;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> ImpactTemplate;
	UPROPERTY(EditAnywhere)
	float DetonatorRadius;
	UPROPERTY(EditAnywhere)
	float LifeTime;
};

USTRUCT()
struct FPBShowItemInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString ID;
	UPROPERTY(EditAnywhere)
	FString Type;
	UPROPERTY(EditAnywhere)
	FString ItemName;
	UPROPERTY(EditAnywhere)
	UClass* ActorClass;
	UPROPERTY(EditAnywhere)
	TArray<UStaticMesh*> StaticMesh;
	UPROPERTY(EditAnywhere)
	USkeletalMesh* SkeltalMesh;
	UPROPERTY(EditAnywhere)
	uint8 Weight;
	UPROPERTY(EditAnywhere)
	uint8 MaxWeight;
	UPROPERTY(EditAnywhere)
	uint8 SlotPoint;
	UPROPERTY(EditAnywhere)
	uint8 SocketPosition;
	UPROPERTY(EditAnywhere)
	FText UnLockDescription;
	UPROPERTY(EditAnywhere)
	UTexture2D* Image;
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
};

USTRUCT()
struct FPBGameModeEXPDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float GameTime;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 Victory;
	UPROPERTY(EditAnywhere)
	int32 Defeat;
	UPROPERTY(EditAnywhere)
	int32 Draw;
	UPROPERTY(EditAnywhere)
	TArray<FString> Map;
	UPROPERTY(EditAnywhere)
	TArray<FString> TempMap;
	UPROPERTY(EditAnywhere)
	float RevaluationCoefficient;
	UPROPERTY(EditAnywhere)
	FText DisplayName;
	UPROPERTY(EditAnywhere)
	int32 ID;
};

USTRUCT()
struct FPBUnlockDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FString> ItemIDArray;
	UPROPERTY(EditAnywhere)
	FString OccupationID;
	UPROPERTY(EditAnywhere)
	FString WeaponPartsListID;
	UPROPERTY(EditAnywhere)
	FString ChallengeId;
	UPROPERTY(EditAnywhere)
	int32 RandChallengeLevel;
	UPROPERTY(EditAnywhere)
	int32 Level;
	UPROPERTY(EditAnywhere)
	int32 CostUnlockPoint;
};

USTRUCT()
struct FPBEventTrackingWeaponHitData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString UserID;
	UPROPERTY(EditAnywhere)
	FName WeaponID;
	UPROPERTY(EditAnywhere)
	float HitDamage;
};

USTRUCT()
struct FPBLevelDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Exp;
	UPROPERTY(EditAnywhere)
	UTexture2D* Image;
	UPROPERTY(EditAnywhere)
	int32 UnlockPoint;
};

USTRUCT()
struct FPBPlayerList_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBPlayerState*> PlayersArray;
};

USTRUCT()
struct FAchievementInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	UTexture2D* ImageInfo;
	UPROPERTY(EditAnywhere)
	uint8 Level;
};

USTRUCT()
struct FPBWeaponPartCustomScope_Runtime
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> PartSkins;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBNameArray> PartPainting;
};

USTRUCT()
struct FPBWeaponCustomScope_Runtime
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBWeaponPartCustomScope_Runtime> PartIDAndCustomScope;
};

USTRUCT()
struct FPBGameplayEventParam_EndCatching : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OnwerCharacter;
};

USTRUCT()
struct FEMPToleranceConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float EMPToleranceMax;
	UPROPERTY(EditAnywhere)
	float WeakEMPToleranceRatio;
	UPROPERTY(EditAnywhere)
	float HUDDisableRatio;
	UPROPERTY(EditAnywhere)
	float HalfStaggerRatio;
	UPROPERTY(EditAnywhere)
	float FullStaggerRatio;
	UPROPERTY(EditAnywhere)
	float EMPToleranceRecoverRatioPerSecond;
	UPROPERTY(EditAnywhere)
	float EMPRecoverDelay;
	UPROPERTY(EditAnywhere)
	float EMPInvulnerableRatioDuringRecover;
	UPROPERTY(EditAnywhere)
	UCurveFloat* EMPEffectCurve;
};

USTRUCT()
struct FPBMagazineConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 InitAmmoPerClip;
	UPROPERTY(EditAnywhere)
	int32 InitClips;
};

USTRUCT()
struct FPBMagazine
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBMagazineConfig Config;
	UPROPERTY(EditAnywhere)
	int32 AmmoInClip;
	UPROPERTY(EditAnywhere)
	int32 TotalAmmo;
	UPROPERTY(EditAnywhere)
	int32 AmmoInMagazine;
	UPROPERTY(EditAnywhere)
	int32 MagazineCapacity;
	UPROPERTY(EditAnywhere)
	int32 StoreAmmoInClip;
};

USTRUCT()
struct FAirPressureConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MaxAirPressure;
	UPROPERTY(EditAnywhere)
	float AirPressureRecoveringPerSecond;
	UPROPERTY(EditAnywhere)
	float AirPressureLeakingPerSecond;
	UPROPERTY(EditAnywhere)
	float AirPressureBackingPerSecond;
	UPROPERTY(EditAnywhere)
	float MinAirPressureWhileChanging;
	UPROPERTY(EditAnywhere)
	float AirPressureRecoveryRateScale;
	UPROPERTY(EditAnywhere)
	float AirPressureLeakingRateScale;
};

USTRUCT()
struct FPBDashConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DashAccelerationTime;
	UPROPERTY(EditAnywhere)
	float DashConstantTime;
	UPROPERTY(EditAnywhere)
	float DashDecelerationTime;
	UPROPERTY(EditAnywhere)
	float DashCoolDownTime;
	UPROPERTY(EditAnywhere)
	float EngineHeatDeltaPerDash;
	UPROPERTY(EditAnywhere)
	float DashRestoreTime;
	UPROPERTY(EditAnywhere)
	int32 UseTimes;
};

USTRUCT()
struct FPBGeneralSlot_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText CurrentEquipItemName;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	UTexture2D* CurrentEquipItemIcon;
	UPROPERTY(EditAnywhere)
	EPBItemGradeType GradeType;
};

USTRUCT()
struct FPBDashMovementConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MaxDashSpeed;
	UPROPERTY(EditAnywhere)
	float DashForce;
	UPROPERTY(EditAnywhere)
	float DashInterruptSpeed;
};

USTRUCT()
struct FPBValueModifyData_General
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBModifyDataMethod_General Method;
};

USTRUCT()
struct FPBValueModifyData_PBRadialDamageParams : public FPBValueModifyData_General
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRadialDamageParams NewValue;
};

USTRUCT()
struct FRayObjectPoolSettings
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBRayProjectile> Projectile;
	UPROPERTY(EditAnywhere)
	int32 PoolSize;
};

USTRUCT()
struct FPBWeaponSuitePaintingDescription : public FPBItemTagDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
	UPROPERTY(EditAnywhere)
	FName StreamLevelTheme;
};

USTRUCT()
struct FPBWeaponSuitePaintingDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBWeaponSuitePaintingDescription Description;
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> SlotAndWeaponPartSkinPaintingIDMap;
};

USTRUCT()
struct FPBValueModifyData_Bool : public FPBValueModifyData_General
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool NewValue;
};

USTRUCT()
struct FPBValueModifyData_Object
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UObject> NewValue;
	UPROPERTY(EditAnywhere)
	EPBModifyDataMethod_General Method;
};

USTRUCT()
struct FPBDeployableADSData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	float MaxFlyDuration;
	UPROPERTY(EditAnywhere)
	float DelayDefence;
	UPROPERTY(EditAnywhere)
	float DefenceRadius;
	UPROPERTY(EditAnywhere)
	float DefenceDuration;
	UPROPERTY(EditAnywhere)
	int32 DefenceTimes;
};

USTRUCT()
struct FPBWeaponDisplayData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float BaseDamage;
	UPROPERTY(EditAnywhere)
	float HeadShotDamage;
	UPROPERTY(EditAnywhere)
	float AimAccuracy;
	UPROPERTY(EditAnywhere)
	float HipAccuracy;
	UPROPERTY(EditAnywhere)
	float FireRate;
	UPROPERTY(EditAnywhere)
	float BulletSpeed;
	UPROPERTY(EditAnywhere)
	float VerticalRecoil;
	UPROPERTY(EditAnywhere)
	float HorizontalRecoil;
	UPROPERTY(EditAnywhere)
	float ADSTime;
	UPROPERTY(EditAnywhere)
	float EquippingTime;
	UPROPERTY(EditAnywhere)
	float UnEquippingTime;
	UPROPERTY(EditAnywhere)
	float TaticalReload;
	UPROPERTY(EditAnywhere)
	float EmptyReload;
	UPROPERTY(EditAnywhere)
	float AmmoCapacity;
};

USTRUCT()
struct FPBCubeSixFlatCenter
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector UpCenter;
	UPROPERTY(EditAnywhere)
	FVector DownCenter;
	UPROPERTY(EditAnywhere)
	FVector LeftCenter;
	UPROPERTY(EditAnywhere)
	FVector RightCenter;
	UPROPERTY(EditAnywhere)
	FVector ForwardCenter;
	UPROPERTY(EditAnywhere)
	FVector BackForwardCenter;
};

USTRUCT()
struct FPBSkinThemeRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UWorld> SkinThemeLevel;
};

USTRUCT()
struct FTimeBasedRotation
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector RotationAxis;
	UPROPERTY(EditAnywhere)
	float OriginAngle;
	UPROPERTY(EditAnywhere)
	float RotationRate;
};

USTRUCT()
struct FDecalData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UMaterialInterface* DecalMaterial;
	UPROPERTY(EditAnywhere)
	float DecalSizeMin;
	UPROPERTY(EditAnywhere)
	float DecalSizeMax;
	UPROPERTY(EditAnywhere)
	float DecalDepth;
	UPROPERTY(EditAnywhere)
	float LifeSpan;
};

USTRUCT()
struct FPBEMPData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> DamageType;
	UPROPERTY(EditAnywhere)
	float PierceDamage;
	UPROPERTY(EditAnywhere)
	float ExplosionDamage;
	UPROPERTY(EditAnywhere)
	float SafeDistance;
	UPROPERTY(EditAnywhere)
	float MaximumDistance;
	UPROPERTY(EditAnywhere)
	float DeadlyRadius;
	UPROPERTY(EditAnywhere)
	float DamageRadius;
	UPROPERTY(EditAnywhere)
	float Speed;
	UPROPERTY(EditAnywhere)
	float ExplosionCountDown;
	UPROPERTY(EditAnywhere)
	float ExplosionCountDownAfterBounce;
	UPROPERTY(EditAnywhere)
	float NearEffectRadius;
	UPROPERTY(EditAnywhere)
	float NearRadiusEffectTime;
	UPROPERTY(EditAnywhere)
	float MediusEffectRadius;
	UPROPERTY(EditAnywhere)
	float MediusRadiusEffectTime;
	UPROPERTY(EditAnywhere)
	float MaxEffectRadius;
	UPROPERTY(EditAnywhere)
	float MaxRadiusEffectTime;
};

USTRUCT()
struct FPBEMPGrenadeData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRadialDamageParams RadialDamageParams;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> ImpactTemplate;
	UPROPERTY(EditAnywhere)
	float DetonatorRadius;
	UPROPERTY(EditAnywhere)
	float LifeTime;
	UPROPERTY(EditAnywhere)
	int32 MaxBoundCount;
	UPROPERTY(EditAnywhere)
	float ExplosionCountDownAfterBounce;
};

USTRUCT()
struct FPBEndGamePlayerScoreInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText ID;
	UPROPERTY(EditAnywhere)
	EPBTeam Team;
	UPROPERTY(EditAnywhere)
	int64 Score;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 Death;
	UPROPERTY(EditAnywhere)
	int32 Assist;
	UPROPERTY(EditAnywhere)
	float KD;
	UPROPERTY(EditAnywhere)
	bool bIsMvp;
	UPROPERTY(EditAnywhere)
	bool bIsSelf;
};

USTRUCT()
struct FPBEnergyConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MaxEnergy;
	UPROPERTY(EditAnywhere)
	float EnergyConsumptionPerSecond;
	UPROPERTY(EditAnywhere)
	float MinimumNumAllowedToUseContinuously;
	UPROPERTY(EditAnywhere)
	float EnergyRecoveryPerSecond;
	UPROPERTY(EditAnywhere)
	float EnergyRecoveryDelay;
	UPROPERTY(EditAnywhere)
	float MinimumNumAllowedToRestart;
	UPROPERTY(EditAnywhere)
	bool bExhaustProtection;
	UPROPERTY(EditAnywhere)
	bool bInfinite;
	UPROPERTY(EditAnywhere)
	EPBEnergyRecoveryMode RecoveryMode;
};

USTRUCT()
struct FPBEventTrackingWeaponData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName WeaponID;
	UPROPERTY(EditAnywhere)
	EPBItemType WeaponType;
	UPROPERTY(EditAnywhere)
	int32 Hit;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 HeadKill;
	UPROPERTY(EditAnywhere)
	int32 Fire;
	UPROPERTY(EditAnywhere)
	int32 Damage;
};

USTRUCT()
struct FPBEventTrackingUserData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBEventTrackingWeaponData> WeaponDataMap;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBEventTrackingCharacterData> CharacterDataMap;
	UPROPERTY(EditAnywhere)
	TMap<FName, int32> MedalDataMap;
	UPROPERTY(EditAnywhere)
	TMap<FName, int32> QuestEventDataMap;
};

USTRUCT()
struct FPBEventTrackingQuestEventData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName EventID;
	UPROPERTY(EditAnywhere)
	int32 CompletedCount;
};

USTRUCT()
struct FPBEventTrackingMedalData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName MedalID;
	UPROPERTY(EditAnywhere)
	int32 CompletedCount;
};

USTRUCT()
struct FPBEventTrackingWeaponKillData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString UserID;
	UPROPERTY(EditAnywhere)
	FName CharacterID;
	UPROPERTY(EditAnywhere)
	AActor* DamageCauserOwner;
	UPROPERTY(EditAnywhere)
	FVector KillUserLocation;
	UPROPERTY(EditAnywhere)
	float KillDistance;
	UPROPERTY(EditAnywhere)
	int32 KillTeamID;
	UPROPERTY(EditAnywhere)
	EPBHitZone HitZone;
};

USTRUCT()
struct FPBScorePointsData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString UserID;
	UPROPERTY(EditAnywhere)
	FName CharacterID;
	UPROPERTY(EditAnywhere)
	int32 Score;
};

USTRUCT()
struct FPBPlayerLeaveData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FDateTime TimePlayerLeave;
	UPROPERTY(EditAnywhere)
	FString UserID;
	UPROPERTY(EditAnywhere)
	int32 RoundID;
};

USTRUCT()
struct FPBBeKilledData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector VictimUserLocation;
	UPROPERTY(EditAnywhere)
	FString UserID;
	UPROPERTY(EditAnywhere)
	FString KillerID;
	UPROPERTY(EditAnywhere)
	FName CharacterID;
	UPROPERTY(EditAnywhere)
	FName VictimWeaponID;
	UPROPERTY(EditAnywhere)
	int32 VictimTeamID;
	UPROPERTY(EditAnywhere)
	TArray<FString> AssisterIDs;
};

USTRUCT()
struct FPBCharacterUsageTimeData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString UserID;
	UPROPERTY(EditAnywhere)
	FName CharacterID;
	UPROPERTY(EditAnywhere)
	TArray<FName> PickWeapons;
	UPROPERTY(EditAnywhere)
	TArray<FName> PickPod;
	UPROPERTY(EditAnywhere)
	FName PickMelee;
	UPROPERTY(EditAnywhere)
	FDateTime StartUsageTime;
	UPROPERTY(EditAnywhere)
	FDateTime EndtUsageTime;
	UPROPERTY(EditAnywhere)
	int32 KillStreak;
	UPROPERTY(EditAnywhere)
	int32 KillInOneLife;
};

USTRUCT()
struct FPBRoundEndData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FDateTime TimeRoundEnd;
	UPROPERTY(EditAnywhere)
	int32 RoundID;
	UPROPERTY(EditAnywhere)
	int32 RoundWinTeamID;
};

USTRUCT()
struct FPBEventTriggerRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Score;
	UPROPERTY(EditAnywhere)
	FText DisplayName;
};

USTRUCT()
struct FPBDelegateInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	USMStateInstance_Base* State;
	UPROPERTY(EditAnywhere)
	UObject* DelegateOwner;
};

USTRUCT()
struct FPBTrophyEventRow : public FPBStateMachineEventRow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString TrophyGroupID;
	UPROPERTY(EditAnywhere)
	bool bIsProcess;
	UPROPERTY(EditAnywhere)
	int32 Goal;
	UPROPERTY(EditAnywhere)
	EPBEventContext Context;
	UPROPERTY(EditAnywhere)
	EPBEventProgressUpdateWay ProgressUpdateWay;
};

USTRUCT()
struct FPBChallengeRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TArray<FName> EventIDArray;
	UPROPERTY(EditAnywhere)
	TArray<int32> EventLimitArray;
	UPROPERTY(EditAnywhere)
	EChallengeLogic EventLogic;
	UPROPERTY(EditAnywhere)
	int32 OverwriteLimitNum;
};

USTRUCT()
struct FPBChallengeSetRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TArray<FName> ChallengeSetIDArray;
	UPROPERTY(EditAnywhere)
	TArray<FName> ChallengeIDArray;
	UPROPERTY(EditAnywhere)
	EChallengeLogic InSetLogic;
};

USTRUCT()
struct FPBFieldModRoleGameSavedNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> RoleArray;
	UPROPERTY(EditAnywhere)
	TArray<FPBInventoryNetworkConfig> RoleInventoryNetworkConfigArray;
};

USTRUCT()
struct FPBFireComponentConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MinSpread;
	UPROPERTY(EditAnywhere)
	float MaxSpread;
	UPROPERTY(EditAnywhere)
	float RecoverSpreadRate;
	UPROPERTY(EditAnywhere)
	float SpreadDeltePreFiring;
};

USTRUCT()
struct FPBLobbyUserInfo_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText DisplayName;
};

USTRUCT()
struct FPBGameModeDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText GameModeName;
	UPROPERTY(EditAnywhere)
	FString MatchmakingString;
	UPROPERTY(EditAnywhere)
	FText GameModeSimpleDescreiption;
	UPROPERTY(EditAnywhere)
	FText GameModeDetailedDescription;
	UPROPERTY(EditAnywhere)
	TArray<FDataTableRowHandle> MapsForMatch;
	UPROPERTY(EditAnywhere)
	FText VictoryCondition;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> GameModeIcon;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> GameModeDetailedImage;
	UPROPERTY(EditAnywhere)
	TArray<FName> ApplicableModes;
	UPROPERTY(EditAnywhere)
	bool bAllyDamage;
	UPROPERTY(EditAnywhere)
	bool bTeamChange;
	UPROPERTY(EditAnywhere)
	int32 GameTime;
	UPROPERTY(EditAnywhere)
	int32 PlayerNum;
	UPROPERTY(EditAnywhere)
	int32 RoundNum;
	UPROPERTY(EditAnywhere)
	FText GameStartTip;
};

USTRUCT()
struct FPBModeInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ModeAliasName;
	UPROPERTY(EditAnywhere)
	FText ModeFullyName;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> ModeBadge;
	UPROPERTY(EditAnywhere)
	float EstimatedPlayTime;
};

USTRUCT()
struct FPBGameplayEventParam_GameStateReceiveGameModeClass : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AGameModeBase> GameModeClass;
};

USTRUCT()
struct FPBGameplayEventParam_PropsGameZoneSurviveZone : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	AActor* Actor;
};

USTRUCT()
struct FPBGameplayEventParam_PropsGameZoneFlagbaseRecycle : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBFlagBase* RecyclingBase;
	UPROPERTY(EditAnywhere)
	int32 RecycledFlagID;
	UPROPERTY(EditAnywhere)
	APlayerState* RecyclingPlayerPS;
};

USTRUCT()
struct FPBGameplayEventParam_OverBoostCoolDown : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBOverBoostModule* OnwerOverBoostModule;
	UPROPERTY(EditAnywhere)
	float CoolDownDuration;
};

USTRUCT()
struct FPBWeaponCustomScope : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ReceiverMain;
	UPROPERTY(EditAnywhere)
	TArray<FName> MuzzleScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> BarrelScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> HandGuardScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> ReceiverUpperScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> GripScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> SightOpticalScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> PointerScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> SightIronScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> AmmoStorageDeviceScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> StockScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> SuitScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> OrnamentScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> ProjectileScope;
	UPROPERTY(EditAnywhere)
	TArray<int32> CustomizedProjectileSequence;
};

USTRUCT()
struct FPBGameplayEventParam_OverBoostActivate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBOverBoostModule* OnwerOverBoostModule;
	UPROPERTY(EditAnywhere)
	float ActiveDuration;
};

USTRUCT()
struct FPBGameplayEventParam_BrakingDeactivate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBBrakingModule* OwnerBrakingModule;
};

USTRUCT()
struct FPBOriginalWeaponSuitePaintingRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBWeaponSuitePaintingDescription Description;
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> SlotAndWeaponSlotSkinPaintingIDMap;
};

USTRUCT()
struct FPBGameplayEventParam_BrakingActivate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBBrakingModule* OwnerBrakingModule;
};

USTRUCT()
struct FPBGameplayEventParam_CatchingEndCoolDown : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCatchingModule* OnwerCatchingModule;
};

USTRUCT()
struct FPBGameplayEventParam_CatchingStartCoolDown : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCatchingModule* OnwerCatchingModule;
	UPROPERTY(EditAnywhere)
	float CoolDownDuration;
};

USTRUCT()
struct FPBGameplayEventParam_CatchingUnlock : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCatchingModule* OnwerCatchingModule;
};

USTRUCT()
struct FPBWeaponSuiteDescription : public FPBItemTagDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
	UPROPERTY(EditAnywhere)
	FName StreamLevelTheme;
};

USTRUCT()
struct FPBGameplayEventParam_CatchingLocked : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCatchingModule* OnwerCatchingModule;
};

USTRUCT()
struct FPBGameplayEventParam_CatchingActivate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCatchingModule* OnwerCatchingModule;
};

USTRUCT()
struct FPBGameplayEventParam_DashCoolDown : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBDashModule* OnwerDashModule;
	UPROPERTY(EditAnywhere)
	float CoolDownDuration;
};

USTRUCT()
struct FPBGameplayEventParam_WeaponMounted : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OnwerCharacter;
};

USTRUCT()
struct FPBGameplayEventParam_BeMarked : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerState* BeMarkedPlayer;
};

USTRUCT()
struct FPBGameplayEventParam_AirPressureUpdate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OnwerCharacter;
	UPROPERTY(EditAnywhere)
	float AirPressure;
};

USTRUCT()
struct FPBGameplayEventParam_AirTightnessUpdate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OnwerCharacter;
	UPROPERTY(EditAnywhere)
	float AirTightness;
};

USTRUCT()
struct FPBGameplayEventParam_CharacterBeRescued : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* BeRescuedCharacter;
};

USTRUCT()
struct FPBGameplayEventParam_CharacterBeDisabled : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* BeDisabledCharacter;
};

USTRUCT()
struct FPBGameplayEventParam_StartCatching : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OnwerCharacter;
};

USTRUCT()
struct FPBGameplayEventParam_PodReloadInterrupt : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLauncher* CurrentPod;
};

USTRUCT()
struct FPBGameplayEventParam_PodReload : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLauncher* CurrentPod;
	UPROPERTY(EditAnywhere)
	float ReloadDuration;
};

USTRUCT()
struct FPBGameplayEventParam_PodUndeploy : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLauncher* CurrentPod;
};

USTRUCT()
struct FPBGameplayEventParam_WeaponInventoryUpdate : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBWeapon*> WeaponInventory;
};

USTRUCT()
struct FPBGameplayEventParam_WeaponReloadInterrupt : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBWeapon* CuurentDeployedWeapon;
};

USTRUCT()
struct FPBGameplayEventParam_WeaponReload : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBWeapon* CuurentDeployedWeapon;
	UPROPERTY(EditAnywhere)
	float ReloadDuration;
};

USTRUCT()
struct FPBGameplayEventParam_UndeployWeapon : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBWeapon* CuurentUndeployedWeapon;
};

USTRUCT()
struct FPBGameplayEventParam_DeployWeapon : public FGESEventParam
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBWeapon* CuurentDeployedWeapon;
};

USTRUCT()
struct FPBVehicleNetworkConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ID;
	UPROPERTY(EditAnywhere)
	FName SkinID;
};

USTRUCT()
struct FPBWeaponPart_GameSaved
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBSkinClass, FName> SkinClassMap;
};

USTRUCT()
struct FPlayerOverlays
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	ULocalPlayer* ThePlayer;
};

USTRUCT()
struct FPBGeneralInventoryItemUI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText ItemText;
	UPROPERTY(EditAnywhere)
	FText EquipingSlotText;
	UPROPERTY(EditAnywhere)
	FText PreOrderingSlotText;
	UPROPERTY(EditAnywhere)
	FText QuotaText;
	UPROPERTY(EditAnywhere)
	UTexture2D* ItemTexture;
};

USTRUCT()
struct FPBGeneralItem_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText ItemName;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	bool bIsLocking;
	UPROPERTY(EditAnywhere)
	bool bIsEquiping;
	UPROPERTY(EditAnywhere)
	bool bShowModify;
	UPROPERTY(EditAnywhere)
	bool bShowSight;
	UPROPERTY(EditAnywhere)
	bool bIsLockByPrice;
	UPROPERTY(EditAnywhere)
	bool bShowCSTMFunction;
	UPROPERTY(EditAnywhere)
	bool bShowQuota;
	UPROPERTY(EditAnywhere)
	int32 Price;
	UPROPERTY(EditAnywhere)
	UTexture2D* Icon;
	UPROPERTY(EditAnywhere)
	EPBItemGradeType GradeType;
	UPROPERTY(EditAnywhere)
	FText EquippedSlotText;
	UPROPERTY(EditAnywhere)
	FText QuotaText;
};

USTRUCT()
struct FPBGeneralWeaponPartSlot_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText CurrentEquipWeaponPartName;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	UTexture2D* CurrentEquipItemIcon;
	UPROPERTY(EditAnywhere)
	bool bDefaultSelect;
};

USTRUCT()
struct FPBHeatComponentConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	USoundBase* ThreatSound;
	UPROPERTY(EditAnywhere)
	float MinHeat;
	UPROPERTY(EditAnywhere)
	float MaxHeat;
	UPROPERTY(EditAnywhere)
	float MaxHeat_SpecialMobility;
	UPROPERTY(EditAnywhere)
	float CoolDownValuePerSecond;
	UPROPERTY(EditAnywhere)
	float CoolDownDelay;
	UPROPERTY(EditAnywhere)
	EPBHeatComponentType Type;
};

USTRUCT()
struct FPBMiniMapIconInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector WorldLocation;
	UPROPERTY(EditAnywhere)
	FVector2D Size;
	UPROPERTY(EditAnywhere)
	FVector2D position;
	UPROPERTY(EditAnywhere)
	UTexture2D* Texture;
	UPROPERTY(EditAnywhere)
	EPBCamp Camp;
	UPROPERTY(EditAnywhere)
	EPBMarkableType MarkableType;
	UPROPERTY(EditAnywhere)
	bool bMarked;
	UPROPERTY(EditAnywhere)
	bool bWeaponFired;
	UPROPERTY(EditAnywhere)
	bool bMobilityHeat;
	UPROPERTY(EditAnywhere)
	bool bIsLocal;
};

USTRUCT()
struct FPBMatchResultShowInfo_Team
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText MyTeam;
	UPROPERTY(EditAnywhere)
	FText OtherTeam;
	UPROPERTY(EditAnywhere)
	int32 MyScore;
	UPROPERTY(EditAnywhere)
	int32 OtherScore;
	UPROPERTY(EditAnywhere)
	EPBGameResult MatchResult;
};

USTRUCT()
struct FPBMessageInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBMessageBaseWidget> MessageClass;
	UPROPERTY(EditAnywhere)
	EPBMessageLocation MessageLocation;
	UPROPERTY(EditAnywhere)
	FText MessageText;
	UPROPERTY(EditAnywhere)
	bool bPersistent;
	UPROPERTY(EditAnywhere)
	float DisplayTime;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<APlayerState> RelatedPlayerState;
};

USTRUCT()
struct FPBImpulseGrenadeData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	float LifeTime;
	UPROPERTY(EditAnywhere)
	float InnerRadius;
	UPROPERTY(EditAnywhere)
	float OuterRadius;
	UPROPERTY(EditAnywhere)
	float InnerImpulseValue;
	UPROPERTY(EditAnywhere)
	float OuterImpulseValue;
	UPROPERTY(EditAnywhere)
	float EffectDuration;
};

USTRUCT()
struct FKeyBindData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName InputName;
	UPROPERTY(EditAnywhere)
	float AxisScale;
	UPROPERTY(EditAnywhere)
	FKey InputKey;
};

USTRUCT()
struct FPBLauncherMontageGroup
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UAnimMontage* LeftProps1P;
	UPROPERTY(EditAnywhere)
	UAnimMontage* LeftProps3P;
	UPROPERTY(EditAnywhere)
	UAnimMontage* RightProps1P;
	UPROPERTY(EditAnywhere)
	UAnimMontage* RightProps3P;
	UPROPERTY(EditAnywhere)
	float Duration;
};

USTRUCT()
struct FPBPodDefinitionRedirectionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName PodDefinitionID;
};

USTRUCT()
struct FPBPlayerScore
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString NickName;
	UPROPERTY(EditAnywhere)
	int32 Kills;
	UPROPERTY(EditAnywhere)
	float KDRate;
	UPROPERTY(EditAnywhere)
	int32 HeadShotCount;
	UPROPERTY(EditAnywhere)
	float HitRate;
	UPROPERTY(EditAnywhere)
	int32 Win;
};

USTRUCT()
struct FGameActivityGameMode
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString GameActivity;
	UPROPERTY(EditAnywhere)
	FString MatchmakingGameModeName;
};

USTRUCT()
struct FPBVisionData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UCurveFloat* MarkingTimeCurve;
};

USTRUCT()
struct FPBMarkableData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<UPBVisionMarkingComponent*, FPBVisionData> MarkerDataMap;
};

USTRUCT()
struct FPBModeToSearch
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FString> Modes;
};

USTRUCT()
struct FPBVisionMarkingConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UCurveFloat* MarkingTimeCurve;
	UPROPERTY(EditAnywhere)
	float CylinderStartHeight;
	UPROPERTY(EditAnywhere)
	float CylinderHeight;
	UPROPERTY(EditAnywhere)
	float CylinderRadius;
	UPROPERTY(EditAnywhere)
	float ConeStartHeight;
	UPROPERTY(EditAnywhere)
	float ConeHeight;
	UPROPERTY(EditAnywhere)
	float ConeDegrees;
	UPROPERTY(EditAnywhere)
	float VisionMarkingTime;
	UPROPERTY(EditAnywhere)
	float VisionUnMarkingTime;
};

USTRUCT()
struct FPBCountryRegionInfoRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString CountryRegion;
};

USTRUCT()
struct FPBSoundEventBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	int32 GameModePriority_Quick;
	UPROPERTY(EditAnywhere)
	int32 GameModePriority_Slow;
	UPROPERTY(EditAnywhere)
	float EventInterval_Quick;
	UPROPERTY(EditAnywhere)
	float EventInterval_Slow;
	UPROPERTY(EditAnywhere)
	float RemainingTime;
	UPROPERTY(EditAnywhere)
	EPBSoundEventType SoundType;
};

USTRUCT()
struct FPBMatchmakingRegionAddressRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText RegionAddressName;
	UPROPERTY(EditAnywhere)
	FText RegionDisplayName;
};

USTRUCT()
struct FPBMeleeWeaponDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBMeleeWeaponDescription Description;
	UPROPERTY(EditAnywhere)
	int32 Quota;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> MeleeWeaponClass;
};

USTRUCT()
struct FPBMemberInfo_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLobbyPlayerState* CurrentPlayerState;
	UPROPERTY(EditAnywhere)
	EPBMemberStatus MemberStatus;
	UPROPERTY(EditAnywhere)
	FString MemberName;
	UPROPERTY(EditAnywhere)
	FText MemberNameText;
	UPROPERTY(EditAnywhere)
	bool bIsMySelf;
	UPROPERTY(EditAnywhere)
	int32 PlayerLevel;
	UPROPERTY(EditAnywhere)
	FText PlayerLevelText;
	UPROPERTY(EditAnywhere)
	EPBSquadType SquadType;
	UPROPERTY(EditAnywhere)
	bool bIsSearching;
	UPROPERTY(EditAnywhere)
	UTexture2D* MemberAvatar;
};

USTRUCT()
struct FPBVehicleDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBVehicleDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBVehicleDescription Description;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> VehicleClass;
};

USTRUCT()
struct FPBMenuItemStyle
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FSlateBrush BackgroundBrush;
	UPROPERTY(EditAnywhere)
	FSlateBrush LeftArrowImage;
	UPROPERTY(EditAnywhere)
	FSlateBrush RightArrowImage;
};

USTRUCT()
struct FPBMenuSoundsStyle
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FSlateSound StartGameSound;
	UPROPERTY(EditAnywhere)
	FSlateSound ExitGameSound;
};

USTRUCT()
struct FPBSoundEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundBase> Sound;
	UPROPERTY(EditAnywhere)
	APBCharacter* Speaker;
};

USTRUCT()
struct FPBSoundEventPoolData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBSoundEvent> WaitingPool;
	UPROPERTY(EditAnywhere)
	TArray<FPBSoundEvent> FinishedPool;
	UPROPERTY(EditAnywhere)
	UAudioComponent* SoundAC;
};

USTRUCT()
struct FPBMenuStyle
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FSlateBrush HeaderBackgroundBrush;
	UPROPERTY(EditAnywhere)
	FSlateBrush LeftBackgroundBrush;
	UPROPERTY(EditAnywhere)
	FSlateBrush RightBackgroundBrush;
	UPROPERTY(EditAnywhere)
	FSlateSound MenuEnterSound;
	UPROPERTY(EditAnywhere)
	FSlateSound MenuBackSound;
	UPROPERTY(EditAnywhere)
	FSlateSound OptionChangeSound;
	UPROPERTY(EditAnywhere)
	FSlateSound MenuItemChangeSound;
};

USTRUCT()
struct FPBSquad_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBLobbyPlayerState*> Members;
	UPROPERTY(EditAnywhere)
	int32 CurrentMemberCount;
	UPROPERTY(EditAnywhere)
	FText CurrentMemberCountText;
};

USTRUCT()
struct FPBMobilityDefinitionRedirectionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName MobilityDefinitionID;
};

USTRUCT()
struct FPBMobilityDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText DisplayNameAbbreviation;
	UPROPERTY(EditAnywhere)
	float UseTimes;
	UPROPERTY(EditAnywhere)
	float CoolDown;
	UPROPERTY(EditAnywhere)
	float MaxSpeed;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> DisplayMesh;
};

USTRUCT()
struct FPBMobilityDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBMobilityDescription Description;
	UPROPERTY(EditAnywhere)
	int32 Quota;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> MobilityClass;
};

USTRUCT()
struct FPBSoundEventOther : public FPBSoundEventBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundBase> Sound;
};

USTRUCT()
struct FPBRoundRuleSetting
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 RoleSelectionTime;
	UPROPERTY(EditAnywhere)
	int32 PostRoleSelectionTime;
	UPROPERTY(EditAnywhere)
	int32 CountdownTime;
	UPROPERTY(EditAnywhere)
	int32 RoundTime;
	UPROPERTY(EditAnywhere)
	int32 WaitingPostRoundTime;
	UPROPERTY(EditAnywhere)
	int32 RoundGoalScore;
	UPROPERTY(EditAnywhere)
	bool bSwitchSide;
};

USTRUCT()
struct FPBModeRuleSetting
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 MaxPlayerNum;
	UPROPERTY(EditAnywhere)
	int32 MinPlayerNum;
	UPROPERTY(EditAnywhere)
	int32 MatchIntroTime;
	UPROPERTY(EditAnywhere)
	int32 ShowingMatchResultTime;
	UPROPERTY(EditAnywhere)
	int32 MatchEndingTime;
	UPROPERTY(EditAnywhere)
	TArray<FPBRoundRuleSetting> RoundsRuleSetting;
	UPROPERTY(EditAnywhere)
	int32 MaxTeamNum;
	UPROPERTY(EditAnywhere)
	int32 MatchGoalScore;
	UPROPERTY(EditAnywhere)
	bool bFriendFireSwitch;
	UPROPERTY(EditAnywhere)
	int32 AllowBeRescuedMaxNum;
	UPROPERTY(EditAnywhere)
	bool bAllowQuickRespawn;
	UPROPERTY(EditAnywhere)
	float QuickRespawnCoolDownTime;
	UPROPERTY(EditAnywhere)
	int32 RespawnWaveIntervalTime;
	UPROPERTY(EditAnywhere)
	float DamageSelfScale;
	UPROPERTY(EditAnywhere)
	bool bAllowSpectate;
	UPROPERTY(EditAnywhere)
	bool bAllowSpectateEnemy;
	UPROPERTY(EditAnywhere)
	TArray<FName> CharacterDefinitionIDScope;
	UPROPERTY(EditAnywhere)
	bool bHardcoreMode;
	UPROPERTY(EditAnywhere)
	bool bDeveloperMode;
};

USTRUCT()
struct FPBChatRoomStyle
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText ChatRoomTypeText;
	UPROPERTY(EditAnywhere)
	FLinearColor ChatRoomColor;
};

USTRUCT()
struct FPBRoomMaximumSetting
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<float> MaxRoundTime;
	UPROPERTY(EditAnywhere)
	TArray<int32> MaxRoundNum;
	UPROPERTY(EditAnywhere)
	TArray<int32> MaxPlayerNum;
};

USTRUCT()
struct FPBGameMusicConfig : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundBase> Music;
	UPROPERTY(EditAnywhere)
	float FadeOutDuration;
};

USTRUCT()
struct FPBMotionSensorData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	float MaxFlyDuration;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	float DelayScanTime;
	UPROPERTY(EditAnywhere)
	float ScanRadius;
	UPROPERTY(EditAnywhere)
	float ScanDuration;
};

USTRUCT()
struct FPBOptionsStyle
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FSlateSound AcceptChangesSound;
	UPROPERTY(EditAnywhere)
	FSlateSound DiscardChangesSound;
};

USTRUCT()
struct FPBGameMapDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText MapNickName;
	UPROPERTY(EditAnywhere)
	FText MapDescription;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> Image;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> BackgroundImage;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> SelectImage;
	UPROPERTY(EditAnywhere)
	int32 ID;
	UPROPERTY(EditAnywhere)
	FSoftObjectPath Map;
};

USTRUCT()
struct FPBOnOptionsChanged
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBInputSecondMappingDataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText InputDes;
	UPROPERTY(EditAnywhere)
	TArray<FName> MappingInputActionName;
	UPROPERTY(EditAnywhere)
	TArray<FName> MappingInputAxisName;
	UPROPERTY(EditAnywhere)
	float AxisScale;
	UPROPERTY(EditAnywhere)
	int32 NonConflictGroup;
};

USTRUCT()
struct FPBStoreProductRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBStoreProductDescription Description;
	UPROPERTY(EditAnywhere)
	TArray<FPBProductPaymentMethod> PaymentMethodArray;
	UPROPERTY(EditAnywhere)
	bool bIsDisplay;
	UPROPERTY(EditAnywhere)
	TArray<FName> RewardItemList;
};

USTRUCT()
struct FPBOptionTableRowBase : public FPBTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Title;
	UPROPERTY(EditAnywhere)
	FText Des;
	UPROPERTY(EditAnywhere)
	bool bEffectiveImmediately;
	UPROPERTY(EditAnywhere)
	bool bAutoSave;
};

USTRUCT()
struct FPBEnumOption : public FPBOptionTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FText> OptionTitles;
	UPROPERTY(EditAnywhere)
	TArray<FPBEnumOptionItem> OptionValues;
	UPROPERTY(EditAnywhere)
	uint8 DefaultValue;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBSettingOption> SettingOptionClass;
};

USTRUCT()
struct FPBFloatOption : public FPBOptionTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DefaultValue;
	UPROPERTY(EditAnywhere)
	float MinValue;
	UPROPERTY(EditAnywhere)
	float MaxValue;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBSettingOption> SettingOptionClass;
};

USTRUCT()
struct FPBTrapGrenadeData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Speed;
	UPROPERTY(EditAnywhere)
	float LifeTime;
	UPROPERTY(EditAnywhere)
	float ActivationDelay;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	FPBRadialDamageParams RadialDamageParams;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> DamageType;
};

USTRUCT()
struct FPBIntOption : public FPBOptionTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 DefaultValue;
};

USTRUCT()
struct FPBBoolOption : public FPBOptionTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool DefaultValue;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBSettingOption> SettingOptionClass;
};

USTRUCT()
struct FPBPawnMontageGroup
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UAnimMontage* Pawn1P;
	UPROPERTY(EditAnywhere)
	UAnimMontage* Pawn3P;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* IdlePose;
	UPROPERTY(EditAnywhere)
	float Duration;
};

USTRUCT()
struct FPBOverBoostMovementConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float FlyForceMultiplier;
	UPROPERTY(EditAnywhere)
	float JetForceMultiplier;
	UPROPERTY(EditAnywhere)
	float MaxFlySpeedMultiplier;
	UPROPERTY(EditAnywhere)
	float MaxJetSpeedMultiplier;
	UPROPERTY(EditAnywhere)
	float FlyFOVInterpSpeed;
	UPROPERTY(EditAnywhere)
	float JetFOVInterpSpeed;
	UPROPERTY(EditAnywhere)
	float FOVMultiplier;
};

USTRUCT()
struct FPBOverBoostConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DelayActivate;
	UPROPERTY(EditAnywhere)
	float Duration;
	UPROPERTY(EditAnywhere)
	float CoolDownTime;
};

USTRUCT()
struct FPBAchievementStatInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	UTexture2D* ImageInfo;
	UPROPERTY(EditAnywhere)
	int32 Count;
};

USTRUCT()
struct FMatchResultPersonalInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsSpectator;
	UPROPERTY(EditAnywhere)
	int32 ExpMulti;
	UPROPERTY(EditAnywhere)
	TMap<FString, int32> UnlockItem;
	UPROPERTY(EditAnywhere)
	int32 HeadShotCount;
	UPROPERTY(EditAnywhere)
	float Accuracy;
	UPROPERTY(EditAnywhere)
	int32 MaxKillDistance;
	UPROPERTY(EditAnywhere)
	int32 AvgKillDistance;
	UPROPERTY(EditAnywhere)
	int32 SPM;
	UPROPERTY(EditAnywhere)
	int32 MaxKillStreakCount;
	UPROPERTY(EditAnywhere)
	int32 Score;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 Death;
	UPROPERTY(EditAnywhere)
	int32 Assist;
	UPROPERTY(EditAnywhere)
	float KDA;
	UPROPERTY(EditAnywhere)
	int32 TeamID;
	UPROPERTY(EditAnywhere)
	int32 PlayerArraySelfIndex;
	UPROPERTY(EditAnywhere)
	TArray<FPBAchievementStatInfo> CombatAchievementStat;
};

USTRUCT()
struct FMatchResultInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPlayerMatchResultInfo> PlayersInfo;
	UPROPERTY(EditAnywhere)
	FString MapName;
	UPROPERTY(EditAnywhere)
	EPBGameMode GameMode;
	UPROPERTY(EditAnywhere)
	int32 MatchTime;
	UPROPERTY(EditAnywhere)
	TArray<int32> TeamScore;
	UPROPERTY(EditAnywhere)
	FMatchResultPersonalInfo PersonalMatchResultInfo;
};

USTRUCT()
struct FPBExplodedDamageSettlement
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector ExplodedLocation;
};

USTRUCT()
struct FPBStyle_Player
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString DisplayName;
	UPROPERTY(EditAnywhere)
	UTexture2D* Avatar;
	UPROPERTY(EditAnywhere)
	EPBOnlineState OnlineState;
	UPROPERTY(EditAnywhere)
	EPBPlayerStatus PlayerStatus;
};

USTRUCT()
struct FPBPelletObjectPoolSettings
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBPellet> Pellet;
	UPROPERTY(EditAnywhere)
	int32 PoolSize;
};

USTRUCT()
struct FPBArmorySaved
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> OwnedItems;
	UPROPERTY(EditAnywhere)
	int32 UnlockPoint;
	UPROPERTY(EditAnywhere)
	int32 UsedUnlockPoint;
	UPROPERTY(EditAnywhere)
	int32 Coin;
	UPROPERTY(EditAnywhere)
	int32 UsedCoin;
};

USTRUCT()
struct FDisplayBestMatchInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText ModeName;
	UPROPERTY(EditAnywhere)
	FText MapName;
	UPROPERTY(EditAnywhere)
	UTexture2D* MapImageInfo;
	UPROPERTY(EditAnywhere)
	FString KDA;
	UPROPERTY(EditAnywhere)
	int32 Kills;
	UPROPERTY(EditAnywhere)
	int32 Deaths;
	UPROPERTY(EditAnywhere)
	int32 Assists;
	UPROPERTY(EditAnywhere)
	int32 Score;
	UPROPERTY(EditAnywhere)
	UTexture2D* BestAchievementImageInfo;
	UPROPERTY(EditAnywhere)
	FText BestAchievementName;
};

USTRUCT()
struct FDisplayMatchStat
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString KDA;
	UPROPERTY(EditAnywhere)
	int32 Kills;
	UPROPERTY(EditAnywhere)
	int32 Deaths;
	UPROPERTY(EditAnywhere)
	int32 Assists;
	UPROPERTY(EditAnywhere)
	FString WinningRate;
	UPROPERTY(EditAnywhere)
	int32 Wins;
	UPROPERTY(EditAnywhere)
	int32 Defeats;
	UPROPERTY(EditAnywhere)
	int32 Draws;
};

USTRUCT()
struct FPBPlayerInfo_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerState* PlayerState;
	UPROPERTY(EditAnywhere)
	FText PlayerName;
	UPROPERTY(EditAnywhere)
	int32 Score;
	UPROPERTY(EditAnywhere)
	FText ScoreText;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	FText KillText;
	UPROPERTY(EditAnywhere)
	int32 Death;
	UPROPERTY(EditAnywhere)
	FText DeathText;
	UPROPERTY(EditAnywhere)
	int32 Assist;
	UPROPERTY(EditAnywhere)
	FText AssistText;
	UPROPERTY(EditAnywhere)
	FText ping;
	UPROPERTY(EditAnywhere)
	FName RoleId;
	UPROPERTY(EditAnywhere)
	int32 PlayerLevel;
	UPROPERTY(EditAnywhere)
	FText PlayerLevelText;
	UPROPERTY(EditAnywhere)
	bool bMute;
	UPROPERTY(EditAnywhere)
	bool bBlockingPlayer;
	UPROPERTY(EditAnywhere)
	bool bIsSelf;
	UPROPERTY(EditAnywhere)
	bool bIsSpeaking;
	UPROPERTY(EditAnywhere)
	bool bIsDying;
	UPROPERTY(EditAnywhere)
	bool bIsFocus;
	UPROPERTY(EditAnywhere)
	EPBCamp CampFlag;
	UPROPERTY(EditAnywhere)
	EPBTeamMemberState TeamMemberState;
	UPROPERTY(EditAnywhere)
	EPBAllyIconState AllyState;
	UPROPERTY(EditAnywhere)
	EPBHostileIconState HostileState;
};

USTRUCT()
struct FPBCharacterLevels
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> CharacterIds;
	UPROPERTY(EditAnywhere)
	TArray<int32> CharacterLevels;
};

USTRUCT()
struct FPBBeHitInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerState* InstigatorPlayer;
	UPROPERTY(EditAnywhere)
	AActor* DamageCauser;
	UPROPERTY(EditAnywhere)
	float Damage;
	UPROPERTY(EditAnywhere)
	FDamageEvent DamageEvent;
	UPROPERTY(EditAnywhere)
	FDateTime BeHitDateTime;
};

USTRUCT()
struct FPBInGameData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 KillInOneMagazine;
	UPROPERTY(EditAnywhere)
	APBPlayerState* LastBreakAirTightnessPlayer;
	UPROPERTY(EditAnywhere)
	TArray<FPBBeHitInfo> BeHitHistory;
	UPROPERTY(EditAnywhere)
	APBCapturableZoneV2* CapturingCapturableZone;
	UPROPERTY(EditAnywhere)
	int32 EMPHitCount;
	UPROPERTY(EditAnywhere)
	TArray<AActor*> DamageCausers;
	UPROPERTY(EditAnywhere)
	int32 FixSpaceSuitCount;
	UPROPERTY(EditAnywhere)
	bool bIsInCaptureZone;
};

USTRUCT()
struct FPBMarkAssistInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerState* MarkPlayer;
	UPROPERTY(EditAnywhere)
	FName CharacterID;
	UPROPERTY(EditAnywhere)
	bool bIsMarkBySensor;
};

USTRUCT()
struct FPBAttackAssistInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DurationTime;
	UPROPERTY(EditAnywhere)
	AActor* DamageCauser;
	UPROPERTY(EditAnywhere)
	FName CharacterID;
};

USTRUCT()
struct FPBProjectileArray
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBProjectileBase*> Array;
};

USTRUCT()
struct FPBRankList
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBBoardRank> RankListArray;
};

USTRUCT()
struct FPBGameModePlotImageDefinitionRow : public FPBTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> PlotImage;
};

USTRUCT()
struct FPBPointImpulseDamageEvent
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBFaceIndexArray
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<int32> FaceIndexArray;
};

USTRUCT()
struct FVertexColorFaceMap
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FColor, FPBFaceIndexArray> VertexColorFaceMap;
};

USTRUCT()
struct FUserSimpleInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 TotalExp;
};

USTRUCT()
struct FPBProgressionItemRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBProgressionType Type;
	UPROPERTY(EditAnywhere)
	FName ProgressionID;
	UPROPERTY(EditAnywhere)
	FText Description;
};

USTRUCT()
struct FPBRadialDamageEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UTexture2D* InstigatorTexture;
};

USTRUCT()
struct FPBProgressionGridItemInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Column;
	UPROPERTY(EditAnywhere)
	uint8 ColumnSpan;
	UPROPERTY(EditAnywhere)
	int32 Row;
	UPROPERTY(EditAnywhere)
	uint8 RowSpan;
};

USTRUCT()
struct FPBProgressionBranchInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBProgressionGridItemInfo GridItemInfo;
	UPROPERTY(EditAnywhere)
	EPBProgressionTreeBranchType BranchType;
};

USTRUCT()
struct FRecentPlayUsersMapWrapper
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FUniqueNetIdRepl, FDateTime> RecentPlayUsers;
};

USTRUCT()
struct FPBProgressionNode
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText NodeId;
	UPROPERTY(EditAnywhere)
	EPBProgressionNodeType Type;
};

USTRUCT()
struct FPBProgressionNodeRow : public FPBTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ContractId;
	UPROPERTY(EditAnywhere)
	FName PreNodeId;
	UPROPERTY(EditAnywhere)
	TArray<FName> PostNodeIdArray;
	UPROPERTY(EditAnywhere)
	TArray<FName> PreDisplayNodeIdArray;
	UPROPERTY(EditAnywhere)
	EPBProgressionNodeType NodeType;
};

USTRUCT()
struct FInstantHitInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector Origin;
	UPROPERTY(EditAnywhere)
	float ReticleSpread;
	UPROPERTY(EditAnywhere)
	int32 RandomSeed;
};

USTRUCT()
struct FPBRayProjectileBaseConfig_Replace
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, float> PenetrationLevelMap;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> WidgetClass;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> ProjectileImpactTemplate;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UParticleSystem> ProjectileAttachableImpactFX;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UParticleSystem> BulletTrailFX;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UNiagaraSystem> NiagaraBulletTrailFX;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> MiniMapIcon;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundBase> Sound;
	UPROPERTY(EditAnywhere)
	float SoundSpeed;
	UPROPERTY(EditAnywhere)
	float SoundRange;
	UPROPERTY(EditAnywhere)
	float BulletSpeed;
	UPROPERTY(EditAnywhere)
	float BulletLifeSpan;
	UPROPERTY(EditAnywhere)
	bool bShouldExploedeBeforeTheEndOfLife;
	UPROPERTY(EditAnywhere)
	bool bShouldShowSmokeTrail;
	UPROPERTY(EditAnywhere)
	EPBRayProjectileTypes ProjectileType;
};

USTRUCT()
struct FPBNormalDamageConfig_Replace
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBHitZone, float> HitZoneDamageModifierMap;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	float ArmorDamage;
	UPROPERTY(EditAnywhere)
	EPBBodyPenetrationType BodyPenetrationType;
};

USTRUCT()
struct FPBEMPConfig_Replace
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRadialDamageParams BaseRadialDamage;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UParticleSystem> Effect;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundCue> EMPBlastSound;
	UPROPERTY(EditAnywhere)
	bool bEnable;
};

USTRUCT()
struct FPBExplosionConfig_Replace
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRadialDamageParams BaseRadialDamage;
	UPROPERTY(EditAnywhere)
	FPBRadialDamageParams ArmorRadialDamage;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UParticleSystem> Effect;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundCue> ExplosionSound;
	UPROPERTY(EditAnywhere)
	int32 ExplosionNumber;
	UPROPERTY(EditAnywhere)
	bool bEnable;
};

USTRUCT()
struct FPBStunConfig_Replace
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRadialDamageParams BaseRadialDamage;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundCue> StunExplosionSound;
	UPROPERTY(EditAnywhere)
	bool bEnable;
};

USTRUCT()
struct FPBImpulseConfig_Replace
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float HitImpulse;
	UPROPERTY(EditAnywhere)
	float KillImpulse;
	UPROPERTY(EditAnywhere)
	bool bEnableExplosion;
	UPROPERTY(EditAnywhere)
	FPBRadialDamageParams BaseRadialDamage;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
};

USTRUCT()
struct FPBRayProjectileConfigRow_Replace : public FPBTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRayProjectileBaseConfig_Replace BaseConfig;
	UPROPERTY(EditAnywhere)
	FPBNormalDamageConfig_Replace DamageConfig;
	UPROPERTY(EditAnywhere)
	FPBEMPConfig_Replace EMPConfig;
	UPROPERTY(EditAnywhere)
	FPBExplosionConfig_Replace ExplosionConfig;
	UPROPERTY(EditAnywhere)
	FPBStunConfig_Replace StunConfig;
	UPROPERTY(EditAnywhere)
	FPBDetonatorConfig_Replace DetonatorConfig;
	UPROPERTY(EditAnywhere)
	FPBImpulseConfig_Replace ImpulseConfig;
};

USTRUCT()
struct FFireTriggerConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float InputThreshold;
	UPROPERTY(EditAnywhere)
	float InputFireSpace;
	UPROPERTY(EditAnywhere)
	float InputResetSpace;
};

USTRUCT()
struct FClipConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 AmmoPerClip;
	UPROPERTY(EditAnywhere)
	int32 InitialClips;
	UPROPERTY(EditAnywhere)
	int32 WarningAmmo;
	UPROPERTY(EditAnywhere)
	int32 CriticalWarningAmmo;
};

USTRUCT()
struct FPBModifyDataBase : public FPBTableRowBase
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBRayProejctileModifyData_BaseConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Class ProjectileImpactTemplate;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Object ProjectileAttachableImpactFX;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Object BulletTrailFX;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Object NiagaraBulletTrailFX;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Float BulletSpeed;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Float BulletLifeSpan;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Bool ShouldExploedeBeforeTheEndOfLife;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Bool ShouldShowSmokeTrail;
};

USTRUCT()
struct FPBRayProejctileModifyData_EMPConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_PBRadialDamageParams BaseRadialDamage;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Class DamageType;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Bool Enable;
};

USTRUCT()
struct FPBRayProejctileModifyData_ExplosionConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_PBRadialDamageParams BaseRadialDamage;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_PBRadialDamageParams ArmorRadialDamage;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Class DamageType;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Bool Enable;
};

USTRUCT()
struct FPBRayProejctileModifyData_StunConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_PBRadialDamageParams BaseRadialDamage;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Class DamageType;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Float HitDamage;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Bool Enable;
};

USTRUCT()
struct FPBRayProejctileModifyData_DetonatorConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Float Radius;
	UPROPERTY(EditAnywhere)
	FPBValueModifyData_Bool Enable;
};

USTRUCT()
struct FPBRayProejctileModifyData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRayProejctileModifyData_BaseConfig BaseConfigModifyData;
	UPROPERTY(EditAnywhere)
	FPBRayProejctileModifyData_NormalDamage NormalDamageModifyData;
	UPROPERTY(EditAnywhere)
	FPBRayProejctileModifyData_EMPConfig EMPConfigModifyData;
	UPROPERTY(EditAnywhere)
	FPBRayProejctileModifyData_ExplosionConfig ExplosionConfigModifyData;
	UPROPERTY(EditAnywhere)
	FPBRayProejctileModifyData_StunConfig StunConfigModifyData;
	UPROPERTY(EditAnywhere)
	FPBRayProejctileModifyData_DetonatorConfig DetonatorConfigModifyData;
};

USTRUCT()
struct FPBWeaponDefinitionRedirectionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName WeaponDefinitionID;
};

USTRUCT()
struct FFireModeConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 BurstFireNum;
};

USTRUCT()
struct FPBWeaponPartLoadout
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ID;
	UPROPERTY(EditAnywhere)
	FName SkinID;
	UPROPERTY(EditAnywhere)
	FName SkinPaintingID;
	UPROPERTY(EditAnywhere)
	FName SpecileSlotID;
	UPROPERTY(EditAnywhere)
	FName OrnamentID;
};

USTRUCT()
struct FPBWeaponPartSkinDescription : public FPBItemTagDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
	UPROPERTY(EditAnywhere)
	FName StreamLevelTheme;
};

USTRUCT()
struct FPBWeaponPartSkinDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBWeaponPartSkinDescription Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBWeaponPartSkinAsset> Mesh1PSkinInfo;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBWeaponPartSkinAsset> Mesh3PSkinInfo;
	UPROPERTY(EditAnywhere)
	TArray<FName> SkinPaintingIDArray;
};

USTRUCT()
struct FPBProximityFuseGrenadeData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> PierceDamageType;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> ExplosionDamageType;
	UPROPERTY(EditAnywhere)
	float PierceDamage;
	UPROPERTY(EditAnywhere)
	float ExplosionDamage;
	UPROPERTY(EditAnywhere)
	float SafeDistance;
	UPROPERTY(EditAnywhere)
	float MaximumDistance;
	UPROPERTY(EditAnywhere)
	float DeadlyRadius;
	UPROPERTY(EditAnywhere)
	float DamageRadius;
	UPROPERTY(EditAnywhere)
	float Speed;
};

USTRUCT()
struct FPBDailyRewardRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName RewardItemID;
	UPROPERTY(EditAnywhere)
	int32 Amount;
};

USTRUCT()
struct FPBWeaponConfigModifyData : public FPBModifyDataBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString HeatOfSingleShot;
	UPROPERTY(EditAnywhere)
	FString Recoil;
	UPROPERTY(EditAnywhere)
	FString BulletInstantImpulseScale;
	UPROPERTY(EditAnywhere)
	FString SubRoundSpreadZY;
	UPROPERTY(EditAnywhere)
	FString SubRoundSmallSpreadZY;
	UPROPERTY(EditAnywhere)
	FString SubRoundNum;
	UPROPERTY(EditAnywhere)
	FString UseSmallSpreadNum;
	UPROPERTY(EditAnywhere)
	FString BulletSpreadMapCurve;
	UPROPERTY(EditAnywhere)
	FString UseSpreadOnSubRound;
	UPROPERTY(EditAnywhere)
	FString BulletTrailFX;
	UPROPERTY(EditAnywhere)
	FString NiagaraBulletTrailFX;
	UPROPERTY(EditAnywhere)
	FString ProjectileAttachableImpactFX;
	UPROPERTY(EditAnywhere)
	FString ProjectileImpactTemplate;
	UPROPERTY(EditAnywhere)
	FString EMPBlastSound;
	UPROPERTY(EditAnywhere)
	FString ExplosiveBlastSound;
	UPROPERTY(EditAnywhere)
	FString StunExplosiveBlastSound;
	UPROPERTY(EditAnywhere)
	FString ShouldAttachToImpactPoint;
	UPROPERTY(EditAnywhere)
	FString AmmoPerClip;
	UPROPERTY(EditAnywhere)
	FString InitialClips;
	UPROPERTY(EditAnywhere)
	FString WarningAmmo;
	UPROPERTY(EditAnywhere)
	FString CriticalWarningAmmo;
	UPROPERTY(EditAnywhere)
	FString MaxAmmo;
	UPROPERTY(EditAnywhere)
	FString BurstFireNum;
	UPROPERTY(EditAnywhere)
	FString AutoFireSwitch;
	UPROPERTY(EditAnywhere)
	FString BurstFireSwitch;
	UPROPERTY(EditAnywhere)
	FString FireModeDisplayType;
	UPROPERTY(EditAnywhere)
	FString InputThreshold;
	UPROPERTY(EditAnywhere)
	FString InputFireSpace;
	UPROPERTY(EditAnywhere)
	FString InputResetSpace;
	UPROPERTY(EditAnywhere)
	FString ApplyPreFireToContinuousShot;
	UPROPERTY(EditAnywhere)
	FString ApplyPostFireToContinuousShot;
	UPROPERTY(EditAnywhere)
	FString SkipLastShotPostFire;
	UPROPERTY(EditAnywhere)
	FString CanPreFireInterruptPostFire;
	UPROPERTY(EditAnywhere)
	FString PreFireDuration;
	UPROPERTY(EditAnywhere)
	FString FireDuration;
	UPROPERTY(EditAnywhere)
	FString BurstPerFireDuration;
	UPROPERTY(EditAnywhere)
	FString PerBurstInterval;
	UPROPERTY(EditAnywhere)
	FString PostFireDuration;
	UPROPERTY(EditAnywhere)
	FString CanBeSkippable;
	UPROPERTY(EditAnywhere)
	FString FiringSkippableTime;
	UPROPERTY(EditAnywhere)
	FString BulletConsumePerShot;
	UPROPERTY(EditAnywhere)
	FString TouchWallState;
	UPROPERTY(EditAnywhere)
	FString FatiguePerShot;
	UPROPERTY(EditAnywhere)
	FString FatigueDecayDelay;
	UPROPERTY(EditAnywhere)
	FString FatigueDecayInterval;
	UPROPERTY(EditAnywhere)
	FString FatigueDecayCurve;
	UPROPERTY(EditAnywhere)
	FString RecoilPatternCurve;
	UPROPERTY(EditAnywhere)
	FString RecoilPatternScaler;
	UPROPERTY(EditAnywhere)
	FString CenterSpeed;
	UPROPERTY(EditAnywhere)
	FString CanCenterModifier;
	UPROPERTY(EditAnywhere)
	FString RecoilVerticalRandomRange;
	UPROPERTY(EditAnywhere)
	FString RecoilVerticalRandomExcludedRange;
	UPROPERTY(EditAnywhere)
	FString RecoilHorizontalRandomRange;
	UPROPERTY(EditAnywhere)
	FString RecoilHorizontalRandomExcludedRange;
	UPROPERTY(EditAnywhere)
	FString SpringVerticalMass;
	UPROPERTY(EditAnywhere)
	FString SpringVerticalStiffness;
	UPROPERTY(EditAnywhere)
	FString SpringVerticalCriticalDampingFactor;
	UPROPERTY(EditAnywhere)
	FString SpringHorizontalMass;
	UPROPERTY(EditAnywhere)
	FString SpringHorizontalStiffness;
	UPROPERTY(EditAnywhere)
	FString SpringHorizontalCriticalDampingFactor;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalIdleCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalSlowlyMovingCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalRunningCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalDashCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalCaughtCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalBrakingCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalIdleScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalSlowlyMovingScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalRunningScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalDashScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalCaughtScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalBrakingScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingIdleCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingSlowlyMovingCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingRunningCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingDashCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingCaughtCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingBrakingCurve;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingIdleScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingSlowlyMovingScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingRunningScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingDashScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingCaughtScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingBrakingScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_NormalCharStatusScaler;
	UPROPERTY(EditAnywhere)
	FString Spread_TargettingCharStatusScaler;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadDuration;
	UPROPERTY(EditAnywhere)
	FString PreReloadDuration;
	UPROPERTY(EditAnywhere)
	FString ReloadDuration;
	UPROPERTY(EditAnywhere)
	FString PostReloadDuration;
	UPROPERTY(EditAnywhere)
	FString PreEmptyReloadDuration;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadDuration;
	UPROPERTY(EditAnywhere)
	FString PostEmptyReloadDuration;
	UPROPERTY(EditAnywhere)
	FString PerBulletReloadDuration;
	UPROPERTY(EditAnywhere)
	FString ReloadType;
	UPROPERTY(EditAnywhere)
	FString EmptyClipReloadDelay;
	UPROPERTY(EditAnywhere)
	FString RoundNumInChamber;
	UPROPERTY(EditAnywhere)
	FString ReloadBulletInPreEmptyReload;
	UPROPERTY(EditAnywhere)
	FString UseTacReload;
	UPROPERTY(EditAnywhere)
	FString TacReloadResetPostFire;
	UPROPERTY(EditAnywhere)
	FString PreReloadResetPostFire;
	UPROPERTY(EditAnywhere)
	FString PostReloadResetPostFire;
	UPROPERTY(EditAnywhere)
	FString PreReloadInterruptPostFire;
	UPROPERTY(EditAnywhere)
	FString CanLoopReload;
	UPROPERTY(EditAnywhere)
	FString Mass;
	UPROPERTY(EditAnywhere)
	FString MassScaler;
	UPROPERTY(EditAnywhere)
	FString StandardMinMass;
	UPROPERTY(EditAnywhere)
	FString StandardMaxMass;
	UPROPERTY(EditAnywhere)
	FString PickUpDuration;
	UPROPERTY(EditAnywhere)
	FString EquipDuration;
	UPROPERTY(EditAnywhere)
	FString UnequipDuration;
	UPROPERTY(EditAnywhere)
	FString EquipUnskippableDuration;
	UPROPERTY(EditAnywhere)
	FString UnequipSkippableDuration;
	UPROPERTY(EditAnywhere)
	FString DragVelocityScale;
	UPROPERTY(EditAnywhere)
	FString DragVelocityScalePhase2;
	UPROPERTY(EditAnywhere)
	FString AutoTargettingRadius;
	UPROPERTY(EditAnywhere)
	FString PreciseZoneRadius;
	UPROPERTY(EditAnywhere)
	FString SweetSpotRadius;
	UPROPERTY(EditAnywhere)
	FString SweetSpotInputScalerFStringCurve;
	UPROPERTY(EditAnywhere)
	FString DragVelocityModifyFStringCurve;
	UPROPERTY(EditAnywhere)
	FString ApplyDragInBodyBox;
	UPROPERTY(EditAnywhere)
	FString OverrideAimingConfig;
	UPROPERTY(EditAnywhere)
	FString EnableGunFunnelDistance;
	UPROPERTY(EditAnywhere)
	FString GunFunnelNearestDistance;
	UPROPERTY(EditAnywhere)
	FString GunFunnelFurthestDistance;
	UPROPERTY(EditAnywhere)
	FString GunFunnelSwitch;
	UPROPERTY(EditAnywhere)
	FString Mesh1PCustomFOVAngle_Normal;
	UPROPERTY(EditAnywhere)
	FString Mesh1PCustomFOVAngle_ADS;
	UPROPERTY(EditAnywhere)
	float DOF_FOV_Multiplier_Override;
	UPROPERTY(EditAnywhere)
	FString AimingFOVMultiplier;
	UPROPERTY(EditAnywhere)
	FString ADS_TargetingDuration;
	UPROPERTY(EditAnywhere)
	FString ADS_UnTargetingDuration;
	UPROPERTY(EditAnywhere)
	FString ADSFOV_InterpSpeed;
	UPROPERTY(EditAnywhere)
	FString ApplyCharStatusChangePercentage;
	UPROPERTY(EditAnywhere)
	FString ApplyADSFOVChangePercentage;
	UPROPERTY(EditAnywhere)
	FString PlayStartADSSoundPercentage;
	UPROPERTY(EditAnywhere)
	FString PlayStopADSSoundPercentage;
	UPROPERTY(EditAnywhere)
	FString bCanReloadWhenAiming;
	UPROPERTY(EditAnywhere)
	FString AimTraceLength;
	UPROPERTY(EditAnywhere)
	FString StraightRange;
	UPROPERTY(EditAnywhere)
	FString BlendRange;
	UPROPERTY(EditAnywhere)
	FString SelfDestroyTime;
	UPROPERTY(EditAnywhere)
	FString PickUpClass;
	UPROPERTY(EditAnywhere)
	FString MuzzleFX;
	UPROPERTY(EditAnywhere)
	FString MuzzleFX1P;
	UPROPERTY(EditAnywhere)
	FString MuzzleFX3P;
	UPROPERTY(EditAnywhere)
	FString MeleeCameraShake;
	UPROPERTY(EditAnywhere)
	FString FireCameraShake;
	UPROPERTY(EditAnywhere)
	FString FireInADSCameraShake;
	UPROPERTY(EditAnywhere)
	FString FireForceFeedback;
	UPROPERTY(EditAnywhere)
	FString RefillingSound;
	UPROPERTY(EditAnywhere)
	FString MeleeSound;
	UPROPERTY(EditAnywhere)
	FString MeleeLoopSound;
	UPROPERTY(EditAnywhere)
	FString MeleeFinishSound;
	UPROPERTY(EditAnywhere)
	FString OutOfAmmoSound;
	UPROPERTY(EditAnywhere)
	FString ReloadSound;
	UPROPERTY(EditAnywhere)
	FString FireSound1P;
	UPROPERTY(EditAnywhere)
	FString FireSound3P;
	UPROPERTY(EditAnywhere)
	FString FireLoopSound1P;
	UPROPERTY(EditAnywhere)
	FString FireLoopSound3P;
	UPROPERTY(EditAnywhere)
	FString FireFinishSound;
	UPROPERTY(EditAnywhere)
	FString EmptyClipClickSound;
	UPROPERTY(EditAnywhere)
	FString EquipSound;
	UPROPERTY(EditAnywhere)
	FString UnEquipSound;
	UPROPERTY(EditAnywhere)
	FString FireAmbientSound;
	UPROPERTY(EditAnywhere)
	FString StartADSSound;
	UPROPERTY(EditAnywhere)
	FString StopADSSound;
	UPROPERTY(EditAnywhere)
	FString LoopedFireSound;
	UPROPERTY(EditAnywhere)
	FString AimingPose;
	UPROPERTY(EditAnywhere)
	FString IdlePose;
	UPROPERTY(EditAnywhere)
	FString ReloadingAimingPose;
	UPROPERTY(EditAnywhere)
	FString CQBAimingPose;
	UPROPERTY(EditAnywhere)
	FString CQBIdlePose;
	UPROPERTY(EditAnywhere)
	FString PreEmptyReloadPawn1PAnim;
	UPROPERTY(EditAnywhere)
	FString PreEmptyReloadPawn3PAnim;
	UPROPERTY(EditAnywhere)
	FString PreEmptyReloadWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	FString PreEmptyReloadWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	FString RefillingPawn1PAnim;
	UPROPERTY(EditAnywhere)
	FString RefillingPawn3PAnim;
	UPROPERTY(EditAnywhere)
	FString RefillingWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	FString RefillingWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	FString EmptyReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	FString PostEmptyReloadPawn1PAnim;
	UPROPERTY(EditAnywhere)
	FString PostEmptyReloadPawn3PAnim;
	UPROPERTY(EditAnywhere)
	FString PostEmptyReloadWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	FString PostEmptyReloadWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	FString MeleePawn1PAnim;
	UPROPERTY(EditAnywhere)
	FString MeleePawn3PAnim;
	UPROPERTY(EditAnywhere)
	FString MeleeWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	FString MeleeWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	FString FirePawn1PAnim0;
	UPROPERTY(EditAnywhere)
	FString FirePawn3PAnim0;
	UPROPERTY(EditAnywhere)
	FString FireWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	FString FireWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	FString FirePawn1PAnim1;
	UPROPERTY(EditAnywhere)
	FString FirePawn3PAnim1;
	UPROPERTY(EditAnywhere)
	FString FireWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	FString FireWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	FString FirePawn1PAnim2;
	UPROPERTY(EditAnywhere)
	FString FirePawn3PAnim2;
	UPROPERTY(EditAnywhere)
	FString FireWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	FString FireWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	FString FirePawn1PAnim3;
	UPROPERTY(EditAnywhere)
	FString FirePawn3PAnim3;
	UPROPERTY(EditAnywhere)
	FString FireWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	FString FireWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	FString FirePawn1PAnim4;
	UPROPERTY(EditAnywhere)
	FString FirePawn3PAnim4;
	UPROPERTY(EditAnywhere)
	FString FireWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	FString FireWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	FString TacticalReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	FString PreReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	FString PreReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	FString ReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	FString ReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	FString ReloadOneBulletWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	FString PostReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	FString PostReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn1PAnim0;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn3PAnim0;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn1PAnim1;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn3PAnim1;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn1PAnim2;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn3PAnim2;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn1PAnim3;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn3PAnim3;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn1PAnim4;
	UPROPERTY(EditAnywhere)
	FString PreFirePawn3PAnim4;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	FString PreFireWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn1PAnim0;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn3PAnim0;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn1PAnim1;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn3PAnim1;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn1PAnim2;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn3PAnim2;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn1PAnim3;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn3PAnim3;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn1PAnim4;
	UPROPERTY(EditAnywhere)
	FString PostFirePawn3PAnim4;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	FString PostFireWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	FString OpeningEquipPawn1PAnim;
	UPROPERTY(EditAnywhere)
	FString OpeningEquipPawn3PAnim;
	UPROPERTY(EditAnywhere)
	FString OpeningEquipWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	FString OpeningEquipWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	FString EquipPawn1PAnim;
	UPROPERTY(EditAnywhere)
	FString EquipPawn3PAnim;
	UPROPERTY(EditAnywhere)
	FString EquipWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	FString EquipWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	FString UnequipPawn1PAnim;
	UPROPERTY(EditAnywhere)
	FString UnequipPawn3PAnim;
	UPROPERTY(EditAnywhere)
	FString UnequipWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	FString UnequipWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	FString EquipSequence;
	UPROPERTY(EditAnywhere)
	FString LoopedFireAnim;
	UPROPERTY(EditAnywhere)
	FString InfiniteAmmo;
	UPROPERTY(EditAnywhere)
	FString InfiniteClip;
	UPROPERTY(EditAnywhere)
	FString ShowHitMessage;
	UPROPERTY(EditAnywhere)
	FString ShowDebugWeaponState;
	UPROPERTY(EditAnywhere)
	FString DebugSwitch;
	UPROPERTY(EditAnywhere)
	FString BPPreview;
	UPROPERTY(EditAnywhere)
	FPBRayProejctileModifyData RayProjectileModifyData;
	UPROPERTY(EditAnywhere)
	TArray<TFieldPath<FProperty>> ValidProperties;
};

USTRUCT()
struct FPBPartConfigRow : public FPBWeaponConfigModifyData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPartDataHolderComponent> PartClass;
	UPROPERTY(EditAnywhere)
	FText M1P_DisplayName;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> M1P_StaticMesh;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> M1P_StaticMesh_Aiming;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USkeletalMesh> M1P_SkeletalMesh;
	UPROPERTY(EditAnywhere)
	bool M1P_UsingSkeletalMesh;
	UPROPERTY(EditAnywhere)
	bool M1P_DuplicateMesh;
	UPROPERTY(EditAnywhere)
	FVector M1P_RelativeLocation;
	UPROPERTY(EditAnywhere)
	FText M3P_DisplayName;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> M3P_StaticMesh;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USkeletalMesh> M3P_SkeletalMesh;
	UPROPERTY(EditAnywhere)
	bool M3P_UsingSkeletalMesh;
	UPROPERTY(EditAnywhere)
	bool M3P_DuplicateMesh;
	UPROPERTY(EditAnywhere)
	FVector M3P_RelativeLocation;
	UPROPERTY(EditAnywhere)
	FText Part_DisplayName;
	UPROPERTY(EditAnywhere)
	FText Part_Discription;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> Part_Image;
	UPROPERTY(EditAnywhere)
	FName PartGroupName;
	UPROPERTY(EditAnywhere)
	FName AttachSocketName;
	UPROPERTY(EditAnywhere)
	float PairInstallOffset;
	UPROPERTY(EditAnywhere)
	bool OverrideAttachSocket;
};

USTRUCT()
struct FPBQuestPoolRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPoolTag PoolTag;
	UPROPERTY(EditAnywhere)
	FName Condition;
};

USTRUCT()
struct FPBRewardItemInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ItemId;
	UPROPERTY(EditAnywhere)
	FText ItemName;
	UPROPERTY(EditAnywhere)
	FText ItemDescription;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> IconTexture;
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
	UPROPERTY(EditAnywhere)
	bool bUnlock;
	UPROPERTY(EditAnywhere)
	int32 Amount;
};

USTRUCT()
struct FPBWeaponInfo_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName RoleId;
	UPROPERTY(EditAnywhere)
	FName WeaponID;
	UPROPERTY(EditAnywhere)
	FText WeaponText;
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType SlotType;
};

USTRUCT()
struct FPBQuestProgress
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, int32> EventProgress;
	UPROPERTY(EditAnywhere)
	bool bIsCompleted;
};

USTRUCT()
struct FPBCrossHairDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
};

USTRUCT()
struct FPBCrossHairDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBCrossHairDescription Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBCustomMeshAsset> CrosshairSkinInfo;
};

USTRUCT()
struct FPBQuestEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName EventID;
	UPROPERTY(EditAnywhere)
	int32 Requirement;
};

USTRUCT()
struct FPBQuestRow : public FPBTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText QuestName;
	UPROPERTY(EditAnywhere)
	EPBQuestType QuestType;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TArray<FPBQuestEvent> EventArray;
	UPROPERTY(EditAnywhere)
	EEventLogicRelation EventLogicRelation;
};

USTRUCT()
struct FMeleeConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FMeleeAttackData MeleeAttackData;
};

USTRUCT()
struct FPBHeatThreshold
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MarkThreshold;
	UPROPERTY(EditAnywhere)
	float LostThreshold;
};

USTRUCT()
struct FPBRadarDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> DisplayMesh;
};

USTRUCT()
struct FPBRadarDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBRadarDescription Description;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> RadarClass;
};

USTRUCT()
struct FPBWeaponPartDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBWeaponPartCustomScope
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> SkinScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> OrnamentsScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> SpecialScope;
};

USTRUCT()
struct FPBWeaponPartDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBWeaponPartDescription Description;
	UPROPERTY(EditAnywhere)
	FPBWeaponPartCustomScope CustomScope;
	UPROPERTY(EditAnywhere)
	FName PropertyConfigID;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> WeaponPartClass;
};

USTRUCT()
struct FPBExplodedDamageData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector ExplodedLocation;
};

USTRUCT()
struct FPBWeaponOrnamentDescription : public FPBItemTagDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
};

USTRUCT()
struct FPBWeaponOrnamentDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBWeaponOrnamentDescription Description;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> OrnamentActor1P;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> OrnamentActor3P;
};

USTRUCT()
struct FPBHitDamageData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	AActor* BeHitActor;
	UPROPERTY(EditAnywhere)
	FHitResult HitResult;
	UPROPERTY(EditAnywhere)
	float HitImpulse;
	UPROPERTY(EditAnywhere)
	float KillImpulse;
	UPROPERTY(EditAnywhere)
	float NormalDamage;
	UPROPERTY(EditAnywhere)
	float StunDamage;
};

USTRUCT()
struct FPBOriginDataBase : public FTableRowBase
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FPBRoleSettleEXP_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 RoleLevelNumber;
	UPROPERTY(EditAnywhere)
	FText RoleLevelText;
	UPROPERTY(EditAnywhere)
	int32 RoleEXPNumber;
	UPROPERTY(EditAnywhere)
	FText RoleEXPText;
	UPROPERTY(EditAnywhere)
	float EXPPercent;
};

USTRUCT()
struct FPBRoundInfo_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 CurrentRound;
	UPROPERTY(EditAnywhere)
	int32 TotalRound;
};

USTRUCT()
struct FPBShortRole_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBRoleName RoleName;
	UPROPERTY(EditAnywhere)
	FName RoleId;
	UPROPERTY(EditAnywhere)
	FName CharacterID;
	UPROPERTY(EditAnywhere)
	FText CareerName;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> Icon;
	UPROPERTY(EditAnywhere)
	bool bSelect;
	UPROPERTY(EditAnywhere)
	bool bIsLocking;
};

USTRUCT()
struct FBPFocusEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBFocusCause Cause;
	UPROPERTY(EditAnywhere)
	int32 UserIndex;
};

USTRUCT()
struct FSignificanceThresholds
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Distance;
	UPROPERTY(EditAnywhere)
	float TickInterval;
};

USTRUCT()
struct FPBSingleRole_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName RoleId;
	UPROPERTY(EditAnywhere)
	FName CharacterID;
	UPROPERTY(EditAnywhere)
	FText CareerName;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> Icon;
	UPROPERTY(EditAnywhere)
	bool bIsLock;
};

USTRUCT()
struct FTransformLimit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FLocationAndRotation Max;
	UPROPERTY(EditAnywhere)
	float ArmLength;
	UPROPERTY(EditAnywhere)
	float ArmDamping;
};

USTRUCT()
struct FHitConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FLocationAndRotation LocationAndRotation;
	UPROPERTY(EditAnywhere)
	float DamageScaler;
};

USTRUCT()
struct FOffsetConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, FLocationAndRotation> CharStatusMap;
};

USTRUCT()
struct FLookSway
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FLocationAndRotation Ordinary;
	UPROPERTY(EditAnywhere)
	FLocationAndRotation ADS;
};

USTRUCT()
struct FMoveSlide
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, FLocationAndRotation> CharStatusMap;
};

USTRUCT()
struct FMoveWaveConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, FWaveConfig> CharStatusMap;
};

USTRUCT()
struct FForceCurve
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UCurveFloat* X;
	UPROPERTY(EditAnywhere)
	UCurveFloat* XWeight;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Y;
	UPROPERTY(EditAnywhere)
	UCurveFloat* YWeight;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Z;
	UPROPERTY(EditAnywhere)
	UCurveFloat* ZWeight;
};

USTRUCT()
struct FFiringHandling
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float ArmLength;
	UPROPERTY(EditAnywhere)
	float ArmDamping;
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, FForceCurve> CharStatusMap;
};

USTRUCT()
struct FWeaponRotateHandling
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UCurveFloat* InputMappingCurve;
	UPROPERTY(EditAnywhere)
	float InputScaler;
};

USTRUCT()
struct FWeaponHandling
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FTransformLimit TransformLimit;
	UPROPERTY(EditAnywhere)
	FOffsetConfig Offset;
	UPROPERTY(EditAnywhere)
	FLookSway LookSway;
	UPROPERTY(EditAnywhere)
	FMoveSlide MoveSlide;
	UPROPERTY(EditAnywhere)
	FShakeConfig Shake;
	UPROPERTY(EditAnywhere)
	FMoveWaveConfig MoveWave;
	UPROPERTY(EditAnywhere)
	FHitConfig Hit;
	UPROPERTY(EditAnywhere)
	FFiringHandling Firing;
	UPROPERTY(EditAnywhere)
	FWeaponRotateHandling RotateHandling;
};

USTRUCT()
struct FPBSpaceSuitPaintingRedirectionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName SkinPaintingDefinitionID;
};

USTRUCT()
struct FPBSkinPaintingDescription : public FPBItemTagDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
	UPROPERTY(EditAnywhere)
	FName StreamLevelTheme;
};

USTRUCT()
struct FPBSkinPaintingDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBSkinPaintingDescription Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBCustomMeshAsset> SkinPaintingInfo;
};

USTRUCT()
struct FMainMenuSavedSettings
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FString> QuickMatchSelectedGameMode;
};

USTRUCT()
struct FPBHeadOrnamentDescription : public FPBItemTagDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
};

USTRUCT()
struct FPBHeadOrnamentDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBHeadOrnamentDescription Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBHeadOrnamentSkin> SkinInfo;
};

USTRUCT()
struct FPBArmBadgeDescription : public FPBItemTagDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
};

USTRUCT()
struct FPBArmBadgeDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBArmBadgeDescription Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBArmBadgeSkinV2> ArmBadgeSkin;
};

USTRUCT()
struct FPBItemTagDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText TagLocalization;
};

USTRUCT()
struct FPBMeleeSkinRow : public FPBSkinRowV1
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBMeleeWeaponSkin_Base> SkinInfo;
};

USTRUCT()
struct FADSConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float ScopeADSFOV;
	UPROPERTY(EditAnywhere)
	float ADS_Duration;
	UPROPERTY(EditAnywhere)
	float ADSFOV_InterpSpeed;
	UPROPERTY(EditAnywhere)
	float ApplyCharStatusChangePercentage;
	UPROPERTY(EditAnywhere)
	float ApplyADSFOVChangePercentage;
	UPROPERTY(EditAnywhere)
	bool bCanReloadWhenAiming;
};

USTRUCT()
struct FPBPodSkinRow : public FPBSkinRowV1
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBPodSkin_Base> SkinInfo;
};

USTRUCT()
struct FPBWeaponSkinRow : public FPBSkinRowV1
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText PartID;
	UPROPERTY(EditAnywhere)
	EPBSkinClass SkinClass;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBWeaponSkinBase> Mesh1PSkinInfo;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBWeaponSkinBase> Mesh3PSkinInfo;
};

USTRUCT()
struct FFatigueConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float FatiguePerShot;
	UPROPERTY(EditAnywhere)
	float FatigueDecayDelay;
	UPROPERTY(EditAnywhere)
	float FatigueDecayInterval;
	UPROPERTY(EditAnywhere)
	UCurveFloat* FatigueDecayCurve;
};

USTRUCT()
struct FPBJetpackSkinRow : public FPBSkinRowV1
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBJetpackSkin_Base> SkinInfo;
};

USTRUCT()
struct FPBItemSkinScope : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> SkinID;
};

USTRUCT()
struct FWeaponPickUpConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float SelfDestroyTime;
};

USTRUCT()
struct FPBSkinRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	FName GroupTag;
	UPROPERTY(EditAnywhere)
	FName Mesh1PSkinInfo;
	UPROPERTY(EditAnywhere)
	FName Mesh3PSkinInfo;
	UPROPERTY(EditAnywhere)
	EPBSkinClass SkinClass;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> Thumbnail;
};

USTRUCT()
struct FBounceForceCurves
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UCurveFloat* PitchForceCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* YawForceCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* RollForceCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* ShotPointDecayCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* PitchDirectionWeightCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* YawDirectionWeightCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* RollDirectionWeightCurve;
};

USTRUCT()
struct FWeaponSightData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float EDP_FringOffset;
	UPROPERTY(EditAnywhere)
	float EDP_ADSFiringOffset;
	UPROPERTY(EditAnywhere)
	float EDP_ADS_Idle;
	UPROPERTY(EditAnywhere)
	float FireAnimIntensity;
	UPROPERTY(EditAnywhere)
	float ADS_FireAnimIntensity;
	UPROPERTY(EditAnywhere)
	float ADS_PostFireAnimIntensity;
	UPROPERTY(EditAnywhere)
	float ADS_IdleAnimIntesity;
	UPROPERTY(EditAnywhere)
	float ADS_IdleAnimPlayRate;
	UPROPERTY(EditAnywhere)
	float IdleAnimIntensity;
	UPROPERTY(EditAnywhere)
	float IdleAnimPlayRate;
	UPROPERTY(EditAnywhere)
	float OffsetX;
	UPROPERTY(EditAnywhere)
	float OffsetY;
	UPROPERTY(EditAnywhere)
	float OffsetZ;
};

USTRUCT()
struct FPBSmokeGrenadeData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Speed;
	UPROPERTY(EditAnywhere)
	float ExplosionCountDown;
	UPROPERTY(EditAnywhere)
	float ExplosionCountDownAfterBounce;
	UPROPERTY(EditAnywhere)
	float EffectRadius;
	UPROPERTY(EditAnywhere)
	float EffectDelay;
	UPROPERTY(EditAnywhere)
	float EffectDuration;
	UPROPERTY(EditAnywhere)
	float EffectFadeOutDuration;
	UPROPERTY(EditAnywhere)
	int32 MaxBoundCount;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBSmokeObscuringVolume> SmokeVolumeClass;
};

USTRUCT()
struct FSmokeObscuringData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float EffectDelay;
	UPROPERTY(EditAnywhere)
	float EffectDuration;
	UPROPERTY(EditAnywhere)
	float FadeOutDuration;
	UPROPERTY(EditAnywhere)
	UParticleSystem* ShapingFX;
	UPROPERTY(EditAnywhere)
	UParticleSystem* EffectFX;
	UPROPERTY(EditAnywhere)
	UParticleSystem* FadingFX;
};

USTRUCT()
struct FFireDurationConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float PreFireDuration;
	UPROPERTY(EditAnywhere)
	float FireDuration;
	UPROPERTY(EditAnywhere)
	float BurstPerFireDuration;
	UPROPERTY(EditAnywhere)
	float PerBurstInterval;
	UPROPERTY(EditAnywhere)
	float PostFireDuration;
};

USTRUCT()
struct FPBSnapshotGrenadeData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	float EffectRadius;
	UPROPERTY(EditAnywhere)
	float MarkedDuration;
	UPROPERTY(EditAnywhere)
	float LifeTime;
};

USTRUCT()
struct FPBRecentPlayerData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FUniqueNetIdRepl> List;
};

USTRUCT()
struct FBounceSpringConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector2D SpringDeltaLengthMax;
	UPROPERTY(EditAnywhere)
	FVector2D SpringDeltaLengthMaxWhileCatching;
	UPROPERTY(EditAnywhere)
	FVector2D SpringDeltaLengthZeroTolerance;
	UPROPERTY(EditAnywhere)
	FVector2D AcclerationZeroTolerance;
	UPROPERTY(EditAnywhere)
	float MassInKg;
	UPROPERTY(EditAnywhere)
	float SpringFactor;
	UPROPERTY(EditAnywhere)
	float SpringDamping;
	UPROPERTY(EditAnywhere)
	float SpringUpdateInterval;
};

USTRUCT()
struct FBounceForceConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FBounceForceCurves BounceForceCurves;
	UPROPERTY(EditAnywhere)
	FVector AxisForceScaler;
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, float> NormalCharStatusScalerMap;
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, float> TargetingCharStatusScalerMap;
	UPROPERTY(EditAnywhere)
	float NormalCharStatusScaler;
	UPROPERTY(EditAnywhere)
	float TargetingCharStatusScaler;
};

USTRUCT()
struct FBounceConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FBounceSpringConfig BounceSpringConfig;
	UPROPERTY(EditAnywhere)
	FBounceForceConfig BounceForceConfig;
};

USTRUCT()
struct FPBChatRoomInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString RoomId;
	UPROPERTY(EditAnywhere)
	EPBChatRoomType RoomType;
};

USTRUCT()
struct FPBChatMessage
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBChatRoomType ChatRoomType;
	UPROPERTY(EditAnywhere)
	FString SenderName;
	UPROPERTY(EditAnywhere)
	FString MessageBody;
	UPROPERTY(EditAnywhere)
	FString SendDate;
};

USTRUCT()
struct FPBSoundEventRole : public FPBSoundEventBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBRole, TSoftObjectPtr<USoundBase>> SoundMap;
};

USTRUCT()
struct FPBSoundEffect_Character : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundBase> Sound;
	UPROPERTY(EditAnywhere)
	EPBCharacterSoundEffectType Type;
};

USTRUCT()
struct FPBSoundEffectConfig : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<USoundBase> Sound;
};

USTRUCT()
struct FPBStaticSpringConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FVector Stiffness;
	UPROPERTY(EditAnywhere)
	FVector Damping;
	UPROPERTY(EditAnywhere)
	FVector Mass;
	UPROPERTY(EditAnywhere)
	FVector MaxDeltaLength;
};

USTRUCT()
struct FPBProductPoolRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBProductPoolType PoolType;
	UPROPERTY(EditAnywhere)
	TArray<FName> PoolItemList;
};

USTRUCT()
struct FPBTeamInfo_UI
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBTeamSelectType TeamSelectType;
	UPROPERTY(EditAnywhere)
	int32 TeamScore;
	UPROPERTY(EditAnywhere)
	int32 TeamID;
	UPROPERTY(EditAnywhere)
	FText TeamScoreText;
	UPROPERTY(EditAnywhere)
	FText TeamIdText;
	UPROPERTY(EditAnywhere)
	bool bIsMyTeam;
};

USTRUCT()
struct FPBCustomPlayerNameRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText CustomizePlayerName;
};

USTRUCT()
struct FPBBackgroundPictureRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> PictureTexture;
};

USTRUCT()
struct FPBKeyDes : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText KeyName;
};

USTRUCT()
struct FPBPawnAndPropsMontageGroup : public FPBPawnMontageGroup
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UAnimMontage* Props1P;
	UPROPERTY(EditAnywhere)
	UAnimMontage* Props3P;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* PropsIdlePose;
};

USTRUCT()
struct FPBMeleeConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBPawnAndPropsMontageGroup Animation;
	UPROPERTY(EditAnywhere)
	UForceFeedbackEffect* ForceFeedbackEffect;
};

USTRUCT()
struct FInputTipsImage : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FKey Key;
	UPROPERTY(EditAnywhere)
	UTexture2D* ButtonImage;
};

USTRUCT()
struct FPBPointDamageEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UTexture2D* InstigatorTexture;
};

USTRUCT()
struct FPBTeamMemberIconInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBAllyIconState AllyState;
	UPROPERTY(EditAnywhere)
	EPBHostileIconState HostileState;
	UPROPERTY(EditAnywhere)
	EPBRole PBRole;
	UPROPERTY(EditAnywhere)
	FName PBRoleID;
	UPROPERTY(EditAnywhere)
	uint8 PlayerIndex;
};

USTRUCT()
struct FPBPawnAndTwoPropsMontageGroup : public FPBPawnAndPropsMontageGroup
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UAnimMontage* SecondProps1P;
	UPROPERTY(EditAnywhere)
	UAnimMontage* SecondProps3P;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* SecondPropsIdlePose;
};

USTRUCT()
struct FUserSimpleInfoMapWrapper
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FUniqueNetIdRepl, FUserSimpleInfo> UsersSimpleInfo;
};

USTRUCT()
struct FInstantWeaponData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float WeaponRange;
	UPROPERTY(EditAnywhere)
	int32 HitDamage;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> DamageType;
	UPROPERTY(EditAnywhere)
	float InstantImpulseScale;
	UPROPERTY(EditAnywhere)
	float ClientSideHitLeeway;
	UPROPERTY(EditAnywhere)
	float AllowedViewDotHitDir;
};

USTRUCT()
struct FWeaponCaptureTask
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBWeapon* PendingWeapon;
	UPROPERTY(EditAnywhere)
	FPBWeaponNetworkConfig WeaponPartConfig;
	UPROPERTY(EditAnywhere)
	UTextureRenderTarget2D* NormalRT;
	UPROPERTY(EditAnywhere)
	UTextureRenderTarget2D* NormalDepthRT;
	UPROPERTY(EditAnywhere)
	UTextureRenderTarget2D* SmallRT;
	UPROPERTY(EditAnywhere)
	UTextureRenderTarget2D* SmallDepthRT;
};

USTRUCT()
struct FPBWeaponLoadout
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName ID;
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FPBWeaponPartLoadout> WeaponPartLoadouts;
	UPROPERTY(EditAnywhere)
	int32 MapNum;
};

USTRUCT()
struct FWeaponSlotPartInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, UPartDataHolderComponent*> TypePartMap;
};

USTRUCT()
struct FPBWeaponPartDefinitionRedirectionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName WeaponPartDefinitionID;
};

USTRUCT()
struct FPBWeaponSkeletalFOVConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float FOVAngle_Normal;
	UPROPERTY(EditAnywhere)
	float FOVAngle_ADS;
};

USTRUCT()
struct FPBWeaponConfigRow : public FPBOriginDataBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Recoil;
	UPROPERTY(EditAnywhere)
	float BulletInstantImpulseScale;
	UPROPERTY(EditAnywhere)
	FVector2D SubRoundSpreadZY;
	UPROPERTY(EditAnywhere)
	FVector2D SubRoundSmallSpreadZY;
	UPROPERTY(EditAnywhere)
	int32 SubRoundNum;
	UPROPERTY(EditAnywhere)
	int32 UseSmallSpreadNum;
	UPROPERTY(EditAnywhere)
	UCurveFloat* BulletSpreadMapCurve;
	UPROPERTY(EditAnywhere)
	UParticleSystem* ProjectileAttachableImpactFX;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBImpactEffect> ProjectileImpactTemplate;
	UPROPERTY(EditAnywhere)
	USoundCue* EMPBlastSound;
	UPROPERTY(EditAnywhere)
	USoundCue* ExplosiveBlastSound;
	UPROPERTY(EditAnywhere)
	USoundCue* StunExplosiveBlastSound;
	UPROPERTY(EditAnywhere)
	int32 AmmoPerClip;
	UPROPERTY(EditAnywhere)
	int32 InitialClips;
	UPROPERTY(EditAnywhere)
	int32 WarningAmmo;
	UPROPERTY(EditAnywhere)
	int32 CriticalWarningAmmo;
	UPROPERTY(EditAnywhere)
	int32 MaxAmmo;
	UPROPERTY(EditAnywhere)
	int32 BurstFireNum;
	UPROPERTY(EditAnywhere)
	EPBFireModeDisplayType FireModeDisplayType;
	UPROPERTY(EditAnywhere)
	float InputThreshold;
	UPROPERTY(EditAnywhere)
	float InputFireSpace;
	UPROPERTY(EditAnywhere)
	float InputResetSpace;
	UPROPERTY(EditAnywhere)
	float PreFireDuration;
	UPROPERTY(EditAnywhere)
	float FireDuration;
	UPROPERTY(EditAnywhere)
	float BurstPerFireDuration;
	UPROPERTY(EditAnywhere)
	float PerBurstInterval;
	UPROPERTY(EditAnywhere)
	float PostFireDuration;
	UPROPERTY(EditAnywhere)
	float FiringSkippableTime;
	UPROPERTY(EditAnywhere)
	int32 BulletConsumePerShot;
	UPROPERTY(EditAnywhere)
	ETouchWallState TouchWallState;
	UPROPERTY(EditAnywhere)
	float FatiguePerShot;
	UPROPERTY(EditAnywhere)
	float FatigueDecayDelay;
	UPROPERTY(EditAnywhere)
	float FatigueDecayInterval;
	UPROPERTY(EditAnywhere)
	UCurveFloat* FatigueDecayCurve;
	UPROPERTY(EditAnywhere)
	UCurveVector* RecoilPatternCurve;
	UPROPERTY(EditAnywhere)
	FVector RecoilPatternScaler;
	UPROPERTY(EditAnywhere)
	float CenterSpeed;
	UPROPERTY(EditAnywhere)
	float CanCenterModifier;
	UPROPERTY(EditAnywhere)
	FVector2D RecoilVerticalRandomRange;
	UPROPERTY(EditAnywhere)
	FVector2D RecoilVerticalRandomExcludedRange;
	UPROPERTY(EditAnywhere)
	FVector2D RecoilHorizontalRandomRange;
	UPROPERTY(EditAnywhere)
	FVector2D RecoilHorizontalRandomExcludedRange;
	UPROPERTY(EditAnywhere)
	float SpringVerticalMass;
	UPROPERTY(EditAnywhere)
	float SpringVerticalStiffness;
	UPROPERTY(EditAnywhere)
	float SpringVerticalCriticalDampingFactor;
	UPROPERTY(EditAnywhere)
	float SpringHorizontalMass;
	UPROPERTY(EditAnywhere)
	float SpringHorizontalStiffness;
	UPROPERTY(EditAnywhere)
	float SpringHorizontalCriticalDampingFactor;
	UPROPERTY(EditAnywhere)
	ERecoilCenterType CenterType;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_NormalIdleCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_NormalSlowlyMovingCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_NormalRunningCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_NormalDashCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_NormalCaughtCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_NormalBrakingCurve;
	UPROPERTY(EditAnywhere)
	float Spread_NormalIdleScaler;
	UPROPERTY(EditAnywhere)
	float Spread_NormalSlowlyMovingScaler;
	UPROPERTY(EditAnywhere)
	float Spread_NormalRunningScaler;
	UPROPERTY(EditAnywhere)
	float Spread_NormalDashScaler;
	UPROPERTY(EditAnywhere)
	float Spread_NormalCaughtScaler;
	UPROPERTY(EditAnywhere)
	float Spread_NormalBrakingScaler;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_TargettingIdleCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_TargettingSlowlyMovingCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_TargettingRunningCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_TargettingDashCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_TargettingCaughtCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* Spread_TargettingBrakingCurve;
	UPROPERTY(EditAnywhere)
	float Spread_TargettingIdleScaler;
	UPROPERTY(EditAnywhere)
	float Spread_TargettingSlowlyMovingScaler;
	UPROPERTY(EditAnywhere)
	float Spread_TargettingRunningScaler;
	UPROPERTY(EditAnywhere)
	float Spread_TargettingDashScaler;
	UPROPERTY(EditAnywhere)
	float Spread_TargettingCaughtScaler;
	UPROPERTY(EditAnywhere)
	float Spread_TargettingBrakingScaler;
	UPROPERTY(EditAnywhere)
	float Spread_NormalCharStatusScaler;
	UPROPERTY(EditAnywhere)
	float Spread_TargettingCharStatusScaler;
	UPROPERTY(EditAnywhere)
	float TacticalReloadDuration;
	UPROPERTY(EditAnywhere)
	float PreReloadDuration;
	UPROPERTY(EditAnywhere)
	float ReloadDuration;
	UPROPERTY(EditAnywhere)
	float PostReloadDuration;
	UPROPERTY(EditAnywhere)
	float PreEmptyReloadDuration;
	UPROPERTY(EditAnywhere)
	float EmptyReloadDuration;
	UPROPERTY(EditAnywhere)
	float PostEmptyReloadDuration;
	UPROPERTY(EditAnywhere)
	float PerBulletReloadDuration;
	UPROPERTY(EditAnywhere)
	EReloadType ReloadType;
	UPROPERTY(EditAnywhere)
	float EmptyClipReloadDelay;
	UPROPERTY(EditAnywhere)
	int32 RoundNumInChamber;
	UPROPERTY(EditAnywhere)
	float Mass;
	UPROPERTY(EditAnywhere)
	float MassScaler;
	UPROPERTY(EditAnywhere)
	float StandardMinMass;
	UPROPERTY(EditAnywhere)
	float StandardMaxMass;
	UPROPERTY(EditAnywhere)
	float PickUpDuration;
	UPROPERTY(EditAnywhere)
	float OpeningEquipDuration;
	UPROPERTY(EditAnywhere)
	float EquipDuration;
	UPROPERTY(EditAnywhere)
	float UnequipDuration;
	UPROPERTY(EditAnywhere)
	float EquipUnskippableDuration;
	UPROPERTY(EditAnywhere)
	float UnequipSkippableDuration;
	UPROPERTY(EditAnywhere)
	float DragVelocityScale;
	UPROPERTY(EditAnywhere)
	float DragVelocityScalePhase2;
	UPROPERTY(EditAnywhere)
	float AutoTargettingRadius;
	UPROPERTY(EditAnywhere)
	float PreciseZoneRadius;
	UPROPERTY(EditAnywhere)
	float SweetSpotRadius;
	UPROPERTY(EditAnywhere)
	UCurveFloat* SweetSpotInputScalerFloatCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* DragVelocityModifyFloatCurve;
	UPROPERTY(EditAnywhere)
	float EnableGunFunnelDistance;
	UPROPERTY(EditAnywhere)
	float GunFunnelNearestDistance;
	UPROPERTY(EditAnywhere)
	float GunFunnelFurthestDistance;
	UPROPERTY(EditAnywhere)
	float Mesh1PCustomFOVAngle_Normal;
	UPROPERTY(EditAnywhere)
	float Mesh1PCustomFOVAngle_ADS;
	UPROPERTY(EditAnywhere)
	float AimingFOVMultiplier;
	UPROPERTY(EditAnywhere)
	float ADS_TargetingDuration;
	UPROPERTY(EditAnywhere)
	float ADS_UnTargetingDuration;
	UPROPERTY(EditAnywhere)
	float ADSFOV_InterpSpeed;
	UPROPERTY(EditAnywhere)
	float ApplyCharStatusChangePercentage;
	UPROPERTY(EditAnywhere)
	float ApplyADSFOVChangePercentage;
	UPROPERTY(EditAnywhere)
	float PlayStartADSSoundPercentage;
	UPROPERTY(EditAnywhere)
	float PlayStopADSSoundPercentage;
	UPROPERTY(EditAnywhere)
	float FlinchResistance;
	UPROPERTY(EditAnywhere)
	float AimTraceLength;
	UPROPERTY(EditAnywhere)
	float StraightRange;
	UPROPERTY(EditAnywhere)
	float BlendRange;
	UPROPERTY(EditAnywhere)
	float SelfDestroyTime;
	UPROPERTY(EditAnywhere)
	UParticleSystem* MuzzleFX;
	UPROPERTY(EditAnywhere)
	UParticleSystem* MuzzleFX1P;
	UPROPERTY(EditAnywhere)
	UParticleSystem* MuzzleFX3P;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> MeleeCameraShake;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> FireCameraShake;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> FireInADSCameraShake;
	UPROPERTY(EditAnywhere)
	UForceFeedbackEffect* FireForceFeedback;
	UPROPERTY(EditAnywhere)
	USoundCue* RefillingSound;
	UPROPERTY(EditAnywhere)
	USoundCue* OutOfAmmoSound;
	UPROPERTY(EditAnywhere)
	USoundCue* ReloadSound;
	UPROPERTY(EditAnywhere)
	USoundCue* FireSound1P;
	UPROPERTY(EditAnywhere)
	USoundCue* FireSound3P;
	UPROPERTY(EditAnywhere)
	USoundCue* FireLoopSound1P;
	UPROPERTY(EditAnywhere)
	USoundCue* FireLoopSound3P;
	UPROPERTY(EditAnywhere)
	USoundCue* FireFinishSound;
	UPROPERTY(EditAnywhere)
	USoundCue* EmptyClipClickSound;
	UPROPERTY(EditAnywhere)
	USoundCue* EquipSound;
	UPROPERTY(EditAnywhere)
	USoundCue* UnEquipSound;
	UPROPERTY(EditAnywhere)
	USoundCue* FireAmbientSound;
	UPROPERTY(EditAnywhere)
	USoundCue* StartADSSound;
	UPROPERTY(EditAnywhere)
	USoundCue* StopADSSound;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* AimingPose;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* IdlePose;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* ReloadingAimingPose;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* CQBAimingPose;
	UPROPERTY(EditAnywhere)
	UAnimSequenceBase* CQBIdlePose;
	UPROPERTY(EditAnywhere)
	FTransform AimOffset;
	UPROPERTY(EditAnywhere)
	FTransform IdleOffset;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreEmptyReloadPawn1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreEmptyReloadPawn3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreEmptyReloadWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreEmptyReloadWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EmptyReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* RefillingPawn1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* RefillingPawn3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* RefillingWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* RefillingWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostEmptyReloadPawn1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostEmptyReloadPawn3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostEmptyReloadWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostEmptyReloadWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* MeleePawn1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* MeleePawn3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* MeleeWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* MeleeWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FirePawn3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* FireWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* TacticalReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* ReloadOneBulletWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadPawn3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostReloadWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFirePawn3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PreFireWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon1PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon3PAnim0;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon1PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon3PAnim1;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon1PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon3PAnim2;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon1PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon3PAnim3;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFirePawn3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon1PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* PostFireWeapon3PAnim4;
	UPROPERTY(EditAnywhere)
	UAnimMontage* OpeningEquipPawn1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* OpeningEquipPawn3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* OpeningEquipWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* OpeningEquipWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EquipPawn1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EquipPawn3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EquipWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* EquipWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* UnequipPawn1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* UnequipPawn3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* UnequipWeapon1PAnim;
	UPROPERTY(EditAnywhere)
	UAnimMontage* UnequipWeapon3PAnim;
	UPROPERTY(EditAnywhere)
	UAnimSequence* EquipSequence;
	UPROPERTY(EditAnywhere)
	float HeatOfSingleShot;
	UPROPERTY(EditAnywhere)
	float WeaponCoolDownPerSecond;
	UPROPERTY(EditAnywhere)
	float WeaponMinHeat;
	UPROPERTY(EditAnywhere)
	float WeaponMaxHeat;
	UPROPERTY(EditAnywhere)
	float OverheatValue;
	UPROPERTY(EditAnywhere)
	float CoolingDownValue;
	UPROPERTY(EditAnywhere)
	USoundBase* OverheatLoopingSound;
	UPROPERTY(EditAnywhere)
	USoundBase* OverheatLoopingSoundWhileUndeployed;
	UPROPERTY(EditAnywhere)
	FPBHeatComponentConfig HeatConfig;
	UPROPERTY(EditAnywhere)
	USkeletalMesh* Mesh1P;
	UPROPERTY(EditAnywhere)
	USkeletalMesh* Mesh3P;
};

USTRUCT()
struct FDebugConfig
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FWeaponHUDConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FText DisplayName;
	UPROPERTY(EditAnywhere)
	UTexture2D* Thumbnail;
};

USTRUCT()
struct FCameraHandling
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FTransformLimit TransformLimit;
	UPROPERTY(EditAnywhere)
	FOffsetConfig Offset;
	UPROPERTY(EditAnywhere)
	FLookSway LookSway;
	UPROPERTY(EditAnywhere)
	FMoveSlide MoveSlide;
	UPROPERTY(EditAnywhere)
	FShakeConfig Shake;
	UPROPERTY(EditAnywhere)
	FMoveWaveConfig MoveWave;
	UPROPERTY(EditAnywhere)
	FHitConfig Hit;
};

USTRUCT()
struct FHandlingConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FWeaponHandling WeaponConfig;
	UPROPERTY(EditAnywhere)
	FCameraHandling CameraConfig;
};

USTRUCT()
struct FBulletTrackConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float AimTraceLength;
	UPROPERTY(EditAnywhere)
	float StraightRange;
	UPROPERTY(EditAnywhere)
	float BlendRange;
};

USTRUCT()
struct FGunFunnelConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float EnableGunFunnelDistance;
	UPROPERTY(EditAnywhere)
	float GunFunnelNearestDistance;
	UPROPERTY(EditAnywhere)
	float GunFunnelFurthestDistance;
};

USTRUCT()
struct FFireStateConfig
{
	GENERATED_BODY()
public:
};

USTRUCT()
struct FFireConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FFireModeConfig FireModeConfig;
	UPROPERTY(EditAnywhere)
	FFireTriggerConfig FireTriggerConfig;
	UPROPERTY(EditAnywhere)
	FFireStateConfig FireStateConfig;
	UPROPERTY(EditAnywhere)
	FFireDurationConfig FireDurationConfig;
	UPROPERTY(EditAnywhere)
	int32 BulletConsumePerShot;
	UPROPERTY(EditAnywhere)
	float FireMarkDistance;
};

USTRUCT()
struct FAmmoAndClipData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FClipConfig ClipConfig;
	UPROPERTY(EditAnywhere)
	int32 MaxAmmo;
};

USTRUCT()
struct FWeaponPartData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString ComponentName;
	UPROPERTY(EditAnywhere)
	FString ParentComponentName;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UMeshComponent> ComponentClass;
};

USTRUCT()
struct FPBWeaponPartSlotPaintingRedirectionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FName SkinPaintingDefinitionID;
};

USTRUCT()
struct FPBWeaponSLotPaintings
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> SlotPaintingIDArray;
};

USTRUCT()
struct FPBWeaponPartSlotPaintingScopeRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FPBWeaponSLotPaintings> WeaponPartSlotAndSlotPaintingIDMap;
};

USTRUCT()
struct FPBWeaponSuiteDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBWeaponSuiteDescription Description;
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> PartSlotAndIDMap;
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> PartSlotAndSkinIDMap;
	UPROPERTY(EditAnywhere)
	FName WeaponOrnamentId;
	UPROPERTY(EditAnywhere)
	FName CrossHairId;
	UPROPERTY(EditAnywhere)
	TArray<FName> WeaponSuitPaintingIDArray;
};

USTRUCT()
struct FPBWeaponDescription : public FPBItemDescription
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBWeaponSubType SubType;
};

USTRUCT()
struct FPBWeaponDefinitionRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FPBWeaponDescription Description;
	UPROPERTY(EditAnywhere)
	FPBWeaponCustomScope CustomScope;
	UPROPERTY(EditAnywhere)
	FName PropertyConfigID;
	UPROPERTY(EditAnywhere)
	int32 Quota;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> WeaponClass;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBWeaponDefaultConfig> DefaultConfig;
};

USTRUCT()
struct FAnimationInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UCurveFloat* Curve;
	UPROPERTY(EditAnywhere)
	float Duration;
};

UCLASS()
class AWSWaypoint : public ATargetPoint
{
	GENERATED_BODY()
public:
};

UCLASS()
class AllowSwitchFriendlyFire : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class ApplyDragInBodyBox : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class ApplyPostFireToContinuousShot : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class ApplyPreFireToContinuousShot : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class AutoActivateVisionMarking : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class AutoFireSwitch : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class USMInstance : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class USMStateInstance_Base : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UWSWaypointManager : public UTickableWorldSubsystem
{
	GENERATED_BODY()
public:
	// 空壳 stub：UTickableWorldSubsystem 的 GetStatId() 是纯虚，不实现会在 PIE 首个
	// world tick 直接 fatal（FTickableGameObject::TickObjects）。空壳无逻辑可 tick，
	// IsTickable=false 语义最安全（原版 BP 有 tick 逻辑时由后续真实 port 覆盖）。
	virtual bool IsTickable() const override { return false; }
	virtual TStatId GetStatId() const override
	{
		RETURN_QUICK_DECLARE_CYCLE_STAT(UWSWaypointManager, STATGROUP_Tickables);
	}
};

UCLASS()
class Unlock : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UseBoxOrSphereForTrace : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UseSpreadOnSubRound : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UseTacReload : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBAIController : public AAIController
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DetectWeightThreshold;
	UPROPERTY(EditAnywhere)
	TArray<FName> TargetAttackableParts;
	UPROPERTY(EditAnywhere)
	float RotateAngularVelocity;
	UPROPERTY(EditAnywhere)
	TArray<FPBAIRoleBehaviorPair> RoleBehaviorConfigs;
	UPROPERTY(EditAnywhere)
	bool bIsRandomRoleBehaviorConfigEachTimes;
	UPROPERTY(EditAnywhere)
	bool bHasInfiniteClip;
	UPROPERTY(EditAnywhere)
	bool bHasInfiniteAmmo;
};

UCLASS()
class APBBasicBoundaryVolume : public AVolume
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 ObjectID;
	UPROPERTY(EditAnywhere)
	UPBGameplayEventManager* PBGameplayEventManager;
	UPROPERTY(EditAnywhere)
	UPBWorldManagerV2* PBWorldManager;
};

UCLASS()
class APBActivitiesCollectionVolume : public APBBasicBoundaryVolume
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBAirLockCenter : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBAirLockHatch*> HatchArray;
	UPROPERTY(EditAnywhere)
	TArray<APBAirLockController*> ControllerArray;
	UPROPERTY(EditAnywhere)
	float MaxPressureLevel;
	UPROPERTY(EditAnywhere)
	float IncreaseAirPressureDuration;
	UPROPERTY(EditAnywhere)
	float ReleaseAirPressureDuration;
	UPROPERTY(EditAnywhere)
	float PressureLevel;
	UPROPERTY(EditAnywhere)
	EPBAirLockState AirLockState;
};

UCLASS()
class APBInteractibleObjectBase : public AActor
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	EPBInteractionEventType GetEventType();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<UPBInteractionConfig>> InteractionConfigClassArray;
	UPROPERTY(EditAnywhere)
	TArray<APBCharacter*> InteractablePlayerArray;
	UPROPERTY(EditAnywhere)
	EPBInteractionEventType EventType;
};

UCLASS()
class APBAirLockController : public APBInteractibleObjectBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBAirLockCenter* AirLockCenter;
};

UCLASS()
class APBAirLockHatch : public APBInteractibleObjectBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBAirLockCenter* AirLockCenter;
	UPROPERTY(EditAnywhere)
	float CurrentHeath;
	UPROPERTY(EditAnywhere)
	float MaxHeath;
	UPROPERTY(EditAnywhere)
	bool bIsOpen;
	UPROPERTY(EditAnywhere)
	bool bShowHitFeedback;
	UPROPERTY(EditAnywhere)
	bool bAutoOpen;
};

UCLASS()
class APBAttachables : public AActor
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	EAttachableTypes GetAttachableType();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	float Mass;
	UPROPERTY(EditAnywhere)
	EAttachableTypes AttachableType;
	UPROPERTY(EditAnywhere)
	bool bIsActiveItem;
};

UCLASS()
class APBAttachedSoundVolume : public APhysicsVolume
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* AttachSoundCue;
};

UCLASS()
class APBLauncher : public APBAttachables
{
	GENERATED_BODY()
public:



	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	FPBLauncherNetworkConfig SavedData;   // native 0x280 (16B = ID+SkinID FName pairs, 0x18191A0)
	FPBLauncherNetworkConfig GetSavedData() const;
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	// ---- PBRecomp native getters (task-11 r32) ----
	bool IsDeloyingOrDeployed();
	bool IsDeploying();
	bool IsStandby();
	bool IsUndeploying();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	UObject* ArmMesh1P;
	UPROPERTY(EditAnywhere)
	UObject* ArmMesh3P;
	UPROPERTY(EditAnywhere)
	UObject* Mesh1P;
	UPROPERTY(EditAnywhere)
	UObject* Mesh3P;
	UPROPERTY(EditAnywhere)
	UPBFireComponent* FireComponent;
	UPROPERTY(EditAnywhere)
	UObject* LeftMesh;
	UPROPERTY(EditAnywhere)
	UObject* RightMesh;
	UPROPERTY(EditAnywhere)
	UObject* LeftArmMesh;
	UPROPERTY(EditAnywhere)
	UObject* RightArmMesh;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UAnimInstance> LeftArmAnimClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UAnimInstance> RightArmAnimClass;
	UPROPERTY(EditAnywhere)
	EPBLauncherPosition LauncherPosition;
	UPROPERTY(EditAnywhere)
	EPBLauncherState CurrentState;
	UPROPERTY(EditAnywhere)
	float CurrentTime;
	UPROPERTY(EditAnywhere)
	EPBLauncherState PendingState;
	UPROPERTY(EditAnywhere)
	float ReloadingDelay;
	UPROPERTY(EditAnywhere)
	float ReloadingDuration;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Fire_Left;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Fire_Right;
	UPROPERTY(EditAnywhere)
	int32 BurstCounter;
	UPROPERTY(EditAnywhere)
	TArray<FName> MuzzleSocketNameArray;
	UPROPERTY(EditAnywhere)
	int32 SocketIndex;
	UPROPERTY(EditAnywhere)
	float MinSpread;
	UPROPERTY(EditAnywhere)
	float MaxSpread;
	UPROPERTY(EditAnywhere)
	float RecoverSpreadRate;
	UPROPERTY(EditAnywhere)
	float SpreadDeltePreFiring;
	UPROPERTY(EditAnywhere)
	float CurrentSpread;
	UPROPERTY(EditAnywhere)
	float EnableFireControlTime;
	UPROPERTY(EditAnywhere)
	TArray<APBProjectileBase*> FiredProjectilesArray;
	UPROPERTY(EditAnywhere)
	float AutoFillMagazineTime;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBLauncherWidget> CrossHairWidgetClass;
	UPROPERTY(EditAnywhere)
	UObject* Thumbnail;
	UPROPERTY(EditAnywhere)
	UPBLauncherWidget* CrossHairWidget;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBHelmetHUD_Pod> HelmetHUDClass_Left;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> HelmetHUDClass_LeftBG;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBHelmetHUD_Pod> HelmetHUDClass_Right;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> HelmetHUDClass_RightBG;
	UPROPERTY(EditAnywhere)
	float RecoverSpeed;
	UPROPERTY(EditAnywhere)
	float MaxOffsetAngle;
};

UCLASS()
class APBAutoMissileLauncher : public APBLauncher
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBLGM_SmallMissile> ProjectileClass;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> TracedArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> HitTargetArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> TargetArray;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* Target;
};

UCLASS()
class APBMobilityModule : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBHelmetHUD_Mobility> HelmetHUDClass_Mobility;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBHelmetHUD_Mobility> HelmetHUDClass_MobilityHint;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> HelmetHUDClass_MobilityBG;
	UPROPERTY(EditAnywhere)
	EPBMobilityModule MobilityModuleType;
	UPROPERTY(EditAnywhere)
	APBCharacter* OwnerCharacter;
	UPROPERTY(EditAnywhere)
	float KeyPressResponseInterval;
	UPROPERTY(EditAnywhere)
	float KeyReleaseResponseInterval;
};

UCLASS()
class APBBrakingModule : public APBMobilityModule
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 BrakingActivatedCounter;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Activate;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Deactivate;
};

UCLASS()
class APBBulletHolesPlane : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBCameraActor : public ACameraActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* CameraSpringArmComponent;
};

UCLASS()
class APBSimpleCollisionZone : public AStaticMeshActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBMarkableComponent* MarkableCom;
	UPROPERTY(EditAnywhere)
	UObject* CollisionStaticMesh;
};

UCLASS()
class APBCapturableZoneV2 : public APBSimpleCollisionZone
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	bool GetContested();
	int32 GetOccupationCampID();
	float GetOccupationPoint();
	int32 GetOccupyingCampID();
	uint8 GetZoneID();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	TArray<APawn*> PlayerPawnsInTheZone;
	UPROPERTY(EditAnywhere)
	int32 OccupyingCampID;
	UPROPERTY(EditAnywhere)
	int32 OccupationCampID;
	UPROPERTY(EditAnywhere)
	int32 InitialOwningCampID;
	UPROPERTY(EditAnywhere)
	bool bContested;
	UPROPERTY(EditAnywhere)
	EPBZoneStatus ZoneStatus;
	UPROPERTY(EditAnywhere)
	bool bIsShown;
	UPROPERTY(EditAnywhere)
	bool bIsActived;
	UPROPERTY(EditAnywhere)
	bool bInitialIsShown;
	UPROPERTY(EditAnywhere)
	bool bInitialIsActived;
	UPROPERTY(EditAnywhere)
	uint8 ZoneID;
	UPROPERTY(EditAnywhere)
	float OccupationPoint;
	UPROPERTY(EditAnywhere)
	float OccupationTimeChangeValue;
	UPROPERTY(EditAnywhere)
	float OccupationCompletionPoint;
	UPROPERTY(EditAnywhere)
	TArray<float> TheArrayOfOccupationPointIncreaseValuesPerTick;
	UPROPERTY(EditAnywhere)
	float DefaultOccupationPointsDecreaseValuePerTick;
	UPROPERTY(EditAnywhere)
	TArray<float> TheArrayOfOccupationPointDecreaseValuesPerTick;
	UPROPERTY(EditAnywhere)
	float TimeCount;
	UPROPERTY(EditAnywhere)
	TMap<APBPlayerState*, float> PlayerOccupationPointMap;
	UPROPERTY(EditAnywhere)
	float DelayIncreaseScoreTime;

	// ---- bp-a (task-9): GameMode BP cluster dependency (SDK: void ActiveCapturableZone(bool)) ----
	void ActiveCapturableZone(bool bNewIsActive);


	// ---- bp-a (task-9) r5: Conquest/Hardcore GameState surface (SDK: FString ZoneName; ShowCapturableZone(bool)) ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString ZoneName;
	void ShowCapturableZone(bool bNewIsShown);

	// ---- PBRecomp native round45 zone capture (match-study P1-8) ----
	// GameState_Capture/Conquest/Hardcore consume: ZoneStatus (1 CAPTURING / 2 LOSING), ZoneName,
	// InitialOwningCampID, manager UpdateZoneStatusEvent(Zone)/ActiveCapturableZoneEvent(Zone,bIsActive)
	// (PBCoreRecompGameStateChildren.cpp L478-560). The native occupation tick has no UFUNCTION anchor;
	// TickOccupation is a PORT ADAPTATION reconstruction from the schema field semantics
	// (per-tick increase/decrease arrays, CompletionPoint, PlayerOccupationPointMap, Net camp fields).
	bool IsPlayerIn(class APawn* InPawn) const;   // contract: PlayerPawnsInTheZone membership (overlap wiring = P1-7)
	void OnRep_IsShown();                          // native 0x1678B20 (96B): visual dispatch = boundary (no consumers ported); record+mirror
	void TickOccupation(float DeltaSeconds);       // reconstructed tick: census -> contested -> accumulate -> flip -> manager events
	float LastBroadcastZoneStatus;                 // port convention: dedupe for UpdateZoneStatusEvent spam
	TArray<FScriptDelegate> OnCampIDChanged;       // SDK: TMulticastInlineDelegate<void(int32 CampID)> @0x258 -- FScriptDelegate approx (plain member, not reflectable)
	TArray<FScriptDelegate> TriggerEvent_ActiveCapturableZone; // SDK: BroadcastTriggerEvent_ActiveCapturableZone 0xCAC3B0 (signature unrecovered; declared only)
	// ---- end PBRecomp native round45 zone capture ----
};

UCLASS()
class APBCarriedObject : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCarriedComponent* CarriedComponent;

	// ---- bp-a (task-9) r4: CapFlag GameState surface (SDK 6113/6114) ----
	FPBCarriedActorAttributes GetCurrentActorStatus() const;
	int32 GetHolderCampID() const;
};

UCLASS()
class APBCatchingModule : public APBMobilityModule
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* TransformComponent;
	UPROPERTY(EditAnywhere)
	UObject* Launcher1P;
	UPROPERTY(EditAnywhere)
	UObject* Launcher3P;
	UPROPERTY(EditAnywhere)
	UObject* Cable1P;
	UPROPERTY(EditAnywhere)
	UObject* Cable3P;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Hook_Launch;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Hook_Lock;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Hook_Snapping;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Reset;
	UPROPERTY(EditAnywhere)
	EPBHookStatus CurrentHookStatus;
};

UCLASS()
class APBChallengeState : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBCharacter : public ACharacter
{
	GENERATED_BODY()
public:




	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	TArray<APBInteractibleObjectBase*> GetInteractibleObjectArray() const;
	TArray<APBWeapon*> GetWeaponArray() const;
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	// ---- PBRecomp native round34 (task-11) ----
	// native offsets: CurrentCaughtData 0x11b8 (CaughtObjectType 0x11e0); GamepadRotateInput 0xb50;
	// AxisInputToController 0xb5c; AnimSimulateMovementInput 0xc04; MovementInput 0xbf8;
	// WallAttachPoint 0xb0c; WallAttachRotation 0xb24 (FVector copies in 0x17BA540/0x17BA570/0x17BA5A0/
	// 0x17BADC0/0x17BB070/0x17BB0A0; CaughtObjectType used by compare4 0x17BB540/580/5C0/0x17BBA80)
	FPBCaughtData CurrentCaughtData;
	FVector GamepadRotateInput;
	FVector AxisInputToController;
	FVector AnimSimulateMovementInput;
	FVector MovementInput;
	FVector WallAttachPoint;
	FVector WallAttachRotation;
	bool IsCatchedDestructibleMesh();
	bool IsCatchedStatic();
	bool IsCatchedStaticMesh();
	bool IsMoveRelatively();
	FVector GetAnimSimulateMovementInput() const;
	FVector GetAxisInput() const;
	FVector GetAxisInputToController() const;
	FVector GetMovementInput() const;
	FVector GetWallAttachPoint() const;
	FVector GetWallAttachRotation() const;
	// ---- end PBRecomp native round34 (task-11) ----
	// ---- PBRecomp native getters (task-11 r32) ----
	APBMobilityModule* GetCurrentMobilityModule();
	ESurfaceCatchingStatus GetCurrentSurfaceCatchingStatus();
	APBVehicle* GetCurrentVehicle();
	EPBDashState GetDashCurrentState();
	float GetFixAirTightnessProcess();
	APBPlayerState* GetSaviorPlayerState();
	bool IsCaught();
	bool IsSnapping();
	// ---- end PBRecomp native getters (task-11 r32) ----
	// F-stage: restored from Dumper SDK (generator omitted methods; impls in PBRecompNativeExt2.cpp)
	APBWeapon* GetCurrentWeapon() const;
	float GetAimingRatio() const;
	float GetAirTightness() const;
	float GetMaxAirTightness() const;
	float GetAirTightnessPercentage() const;
	bool IsInCharacterLifeStatus(EPBCharacterLifeStatus InStatus) const;
	UPROPERTY(EditAnywhere)
	UPBCharacterMovement* PBCharacterMovement;
	UPROPERTY(EditAnywhere)
	UPBCharacterSkeletalMeshComponent* Mesh1P;
	UPROPERTY(EditAnywhere)
	UCameraComponent* FirstPersonCameraComponent;
	UPROPERTY(EditAnywhere)
	UObject* HeadHitBox;
	UPROPERTY(EditAnywhere)
	UObject* AIPerceptionStimuliSourceComponent;
	UPROPERTY(EditAnywhere)
	APBPlayerState* PBPlayerState;
	UPROPERTY(EditAnywhere)
	TArray<APBCharacter*> ExcludeActorArray;
	UPROPERTY(EditAnywhere)
	float ExcludeDistance;
	UPROPERTY(EditAnywhere)
	float AnimRotatorYawScale;
	UPROPERTY(EditAnywhere)
	float AnimRotatorPitchScale;
	UPROPERTY(EditAnywhere)
	float AnimRotatorRollScale;
	UPROPERTY(EditAnywhere)
	float AnimMovementForwardScale;
	UPROPERTY(EditAnywhere)
	float AnimMovementUpScale;
	UPROPERTY(EditAnywhere)
	float AnimMovementRightScale;
	UPROPERTY(EditAnywhere)
	float AnimTraceDefaultLength;
	UPROPERTY(EditAnywhere)
	float AnimTraceSize;
	UPROPERTY(EditAnywhere)
	float AnimFeetTraceModifier;
	UPROPERTY(EditAnywhere)
	float AnimFeetTraceSphereSizeModifier;
	UPROPERTY(EditAnywhere)
	float AnimDistanceToFloorClampedMin;
	UPROPERTY(EditAnywhere)
	float AnimDistanceToFloorClampedMax;
	UPROPERTY(EditAnywhere)
	float AnimWallAttachTraceDistance;
	UPROPERTY(EditAnywhere)
	float AnimWallAttaceTraceSphrerSizeModifier;
	UPROPERTY(EditAnywhere)
	float HandLiftDistance;
	UPROPERTY(EditAnywhere)
	float NotMoveConfirmDuration;
	UPROPERTY(EditAnywhere)
	float AutoAimSwitchDuration;
	UPROPERTY(EditAnywhere)
	float MouseWheelInputInterval;
	UPROPERTY(EditAnywhere)
	float CatchSurfaceDoubleClickDelayTime;
	UPROPERTY(EditAnywhere)
	float DetachSurfaceDoubleClickDelayTime;
	UPROPERTY(EditAnywhere)
	AActor* LastControllerBeforeDie;
	UPROPERTY(EditAnywhere)
	TMap<TSubclassOf<UPBUserWidget>, UPBUserWidget*> InUseWidgetPool;
	UPROPERTY(EditAnywhere)
	TArray<APBWeapon*> Inventory;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBMarker> MoveMarker;
	UPROPERTY(EditAnywhere)
	APBVehicle* CurrentVehicle;
	UPROPERTY(EditAnywhere)
	int32 InventoryCapacity;
	UPROPERTY(EditAnywhere)
	float TargetingSpeedModifier;
	UPROPERTY(EditAnywhere)
	float BeginPlaySoundAccelerationMag;
	UPROPERTY(EditAnywhere)
	float BaseTurnRate;
	UPROPERTY(EditAnywhere)
	float BaseRollRate;
	UPROPERTY(EditAnywhere)
	UObject* DeathAnim;
	UPROPERTY(EditAnywhere)
	UObject* MeleeAnim1P;
	UPROPERTY(EditAnywhere)
	UObject* MeleeAnim3P;
	UPROPERTY(EditAnywhere)
	UObject* RespawnFX;
	UPROPERTY(EditAnywhere)
	UObject* OnEMPCrosshairToggleCollection;
	UPROPERTY(EditAnywhere)
	float RagdollLifeTime;
	UPROPERTY(EditAnywhere)
	TMap<FName, EPBHitZone> HitZoneMap;
	UPROPERTY(EditAnywhere)
	float HeadshotRatio;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBGameplayEffect> GE_ZeroHealthClass;
	UPROPERTY(EditAnywhere)
	float DamageWeight;
	UPROPERTY(EditAnywhere)
	UObject* FFE_BeHit_Light;
	UPROPERTY(EditAnywhere)
	UObject* FFE_BeHit_Heavy;
	UPROPERTY(EditAnywhere)
	UObject* FFE_ZeroHealth;
	UPROPERTY(EditAnywhere)
	APBCharacter* PendingBeingRescuedCharacter;
	UPROPERTY(EditAnywhere)
	APBCharacter* Savior;
	UPROPERTY(EditAnywhere)
	APBPlayerState* SaviorPlayerState;
	UPROPERTY(EditAnywhere)
	APBCharacter* BeingRescuedCharacter;
	// ---- PBRecomp native round44 rescue chain (match-study P1-4) ----
	// native timer-face: FTimerHandle @0xE50 (rescue-other) / @0x1800 (being-rescued) per
	// GetRescueOtherPercent 0x1564910 (33B exact), GetRescueOtherEscapeTime 0x15648D0 (56B exact),
	// GetBeingRescued* 0x1562E70 (150B, ICF pair). Port arms world-seconds fields (same convention
	// as the QuickRespawn face); divisors are the schema fields RescueTime @0xE68 / BeingRescuedTime @0x1F88.
	FTimerHandle RescueOtherTimerHandle;
	float RescueOtherTimerArmTime;
	float RescueOtherTimerTotalTime;
	FTimerHandle BeingRescuedTimerHandle;
	float BeingRescuedTimerArmTime;
	float BeingRescuedTimerTotalTime;
	float GetRescueOtherPercent() const;
	float GetRescueOtherEscapeTime() const;
	float GetBeingRescuedPercent() const;
	float GetBeingRescuedEscapeTime() const;
	void EndBeingRescued();       // native 0x155D100 (282B; recovered prefix = session cleanup; mode/authority tail = boundary)
	bool AllowRescueOther();      // native 0x154E6D0 (38B): mode obj int @+0x3B4 > 0 -> port rule AllowBeRescuedMaxNum > 0 (mapping inferred)
	virtual void NotifyEndBeingRescued();   // BP hook (PBCharacter_BP_C.NotifyEndBeingRescued; native caller inferred)
	// ---- end PBRecomp native round44 rescue chain ----
	UPROPERTY(EditAnywhere)
	UObject* DoctorMontage;
	UPROPERTY(EditAnywhere)
	UObject* PatientMontage;
	UPROPERTY(EditAnywhere)
	float RescueTime;
	UPROPERTY(EditAnywhere)
	float RescueDistance;
	UPROPERTY(EditAnywhere)
	AActor* InteractActor;
	UPROPERTY(EditAnywhere)
	float GrabWeaponHoldTime;
	UPROPERTY(EditAnywhere)
	APBWeapon* PendingPickupWeapon;
	UPROPERTY(EditAnywhere)
	float PickUpHoldTime;
	UPROPERTY(EditAnywhere)
	float MaxFlySpeedInVehicleDown;
	UPROPERTY(EditAnywhere)
	UObject* InputScalerCurveInVehicleDown;
	UPROPERTY(EditAnywhere)
	UObject* MaxRotationSpeedCurveInVehicleDown;
	UPROPERTY(EditAnywhere)
	int32 TeamID;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> OutOfWorldDmgType;
	UPROPERTY(EditAnywhere)
	UPBDamageEMPComponent* DamageEMPComponent;
	UPROPERTY(EditAnywhere)
	TArray<FName> AimingSocketPriorityArray;
	UPROPERTY(EditAnywhere)
	EPBDashState CurrentDashState;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> DashAccelerationShake;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> DashDecelerationShake;
	UPROPERTY(EditAnywhere)
	float DashFOVMultiplier;
	UPROPERTY(EditAnywhere)
	float DashFOVInterpSpeed;
	UPROPERTY(EditAnywhere)
	float DashDecelerationFOVInterpSpeed;
	UPROPERTY(EditAnywhere)
	EPBStateInHookUsing StateInHookUsing;
	UPROPERTY(EditAnywhere)
	ESurfaceCatchingStatus SurfaceCatchingStatus;
	UPROPERTY(EditAnywhere)
	float NormalFOV;
	UPROPERTY(EditAnywhere)
	float TargetingFOVMultiplier;
	UPROPERTY(EditAnywhere)
	float TargetingFOVInterpSpeed;
	UPROPERTY(EditAnywhere)
	float HighSpeedLimit;
	UPROPERTY(EditAnywhere)
	float HighSpeedVariation;
	UPROPERTY(EditAnywhere)
	float HighSpeedInterpSpeed;
	UPROPERTY(EditAnywhere)
	float ExtremeSpeedLimit;
	UPROPERTY(EditAnywhere)
	float ExtremeSpeedVariation;
	UPROPERTY(EditAnywhere)
	float ExtremeSpeedInterpSpeed;
	UPROPERTY(EditAnywhere)
	UPBDamageStunComponent* DamageStunComponent;
	UPROPERTY(EditAnywhere)
	APBMobilityModule* CurrentMobilityModule;
	UPROPERTY(EditAnywhere)
	UPBCollisionSoundComponent* CurrentCollisionSoundComponent;
	UPROPERTY(EditAnywhere)
	float CheckMarkableRadius;
	UPROPERTY(EditAnywhere)
	TArray<APBCharacter*> CurrentBeCheckedEnemys;
	UPROPERTY(EditAnywhere)
	TArray<APBCharacter*> LastBeCheckedEnemys;
	UPROPERTY(EditAnywhere)
	UPBVisionMarkingComponent* VisionMarkingComponent;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	EPBRole PBRole;
	UPROPERTY(EditAnywhere)
	UObject* FixAirTight_SelfAidFX_Spawned;
	UPROPERTY(EditAnywhere)
	UObject* FixAirTight_SelfAidFX;
	UPROPERTY(EditAnywhere)
	UObject* FixAirTightnessMontage;
	UPROPERTY(EditAnywhere)
	float FixAirTightnessHoldTime;
	UPROPERTY(EditAnywhere)
	UObject* AirTightnessDropToCriticalFX;
	UPROPERTY(EditAnywhere)
	float ManuallyFixAirTightnessDuration;
	UPROPERTY(EditAnywhere)
	UPBDamageNormalComponent* DamageNormalComponent;
	UPROPERTY(EditAnywhere)
	UObject* FFE_ArmorBroken;
	UPROPERTY(EditAnywhere)
	UObject* FFE_TakeEMPEffect;
	UPROPERTY(EditAnywhere)
	UObject* FFE_TakeImpulseEffect;
	UPROPERTY(EditAnywhere)
	float FadeOutDuration_AirLeaking;
	UPROPERTY(EditAnywhere)
	TMap<EPBHitZone, FName> HitZoneBeHitSoundEventMap;
	UPROPERTY(EditAnywhere)
	APBSupplyPoint* PendingSupplyPoint;
	UPROPERTY(EditAnywhere)
	float ReplenishDuration;
	UPROPERTY(EditAnywhere)
	float HoldTimeToStartReplenish;
	UPROPERTY(EditAnywhere)
	float StartReplenishTime;
	UPROPERTY(EditAnywhere)
	float StopReplenishTime;
	UPROPERTY(EditAnywhere)
	UObject* StartReplenishAnimMontage;
	UPROPERTY(EditAnywhere)
	UObject* ReplenishingAnimMontage;
	UPROPERTY(EditAnywhere)
	UObject* StopReplenishAnimMontage;
	UPROPERTY(EditAnywhere)
	float CollisionAccVelocityCosThresholdToPlaySound;
	UPROPERTY(EditAnywhere)
	float MinAccOnVDirectionToPlaySound;
	UPROPERTY(EditAnywhere)
	float MinSpeedOnNormalToPlaySound;
	UPROPERTY(EditAnywhere)
	EPBHandsState PrevInherentHandsState;
	UPROPERTY(EditAnywhere)
	EPBHandsState CurrentHandsState;
	UPROPERTY(EditAnywhere)
	EPBHandsState PendingHandsState;
	UPROPERTY(EditAnywhere)
	EPBHandsState BaseState;
	UPROPERTY(EditAnywhere)
	EPBHandsState PendingBaseState;
	UPROPERTY(EditAnywhere)
	UObject* PendingIdlePose;
	UPROPERTY(EditAnywhere)
	UObject* EmptyHandsIdlePose;
	UPROPERTY(EditAnywhere)
	APBWeapon* CurrentWeapon;
	UPROPERTY(EditAnywhere)
	APBWeapon* PendingWeapon;
	UPROPERTY(EditAnywhere)
	TMap<EPBLauncherPosition, FPBPawnMontageGroup> ActivateMontage_LauncherController;
	UPROPERTY(EditAnywhere)
	TMap<EPBLauncherPosition, FPBPawnMontageGroup> DeployMontage_LauncherController;
	UPROPERTY(EditAnywhere)
	TMap<EPBLauncherPosition, FPBPawnMontageGroup> UndeployMontage_LauncherController;
	UPROPERTY(EditAnywhere)
	TMap<EPBLauncherPosition, UAnimSequenceBase*> DeployedIdlePose_LauncherController;
	UPROPERTY(EditAnywhere)
	TMap<EPBLauncherPosition, UAnimSequenceBase*> UndeployedIdlePose_LauncherController;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UAnimInstance> DefaultLinkAnimGraph;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UAnimInstance> LauncherLinkAnimGraph;
	UPROPERTY(EditAnywhere)
	EPBAnimLinkSlot LauncerAnimSlot;
	UPROPERTY(EditAnywhere)
	UObject* LauncherPendingBlendIdlePose;
	UPROPERTY(EditAnywhere)
	UObject* LauncherBlendIdlePose;
	UPROPERTY(EditAnywhere)
	APBLauncher* CurrentLauncher;
	UPROPERTY(EditAnywhere)
	UObject* DroppedWeaponIdlePose;
	UPROPERTY(EditAnywhere)
	UObject* DroppingWeaponMontage;
	UPROPERTY(EditAnywhere)
	UObject* GrabingWeaponMontage;
	UPROPERTY(EditAnywhere)
	float GrabbingWeaponTime;
	UPROPERTY(EditAnywhere)
	float GrabbingLerpWeaponTime;
	UPROPERTY(EditAnywhere)
	float DroppingWeaponTime;
	UPROPERTY(EditAnywhere)
	APBWeapon* PendingGrabWeapon;
	UPROPERTY(EditAnywhere)
	APBMeleeWeapon* CurrentMeleeWeapon;
	UPROPERTY(EditAnywhere)
	AActor* MeleeTarget;
	UPROPERTY(EditAnywhere)
	float DashMeleeDetectEnemyRadius;
	UPROPERTY(EditAnywhere)
	float DashMeleeRotateAnglePreSecond;
	UPROPERTY(EditAnywhere)
	float DashMeleePunchImpulseScale;
	UPROPERTY(EditAnywhere)
	UObject* UnarmedIdlePose;
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, float> NormalStatusMap;
	UPROPERTY(EditAnywhere)
	TMap<ECharacterStatus, float> TargetingStatusMap;
	UPROPERTY(EditAnywhere)
	bool bReadyInStartSpot;
	UPROPERTY(EditAnywhere)
	AActor* LastRestartedStartSpot;
	UPROPERTY(EditAnywhere)
	APBLauncher* CurrentLeftLauncher;
	UPROPERTY(EditAnywhere)
	APBLauncher* CurrentRightLauncher;
	UPROPERTY(EditAnywhere)
	float FixAirTightnessProgress;
	UPROPERTY(EditAnywhere)
	float BeingRescuedTime;
	UPROPERTY(EditAnywhere)
	float BeingRescuedPercent;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBWarningWidget> WarningWidgetClass;
	UPROPERTY(EditAnywhere)
	UPBWarningWidget* WarningWidget;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBHelmetHUD_WeaponInfo> HelmetHUD_WeaponInfoClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> HelmetHUD_WeaponInfoBGClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBHelmetHUD_Health> HelmetHUD_HealthClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> HelmetHUD_HealthBGClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBHelmetHUD_MiniMap> HelmetHUD_MiniMapClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> HelmetHUD_MiniMapBGClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBHelmetHUD_Velocity> HelmetHUD_VelocityClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> HelmetHUD_VelocityBGClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBHelmetHUD_HorizonIndicator> HelmetHUD_HorizonIndicatorClass;
	UPROPERTY(EditAnywhere)
	UObject* HandleWeaponRotationScalerCurve;
	UPROPERTY(EditAnywhere)
	UObject* HandleWeaponTranslationScalerCurve;
	UPROPERTY(EditAnywhere)
	UPBDamageImpulseComponent* DamageImpulseComponent;
	UPROPERTY(EditAnywhere)
	TArray<APBMedicine*> MedStationArray;
	UPROPERTY(EditAnywhere)
	bool bIsFixingByMedStation;
	UPROPERTY(EditAnywhere)
	TMap<FName, float> SocketWeightConfig;
	UPROPERTY(EditAnywhere)
	EPBCharacterLifeStatus CharacterLifeStatus;
	UPROPERTY(EditAnywhere)
	TArray<APBInteractibleObjectBase*> InteractibleObjectArray;
	UPROPERTY(EditAnywhere)
	AActor* CarriedActor;
	UPROPERTY(EditAnywhere)
	EPBWeaponMountedStatus CurrentWeaponMountedStatus;
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<UPBInteractionConfig>> InteractionConfigClassArray;
	// ---- PBRecomp native round43 near-death chain (match-study P0-1/P0-2/P0-5) ----
	// schema APBCharacter: ZeroHealthInfo FPBZeroHealthInfo @0xDD8 (40B, Net+RepNotify);
	// CharacterLifeStatus @0x20E0. FPBZeroHealthInfo port layout verified vs the 12-16 night crash
	// archive: weak@0, DamageEvent@8 (16B), HitZone@0x18 (uint8 enum), BeKilledImpulseFromAmmo@0x1C,
	// ChangedCharacterLifeStatus@0x20, pad -> 40B (schema size 40).
	UPROPERTY(EditAnywhere)
	FPBZeroHealthInfo ZeroHealthInfo;
	UPROPERTY(EditAnywhere)
	FPBZeroHealthInfo LastClientBeKnockedInfo;   // round43 port convention: payload of the last ClientBeKnockedDown/ClientBeKilled (HUD consumers C3/C4 unported)
	// PORT ADAPTATION: the original TakeDamage->ZeroHealth native bodies are mode-coupled with no
	// UFUNCTION thunk to anchor on; the chain below is reconstructed from the OnRep bodies
	// (0x15BAA30/0x1679090/0x1678E00), the PBCheatManager::ForceChangeCharacterLifeStatus surface,
	// schema offsets and the 12-16 client_msg_trace. The GES broadcast point is native (high-confidence
	// inference: 0 Broadcast sites in the whole BP corpus - knockdown_chain.md section 1.3).
	void ZeroHealth(const FDamageEvent& DamageEvent, class APawn* PawnInstigator, class AActor* DamageCauser, EPBHitZone HitZone, float BeKilledImpulseFromAmmo);
	void BeKilled(const FDamageEvent& DamageEvent, class APawn* PawnInstigator, EPBHitZone HitZone, float BeKilledImpulseFromAmmo);
	void ClientBeKnockedDown(const FPBZeroHealthInfo& Info);   // Client RPC shape (port: local direct call; params unrecoverable, payload = replicated ZeroHealthInfo)
	void ClientBeKilled(const FPBZeroHealthInfo& Info);        // Client RPC shape (0x183C510/0x1840930; 12-16 client_msg_trace RPC)
	void OnRep_ZeroHealthInfo();                               // RepNotify shape (thunk 0x17BCDF0 -> param-frame layer; port: mirror + record)
	void ClientReadyAtStartSpot(class APBTeamStart* StartSpot);   // respawn loop P0-5 (thunk 0x1841860)
	void ServerReadyAtStartSpot(class APBTeamStart* StartSpot);   // thunk 0x1843890 -> 0x1A94F20
	virtual void NotifyZeroHealth();                           // BP hook (PBCharacter_BP_C.NotifyZeroHealth in BP corpus; native caller inferred)
	virtual void NotifyBeKilled();                             // BP hook (PBCharacter_BP_C.NotifyBeKilled)
	// ---- end PBRecomp native round43 near-death chain ----
};

UCLASS()
class APBDailyChallengeCounter : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBDashModule : public APBMobilityModule
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* FFE_Activate;
	UPROPERTY(EditAnywhere)
	int32 CurrentUseTimes;
};

UCLASS()
class APBDataStatistics : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBDemoSpectator : public APlayerController
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBProjectileBase : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	AActor* OwnerPawn;
	UPROPERTY(EditAnywhere)
	UObject* InstigatorTexture;
	UPROPERTY(EditAnywhere)
	EProjectileTypes ProjectileType;
	UPROPERTY(EditAnywhere)
	bool bIsDeployedType;
};

UCLASS()
class APBProjectile : public APBProjectileBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* MovementComp;
	UPROPERTY(EditAnywhere)
	UObject* CollisionComp;
	UPROPERTY(EditAnywhere)
	UObject* ParticleComp;
	UPROPERTY(EditAnywhere)
	UObject* ExplosionSound;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBExplosionEffect> ExplosionTemplate;
	UPROPERTY(EditAnywhere)
	bool bExploded;
	UPROPERTY(EditAnywhere)
	int32 MaxBounceCounts;
	UPROPERTY(EditAnywhere)
	int32 BounceCounts;
	UPROPERTY(EditAnywhere)
	float ImpulseScale;
	UPROPERTY(EditAnywhere)
	float BounceImpulseModifier;
	UPROPERTY(EditAnywhere)
	APBPlayerState* OwnerPlayerState;
	UPROPERTY(EditAnywhere)
	UObject* NS_ExplodeParticleFX;
	UPROPERTY(EditAnywhere)
	UObject* ExplodeParticleFX;
};

UCLASS()
class APBDeployableADS : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	int32 CurrentDefenceTimes;
	UPROPERTY(EditAnywhere)
	UObject* TakenDamageDestoryFX;
};

UCLASS()
class APBDisplayActor : public AActor
{
	GENERATED_BODY()
public:


	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	bool bReserveFlag;   // native 0x288 (ClearReserveFlag=0 / MarkReserveFlag=1, 0x17DA9D0/0x17DABE0; schema missing -> port name)
	void ClearReserveFlag();
	void MarkReserveFlag();
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	UPROPERTY(EditAnywhere)
	TMap<FName, APBDisplayActor*> ChildDisplayActorMap;
	UPROPERTY(EditAnywhere)
	TArray<APBDisplayActor*> ChildDisplayActors;
	UPROPERTY(EditAnywhere)
	UObject* DisplayActorBody;
	UPROPERTY(EditAnywhere)
	UObject* DisplayActorBodyMesh;
	UPROPERTY(EditAnywhere)
	UObject* DisplayTexture;
	UPROPERTY(EditAnywhere)
	UObject* DisplayWidget;
};

UCLASS()
class APBDisplayArmBadge : public APBDisplayActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* ArmBadgeMaterial;
};

UCLASS()
class APBDisplayCharacter : public APBDisplayActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* BodySkeletal;
	UPROPERTY(EditAnywhere)
	UObject* Vehicle;
	UPROPERTY(EditAnywhere)
	APBDisplayHeadOrnament* DisplayHeadOrnament;
	UPROPERTY(EditAnywhere)
	APBDisplayArmBadge* DisplayLeftArmBadge;
	UPROPERTY(EditAnywhere)
	APBDisplayArmBadge* DisplayRightArmBadge;
	UPROPERTY(EditAnywhere)
	APBDisplayPod* DisplayLeftPylon;
	UPROPERTY(EditAnywhere)
	APBDisplayPod* DisplayRightPylon;
	UPROPERTY(EditAnywhere)
	APBDisplayWeapon* DisplayFirstWeapon;
	UPROPERTY(EditAnywhere)
	APBDisplayWeapon* DisplaySecondWeapon;
	UPROPERTY(EditAnywhere)
	APBDisplayMeleeWeapon* DisplayMeleeWeapon;
	UPROPERTY(EditAnywhere)
	APBDisplayMobilityModule* DisplayMobilityModule;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayWeapon> DisplayWeaponClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayPod> DisplayPylonClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayMeleeWeapon> DisplayMeleeWeaponClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayMobilityModule> DisplayMobilityModuleClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayHeadOrnament> DisplayHeadOrnamentClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayArmBadge> DisplayArmBadgeClass;
};

UCLASS()
class APBDisplayHeadOrnament : public APBDisplayActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBHeadOrnamentBase* HeadOrnament;
};

UCLASS()
class APBDisplayMeleeWeapon : public APBDisplayActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBDisplayMobilityModule : public APBDisplayActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBDisplayPod : public APBDisplayActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBDisplayWeapon : public APBDisplayActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayWeaponPart> DisplayWeaponPartClass;
	UPROPERTY(EditAnywhere)
	UObject* WeaponBody;
	UPROPERTY(EditAnywhere)
	UObject* WeaponBodyMesh;
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, APBDisplayWeaponPart*> ChildWeaponPartsMap;
};

UCLASS()
class APBDisplayWeaponPart : public APBDisplayActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBDynamicObjectSpawnStart : public APlayerStart
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBEMP : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* EMPMesh;
	UPROPERTY(EditAnywhere)
	UDetonatorComponent* Detonator;
};

UCLASS()
class APBEMPGrenade : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* EMPGrenadeMesh;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	UDetonatorComponent* DetonatorComponent;
};

UCLASS()
class APBEarthAndSun : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SunEarthRoot;
	UPROPERTY(EditAnywhere)
	UObject* Atmosphere;
	UPROPERTY(EditAnywhere)
	UObject* Earth;
	UPROPERTY(EditAnywhere)
	UObject* Sun;
	UPROPERTY(EditAnywhere)
	UObject* SunDirection;
	UPROPERTY(EditAnywhere)
	UObject* SunLight;
	UPROPERTY(EditAnywhere)
	UObject* EarthBounceLight;
};

UCLASS()
class APBEarthAndSunV2 : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SunEarthRoot;
	UPROPERTY(EditAnywhere)
	UObject* Earth;
	UPROPERTY(EditAnywhere)
	UObject* SunDirection;
	UPROPERTY(EditAnywhere)
	UObject* SunLight;
	UPROPERTY(EditAnywhere)
	UObject* DynamicSunMI;
	UPROPERTY(EditAnywhere)
	UObject* DynamicAtmosphereMI;
	UPROPERTY(EditAnywhere)
	UObject* DynamicEarthMI;
};

UCLASS()
class APBExplosionEffect : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* ExplosionFX;
	UPROPERTY(EditAnywhere)
	UObject* NS_ExplosionFX;
	UPROPERTY(EditAnywhere)
	UObject* ExplosionLight;
	UPROPERTY(EditAnywhere)
	float ExplosionLightFadeOut;
	UPROPERTY(EditAnywhere)
	UObject* ExplosionSound;
};

UCLASS()
class APBExpressTransit : public APBInteractibleObjectBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<ACharacter*, bool> TransitCharacterMap;
	UPROPERTY(EditAnywhere)
	bool bEnableMaxTransitRadius;
	UPROPERTY(EditAnywhere)
	float MaxTransitRadius;
	UPROPERTY(EditAnywhere)
	bool bEnableDelayRemoveTime;
	UPROPERTY(EditAnywhere)
	float DelayRemoveTime;
	UPROPERTY(EditAnywhere)
	uint8 CollisionNumberOfPerNode;
	UPROPERTY(EditAnywhere)
	float CollisionRadius;
	UPROPERTY(EditAnywhere)
	float CollisionCompensationHeight;
	UPROPERTY(EditAnywhere)
	TArray<UCapsuleComponent*> InteractiveCollisionArray;
};

UCLASS()
class APBFlag : public APBCarriedObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SkeletalMesh;
	UPROPERTY(EditAnywhere)
	UObject* CapsuleCollision;
	UPROPERTY(EditAnywhere)
	bool bIsOutOfWorldReseting;
	UPROPERTY(EditAnywhere)
	float ResetRemainingTime;
};

UCLASS()
class APBFlagBase : public APBSimpleCollisionZone
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 BaseOwnerCampID;
	UPROPERTY(EditAnywhere)
	float HoldingTime;
	UPROPERTY(EditAnywhere)
	bool bRecycling;
	UPROPERTY(EditAnywhere)
	float HasHoldingTime;
	UPROPERTY(EditAnywhere)
	TArray<FlagRecordInfo> RecycledFlags;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBFlagBaseMessage> MessageClass;
};

UCLASS()
class APBGameEventManager : public AInfo
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameMode : public AGameMode
{
	GENERATED_BODY()
public:
	// E-stage: restored from Dumper SDK (generator omitted field)
	UPROPERTY(EditAnywhere)
	FPBModeRuleSetting ModeRuleSetting;
	void UpdateGameServerJoinability(bool bJoinable);
	// native round7: bool written by UpdateGameServerJoinability
	// (native 0x164CB50 = `mov byte ptr [rcx+0x418], dl ; ret`). The dumper schema has a hole at
	// 0x418..0x430 (property not dumped) so the original name is unknown -> added as bGameServerJoinable.
	UPROPERTY(EditAnywhere)
	bool bGameServerJoinable;
	UPROPERTY(EditAnywhere)
	APBGameState* PBGameState;
	UPROPERTY(EditAnywhere)
	APBGameSession* PBGameSession;
	UPROPERTY(EditAnywhere)
	float WaitingFirstPlayersToJoinBeforeShutdownServer;
	UPROPERTY(EditAnywhere)
	float WaitingPlayersToRejoinBeforeShutdownServer;
	UPROPERTY(EditAnywhere)
	float WaitingToCleanUpBeforeShutdownServer;
	UPROPERTY(EditAnywhere)
	TArray<AController*> QueueOfPlayersWaitingToBeRespawn;
	UPROPERTY(EditAnywhere)
	int32 InitQuota;
	UPROPERTY(EditAnywhere)
	int32 MaxQuota;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBScoreMessage> MessageClass;
	UPROPERTY(EditAnywhere)
	int32 TeamNumZero;
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<APBAIController>> AIControllerClasses;
	UPROPERTY(EditAnywhere)
	TArray<APBAIController*> BotControllers;
	UPROPERTY(EditAnywhere)
	TArray<int32> TeamBotNums;
	UPROPERTY(EditAnywhere)
	bool bEnableBots;
	UPROPERTY(EditAnywhere)
	TArray<int32> TeamBotMaxNums;
	UPROPERTY(EditAnywhere)
	EPBBotBackfillType BotBackfillType;
	UPROPERTY(EditAnywhere)
	bool bCanBackfillPlayersIfBotsAlreadyInGame;
	UPROPERTY(EditAnywhere)
	bool bCanBotsJoinTeamContainsPlayers;
	UPROPERTY(EditAnywhere)
	float BotBackfillTickInterval;
	UPROPERTY(EditAnywhere)
	int32 MaxBotBackfillNumPerTick;
	UPROPERTY(EditAnywhere)
	float KillingStreakDuration;

	// ---- bp-a (task-9): GameMode BP cluster surface, restored from Dumper-7 SDK ----
	// BP subclasses override the BP-implementable hooks below; the rest are native-side surface the
	// BP bytecode calls (implemented in PBCoreRecompGameModes.cpp; record-only where native body unknown).
	virtual void K2_OnSetRoundState(FName NewState);
	virtual void K2_OnLogout(AController* ExitingController);
	virtual void SetUpScorePointsEvent();
	virtual void ScoreRoundPointsToCampDirectly(int32 CampID, int32 ScorePointsForCamp);
	virtual void ScoreRoundPointsToTeamDirectly(const FGenericTeamId& InGenericTeamId, int32 ScorePointsForTeam);
	virtual FPBModeRuleSetting GetModeRuleSetting() const;
	virtual int32 CalculateMatchExperience(int32 PlayerScore);


	// ---- bp-a (task-9) r3: GameState BP children surface (SDK: void APBGameMode::DoubleScoring()) ----
	virtual void DoubleScoring();

	// ---- bp-a (task-9) r6: Capture GameState surface (SDK 1064) ----
	virtual void NormalScoring();
};

UCLASS()
class APBGameMode_Menu : public AGameModeBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameMode_Prerequisite : public APBGameMode
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameMode_Range : public AGameModeBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameMode_Server : public AGameMode
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameMode_ShowRoom : public AGameModeBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> CustomizeWidgetClass;
	UPROPERTY(EditAnywhere)
	UObject* CustomizeWidget;
};

UCLASS()
class APBGameMode_TrainingL : public APBGameMode
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameMode_Tutorial : public APBGameMode
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameSession : public AGameSession
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerController* CurrentGameMatchReporter;
	// bp-a r42: original exe FUN_167de00 was not ported (gap_audit 1.2) -> server registration hook
	// (the port's HTTP/DS registration is a documented log-only boundary; the login chain covers the
	// client->metaserver plane that the e2e acceptance exercises).
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	void RegisterServer();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	void UnregisterServer();
};

UCLASS()
class APBGameState : public AGameState
{
	GENERATED_BODY()
public:



	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	TArray<FPBTeamMemberIconInfo> GetMemberIconList() const;
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	// ---- PBRecomp native getters (task-11 r32) ----
	EPBGameMode GetCurrentGameModeEnum();
	int32 GetMatchGoalScore();
	APBGameEventManager* GetPBGameEventManager();
	bool IsTimerPaused();
	// ---- end PBRecomp native getters (task-11 r32) ----
	// native 0x166C460 (thunk-only 0x166C460): `mov eax,[rcx+0x340]; ret` -> RemainingTime@0x340.
	int32 GetRemainingTime() const;
	// F-stage: restored from Dumper SDK (generator omitted the field)
	UPROPERTY(EditAnywhere)
	FPBModeInfo ModeInfo;
	UPROPERTY(EditAnywhere)
	int32 CurrentRoundCount;
	UPROPERTY(EditAnywhere)
	int32 MaxRoundCount;
	UPROPERTY(EditAnywhere)
	TArray<int32> TeamMatchScores;
	UPROPERTY(EditAnywhere)
	TArray<int32> TeamRoundScores;
	UPROPERTY(EditAnywhere)
	int32 MatchGoalScore;
	UPROPERTY(EditAnywhere)
	TArray<int32> RoundGoalScore;
	UPROPERTY(EditAnywhere)
	TMap<uint8, FPBAITeamSharedData> AITeamSharedDataMap;
	UPROPERTY(EditAnywhere)
	TArray<FString> PresetName;
	UPROPERTY(EditAnywhere)
	int32 RemainingTime;
	UPROPERTY(EditAnywhere)
	int32 ReplicatedRemainingTime;
	UPROPERTY(EditAnywhere)
	bool bTimerPaused;
	UPROPERTY(EditAnywhere)
	int32 SelectedRoleRemainingTime;
	UPROPERTY(EditAnywhere)
	UPBGameplayEventManager* PBGameplayEventManager;
	UPROPERTY(EditAnywhere)
	TArray<APBPlayerState*> PBPlayerArray;
	UPROPERTY(EditAnywhere)
	int32 MaxPlayerNum;
	UPROPERTY(EditAnywhere)
	TArray<FTimerHandle> RoundEventsTimerHandles;
	UPROPERTY(EditAnywhere)
	APBGameEventManager* PBGameEventMgr;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBGameEventManager> PBGameEventManagerClassPtr;
	UPROPERTY(EditAnywhere)
	APBWeaponCapture* PBWeaponCaprure;
	UPROPERTY(EditAnywhere)
	int32 TeamZeroKills;
	UPROPERTY(EditAnywhere)
	int32 TeamOneKills;
	UPROPERTY(EditAnywhere)
	TMap<int32, int32> TeamTotalKills;
	UPROPERTY(EditAnywhere)
	EPBGameMode CurrentGameModeEnum;
	UPROPERTY(EditAnywhere)
	int32 HostPlayerNum;
	UPROPERTY(EditAnywhere)
	UPBMainMenuWidget* GameTipsWidget;
	UPROPERTY(EditAnywhere)
	int32 TotalGameTime;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBMainMenuWidget> GameTipsWidgetClass;
	UPROPERTY(EditAnywhere)
	float DelayShowGameTipsTime;
	UPROPERTY(EditAnywhere)
	TArray<FPBTeamMemberIconInfo> MemberIconInfoList;

	// ---- bp-a (task-9) r3: GameState BP children surface (SDK: FTimerHandle K2_SetRoundEventTimer(...)) ----
	FTimerHandle K2_SetRoundEventTimer(UObject* Object, const FString& FunctionName, float Time, bool bLooping, float InitialStartDelay, float InitialStartDelayVariance);
};

UCLASS()
class APBGameState_Menu : public AGameStateBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameState_Range : public AGameStateBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameState_Training : public APBGameState_Menu
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGameplayEffect : public AActor
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBGrenade : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* GrenadeMesh;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	UDetonatorComponent* DetonatorComponent;
};

UCLASS()
class APBHUD : public AHUD
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* PredictingAimingTexture;
	UPROPERTY(EditAnywhere)
	UObject* PredictingAimingMaterial;
	UPROPERTY(EditAnywhere)
	UObject* PredictingAimingLightMaterial;
	UPROPERTY(EditAnywhere)
	UObject* PredictingAimingLineMaterial;
	UPROPERTY(EditAnywhere)
	float PredictingAimingLineThickness;
	UPROPERTY(EditAnywhere)
	UObject* HotLineTexture;
	UPROPERTY(EditAnywhere)
	UObject* HotLineMaterial;
	UPROPERTY(EditAnywhere)
	UObject* LineMaterial;
	UPROPERTY(EditAnywhere)
	UObject* GunFunnelLineMaterial;
	UPROPERTY(EditAnywhere)
	UObject* GunFunnelLineLightMaterial;
	UPROPERTY(EditAnywhere)
	float CharacterHalfHeight;
	UPROPERTY(EditAnywhere)
	float GunFunnelLineThickness;
	UPROPERTY(EditAnywhere)
	float HotLineThickness;
	UPROPERTY(EditAnywhere)
	float GunFunnelStartRotationThreshold;
	UPROPERTY(EditAnywhere)
	float GunFunnelResetSpeed;
	UPROPERTY(EditAnywhere)
	float GunFunnelLerpSpeed;
	UPROPERTY(EditAnywhere)
	float GunFunnelLerpMinSpeed;
};

UCLASS()
class APBOrnamentBase : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIs1P;
};

UCLASS()
class APBHeadOrnamentBase : public APBOrnamentBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* MeshComp;
};

UCLASS()
class APBLauncher_Deploy : public APBLauncher
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBHomingMissileLauncher : public APBLauncher_Deploy
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* LockOnTarget;
	UPROPERTY(EditAnywhere)
	TArray<APBLGM_TargetMissile*> BulletArray;
	UPROPERTY(EditAnywhere)
	int32 EffectiveRadiusOnScreen;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBLGM_TargetMissile> ProjectileClass;
};

UCLASS()
class APBImpactEffect : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float EffectLifeSpan;
	UPROPERTY(EditAnywhere)
	UObject* DefaultFX;
	UPROPERTY(EditAnywhere)
	UObject* NS_DefaultFX;
	UPROPERTY(EditAnywhere)
	UObject* PolymerFX;
	UPROPERTY(EditAnywhere)
	UObject* NS_MetalFX;
	UPROPERTY(EditAnywhere)
	UObject* NS_ClothFX;
	UPROPERTY(EditAnywhere)
	UObject* NS_PanelFX;
	UPROPERTY(EditAnywhere)
	UObject* NS_RockImpactFX;
	UPROPERTY(EditAnywhere)
	UObject* MetalFX;
	UPROPERTY(EditAnywhere)
	UObject* ConcreteFX;
	UPROPERTY(EditAnywhere)
	UObject* ClothFX;
	UPROPERTY(EditAnywhere)
	UObject* ClothMetalFX;
	UPROPERTY(EditAnywhere)
	UObject* WoodFX;
	UPROPERTY(EditAnywhere)
	UObject* GlassFX;
	UPROPERTY(EditAnywhere)
	UObject* PanelFX;
	UPROPERTY(EditAnywhere)
	UObject* FleshFX;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBGameplayEffect> GE_FleshHitClass;
	UPROPERTY(EditAnywhere)
	UObject* ArmorFX;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> ImpactShakeClass;
	UPROPERTY(EditAnywhere)
	float ShakeInnerRadius;
	UPROPERTY(EditAnywhere)
	float ShakeOuterRaidus;
	UPROPERTY(EditAnywhere)
	float ShakeDelay;
	UPROPERTY(EditAnywhere)
	UObject* DefaultSound;
	UPROPERTY(EditAnywhere)
	UObject* PolymerSound;
	UPROPERTY(EditAnywhere)
	UObject* ConcreteSound;
	UPROPERTY(EditAnywhere)
	UObject* ClothSound;
	UPROPERTY(EditAnywhere)
	UObject* ClothMetalSound;
	UPROPERTY(EditAnywhere)
	UObject* MetalSound;
	UPROPERTY(EditAnywhere)
	UObject* WoodSound;
	UPROPERTY(EditAnywhere)
	UObject* GlassSound;
	UPROPERTY(EditAnywhere)
	UObject* PanelSound;
	UPROPERTY(EditAnywhere)
	UObject* FleshSound;
	UPROPERTY(EditAnywhere)
	UObject* ArmorSound;
	UPROPERTY(EditAnywhere)
	float Damage;
	UPROPERTY(EditAnywhere)
	UObject* ImpactFX;
};

UCLASS()
class APBImpulseGrenade : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	UObject* ImpulseGrenadeMesh;
};

UCLASS()
class APBLGM_Base : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* MeshComp;
	UPROPERTY(EditAnywhere)
	UObject* ParticleComp;
	UPROPERTY(EditAnywhere)
	UObject* NiagaraComp;
	UPROPERTY(EditAnywhere)
	UObject* CollisionComp;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	float Velocity;
	UPROPERTY(EditAnywhere)
	float DeviationRange;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* TargetMarkable;
	UPROPERTY(EditAnywhere)
	APBPlayerState* PlayerState;
	UPROPERTY(EditAnywhere)
	float DetonatorRadius;
	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UClass> DamageType;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> InstigatorTexture;
	UPROPERTY(EditAnywhere)
	float DirectHitDamge;
	UPROPERTY(EditAnywhere)
	UObject* ExplosionSound;
	UPROPERTY(EditAnywhere)
	UObject* ExplosionEmitter;
};

UCLASS()
class APBLGM_SmallMissile : public APBLGM_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 MovementTrajectoryMode;
	UPROPERTY(EditAnywhere)
	float DelayTime;
	UPROPERTY(EditAnywhere)
	float InitVelocity;
	UPROPERTY(EditAnywhere)
	UObject* NS_OnBeginPlay;
	UPROPERTY(EditAnywhere)
	UObject* NS_OnDestroyed;
	UPROPERTY(EditAnywhere)
	UObject* Emitter_Reset;
	UPROPERTY(EditAnywhere)
	UObject* NS_BeamSpawned;
	UPROPERTY(EditAnywhere)
	UObject* NS_Spawnded;
};

UCLASS()
class APBLGM_TargetMissile : public APBLGM_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBLauncher_Delay : public APBLauncher
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBLauncher_Direct : public APBLauncher
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBLobbyBeaconClient : public ALobbyBeaconClient
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLobbyPlayerState* PBLobbyPlayerState;
	UPROPERTY(EditAnywhere)
	APBLobbyState* PBLobbyState;
};

UCLASS()
class APBLobbyBeaconHost : public ALobbyBeaconHost
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLobbyState* PBLobbyState;
};

UCLASS()
class APBLobbyBeaconListener : public AOnlineBeaconHost
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBLobbyPlayerState : public ALobbyBeaconPlayerState
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Level;
	UPROPERTY(EditAnywhere)
	int32 TeamID;
};

UCLASS()
class APBLobbyState : public ALobbyBeaconState
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBLobbyPlayerState*> RepPlayers;
	UPROPERTY(EditAnywhere)
	float LobbyTimeRemaining;
	UPROPERTY(EditAnywhere)
	bool bFastStage;
	UPROPERTY(EditAnywhere)
	float FastStartTime;
};

UCLASS()
class APBMapCalculateAvailableSpaceVolumes : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 HugeVolumeMaxNum;
	UPROPERTY(EditAnywhere)
	int32 BigVolumeMaxNum;
	UPROPERTY(EditAnywhere)
	int32 MediumVolumeMaxNum;
	UPROPERTY(EditAnywhere)
	int32 RandomSeed;
	UPROPERTY(EditAnywhere)
	int32 IterationMaxNum;
	UPROPERTY(EditAnywhere)
	int32 HugeVolumeRadius;
	UPROPERTY(EditAnywhere)
	int32 BigVolumeRadius;
	UPROPERTY(EditAnywhere)
	int32 MediumVolumeRadius;
	UPROPERTY(EditAnywhere)
	TArray<FBox> ObstaclesVolumeArray;
	UPROPERTY(EditAnywhere)
	TArray<USphereComponent*> SphereObstaclesArray;
	UPROPERTY(EditAnywhere)
	TArray<FVolumeNode> AvailableVolumeArray;
	UPROPERTY(EditAnywhere)
	TArray<FVolumeNodeIndex> VolumeNodeIndexArray;
};

UCLASS()
class APBMapRandomSpawnActor : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBAvailableVolumeDataAsset* AvailableVolumeDataAsset;
	UPROPERTY(EditAnywhere)
	int32 RandomSeed;
	UPROPERTY(EditAnywhere)
	float InnerRadius;
	UPROPERTY(EditAnywhere)
	bool bNeedCollision;
	UPROPERTY(EditAnywhere)
	bool bCastShadow;
	UPROPERTY(EditAnywhere)
	bool bIsDebug;
	UPROPERTY(EditAnywhere)
	bool bIsEditorSpawn;
	UPROPERTY(EditAnywhere)
	TArray<FVolumeNode> AssetVolumeNodeArray;
	UPROPERTY(EditAnywhere)
	TArray<FVolumeNodeIndex> AssetVolumeNodeIndexArray;
	UPROPERTY(EditAnywhere)
	int32 HugeVolumeRadius;
	UPROPERTY(EditAnywhere)
	int32 BigVolumeRadius;
	UPROPERTY(EditAnywhere)
	int32 MediumVolumeRadius;
};

UCLASS()
class APBMarker : public AActor
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native round34 (task-11) ----
	FVector LastLocation;   // native 0x264 (0x1826F10)
	FVector GetLastLocation() const;
	// ---- end PBRecomp native round34 (task-11) ----
	UPROPERTY(EditAnywhere)
	UObject* RootSceneComponent;
	UPROPERTY(EditAnywhere)
	UObject* FirstMesh;
	UPROPERTY(EditAnywhere)
	UObject* SecondMesh;
	UPROPERTY(EditAnywhere)
	TArray<FVector> AdjacentOffsets;
	UPROPERTY(EditAnywhere)
	float fCenterMoveThreshold;
	UPROPERTY(EditAnywhere)
	float fInZoneDistance;
	UPROPERTY(EditAnywhere)
	float fCenterMoveUnit;
};

UCLASS()
class APBMedicine : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	float DeferredDestroyTime;
	UPROPERTY(EditAnywhere)
	float Health;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> DamageType;
	UPROPERTY(EditAnywhere)
	float ScanDistance;
	UPROPERTY(EditAnywhere)
	float DelayScanTime;
	UPROPERTY(EditAnywhere)
	float ScanDuration;
	UPROPERTY(EditAnywhere)
	float MaxFlyDuration;
	UPROPERTY(EditAnywhere)
	float MaxSpeedDelay;
	UPROPERTY(EditAnywhere)
	float RecoverRate;
	UPROPERTY(EditAnywhere)
	float FixTime;
	UPROPERTY(EditAnywhere)
	float InterpSpeed;
	UPROPERTY(EditAnywhere)
	TArray<APBCharacter*> ScanCharacterArray;
};

UCLASS()
class APBMeleeWeapon : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* TransformComponent;
	UPROPERTY(EditAnywhere)
	UObject* Mesh1P;
	UPROPERTY(EditAnywhere)
	UObject* Mesh3P;
};

UCLASS()
class APBMine : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> DamageType;
	UPROPERTY(EditAnywhere)
	float ScanDistance;
	UPROPERTY(EditAnywhere)
	float MarkedDistance;
	UPROPERTY(EditAnywhere)
	float DelayStartScanTime;
	UPROPERTY(EditAnywhere)
	float DelayExplosionTime;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	TArray<APBPlayerState*> PassiveMarkArray;
};

UCLASS()
class APBMotionSensor : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
};

UCLASS()
class APBNormalRadarSignalVolume : public APBBasicBoundaryVolume
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBOverBoostModule : public APBMobilityModule
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* FFE_Activate;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Activating;
	UPROPERTY(EditAnywhere)
	UObject* FFE_Deactivate;
};

UCLASS()
class APBPawn_ShowRoom : public APawn
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* CameraSprintArm;
	UPROPERTY(EditAnywhere)
	UObject* Camera;
	UPROPERTY(EditAnywhere)
	float MaxPitch;
	UPROPERTY(EditAnywhere)
	float MinPitch;
	UPROPERTY(EditAnywhere)
	float PitchInputScale;
	UPROPERTY(EditAnywhere)
	float YawInputScale;
	UPROPERTY(EditAnywhere)
	UObject* TurnInterpCurve;
	UPROPERTY(EditAnywhere)
	float MoveInterpSpeed;
	UPROPERTY(EditAnywhere)
	APBDisplayActor* FocusDisplayActor;
	UPROPERTY(EditAnywhere)
	float CurrentFOV;
	UPROPERTY(EditAnywhere)
	float FOVInput;
	UPROPERTY(EditAnywhere)
	float DefaultFOV;
	UPROPERTY(EditAnywhere)
	float MaxFOV;
	UPROPERTY(EditAnywhere)
	float MinFOV;
	UPROPERTY(EditAnywhere)
	float ZoomInScale;
	UPROPERTY(EditAnywhere)
	float ZoomOutScale;
	UPROPERTY(EditAnywhere)
	float ZoomInterpSpeed;
};

UCLASS()
class APBPellet : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SceneComponent;
	UPROPERTY(EditAnywhere)
	UObject* NiagaraComp;
	UPROPERTY(EditAnywhere)
	UObject* ParticleComp;
	UPROPERTY(EditAnywhere)
	UDetonatorComponent* DetonatorComponent;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	APBRayProjectile* OwnerRayProjectile;
	UPROPERTY(EditAnywhere)
	APBImpactEffect* EffectActor;
	UPROPERTY(EditAnywhere)
	bool bSpawnedImpactEffect;
	UPROPERTY(EditAnywhere)
	TArray<FPBExplodedDamageSettlement> ExplodedDamageSettlementArray_Async;
	UPROPERTY(EditAnywhere)
	TArray<FPBHitDamageSettlement> HitDamageSettlementArray_Async;
	UPROPERTY(EditAnywhere)
	AActor* LastHitActor_Async;
	UPROPERTY(EditAnywhere)
	TArray<FName> ValidHitActorTags;
};

UCLASS()
class APBPlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerController* PBPCOwner;
	UPROPERTY(EditAnywhere)
	AActor* SavedActivatedCameraComponentOwner;
	UPROPERTY(EditAnywhere)
	UObject* SavedActivatedCameraComponent;
};

UCLASS()
class APBPlayerController : public APlayerController
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	UPBAimingComponent* GetAimingAssist();
	float GetCameraAccelerationDefault();
	float GetCameraAccelerationMax();
	float GetOnDeathBlendTime();
	// ---- end PBRecomp native getters (task-11 r32) ----
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	APBCharacter* GetPBCharacter() const;
	// F-stage round 12: restored from SDK header (generator omitted method; placeholder impl)
	void OnConfirm(bool bConfirm);
	// F-stage round 14: restored from SDK header (generator omitted method; placeholder impl)
	void SetNormalNavigationConfig();
	// F-stage round 20: restored from SDK header (generator omitted method; placeholder impl)
	void StartKillCamera(float DelayTime);
	// F-stage round 21: restored from SDK header + BP ubergraph (generator omitted; placeholder impl)
	TArray<FScriptDelegate> OnMatchEnd;
	class UPBUserWidget* GetOnDeathWidget();
	void SaveGameData();
	void UnBindGameInputComponetKey();
	// F-stage: restored from Dumper SDK (generator omitted multicast; SDK: OnClientInstigatedAnyDamage, approximated as TArray<FScriptDelegate>)
	TArray<FScriptDelegate> OnClientInstigatedAnyDamage;
	// F-stage: restored from Dumper SDK (generator omitted the field)
	UPROPERTY(EditAnywhere)
	FVector KillCamFocusLocation;
	// F-stage: restored from the BP bytecode (generator omitted the fields)
	UPROPERTY(EditAnywhere)
	FVector StartKillCamLocation;
	UPROPERTY(EditAnywhere)
	FVector StartTPCameraLocation;
	// native round25 (killcam): native-only fields in the SDK dump hole between KillCamFocusLocation
	// (0x6AC) and StartTPCameraLocation (0x6C8): bool @0x6B8 (kill camera started/fired) +
	// FTimerHandle @0x6C0. Names are guessed (not reflected); recompiled layout is not offset-matched.
	UPROPERTY(EditAnywhere)
	bool bKillCameraStarted;
	FTimerHandle KillCameraTimerHandle;
	// native round26 (onconfirm): native private (SDK Pad_7F0[0x120]): TArray<FConfirmInfo> at this+0x7F8
	// (data 0x7F8 / Num 0x800 / Max 0x804, stride 0x78). Evidence: FUN_1415B7250, FUN_1415BE8A0.
	// Name is a convention (SDK does not expose it). NOTE: no native producer was found for this queue
	// (only UPBLocalPlayer::ConfirmInfoQueue @0x2D8 has native writers: ShowConfirm/ShowConfirmPage).
	TArray<FConfirmInfo> ConfirmInfoQueue;
	// E-stage: restored from Dumper SDK (generator omitted field; SDK: TMulticastInlineDelegate<void(FName)> 0x760)
	TArray<FScriptDelegate> OnStateNameChange;
	UPROPERTY(EditAnywhere)
	UPBAimingComponent* PBAimingComponent;
	UPROPERTY(EditAnywhere)
	UPredictingAimingComponent* PredictingAimmingComponent;
	UPROPERTY(EditAnywhere)
	UCameraComponent* AllyCameraComponent;
	UPROPERTY(EditAnywhere)
	UPBBulletHoleDisplayingComponent* PBBulletHoleDisplayingComponent;
	UPROPERTY(EditAnywhere)
	APBHUD* MyPBHUD;
	UPROPERTY(EditAnywhere)
	APBCharacter* PBCharacter;
	UPROPERTY(EditAnywhere)
	APBPlayerState* PBPlayerState;
	UPROPERTY(EditAnywhere)
	APBPlayerCameraManager* PBPlayerCameraManager;
	UPROPERTY(EditAnywhere)
	UPBGameInstance* PBGameInstance;
	UPROPERTY(EditAnywhere)
	UPBGameplayEventManager* PBGameplayEventManager;
	UPROPERTY(EditAnywhere)
	bool bShowScoreboard;
	UPROPERTY(EditAnywhere)
	UObject* FFE_EnableVibration;
	UPROPERTY(EditAnywhere)
	APBTeamStartZone* ManuallyConfirmedStartSpotZone;
	UPROPERTY(EditAnywhere)
	AActor* LastRestartedStartSpot;
	UPROPERTY(EditAnywhere)
	AActor* KillCamFocusActor;
	UPROPERTY(EditAnywhere)
	float CameraVelocityMax;
	UPROPERTY(EditAnywhere)
	float CameraAccelerationMax;
	UPROPERTY(EditAnywhere)
	float CameraAccelerationDefault;
	UPROPERTY(EditAnywhere)
	float CameraFriction;
	UPROPERTY(EditAnywhere)
	float CameraFrictionCoefficient;
	UPROPERTY(EditAnywhere)
	float CameraFrictionCoefficientInEMP;
	UPROPERTY(EditAnywhere)
	float BodyReturnSpeed;
	UPROPERTY(EditAnywhere)
	bool bEnableCameraSwag;
	UPROPERTY(EditAnywhere)
	bool bApplyCameraFriction;
	UPROPERTY(EditAnywhere)
	TWeakObjectPtr<UPBUserWidget> OptionWidget;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBUserWidget> OnDeathWidgetClass;
	UPROPERTY(EditAnywhere)
	float OnDeathBlendTime;
	UPROPERTY(EditAnywhere)
	float OnDeathBlendExp;
	UPROPERTY(EditAnywhere)
	bool bShowDamageIndicator;
	UPROPERTY(EditAnywhere)
	float PredictionFudgeFactor;
	UPROPERTY(EditAnywhere)
	float MaxPredictionPing;
	UPROPERTY(EditAnywhere)
	float DesiredPredictionPing;
	UPROPERTY(EditAnywhere)
	bool bHasLoadedArchive;
	UPROPERTY(EditAnywhere)
	bool bHasLoadedCharacterAvailableInventorys;
	UPROPERTY(EditAnywhere)
	float LoadedArchiveTimeOutTime;
	UPROPERTY(EditAnywhere)
	UPBInteractionManager* InteractionManager;
	UPROPERTY(EditAnywhere)
	float InteractionCheckRadius;
	UPROPERTY(EditAnywhere)
	float InteractionCheckDistance;
	// ---- PBRecomp native round43 QuickRespawn face (match-study P0-4/P0-5) ----
	// native-only state (dumper schema hole): enabled bit @0x690 (bit0) + engine timer handle @0x680
	// (EnableQuickRespawn 0x15ACDD0 / GetEnableQuickRespawnPercent 0x15AFD80 / GetEnableQuickRespawnRemainTime
	// 0x15AFE30 evidence). Names are port conventions (not reflected).
	UPROPERTY(EditAnywhere)
	bool bQuickRespawnEnabled;
	UPROPERTY(EditAnywhere)
	float QuickRespawnTotalTime;
	UPROPERTY(EditAnywhere)
	float QuickRespawnArmTime;
	FTimerHandle QuickRespawnTimerHandle;
	bool AllowQuickRespawn();
	void EnableQuickRespawn();
	void DisableQuickRespawn();
	bool IsQuickRespawnEnable() const;
	float GetEnableQuickRespawnPercent() const;
	float GetEnableQuickRespawnRemainTime() const;
	void ServerQuickRespawn();
	void ClientRestartAtStartSpot(class APBTeamStart* StartSpot);
	// ---- end PBRecomp native round43 QuickRespawn face ----
};

UCLASS()
class APBPlayerController_Menu : public APlayerController
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBPlayerController_ShowRoom : public APlayerController
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBShowRoomCameraActor> CameraActorClass;
	UPROPERTY(EditAnywhere)
	APBShowRoomCameraActor* ShowRoomCameraActor;
	UPROPERTY(EditAnywhere)
	APBDisplayActor* CurrentLookAtActor;
};

UCLASS()
class APBPlayerState : public APlayerState
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	int32 GetAssist();
	int32 GetDeaths();
	int32 GetKills();
	APBPlayerState* GetLastKiller();
	// ---- end PBRecomp native getters (task-11 r32) ----
	// native 0x16728C0: `cmp byte[rcx+0x3d0], dl; sete al; ret` -> LastUpdatedPlayerLifeStatus@0x3d0 == InStatus.
	bool IsInPlayerLifeStatus(EPBPlayerLifeStatus InStatus) const;
	// E-stage: restored from Dumper SDK (the generator omitted this field)
	UPROPERTY(EditAnywhere)
	FName PossessedCharacterId;
	UPROPERTY(EditAnywhere)
	UPBGameplayEventManager* PBGameplayEventManager;
	UPROPERTY(EditAnywhere)
	int32 MyCampID;
	UPROPERTY(EditAnywhere)
	int32 NumKills;
	UPROPERTY(EditAnywhere)
	int32 NumAssists;
	UPROPERTY(EditAnywhere)
	int32 NumDeaths;
	UPROPERTY(EditAnywhere)
	TMap<APBPlayerState*, FPBAttackAssistInfo> EnemyAttackAssistMap;
	UPROPERTY(EditAnywhere)
	EPBPlayerLifeStatus LastUpdatedPlayerLifeStatus;
	UPROPERTY(EditAnywhere)
	int32 Level;
	UPROPERTY(EditAnywhere)
	TMap<FName, int64> RoleScoreMap;
	UPROPERTY(EditAnywhere)
	TMap<APBPlayerState*, FHitTag> AttackerMap;
	UPROPERTY(EditAnywhere)
	int32 NumBulletsFired;
	UPROPERTY(EditAnywhere)
	int32 NumRocketsFired;
	UPROPERTY(EditAnywhere)
	APBPlayerState* LastKiller;
	UPROPERTY(EditAnywhere)
	TArray<APBTeamStart*> LastSpawnPointArray;
	UPROPERTY(EditAnywhere)
	UObject* BestWeaponTRT2D;
	UPROPERTY(EditAnywhere)
	TArray<FBestWeaponInfo> StatWeaponKillArray;
	UPROPERTY(EditAnywhere)
	bool IsVisitor;
	UPROPERTY(EditAnywhere)
	bool bHasEverPlayAsCharacterInMatch;
	UPROPERTY(EditAnywhere)
	EPBRole PBRole;
	UPROPERTY(EditAnywhere)
	uint8 PlayerIndex;
	UPROPERTY(EditAnywhere)
	int32 PlayingGameTime;
	UPROPERTY(EditAnywhere)
	TMap<FName, int32> MatchCharacterScoreMap;
	UPROPERTY(EditAnywhere)
	bool bRecordRoleUsageTime;
	UPROPERTY(EditAnywhere)
	TArray<FPBAIEnemyInfo> SensedEnemies;
	UPROPERTY(EditAnywhere)
	TArray<FPBAIEnemyInfo> DetectedEnemies;

	// ---- bp-a (task-9): GameMode BP cluster dependencies (SDK decls) ----
	int32 GetCampID() const;
	bool IsTheLastAliveOfTheTeam() const;


	// ---- bp-a (task-9) r5: Conquest/Hardcore GameState surface (SDK 20856) ----
	bool IsRoundWinner() const;
};

UCLASS()
class APBProcPlane : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* MeshForCopy;
	UPROPERTY(EditAnywhere)
	UObject* FractureFX;
	UPROPERTY(EditAnywhere)
	UObject* FractureNiagaraFX;
	UPROPERTY(EditAnywhere)
	UObject* ProcMesh;
	UPROPERTY(EditAnywhere)
	float MaxHealth;
	UPROPERTY(EditAnywhere)
	bool NoVertexColorMode;
	UPROPERTY(EditAnywhere)
	bool bNeedUpdateCollision;
	UPROPERTY(EditAnywhere)
	bool bNeedDisapear;
	UPROPERTY(EditAnywhere)
	TMap<FColor, float> ColorHealth;
	UPROPERTY(EditAnywhere)
	TMap<int32, float> HitedFaceAndHealthArray;
	UPROPERTY(EditAnywhere)
	TMap<int32, FVertexColorFaceMap> PreMap;
	UPROPERTY(EditAnywhere)
	TArray<FColor> RemovedColorArray;
	UPROPERTY(EditAnywhere)
	TArray<int32> RemovedFaceIndexArray;
};

UCLASS()
class APBProps : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* PropsMesh;
	UPROPERTY(EditAnywhere)
	TArray<USceneComponent*> ChildComponentArray;
};

UCLASS()
class APBProximityFuseGrenade : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* PFGMesh;
	UPROPERTY(EditAnywhere)
	UDetonatorComponent* Detonator;
};

UCLASS()
class APBRadar : public APBAttachables
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* Mesh;
	UPROPERTY(EditAnywhere)
	TArray<UPBHeatComponent*> RadarScanThreatResult;
	UPROPERTY(EditAnywhere)
	TArray<UPBHeatComponent*> PendingAdd;
	UPROPERTY(EditAnywhere)
	TArray<UPBHeatComponent*> PendingRemove;
	UPROPERTY(EditAnywhere)
	TMap<UPhysicalMaterial*, float> TraceThickness;
	UPROPERTY(EditAnywhere)
	TMap<EPBHeatComponentType, FPBHeatThreshold> Threshold;
	UPROPERTY(EditAnywhere)
	UObject* HeatDistanceDecayCurve;
	UPROPERTY(EditAnywhere)
	TArray<UPBHeatComponent*> PendingScanWeaponThreats;
	UPROPERTY(EditAnywhere)
	TMap<UPBHeatComponent*, UAudioComponent*> ThreatSoundMap;
	UPROPERTY(EditAnywhere)
	TArray<UPBHeatComponent*> PendingScanWeaponThreats_Async;
	UPROPERTY(EditAnywhere)
	TArray<UPBHeatComponent*> MobilityHeatComponentArray_Async;
};

UCLASS()
class APBRayProjectile : public APBProjectileBase
{
	GENERATED_BODY()
public:


	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	FTransform MuzzleWorldTransform;   // native 0x260 (3x movups 0x260/0x270/0x280, 0x185A150; schema missing -> method-derived port name)
	FTransform GetMuzzleWorldTransform() const;
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	UPROPERTY(EditAnywhere)
	float AimTraceLength;
	UPROPERTY(EditAnywhere)
	UObject* AudioCmp;
	UPROPERTY(EditAnywhere)
	TMap<AActor*, FPBHitDamageSum> HitDamageSettlementSumMap_Async;
	UPROPERTY(EditAnywhere)
	TArray<FPBHitDamageData> HitDamageDataArray_Async;
	UPROPERTY(EditAnywhere)
	TArray<FPBExplodedDamageData> ExplodedDamageDataArray_Async;
	UPROPERTY(EditAnywhere)
	AActor* PlayerState;
	UPROPERTY(EditAnywhere)
	TArray<APBPellet*> PBPelletArray;
};

UCLASS()
class APBSensor : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> DamageType;
	UPROPERTY(EditAnywhere)
	float HitDamage;
	UPROPERTY(EditAnywhere)
	float ScanDistance;
	UPROPERTY(EditAnywhere)
	float DelayStartScanTime;
	UPROPERTY(EditAnywhere)
	float MarkedDistance;
	UPROPERTY(EditAnywhere)
	float LifeTime;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> PeopleMarkedArray;
	UPROPERTY(EditAnywhere)
	TArray<APBPlayerState*> PassiveMarkArray;
};

UCLASS()
class APBShieldHover : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float CurrentHealth;
};

UCLASS()
class APBShowRoomCameraActor : public ACameraActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* CameraFocusPoint;
	UPROPERTY(EditAnywhere)
	UObject* SpringArmComponent;
	UPROPERTY(EditAnywhere)
	bool bMoveWhenScaling;
	UPROPERTY(EditAnywhere)
	bool bIsRotating;
	UPROPERTY(EditAnywhere)
	bool bIsScaling;
	UPROPERTY(EditAnywhere)
	float CurrentFOV;
	UPROPERTY(EditAnywhere)
	float DefaultFOV;
	UPROPERTY(EditAnywhere)
	float RotateInputScale;
	UPROPERTY(EditAnywhere)
	float ScaleInputScale;
	UPROPERTY(EditAnywhere)
	float RotateInterpSpeed;
	UPROPERTY(EditAnywhere)
	float MoveInterpSpeed;
	UPROPERTY(EditAnywhere)
	float ScaleInterpSpeed;
	UPROPERTY(EditAnywhere)
	float MinFOV;
	UPROPERTY(EditAnywhere)
	float MaxFOV;
};

UCLASS()
class APBSimpleAnimProps : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* RotatingDirectionArrowComp;
	UPROPERTY(EditAnywhere)
	float AngularSpeed;
	UPROPERTY(EditAnywhere)
	float ComponentTickInterval;
};

UCLASS()
class APBSimplePhysicsProp : public AStaticMeshActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* AngularVelocityArrowComp;
	UPROPERTY(EditAnywhere)
	UObject* LinearVelocityArrowComp;
	UPROPERTY(EditAnywhere)
	UObject* DestructionParticle;
	UPROPERTY(EditAnywhere)
	float Radius;
	UPROPERTY(EditAnywhere)
	float MinAngularVelocity;
	UPROPERTY(EditAnywhere)
	float MaxAngularVelocity;
	UPROPERTY(EditAnywhere)
	float MinLinearVelocity;
	UPROPERTY(EditAnywhere)
	float MaxLinearVelocity;
	UPROPERTY(EditAnywhere)
	float ComponentTickInterval;
};

UCLASS()
class APBSmokeGrenade : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SmokeGrenadeMesh;
};

UCLASS()
class APBSmokeLineEffect : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* QuadRoot;
	UPROPERTY(EditAnywhere)
	float DisappearTime;
};

UCLASS()
class APBSmokeObscuringVolume : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* VolumeMesh;
	UPROPERTY(EditAnywhere)
	UObject* ParticleComp;
	UPROPERTY(EditAnywhere)
	float Radius;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> InVolumeMarkables;
};

UCLASS()
class APBSnapshotGrenade : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponent;
};

UCLASS()
class APBSoundTester : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* TestSound;
};

UCLASS()
class APBSpectatorPawn : public ASpectatorPawn
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SpectatingCameraComponent;
	UPROPERTY(EditAnywhere)
	float RotationInterpSpeed;
	UPROPERTY(EditAnywhere)
	float LocationInterpSpeed;
	UPROPERTY(EditAnywhere)
	float SpectatingDistanceMin;
	UPROPERTY(EditAnywhere)
	float SpectatingDistanceMax;
	UPROPERTY(EditAnywhere)
	float NormalFOV;
	UPROPERTY(EditAnywhere)
	float FOVDecrementAmount;
	UPROPERTY(EditAnywhere)
	float MinFOV;
	UPROPERTY(EditAnywhere)
	float VictimViewDuration;
	UPROPERTY(EditAnywhere)
	float SpectatingHalfAngle;
};

UCLASS()
class APBSpectatorPawn_Elimination : public ASpectatorPawn
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SpectatingCameraComponent;
};

UCLASS()
class APBSupplyPoint : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SupplyPointStaticMeshComponent;
	UPROPERTY(EditAnywhere)
	float InteractDistance;
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<UPBInteractionConfig>> InteractionConfigClassArray;
};

UCLASS()
class APBSurviveVolume : public APBBasicBoundaryVolume
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> OutOfWorldDmgType;
	UPROPERTY(EditAnywhere)
	float OutOfWorldSurviveTime;
};

UCLASS()
class APBTankBase : public APBInteractibleObjectBase
{
	GENERATED_BODY()
public:


	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	FTransform InitialTransform;   // native 0x310 (3x movups 0x310/0x320/0x330, 0x18778B0)
	FTransform GetInitialTransform() const;
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	UPROPERTY(EditAnywhere)
	UObject* MainComponent;
	UPROPERTY(EditAnywhere)
	float CurrentHeath;
	UPROPERTY(EditAnywhere)
	bool bIsExplode;
	UPROPERTY(EditAnywhere)
	float MaxHeath;
	UPROPERTY(EditAnywhere)
	float RecoverDuration;
	UPROPERTY(EditAnywhere)
	bool bMovable;
	UPROPERTY(EditAnywhere)
	float MaxSpeed;
	UPROPERTY(EditAnywhere)
	bool bExplosible;
	UPROPERTY(EditAnywhere)
	bool bIsCarriable;
	UPROPERTY(EditAnywhere)
	UPBCarriedComponent* CarriedComponent;
	UPROPERTY(EditAnywhere)
	float TankTossingSpeed;
};

UCLASS()
class APBTargetActor : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bHaveHeat;
	UPROPERTY(EditAnywhere)
	bool bTargetDown;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* TargetMarkable;
	UPROPERTY(EditAnywhere)
	UPBHeatComponent* TargetHeat;
};

UCLASS()
class APBTeamStart : public APlayerStart
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* Spline;
	UPROPERTY(EditAnywhere)
	UObject* VelocityCurve;
	UPROPERTY(EditAnywhere)
	float DefaultVelocity;
	UPROPERTY(EditAnywhere)
	int32 InitialOwningCampID;
	UPROPERTY(EditAnywhere)
	float CooldownTimeOfRespawn;
	UPROPERTY(EditAnywhere)
	AActor* Claimer;
	UPROPERTY(EditAnywhere)
	float Radius;
	UPROPERTY(EditAnywhere)
	float PBCapsuleHalfHeight;
	UPROPERTY(EditAnywhere)
	float PBCapsuleRadius;
	UPROPERTY(EditAnywhere)
	float ZoneGroupRadius;
};

UCLASS()
class APBTeamStartZone : public AVolume
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 CurrentOwningCampID;
	UPROPERTY(EditAnywhere)
	TArray<int32> RiskLevelsForEachCamp;
	UPROPERTY(EditAnywhere)
	bool bDynamicRespawn;
	UPROPERTY(EditAnywhere)
	int32 InitialOwningCampID;
	UPROPERTY(EditAnywhere)
	TArray<int32> InitialCampPreferenceLevel;
	UPROPERTY(EditAnywhere)
	TArray<APBActivitiesCollectionVolume*> BoundVolumes;
	UPROPERTY(EditAnywhere)
	TArray<APBTeamStart*> PBTeamStartArray;
};

UCLASS()
class APBTeamStart_KOH : public APBTeamStart
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<uint8> CapturableZoneID;
};

UCLASS()
class APBTrapGrenade : public APBProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* TrapGrenadeMesh;
	UPROPERTY(EditAnywhere)
	UObject* TrigerSphere;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* MarkableComponen;
};

UCLASS()
class APBVehicle : public AActor
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	APBCharacter* GetCharacter();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	UObject* VehicleRootComponent;
	UPROPERTY(EditAnywhere)
	UPBEnergyComponent* DefenseEnergyComponent;
	UPROPERTY(EditAnywhere)
	UPBHeatComponent* DefenseHeatComponent;
	UPROPERTY(EditAnywhere)
	UObject* StaticMesh;
	UPROPERTY(EditAnywhere)
	UPBEnergySupplyComponent* EnergySupplyComponent;
	UPROPERTY(EditAnywhere)
	UPBHeatComponent* MobilityHeatComponent;
	UPROPERTY(EditAnywhere)
	UPBArmorManagerComponent* CachedArmorMgr;
	UPROPERTY(EditAnywhere)
	TArray<UActorComponent*> NiagaraComponents;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBExplosionEffect> ExplosionTemplate;
	UPROPERTY(EditAnywhere)
	UObject* ImpulseCurve;
	UPROPERTY(EditAnywhere)
	AActor* OwningPawn;
	UPROPERTY(EditAnywhere)
	APBCharacter* OwningCharacter;
	UPROPERTY(EditAnywhere)
	int32 TeamID;
	UPROPERTY(EditAnywhere)
	APBRadar* TopPassiveSlotItem;
	UPROPERTY(EditAnywhere)
	APBLauncher* LeftLauncher;
	UPROPERTY(EditAnywhere)
	APBLauncher* RightLauncher;
};

UCLASS()
class APBVirtualJetZone : public APBInteractibleObjectBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBWeapon : public AActor
{
	GENERATED_BODY()
public:


	// ---- PBRecomp native round34 (task-11) ----
	FVector AimToAlignSocketOffset;   // native 0x3b8 (0x18874F0)
	FVector GetAimToAlignSocketOffset() const;
	// ---- end PBRecomp native round34 (task-11) ----
	// ---- PBRecomp native getters (task-11 r32) ----
	UPBWeaponSkeletalMeshComponent* GetMesh1P();
	UObject* GetMesh3P();
	// ---- end PBRecomp native getters (task-11 r32) ----
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	UPBWeaponPartManager* GetWeaponPartMgr() const;
	UPROPERTY(EditAnywhere)
	UObject* OverheatAudio;
	UPROPERTY(EditAnywhere)
	APBCharacter* MyPBCharacter;
	UPROPERTY(EditAnywhere)
	UObject* TransformComponent;
	UPROPERTY(EditAnywhere)
	UObject* Mesh3P;
	UPROPERTY(EditAnywhere)
	UPBWeaponSkeletalMeshComponent* Mesh1P;
	UPROPERTY(EditAnywhere)
	UPBHeatComponent* HeatComponent;
	UPROPERTY(EditAnywhere)
	UObject* FireAC;
	UPROPERTY(EditAnywhere)
	UObject* FireAmbientAC;
	UPROPERTY(EditAnywhere)
	UObject* MeleeAC;
	UPROPERTY(EditAnywhere)
	UObject* EmptyClipAC;
	UPROPERTY(EditAnywhere)
	UObject* MuzzlePSC;
	UPROPERTY(EditAnywhere)
	UObject* MuzzlePSCSecondary;
	UPROPERTY(EditAnywhere)
	int32 CurrentAmmo;
	UPROPERTY(EditAnywhere)
	int32 CurrentAmmoInClip;
	UPROPERTY(EditAnywhere)
	UPBRecoilComponent* RecoilComponent;
	UPROPERTY(EditAnywhere)
	TMap<EPBWeaponState, FWeaponState> WeaponStatesMap;
	UPROPERTY(EditAnywhere)
	EPBWeaponState CurrentState;
	UPROPERTY(EditAnywhere)
	UObject* SmallRenderTarget;
	UPROPERTY(EditAnywhere)
	AActor* TopOwner;
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<UPBInteractionConfig>> InteractionConfigClassArray;
	// native round8: float read by APBCharacter::GetAimingRatio (native 0x1562D50 reads float [weapon+0x15d0])
	// 0x15d0 not present in our generated APBWeapon skeleton -> added as AimingRatio.
	UPROPERTY(EditAnywhere)
	float AimingRatio;

	// native round11: field read by APBWeapon::GetWeaponPartMgr (native 0x1887B20: mov rax,[rcx+0x1630])
	// 0x1630 not present in our generated APBWeapon skeleton -> added as WeaponPartMgr (name from getter).
	UPROPERTY(EditAnywhere)
	UPBWeaponPartManager* WeaponPartMgr;


	// ---- bp-a (task-9): GameMode BP cluster dependencies (SDK decls) ----
	int32 GetCurrentAmmo() const;
	void SetCurrentAmmo(int32 Ammo);
	// ---- PBRecomp native round44 reload face (match-study P1-1) ----
	bool GetReloadSkippable() const;   // native 0x15F2B60 (32B exact): WeaponStatesMap[Reloading] entry bit @+0x71
	void OnReloadFinished();           // native 0x1603EC0 (40B): parent dispatch (record) + EmptyReload(10) clears loop flag @0x9E bit0
	uint8 bReloadLoopActive;           // round44 port convention: native byte @0x9E bit0 (name unrecoverable)
	// BOUNDARY: GetWarningAmmo/GetCriticalWarningAmmo thunks are ICF-merged with GetCurrentAmmo's
	// body (0x15EFEF0 serves all three) -- per-symbol attribution unreliable, not ported this round.
	// GetWeaponSlotPartMap 0x884DC0 is an FScriptArray Reset helper (callee misattribution, README).
	// ---- end PBRecomp native round44 reload face ----

};

UCLASS()
class APBWeaponCapture : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBWeapon*> WeaponArray;
	UPROPERTY(EditAnywhere)
	TArray<FWeaponCaptureTask> PendingCaptureTaskArray;
	UPROPERTY(EditAnywhere)
	bool bIsProcessingTask;
	UPROPERTY(EditAnywhere)
	int32 StepIndex;
};

UCLASS()
class APBWeaponPart : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* MeshComponent;
};

UCLASS()
class APBWeapon_Instant : public APBWeapon
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool DebugDrawEnable;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBImpactEffect> ImpactTemplate;
	UPROPERTY(EditAnywhere)
	UObject* TrailFX;
};

UCLASS()
class APBWeapon_Projectile : public APBWeapon
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool DebugDrawEnable;
};

UCLASS()
class APBWeapon_RayProjectile : public APBWeapon
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBRayProjectileConfigRow_Replace> RayProjectileConfigArray;
	UPROPERTY(EditAnywhere)
	TArray<int32> ProjectileSequence;
};

UCLASS()
class APBWeapon_Shotgun : public APBWeapon_Projectile
{
	GENERATED_BODY()
public:
};

UCLASS()
class APBWorldManager : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float ServerElapsedTime;
	UPROPERTY(EditAnywhere)
	TArray<AActor*> ProcPlanePool;
};

UCLASS()
class APBWorldTimer : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float ServerElapsedTime;
	UPROPERTY(EditAnywhere)
	bool bStopTime;
};

UCLASS()
class UAsyncTaskAttributeChanged : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* ASC;
};

UCLASS()
class UAsyncTaskGameplayTagAddedRemoved : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* ASC;
};

UCLASS()
class UBlueprintFunctions : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	static bool GetScreenPositionFromWorldLocation(class UObject* WorldContextObject, const FVector& WorldLocation, FVector2D& ScreenPosition);
	static void SetLayerVisibility(const UObject* WorldContextObject, class APlayerController* Player, EWidgetContainerType Type, ESlateVisibility InVisibility);
};

UCLASS()
class UDetonatorComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float SensorRadius;
	UPROPERTY(EditAnywhere)
	EProjectileTypes ProjectileTypes;
	UPROPERTY(EditAnywhere)
	AActor* AttachedExplosive;
	UPROPERTY(EditAnywhere)
	AActor* OwnerPlayerState;
	UPROPERTY(EditAnywhere)
	TMap<AActor*, bool> InRangeCharacterSideMap;
};

UCLASS()
class UPBAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBUserWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	// E-stage: restored from Dumper SDK (generator omitted methods). Placeholder impl in PBRecompUserWidgetExt.cpp.
	void PBAddWidgetToViewport(EWidgetContainerType ContainerType, int32 ZOrder);
};

UCLASS()
class UPBActionTeamWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCamp ActionCamp;
};

UCLASS()
class UPBActivityCenterPageWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FString> News;
	UPROPERTY(EditAnywhere)
	TArray<FString> Events;
};

UCLASS()
class UPBActivityContentWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBActivityManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FString, FPBActivity> ActivityMap;
	UPROPERTY(EditAnywhere)
	TMap<FString, FPBActivityQuest> ActivityQuestMap;
	UPROPERTY(EditAnywhere)
	int32 RemainingRefreshCount;
	UPROPERTY(EditAnywhere)
	bool bCanRefreshDailyActivity;
};

UCLASS()
class UPBCommonActivatableWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBActivityPopupPageWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBDailyLoginActivityPageWidget> DailyLoginActivityPageClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBCumulativeLoginActivityPageWidget> CumulativeLoginActivityPageClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBLimitedTimeLoginActivityPageWidget> LimitedTimeLoginActivityPageClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBNotificationPageWidget> NotificationPageClass;
	UPROPERTY(EditAnywhere)
	bool bCheckUpdated;
};

UCLASS()
class UPBActorPoolManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBAdvancedScrollBox : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float ControllerScrollSpeedScale;
	UPROPERTY(EditAnywhere)
	float ControllerDeathZone;
};

UCLASS()
class UPBAdvancedSwitcher : public UCommonActivatableWidgetSwitcher
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBAdvancedSwitcherTabBar> TabBarClass;
	UPROPERTY(EditAnywhere)
	UPBAdvancedSwitcherTabBar* TabBar;
	UPROPERTY(EditAnywhere)
	TArray<FText> CategoryTexts;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBAdvancedSwitcherTab> CategoryClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBInputTips> InputTipsClass;
	UPROPERTY(EditAnywhere)
	TArray<UPBAdvancedSwitcherTab*> Tabs;
};

UCLASS()
class UPBAdvancedSwitcherSlot : public UWidgetSwitcherSlot
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBAdvancedSwitcherTab : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bSelecting;
};

UCLASS()
class UPBAdvancedSwitcherTabBar : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* PanelWidget_TabBar;
	UPROPERTY(EditAnywhere)
	UObject* Border_LeftNavigation;
	UPROPERTY(EditAnywhere)
	UObject* Border_RightNavigation;
};

UCLASS()
class UPBAimingComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* DistanceWeightCurve;
	UPROPERTY(EditAnywhere)
	UObject* ScreenDistanceWeightCurve;
	UPROPERTY(EditAnywhere)
	UObject* DragVelocityDistanceFloatCurve;
	UPROPERTY(EditAnywhere)
	float MaximumTrackingRadiusTolerance;
	UPROPERTY(EditAnywhere)
	float DefaultScreenDistanceWeight;
	UPROPERTY(EditAnywhere)
	float DefaultDistanceWeight;
	UPROPERTY(EditAnywhere)
	uint8 bDrawDebug;
	UPROPERTY(EditAnywhere)
	APBPlayerState* OwnerPlayerState;
	UPROPERTY(EditAnywhere)
	APBPlayerController* OwnerController;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> PendingCheckArray_Async;
	UPROPERTY(EditAnywhere)
	TArray<AActor*> PendingCheckOwnerArray_Async;
	UPROPERTY(EditAnywhere)
	TArray<AActor*> PendingCheckOwnerArrayWithoutTarget_Async;
};

UCLASS()
class UPBAllPlayerSettleWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCareerManager* PBCareerManager;
};

UCLASS()
class UPBAnimInstance_BackPcak_Jet : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float ZMovement;
	UPROPERTY(EditAnywhere)
	float YMovement;
	UPROPERTY(EditAnywhere)
	float FBMovement;
};

UCLASS()
class UPBAnimInstance_MachArm : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLauncher* OwningLauncher;
};

UCLASS()
class UPBAnimNotify_PlaySound : public UAnimNotify_PlaySound
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* Sound3P;
};

UCLASS()
class UPBAreaPointWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSkinBase : public UDataAsset
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCharacterSkinBase : public UPBSkinBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBArmBadgeSkin : public UPBCharacterSkinBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBSkinMaterialDetailV1> SlotAndMaterialInfoMap;
};

UCLASS()
class UPBCustomMeshAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBMeshAsset* MeshAsset;
	UPROPERTY(EditAnywhere)
	TMap<FName, UPBCustomMaterialAsset*> SlotAndCustomMaterialAssetMap;
	UPROPERTY(EditAnywhere)
	UPBCustomMaterialAsset* CustomMaterialAssetForAllSlot;
	UPROPERTY(EditAnywhere)
	bool bShouldApplyToAllSlot;
};

UCLASS()
class UPBArmBadgeSkinV2 : public UPBCustomMeshAsset
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBArmorComponent : public UStaticMeshComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBArmorManagerComponent : public USceneComponent
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	EPBArmorState GetCurrentState();
	float GetHealth();
	float GetHealthPercent();
	bool IsNormal();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	AActor* OwnerPawn;
	UPROPERTY(EditAnywhere)
	EPBArmorState CurrentState;
	UPROPERTY(EditAnywhere)
	float Health;
	UPROPERTY(EditAnywhere)
	UObject* BeHitSound;
	UPROPERTY(EditAnywhere)
	float MaxHealth;
	UPROPERTY(EditAnywhere)
	float RecoverHealthPreSecond;
	UPROPERTY(EditAnywhere)
	float RecoverHealthPreSecondWhenReboot;
	UPROPERTY(EditAnywhere)
	float RecoverHealthPauseTime;
	UPROPERTY(EditAnywhere)
	float EndRebootHealthVolume;
	UPROPERTY(EditAnywhere)
	EPBArmorBreakMode BreakMode;
	// ---- PBRecomp native round43 armor BeDisabledInfo (match-study P0-2) ----
	// schema UPBArmorManagerComponent: BeDisabledInfo FPBBeDisabledInfo @0x1F8 (48B, Net+RepNotify),
	// OnBeHit TMulticastInlineDelegate<void(float,FDamageEvent&,APawn*,AActor*)> @0x248.
	// OnRep_BeDisabledInfo native 0x15BAA30 (25B): gate on struct byte @+0x28 then fire a virtual
	// (vtable+0x568) with (DamageTaken, &DamageEvent, Resolve(PawnInstigator), Resolve(DamageCauser)) --
	// exactly the OnBeHit delegate signature.
	UPROPERTY(EditAnywhere)
	FPBBeDisabledInfo BeDisabledInfo;
	// SDK: TMulticastInlineDelegate (16B true layout) -- TArray<FScriptDelegate> unified approximation
	// (round43 layout rule, matches PBGenerated.h delegate convention; FScriptDelegate is not a
	// reflected struct, so no UPROPERTY -- same as APBPlayerController.OnMatchEnd)
	TArray<FScriptDelegate> OnBeHit;
	void OnRep_BeDisabledInfo();
	virtual void DispatchBeDisabled(float DamageTaken, const FDamageEvent& DamageEvent, class APawn* PawnInstigator, class AActor* DamageCauser);
	// ---- end PBRecomp native round43 armor BeDisabledInfo ----
};

UCLASS()
class UPBArmoryDefaultConfig : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> OwnedItems;
};

UCLASS()
class UPBArmoryManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBArmoryDefaultConfig* DefaultConfig;
};

UCLASS()
class UPBArmoryProductWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBProductPaymentMethod> PaymentMethodArray;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> ProductTexture;
	UPROPERTY(EditAnywhere)
	EPBItemGradeType ProductGrade;
	UPROPERTY(EditAnywhere)
	EPBItemType ProductType;
};

UCLASS()
class UPBArtBookWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsShowUI;
};

UCLASS()
class UPBAssetManager : public UAssetManager
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBAssignmentWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsPartyMember;
	UPROPERTY(EditAnywhere)
	UPBPlaylistItemWidget* FocusedWidget;
	UPROPERTY(EditAnywhere)
	EPBPlayListType PlayListType;
};

UCLASS()
class UPBAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBAuthManager : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 MaxReloginTimes;
	UPROPERTY(EditAnywhere)
	int32 MaxReconnectTimes;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBLoginWidget> LoginClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBLoginGateWidget> LoginGateClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBRealNameVerifyWidget> RealNameVerifyClass;
	// ---- bp-a r42 online-stack port: login/account flow driver ----
	UPROPERTY(Transient)
	bool bPBLoggedIn = false;
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineLogin();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	void PBOnlineLogout();
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	FString PBOnlineServerURL() const;
};

UCLASS()
class UPBAvailableVolumeDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 HugeVolumeRadius;
	UPROPERTY(EditAnywhere)
	int32 BigVolumeRadius;
	UPROPERTY(EditAnywhere)
	int32 MediumVolumeRadius;
	UPROPERTY(EditAnywhere)
	TArray<FVolumeNode> AssetVolumeNodeArray;
	UPROPERTY(EditAnywhere)
	TArray<FVolumeNodeIndex> AssetVolumeNodeIndexArray;
};

UCLASS()
class UPBBTService_Base : public UBTService
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBAIController* AIOwner;
};

UCLASS()
class UPBBTService_AimAtTarget : public UPBBTService_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float NearlyAimedAngle;
	UPROPERTY(EditAnywhere)
	bool bNeedCalculateLeadValue;
};

UCLASS()
class UPBBTService_ChoosePartToAttack : public UPBBTService_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bNeedDrawDebugLine;
	UPROPERTY(EditAnywhere)
	float DebugLineDuration;
};

UCLASS()
class UPBBTService_CopyValue : public UPBBTService_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBBTService_DetectEnemy : public UPBBTService_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBAIDetectEnemyFilter> DetectFilters;
};

UCLASS()
class UPBBTService_KeepAlert : public UPBBTService_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float LookAroundAngle;
	UPROPERTY(EditAnywhere)
	float LookAroundWaitSeconds;
	UPROPERTY(EditAnywhere)
	float StartLookingAroundDelay;
	UPROPERTY(EditAnywhere)
	int32 LookAroundTimes;
	UPROPERTY(EditAnywhere)
	EPBBTService_LookingSide PriorityLookSide;
};

UCLASS()
class UPBBTService_Move : public UPBBTService_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bNeedSmoothPath;
	UPROPERTY(EditAnywhere)
	int32 PathPointsThresholdToApplySmoothPath;
	UPROPERTY(EditAnywhere)
	float AcceptanceRadius;
};

UCLASS()
class UPBBTTask_3DPathFinding : public UBTTask_BlueprintBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBBTTask_Base : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBAIController* AIOwner;
};

UCLASS()
class UPBBTTask_ClearFocus : public UPBBTTask_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBBTTask_ClearValue : public UPBBTTask_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBBTTask_CopyValue : public UPBBTTask_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBBTTask_MoveToWaypoint : public UPBBTTask_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bUseTeamIdAsAFilterTag;
	UPROPERTY(EditAnywhere)
	TArray<FName> FilterTags;
	UPROPERTY(EditAnywhere)
	float ReachAcceptantRadius;
	UPROPERTY(EditAnywhere)
	UObject* WaypointManager;
	UPROPERTY(EditAnywhere)
	AActor* CurrentWaypoint;
};

UCLASS()
class UPBBTTask_QueryWaypointNumber : public UPBBTTask_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> FilterTags;
};

UCLASS()
class UPBBTTask_ReloadWeapon : public UPBBTTask_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBBTTask_StopMoving : public UPBBTTask_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBBTTask_SwitchWeapon : public UPBBTTask_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBAIWeaponType WeaponType;
};

UCLASS()
class UPBBTTask_WeaponFire : public UPBBTTask_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 FiringTimes;
	UPROPERTY(EditAnywhere)
	bool bNeedADS;
	UPROPERTY(EditAnywhere)
	bool bNeedFailedWhenHasInsufficientAmmo;
};

UCLASS()
class UPBBattleBoardInGameWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBBenchmarkBottomWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBBenchmarkDataItemWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* TitleTextBlock;
	UPROPERTY(EditAnywhere)
	UObject* ValueTextBlock;
	UPROPERTY(EditAnywhere)
	UObject* UnitTextBlock;
};

UCLASS()
class UPBBenchmarkProgressPage : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonActivatableWidget> ResultPageClass;
	UPROPERTY(EditAnywhere)
	float ChangeEverySeconds;
	UPROPERTY(EditAnywhere)
	UObject* FPSTextBlock;
	UPROPERTY(EditAnywhere)
	UObject* CPUFPSTextBlock;
	UPROPERTY(EditAnywhere)
	UObject* GPUFPSTextBlock;
};

UCLASS()
class UPBBenchmarkResultWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EBenchmarkResultState State;
	UPROPERTY(EditAnywhere)
	UObject* RenderResolutionTextBlock;
	UPROPERTY(EditAnywhere)
	UObject* AntiAliasingTextBlock;
	UPROPERTY(EditAnywhere)
	UObject* RenderPathTextBlock;
	UPROPERTY(EditAnywhere)
	UObject* UpScalingTextBlock;
	UPROPERTY(EditAnywhere)
	UObject* TotalVRAMUsedTextBlock;
	UPROPERTY(EditAnywhere)
	UObject* WindowsVersionTextBlock;
	UPROPERTY(EditAnywhere)
	UPBBenchmarkDataItemWidget* AvgFPSItem;
	UPROPERTY(EditAnywhere)
	UPBBenchmarkDataItemWidget* CPUFPSItem;
	UPROPERTY(EditAnywhere)
	UPBBenchmarkDataItemWidget* GPUFPSItem;
};

UCLASS()
class UPBBenchmarkStartWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonActivatableWidget> BenchmarkProgressPageClass;
};

UCLASS()
class UPBSettingOption : public UObject
{
	GENERATED_BODY()
public:


	// ---- PBRecomp native round34 (task-11) ----
	UPBSettingOption* GetRootParent();
	// ---- end PBRecomp native round34 (task-11) ----
	// ---- bp-a (task-9) r4: option cluster fields (SDK: OptionName/Title/Description) ----
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName OptionName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Title;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Description;
	UPROPERTY(EditAnywhere)
	EPBOptionsTypes OptionType;
	UPROPERTY(EditAnywhere)
	bool bEffectiveImmediately;
	UPROPERTY(EditAnywhere)
	bool bAutoSave;
	UPROPERTY(EditAnywhere)
	bool bExtraOptionCollapsible;
	UPROPERTY(EditAnywhere)
	bool bShowExtraOption;
	UPROPERTY(EditAnywhere)
	bool bIsDirty;
	UPROPERTY(EditAnywhere)
	bool bIsInitializedManually;
	UPROPERTY(EditAnywhere)
	UPBSettingOption* Parent;
	UPROPERTY(EditAnywhere)
	TArray<UPBSettingOption*> Children;
	UPROPERTY(EditAnywhere)
	UPBOptionBaseWidget* OptionWidget;
	UPROPERTY(EditAnywhere)
	UPBOptionItemBase* OptionItemWidget;

	// ---- bp-a (task-9) r4: option cluster native surface (SDK decls; GetRootParent is native round34) ----
	virtual void K2_Apply();
	virtual void K2_DiscardModification();
	virtual void K2_Modify(bool bIsDependencyChanged);
	virtual void K2_OnInitialization();
	virtual void K2_Save();
	void BroadcastOnOptionClickEvent(bool bIsInGame, UPBMainMenuManager* MainMenuManagerBP);
	UObject* GetDefaultObject(TSubclassOf<UObject> ObjectClass);
	void ManuallyInitialize();
	void ModifyValue(bool bIsDependencyChanged);
};

UCLASS()
class UPBBindingKeySettingOption : public UPBSettingOption
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float AxisScale;
};

UCLASS()
class UPBBlackMarketCountDownWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsOneWeek;
	UPROPERTY(EditAnywhere)
	bool bIsOverOneDay;
	UPROPERTY(EditAnywhere)
	bool bStoreInfoQueried;
	UPROPERTY(EditAnywhere)
	bool bIsRemainingHours;
	UPROPERTY(EditAnywhere)
	bool bIsRemainingMinutes;
	UPROPERTY(EditAnywhere)
	int32 RemainWeek;
	UPROPERTY(EditAnywhere)
	int32 RemainDays;
	UPROPERTY(EditAnywhere)
	int32 RemainHours;
	UPROPERTY(EditAnywhere)
	int32 RemainMinutes;
	UPROPERTY(EditAnywhere)
	int32 RemainSeconds;
};

UCLASS()
class UPBBlackStoreProductWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBProductPaymentMethod> PaymentMethodArray;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> ProductTexture;
	UPROPERTY(EditAnywhere)
	EPBItemGradeType ProductGrade;
	UPROPERTY(EditAnywhere)
	EPBItemType ProductType;
	UPROPERTY(EditAnywhere)
	bool bHasProduct;
};

UCLASS()
class UPBOptionItemBase : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBOptionBaseWidget* OptionWidget;
	UPROPERTY(EditAnywhere)
	bool bHandleBackKeyDown;
};

UCLASS()
class UPBBoolOptionItemWidget : public UPBOptionItemBase
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	bool GetValue();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	bool bValue;
};

UCLASS()
class UPBBoolSettingOption : public UPBSettingOption
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native round34 (task-11) ----
	void SetUserSetting(bool InValue);
	// ---- end PBRecomp native round34 (task-11) ----
	UPROPERTY(EditAnywhere)
	bool DefaultValue;
	UPROPERTY(EditAnywhere)
	bool Value;
};

UCLASS()
class UPBBulletHoleDisplayingComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* NS_BulletHole;
	UPROPERTY(EditAnywhere)
	float SpawnDistance;
	UPROPERTY(EditAnywhere)
	float ScreenPositionInnerBoundPercentage;
	UPROPERTY(EditAnywhere)
	float ScreenPositionOuterBoundPercentage;
	UPROPERTY(EditAnywhere)
	UObject* CurveFloat;
	UPROPERTY(EditAnywhere)
	TArray<UNiagaraComponent*> BulletHoleArray;
	UPROPERTY(EditAnywhere)
	APBPlayerController* PlayerController;
};

UCLASS()
class UPBButton : public UButton
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool HandleDefaultInput;
};

UCLASS()
class UPBCapFlagWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	bool IsInFlagBase();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	APBFlagBase* OverlapFlagBase;
	UPROPERTY(EditAnywhere)
	float NearestDistanceRate;
	UPROPERTY(EditAnywhere)
	float TargetDistanceRate;
	UPROPERTY(EditAnywhere)
	APBFlag* PBFlag;
	UPROPERTY(EditAnywhere)
	APBFlagBase* MyTeamFlagBase;
	UPROPERTY(EditAnywhere)
	APBFlagBase* EnemyTeamFlagBase;
};

UCLASS()
class UPBCareerManager : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FString, int32> MatchMedals;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBCharacterProfileData> LastCharacterDataMap;
};

UCLASS()
class UPBCareerWeaponDataWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBWeaponProfileData> WeaponData;
};

UCLASS()
class UPBCarouselPanelWidget : public UCanvasPanel
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bAnimateScroll;
	UPROPERTY(EditAnywhere)
	bool bAutoInitChildren;
	UPROPERTY(EditAnywhere)
	TArray<UWidget*> CarouselItemArr;
	UPROPERTY(EditAnywhere)
	TArray<UWidget*> CarouselButtonArr;
	UPROPERTY(EditAnywhere)
	UObject* ScrollBox;
	UPROPERTY(EditAnywhere)
	int32 CurrentItemIndex;
	UPROPERTY(EditAnywhere)
	int32 CurrentButtonIndex;
	UPROPERTY(EditAnywhere)
	bool bAutoScroll;
	UPROPERTY(EditAnywhere)
	bool bReverse;
	UPROPERTY(EditAnywhere)
	float TimeInterval;
};

UCLASS()
class UPBCarriedComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* MeshComponent;
	UPROPERTY(EditAnywhere)
	UObject* CollisionComponent;
	UPROPERTY(EditAnywhere)
	UObject* MainComponent;
	UPROPERTY(EditAnywhere)
	bool bIsInitialized;
	UPROPERTY(EditAnywhere)
	bool bAutoPickUp;
	UPROPERTY(EditAnywhere)
	float AutoDestroyTime;
	UPROPERTY(EditAnywhere)
	float TossingSpeed;
	UPROPERTY(EditAnywhere)
	int32 TossingSpeedCoefficient;
	UPROPERTY(EditAnywhere)
	bool bUseDefaultCollisionSetting;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBCarriedObjectMessage> MessageClass;
	UPROPERTY(EditAnywhere)
	UPBGameplayEventManager* PBGameplayEventManager;
	UPROPERTY(EditAnywhere)
	bool bUseDefaultPhysics;
	UPROPERTY(EditAnywhere)
	bool bUseDefaultLocationOffset;
	UPROPERTY(EditAnywhere)
	float LocationOffset;
};

UCLASS()
class UPBCarriedObjectMessage : public ULocalMessage
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBChallengeWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCharacterAnimInstance_FP : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DisToWallTime_AfterInterp;
	UPROPERTY(EditAnywhere)
	bool bIsOnWallHandsUp;
	UPROPERTY(EditAnywhere)
	UObject* SkillAnim;
	UPROPERTY(EditAnywhere)
	UObject* AimingAnim;
	UPROPERTY(EditAnywhere)
	UObject* IdleAnim;
	UPROPERTY(EditAnywhere)
	UObject* ReloadingAimingPose;
	UPROPERTY(EditAnywhere)
	APBCharacter* OwningCharacter;
	UPROPERTY(EditAnywhere)
	float ADSRate;
	UPROPERTY(EditAnywhere)
	EPBHandsState OwnerCurrentHandState;
	UPROPERTY(EditAnywhere)
	bool bIsOwnerADS;
	UPROPERTY(EditAnywhere)
	APBWeapon_RayProjectile* CurrentWeapon;
	UPROPERTY(EditAnywhere)
	bool bCanAimingReloading;
	UPROPERTY(EditAnywhere)
	bool bShouldAttach;
	UPROPERTY(EditAnywhere)
	EPBWeaponState CurrentWeaponState;
	UPROPERTY(EditAnywhere)
	bool bIsMelee;
	UPROPERTY(EditAnywhere)
	UObject* AimingRateChangeCurve;
	UPROPERTY(EditAnywhere)
	float WalkSwayIntensity;
	UPROPERTY(EditAnywhere)
	float LookSwayIntensity;
	UPROPERTY(EditAnywhere)
	float MaxMouseDelta;
	UPROPERTY(EditAnywhere)
	float AimWalkSwayInterpSpeed;
	UPROPERTY(EditAnywhere)
	float AimLookSwayInterpSpeed;
	UPROPERTY(EditAnywhere)
	float AimWalkSwayScale;
	UPROPERTY(EditAnywhere)
	float AimLookSwayMaxAngleScale;
	UPROPERTY(EditAnywhere)
	float WeaponLookSwayLeftMaxAngle;
	UPROPERTY(EditAnywhere)
	float WeaponLookSwayDownMaxAngle;
	UPROPERTY(EditAnywhere)
	float AttachPointInterpSpeed;
	UPROPERTY(EditAnywhere)
	float UpNoiseSpeed;
	UPROPERTY(EditAnywhere)
	float LeftNoiseSpeed;
	UPROPERTY(EditAnywhere)
	float NoiseRotationRate;
	UPROPERTY(EditAnywhere)
	float NoiseRotationOffsetRate;
};

UCLASS()
class UPBCharacterAnimInstance_Post : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OwningCharacter;
	UPROPERTY(EditAnywhere)
	bool bIKMode;
};

UCLASS()
class UPBCharacterAnimInstance_TP : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OwningCharacter;
};

UCLASS()
class UPBCharacterAttackSocket : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBSkinClass, FName> SkinAttackSockets;
	UPROPERTY(EditAnywhere)
	TMap<EPBCharacterSlotType, FName> CharacterAttackSockets;
};

UCLASS()
class UPBCharacterDefaultConfig : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsBot;
};

UCLASS()
class UPBCharacterMovement : public UCharacterMovementComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* PBCharacterOwner;
	UPROPERTY(EditAnywhere)
	float ActiveBrakingFriction;
	UPROPERTY(EditAnywhere)
	float EngineHeatThresholdAngle;
	UPROPERTY(EditAnywhere)
	float MaxSurfaceMovingSpeed;
	UPROPERTY(EditAnywhere)
	float CaughtMovementBrakingDeceleration;
	UPROPERTY(EditAnywhere)
	float CaughtFriction;
};

UCLASS()
class UPBCharacterOptionsPanel : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCharacterQuotaWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 CharacterUsedQuota;
	UPROPERTY(EditAnywhere)
	int32 CharacterOwnedQuota;
};

UCLASS()
class UPBSkeletalMeshComponent : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCharacterSkeletalMeshComponent : public UPBSkeletalMeshComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBChatManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBChatRoomInfo> ChatRoomInfos;
	UPROPERTY(EditAnywhere)
	TArray<FPBChatMessage> SavedMessages;
};

UCLASS()
class UPBChatWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBChatRoomType CurrentChatRoomType;
	UPROPERTY(EditAnywhere)
	TArray<EPBChatRoomType> ChatRoomTypes;
	UPROPERTY(EditAnywhere)
	TMap<EPBChatRoomType, FPBChatRoomStyle> DefaultChatRoomStyles;
	UPROPERTY(EditAnywhere)
	float DelayHideTime;
	UPROPERTY(EditAnywhere)
	bool bShowChatPanel;
};

UCLASS()
class UPBChatWidgetStyle : public USlateWidgetStyleContainerBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCheatManager : public UCheatManager
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCollisionSoundComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBHitZone, FPBCollisionSoundMap> CollisionSoundMap;
	UPROPERTY(EditAnywhere)
	UObject* PhyColSoundCurve;
	UPROPERTY(EditAnywhere)
	float SelectCrushLevelBySpeed;
};

UCLASS()
class UPBCommonButton : public UCommonButtonBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCommonRichTextBlock : public UCommonRichTextBlock
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCommonSettingWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCommonUserWidget : public UCommonUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEventConduit : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bAutoStopStateMachine;
};

UCLASS()
class UPBConduit_CareerData : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	ETriggerCountTypeInCareerData TriggerCountType;
	UPROPERTY(EditAnywhere)
	int32 PlayerLevel;
	UPROPERTY(EditAnywhere)
	int32 PeaceLevel;
	UPROPERTY(EditAnywhere)
	int32 ProbeLevel;
	UPROPERTY(EditAnywhere)
	int32 SniperLevel;
	UPROPERTY(EditAnywhere)
	int32 FortLevel;
	UPROPERTY(EditAnywhere)
	int32 SpikeLevel;
	UPROPERTY(EditAnywhere)
	int32 FixerLevel;
};

UCLASS()
class UPBConduit_Character : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> AttackerCharacterIdArray;
};

UCLASS()
class UPBConduit_CumulativeDamage : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bTotalCumulativeDamage;
	UPROPERTY(EditAnywhere)
	TArray<FName> CharacterIDArray;
	UPROPERTY(EditAnywhere)
	TArray<FName> WeaponIDArray;
	UPROPERTY(EditAnywhere)
	float CumulativeDamage;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
	UPROPERTY(EditAnywhere)
	bool bDamageAsTriggerCount;
};

UCLASS()
class UPBConduit_DamageCauser : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsRawID;
	UPROPERTY(EditAnywhere)
	TArray<FName> DamageCauserIDArray;
	UPROPERTY(EditAnywhere)
	bool bDamageAsTriggerCount;
};

UCLASS()
class UPBConduit_DamageCauserType : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsMelee;
	UPROPERTY(EditAnywhere)
	bool bIsGun;
	UPROPERTY(EditAnywhere)
	EPBWeaponSubType EWeaponSubType;
	UPROPERTY(EditAnywhere)
	bool bIsPod;
};

UCLASS()
class UPBConduit_Distance : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Distance;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBConduit_EMPEffectState : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	bool bIsEMPEffectState;
};

UCLASS()
class UPBConduit_Equip : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	TArray<FName> EquipItemIDArray;
	UPROPERTY(EditAnywhere)
	bool bIsContains;
};

UCLASS()
class UPBConduit_FinishedFixAirTightness : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 FixCountInOneLife;
};

UCLASS()
class UPBConduit_FinishedProgression : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bWeaponMasterProgressionIsFinished;
};

UCLASS()
class UPBConduit_FirstAttack : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	bool bFirstAttack;
};

UCLASS()
class UPBConduit_FirstMarkState : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	bool bMarkByOpponent;
	UPROPERTY(EditAnywhere)
	bool bMarkByOpponentTeammate;
};

UCLASS()
class UPBConduit_HitZone : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<EPBHitZone> HitZoneArray;
};

UCLASS()
class UPBConduit_InCaptureZone : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsInCaptureZone;
};

UCLASS()
class UPBConduit_IsBreakAirTightness : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	bool bIsBreakAirTightnessPlayer;
};

UCLASS()
class UPBConduit_IsCapturing : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	bool bIsCapturing;
};

UCLASS()
class UPBConduit_IsFixingByMedStation : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	bool bIsFixingByMedStation;
};

UCLASS()
class UPBConduit_IsHaveFlag : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool IsHaveFlag;
};

UCLASS()
class UPBConduit_IsInReloadState : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	bool bIsInReloadState;
};

UCLASS()
class UPBConduit_IsMeleeDashed : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsMeleeDashed;
};

UCLASS()
class UPBConduit_KillAssist_Causer : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> DamageCauserIDArray;
	UPROPERTY(EditAnywhere)
	bool bContains;
};

UCLASS()
class UPBConduit_Kill_AirPressure : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bVictimPlayer;
	UPROPERTY(EditAnywhere)
	float AirPressurePercentage;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBConduit_Kill_AttackTeammate : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsAttackTeammate;
};

UCLASS()
class UPBConduit_Kill_AttackTime : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float AttackTime;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBConduit_Kill_BackAttack : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsBackAttack;
	UPROPERTY(EditAnywhere)
	float BackAttackMinAngle;
};

UCLASS()
class UPBConduit_Kill_ByAbandonedWeapon : public UPBEventConduit
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBConduit_Kill_ImpluseEffectState : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	bool bIsImpluseEffectState;
};

UCLASS()
class UPBConduit_Kill_IsDying : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsDying;
};

UCLASS()
class UPBConduit_Kill_IsMaxDmgPlayer : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsMaxDmgPlayerState;
};

UCLASS()
class UPBConduit_Kill_KillInOneMagazine : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bVictimPlayer;
	UPROPERTY(EditAnywhere)
	int32 KillInOneMagazine;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBConduit_Kill_LastBullet : public UPBEventConduit
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBConduit_Kill_LastKillCount : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bVictimPlayer;
	UPROPERTY(EditAnywhere)
	int32 KillCount;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBConduit_Kill_LastKiller : public UPBEventConduit
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBConduit_Kill_Melee : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsMelee;
	UPROPERTY(EditAnywhere)
	EPBHitZone HitZone;
};

UCLASS()
class UPBConduit_Kill_NoKillDeathCount : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	int32 NoKillDeathCount;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBConduit_Kill_OneLife : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 WeaponTypeCount;
};

UCLASS()
class UPBConduit_Kill_OneRound : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 KillCount;
};

UCLASS()
class UPBConduit_Kill_OneShotOneKill : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsOneShotOneKill;
};

UCLASS()
class UPBConduit_Kill_SameTimeKillCount : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 SameTimeKillCount;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBConduit_Kill_StreakCount : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 KillingStreakCount;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBConduit_MarkAssist_IsSensor : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsMarkBySensor;
};

UCLASS()
class UPBConduit_MatchEnd_Result : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBGameResult Result;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	bool MVP;
	UPROPERTY(EditAnywhere)
	TArray<FName> Medals;
};

UCLASS()
class UPBConduit_MatchEnd_Settlement : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	ETriggerCountTypeInMatchEnd TriggerCountType;
	UPROPERTY(EditAnywhere)
	int32 PlayerLevel;
	UPROPERTY(EditAnywhere)
	int32 PeaceLevel;
	UPROPERTY(EditAnywhere)
	int32 ProbeLevel;
	UPROPERTY(EditAnywhere)
	int32 SniperLevel;
	UPROPERTY(EditAnywhere)
	int32 FortLevel;
	UPROPERTY(EditAnywhere)
	int32 SpikeLevel;
	UPROPERTY(EditAnywhere)
	int32 FixerLevel;
};

UCLASS()
class UPBConduit_MobilityModuleType : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<EPBMobilityModule> MobilityModuleArray;
};

UCLASS()
class UPBConduit_OwnedAssets : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 UnlockedWeaponCount;
	UPROPERTY(EditAnywhere)
	bool bIsSetUnlockedWeaponCountToTriggerCount;
};

UCLASS()
class UPBConduit_PlayerOccupationPoint : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float PlayerOccupationPointProportion;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBConduit_PreHit : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	bool bLastHit;
	UPROPERTY(EditAnywhere)
	bool bIsOpponentPlayer;
	UPROPERTY(EditAnywhere)
	TArray<FName> DamageCauserIDArray;
	UPROPERTY(EditAnywhere)
	bool bIsContainsDamageCauserID;
	UPROPERTY(EditAnywhere)
	bool bCompareDamage;
	UPROPERTY(EditAnywhere)
	float Damage;
	UPROPERTY(EditAnywhere)
	EPBCondition DamageCondition;
	UPROPERTY(EditAnywhere)
	bool bCompareHitTime;
	UPROPERTY(EditAnywhere)
	float HitTime;
	UPROPERTY(EditAnywhere)
	EPBCondition HitTimeCondition;
};

UCLASS()
class UPBConduit_StateInHookUsing : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsVictimPlayer;
	UPROPERTY(EditAnywhere)
	TArray<EPBStateInHookUsing> StateInHookUsingArray;
	UPROPERTY(EditAnywhere)
	bool bContains;
};

UCLASS()
class UPBConduit_TrophyUnlock : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool IsTrophyUnlock;
};

UCLASS()
class UPBConduit_Weapon : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> WeaponIDArray;
};

UCLASS()
class UPBConduit_ZeroHealth_OutOfWorld : public UPBEventConduit
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBConfirmModeWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBConfirmationWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBConnectionStatusWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBControllerButtonSettingsWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCountdownWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCrossHairListWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCrosshairSkinAsset : public UPBCustomMeshAsset
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPopupPageWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCumulativeLoginActivityPageWidget : public UPBPopupPageWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCustomMaterialAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* MaterialInstance;
	UPROPERTY(EditAnywhere)
	TMap<FName, UTexture2D*> TextureParamMap;
	UPROPERTY(EditAnywhere)
	TMap<FName, float> FloatParamMap;
};

UCLASS()
class UPBCustomizeManager : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBCustomizeUIManager : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	void ExitRange(float ExitRangeLevelDelayTime);
	UPROPERTY(EditAnywhere)
	EPBCustomizeLevel CurrentCustomizeLevel;
};

UCLASS()
class UPBPageWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* NewWorld;
	UPROPERTY(EditAnywhere)
	bool bRegistPage;
};

UCLASS()
class UPBCustomizeWidget : public UPBPageWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType EditingCharacterSlot;
	UPROPERTY(EditAnywhere)
	EPBSkinClass EditingCharacterSkinClass;
	UPROPERTY(EditAnywhere)
	EPBSkinClass EditingWeaponSkinClass;
	UPROPERTY(EditAnywhere)
	EPBPartSlotType EditingWeaponSlot;
	UPROPERTY(EditAnywhere)
	UObject* PromptStack;
};

UCLASS()
class UPBDailyLoginActivityPageWidget : public UPBPopupPageWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDailyLoginActivityWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBLoginActivityRecord> LoginActivityRecordArray;
	UPROPERTY(EditAnywhere)
	int32 CurrentDate;
};

UCLASS()
class UPBDailyTaskWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDamageEMPComponent : public UActorComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDamageImpulseComponent : public UActorComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDamageNormalComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impls)
	float GetAirTightness() const;
	float GetMaxAirTightness() const;
	UPROPERTY(EditAnywhere)
	float OverAirPressureLimit;
	UPROPERTY(EditAnywhere)
	float OneShotOneKillScaler;
	UPROPERTY(EditAnywhere)
	float AirTightness;
	UPROPERTY(EditAnywhere)
	float AirPressure;
	// native round10: fields read by APBCharacter::GetMaxAirTightness / GetAirTightnessPercentage
	// (0x17BAD50: rax=[DNC+0x160]; float v=*rax; max(v,0) ; 0x17BA440: DNC->[0x168] * DNC->AirTightness)
	// 0x160 / 0x168 are not in the dumper schema -> names guessed.
	float* MaxAirTightnessPtr;
	float AirTightnessPercentageFactor;

};

UCLASS()
class UPBDamageStunComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MaxStunEndurance;
	UPROPERTY(EditAnywhere)
	float MinStunEndurance;
	UPROPERTY(EditAnywhere)
	float StunEnduranceRecoveryRate;
	UPROPERTY(EditAnywhere)
	float StunEnduranceRecoveryDelay;
	UPROPERTY(EditAnywhere)
	UObject* StunRotationScalerCurve;
	UPROPERTY(EditAnywhere)
	UObject* StunTranslationScalerCurve;
	UPROPERTY(EditAnywhere)
	UObject* StunRecoveryCurve;
};

UCLASS()
class UPBDamageType : public UDamageType
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* HitForceFeedback;
	UPROPERTY(EditAnywhere)
	UObject* KilledForceFeedback;
	UPROPERTY(EditAnywhere)
	UObject* KillTexture;
	UPROPERTY(EditAnywhere)
	float KillScore;
};

UCLASS()
class UPBDataFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDataTableFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDataTableManager : public UEngineSubsystem
{
	GENERATED_BODY()
public:


	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	TArray<FName> GetDefaultCharacterDefinitionTableIDScope() const;
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> ItemTypeMappingDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> RawItemTypeDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> CharacterDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> WeaponDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> WeaponPartDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> PodDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> RadarDefinationDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> MeleeWeaponDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> MobilityDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> VehicleDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> WeaponConfigDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> WeaponPartConfigDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> RayProjectileConfigDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> CharacterSkin_OperatorDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> CharacterSkin_HeadAccessoryDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> CharacterSkin_ArmBadgeDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> WeaponSuitDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> WeaponSuitPaintingDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> WeaponPartSkinDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> CrossHairDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> WeaponOrnamentDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> SkinPaintingDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> SkinThemeDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> EventTriggerDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> GeneralEventDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> RewardPackageDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> ChallengeEventDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> MedalEventDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> TrophyEventDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> ChallengeDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> ChallengeSetDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> ContractDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> AlexandraProgressionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> GarandProgressionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> SergeyevProgressionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> YangProgressionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> YaoYiProgressionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> YaoErProgressionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> CharacterLevelExpDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> PlayerLevelExpDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> SoundEffect_ConfigDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> SoundEffect_InGameDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> SoundEffect_CharacterDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> SoundEffect_RoleDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> SoundEffect_OtherDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> GameMusic_ConfigDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> MedalDetailsDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> StoreCoinDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> FloatOptionDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> EnumOptionDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> BoolOptionDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> KeyboardInputDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> PSInputDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> XBOXInputDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> KeyboardInputImageDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> PSInputImageDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> XBOXInputImageDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> WeaponRedirectionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> WeaponPartRedirectionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> WeaponSlotPaintingScopeDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> WeaponSlotPaintingRedirectionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> SpaceSuitPaintingRedirectionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> PodRedirectionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> MobilityRedirectionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> QuestDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> ProgressionDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> ProgressionEventsDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> ServerEventsDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> BackgroundPictureDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UCompositeDataTable> GameModeDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> GameMapDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> CustomPlayerNameDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> PartnerItemDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> GameModePlotImageDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UDataTable> StoreProductDefinitionDataTable;
	UPROPERTY(EditAnywhere)
	TArray<FName> DefaultCharacterDefinitionTableIDScope;
	UPROPERTY(EditAnywhere)
	TArray<FName> DefaultWeaponDefinitionTableIDScope;
};

UCLASS()
class UPBDataTransformType : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Layer;
	UPROPERTY(EditAnywhere)
	int32 Row;
	UPROPERTY(EditAnywhere)
	int32 Column;
	UPROPERTY(EditAnywhere)
	float MeterToCentimeter;
	UPROPERTY(EditAnywhere)
	float CentimeterToMeter;
	UPROPERTY(EditAnywhere)
	float ActorCenter;
};

UCLASS()
class UPBEnergyComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float RemainingEnergy;
	UPROPERTY(EditAnywhere)
	float RemainingDelay;
};

UCLASS()
class UPBDefenseEnergyComponent : public UPBEnergyComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDestructibleMeshComponent : public UStaticMeshComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FMeshPool> DestructionStages;
	UPROPERTY(EditAnywhere)
	UObject* DestructionParticle;
	UPROPERTY(EditAnywhere)
	UObject* ImpactParticle;
	UPROPERTY(EditAnywhere)
	float StageThresholdDamage;
	UPROPERTY(EditAnywhere)
	int32 SimulatePhysicsStage;
	UPROPERTY(EditAnywhere)
	int32 BreakDownStage;
	UPROPERTY(EditAnywhere)
	UObject* Expo_Sound;
	UPROPERTY(EditAnywhere)
	TArray<APBCharacter*> CaughtCharacters;
};

UCLASS()
class UPBDetailedWeaponDataWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDiscreteProgressBar : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 MaxValue;
	UPROPERTY(EditAnywhere)
	int32 CurrentValue;
	UPROPERTY(EditAnywhere)
	int32 CompareValue;
	UPROPERTY(EditAnywhere)
	bool bIsShowCompare;
};

UCLASS()
class UPBDiscreteProgressBlock : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsActived;
};

UCLASS()
class UPBDisplayActorLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDisplayActorTopBarWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDisplayLogoWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBDisplayModeWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsLock;
};

UCLASS()
class UPBMarkableComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* LocationComponent;
	UPROPERTY(EditAnywhere)
	APBPlayerState* OwnerPlayerState;
	UPROPERTY(EditAnywhere)
	TArray<FName> SocketNameArray;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBIndicator> WidgetClass;
	UPROPERTY(EditAnywhere)
	UObject* MiniMapTexture;
	UPROPERTY(EditAnywhere)
	EPBMarkableType MarkableType;
};

UCLASS()
class UPBDynamicMarkableComponent : public UPBMarkableComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBPlayerState*> MarkCounterArray;
	UPROPERTY(EditAnywhere)
	TArray<APBPlayerState*> SharedMarkCounterArray;
	UPROPERTY(EditAnywhere)
	TArray<APBPlayerState*> SensorMarkCounterArray;
	UPROPERTY(EditAnywhere)
	float MarkingTimeScaler;
	UPROPERTY(EditAnywhere)
	float UnMarkingTimeScaler;
};

UCLASS()
class UPBEMPDamageType : public UPBDamageType
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEMPDamageType_Powerful : public UPBEMPDamageType
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEMPDamageType_Weakness : public UPBEMPDamageType
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEULAWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEndGameChallengeCardWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* WeaponTexture;
	UPROPERTY(EditAnywhere)
	int32 Requirement;
	UPROPERTY(EditAnywhere)
	int32 CompletedCount;
	UPROPERTY(EditAnywhere)
	bool bIsCompleted;
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressionItem> RewardItemIDArray;
};

UCLASS()
class UPBEndGameChallengePage : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBProgressionManager* ProgressionManager;
	UPROPERTY(EditAnywhere)
	TArray<UPBProgression*> Progressions;
};

UCLASS()
class UPBEndGameLevelUpWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCareerManager* PBCareerManager;
	UPROPERTY(EditAnywhere)
	int32 TotalBasicOperationScore;
	UPROPERTY(EditAnywhere)
	int32 TotalMedalScore;
	UPROPERTY(EditAnywhere)
	int32 TotalOperationScore;
	UPROPERTY(EditAnywhere)
	int32 TotalExp;
	UPROPERTY(EditAnywhere)
	TArray<FName> CharacterIds;
};

UCLASS()
class UPBEndGameMenu : public UPBPageWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEndGameOperatorCardWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Level;
	UPROPERTY(EditAnywhere)
	int32 LevelMaxExp;
	UPROPERTY(EditAnywhere)
	int32 Exp;
	UPROPERTY(EditAnywhere)
	UObject* OperatorImage;
	UPROPERTY(EditAnywhere)
	UObject* OperatorIconImage;
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressionItem> RewardItems;
	UPROPERTY(EditAnywhere)
	UPBEndGameScrollBox* RewardScrollBox;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBEndGameScrollBoxWidget> RewardWidgetItem;
};

UCLASS()
class UPBEndGamePerformancePage : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCareerManager* PBCareerManager;
	UPROPERTY(EditAnywhere)
	int32 DeltaSpaceCoin;
	UPROPERTY(EditAnywhere)
	int32 PreSpaceCoin;
	UPROPERTY(EditAnywhere)
	int32 MaxSpaceCoin;
};

UCLASS()
class UPBEndGamePlayerScoreWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int64 Score;
	UPROPERTY(EditAnywhere)
	int32 Kill;
	UPROPERTY(EditAnywhere)
	int32 Death;
	UPROPERTY(EditAnywhere)
	int32 Assist;
	UPROPERTY(EditAnywhere)
	float KD;
	UPROPERTY(EditAnywhere)
	bool bIsMvp;
	UPROPERTY(EditAnywhere)
	bool bIsSelf;
	UPROPERTY(EditAnywhere)
	bool bIsEmpty;
};

UCLASS()
class UPBEndGameScoreboardPage : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBEndGamePlayerScoreInfo> PlayerIds;
	UPROPERTY(EditAnywhere)
	EPBTeam CurrentPlayerTeamID;
	UPROPERTY(EditAnywhere)
	EPBTeam EnemyTeamID;
	UPROPERTY(EditAnywhere)
	TMap<EPBTeam, int32> Score;
	UPROPERTY(EditAnywhere)
	int32 MyTeamResult;
	UPROPERTY(EditAnywhere)
	int32 EnemyTeamResult;
	UPROPERTY(EditAnywhere)
	bool bCustomPlayerName;
	UPROPERTY(EditAnywhere)
	UPBCareerManager* CareerManager;
};

UCLASS()
class UPBEndGameScrollBox : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float AnimationDuration;
	UPROPERTY(EditAnywhere)
	UObject* AnimationCurve;
};

UCLASS()
class UPBEndGameScrollBoxWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressionItem> ItemIDs;
	UPROPERTY(EditAnywhere)
	int32 Level;
	UPROPERTY(EditAnywhere)
	UObject* ItemBox;
	UPROPERTY(EditAnywhere)
	bool bOverrideWidthOverride;
	UPROPERTY(EditAnywhere)
	bool bOverrideHeightOverride;
	UPROPERTY(EditAnywhere)
	bool bOverrideMaxDesiredWidth;
	UPROPERTY(EditAnywhere)
	bool bOverrideMaxDesiredHeight;
	UPROPERTY(EditAnywhere)
	bool bOverrideMinDesiredWidth;
	UPROPERTY(EditAnywhere)
	bool bOverrideMinDesiredHeight;
	UPROPERTY(EditAnywhere)
	bool bOverrideMinAspectRatio;
	UPROPERTY(EditAnywhere)
	bool bOverrideMaxAspectRatio;
	UPROPERTY(EditAnywhere)
	float WidgetOverride;
	UPROPERTY(EditAnywhere)
	float HeightOverride;
	UPROPERTY(EditAnywhere)
	float MaxDesiredWidth;
	UPROPERTY(EditAnywhere)
	float MaxDesiredHeight;
	UPROPERTY(EditAnywhere)
	float MinDesiredWidth;
	UPROPERTY(EditAnywhere)
	float MinDesiredHeight;
	UPROPERTY(EditAnywhere)
	float MinAspectRatio;
	UPROPERTY(EditAnywhere)
	float MaxAspectRatio;
	UPROPERTY(EditAnywhere)
	UObject* ProgressMaterial;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBProgressionRewardItemWidget> RewardItemWidget;
	UPROPERTY(EditAnywhere)
	float ExpProgress;
};

UCLASS()
class UPBEndGameUpgradePage : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCareerManager* PBCareerManager;
	UPROPERTY(EditAnywhere)
	TArray<FName> OperatorIDs;
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressionItem> LevelRewards;
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressionItem> NextLevelRewards;
	UPROPERTY(EditAnywhere)
	int32 TotalBehaviorScore;
	UPROPERTY(EditAnywhere)
	int32 TotalExp;
	UPROPERTY(EditAnywhere)
	int32 PlayerLevel;
	UPROPERTY(EditAnywhere)
	int32 LastPlayerLevel;
	UPROPERTY(EditAnywhere)
	int32 NextLevelExp;
	UPROPERTY(EditAnywhere)
	int32 PlayerExp;
	UPROPERTY(EditAnywhere)
	int32 LastPlayerExp;
	UPROPERTY(EditAnywhere)
	bool bIsMaxLevel;
	UPROPERTY(EditAnywhere)
	UObject* ExpProgressBar;
	UPROPERTY(EditAnywhere)
	UObject* ExpProgressBarCurve;
	UPROPERTY(EditAnywhere)
	float ExpProgressBarDuration;
	UPROPERTY(EditAnywhere)
	float ExpProgressBarMaxPercent;
};

UCLASS()
class UPBEndGameWidget : public UPBPageWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCareerManager* PBCareerManager;
	UPROPERTY(EditAnywhere)
	float LoadingTime;
};

UCLASS()
class UPBEnergySupplyComponent : public UPBEnergyComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBEnergySupplyType Type;
};

UCLASS()
class UPBEngine : public UGameEngine
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float ServerMaxPredictionPing;
};

UCLASS()
class UPBEnterGameWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEnumOptionItemWidget : public UPBOptionItemBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FText> OptionValueArray;
	UPROPERTY(EditAnywhere)
	uint8 Value;
};

UCLASS()
class UPBEnumSettingOption : public UPBSettingOption
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	uint8 DefaultValue;
	UPROPERTY(EditAnywhere)
	TArray<FPBEnumOptionItem> Values;
	UPROPERTY(EditAnywhere)
	uint8 Value;
	UPROPERTY(EditAnywhere)
	TArray<FText> Titles;

	// ---- bp-a (task-9) r4: option cluster native surface (SDK decls) ----
	TArray<FText> GetValueTitleArray();
	bool IsValidValue();
	virtual void K2_GetValueTitleArray();
	void SetUserSetting(uint8 InValue);
};

UCLASS()
class UPBEquipmentItem : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 QuotaToCompare;
	UPROPERTY(EditAnywhere)
	EShowRoomEquipmentMarkState MarkState;
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType CurrentType;
	UPROPERTY(EditAnywhere)
	int32 QuotaNum;
	UPROPERTY(EditAnywhere)
	bool bIsShowCompare;
};

UCLASS()
class UPBEquipmentSkinBase : public UPBSkinBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerController* TriggerController;
	UPROPERTY(EditAnywhere)
	int32 TriggerCount;
};

UCLASS()
class UPBStateMachineManagerBase : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEventManager : public UPBStateMachineManagerBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, UPBEvent*> EventStateMachineMap;
	UPROPERTY(EditAnywhere)
	TSet<FName> QuestEventIDs;
	UPROPERTY(EditAnywhere)
	TMap<FName, uint32> EventCountMap;
	UPROPERTY(EditAnywhere)
	TMap<FString, FPBCharacterDamageData> CurrentCumulativeDamageMap;
	UPROPERTY(EditAnywhere)
	TMap<FString, FPBDataStaticsInfo> DataStaticsInfoMap;
};

UCLASS()
class UPBEventTrackingManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bEnableLocalRecord;
	UPROPERTY(EditAnywhere)
	bool bEnableRecordData;
	UPROPERTY(EditAnywhere)
	bool bEnableRecordRoundData;
};

UCLASS()
class UPBEvent_ADSDefenceSuccessful : public UPBEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerController* ADSOwnerPlayerController;
	UPROPERTY(EditAnywhere)
	APBPlayerController* OtherPlayerController;
};

UCLASS()
class UPBEvent_ActiveMobilityModule : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_Attack : public UPBEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bDamageAsTriggerCount;
	UPROPERTY(EditAnywhere)
	bool bExcludeAttackSelf;
};

UCLASS()
class UPBEvent_Captured : public UPBEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCapturableZoneV2* CapturableZone;
};

UCLASS()
class UPBEvent_Capturing : public UPBEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DurationTime;
	UPROPERTY(EditAnywhere)
	APBCapturableZoneV2* CapturableZone;
	UPROPERTY(EditAnywhere)
	TMap<AController*, FTimerHandle> TimerHandleMap;
};

UCLASS()
class UPBEvent_FinishedFixAirTightness : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_GameEnd : public UPBEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerController* PlayerController;
	UPROPERTY(EditAnywhere)
	EPBGameResult GameResult;
};

UCLASS()
class UPBEvent_Hit : public UPBEvent_Attack
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_Kill : public UPBEvent_Attack
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_KillAssist : public UPBEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	AActor* DamageCauser;
};

UCLASS()
class UPBEvent_LoadAssets : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_LoadPlayerData : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_LoadQuest : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_MarkAssist : public UPBEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsMarkBySensor;
};

UCLASS()
class UPBEvent_MatchEnd : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_OnEMPEffect : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_RecycleFlag : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_Revive : public UPBEvent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerController* RescuePlayerController;
	UPROPERTY(EditAnywhere)
	APBPlayerController* BeingRescuedPlayerController;
};

UCLASS()
class UPBEvent_VisionMark : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_WeaponFire : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBEvent_ZeroHealth : public UPBEvent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBExpandArea : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* ButtonSwitch;
	UPROPERTY(EditAnywhere)
	UObject* OverlayMask;
	UPROPERTY(EditAnywhere)
	UObject* Body;
	UPROPERTY(EditAnywhere)
	UObject* VerticalBoxRoot;
	UPROPERTY(EditAnywhere)
	float ExtendSpeed;
	UPROPERTY(EditAnywhere)
	float LimitTime;
	UPROPERTY(EditAnywhere)
	bool bExtend;
};

UCLASS()
class UPBFeedbackManager : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBFeedbackWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* TitleWidget;
	UPROPERTY(EditAnywhere)
	UObject* ContentWidget;
};

UCLASS()
class UPBFieldModCompareTipWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType CharacterSlot;
};

UCLASS()
class UPBFieldModInSelectRoleWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBFieldModInventoryWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType InventoryEquippedSlot;
};

UCLASS()
class UPBFieldModManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	int32 GetSelectingCharacterMaxOwnedQuota();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBInventoryNetworkConfig> CharacterPreOrderingInventoryConfigs;
	UPROPERTY(EditAnywhere)
	int32 SelectingCharacterUsedQuota;
	UPROPERTY(EditAnywhere)
	int32 SelectingCharacterMaxOwnedQuota;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBCharacterInventoryStatus> CharacterInventoryStatus;
};

UCLASS()
class UPBFieldModQuotaWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBCharacterSlotType, int32> SlotUsedQuotas;
	UPROPERTY(EditAnywhere)
	int32 MaxQuota;
	UPROPERTY(EditAnywhere)
	int32 TotalCurrentUesdQuota;
	UPROPERTY(EditAnywhere)
	int32 TotalUpcomingUesdQuota;
};

UCLASS()
class UPBFieldModRoleInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> CurrentRoleIcon;
	UPROPERTY(EditAnywhere)
	int32 RoleCurrentQuota;
	UPROPERTY(EditAnywhere)
	int32 RoleMaxQuota;
};

UCLASS()
class UPBFieldModWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> ModeBadge;
};

UCLASS()
class UPBFireComponent : public UActorComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBFireComponent_Projectile : public UPBFireComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBProjectile> ProjectileClass;
};

UCLASS()
class UPBFireComponent_RayProjectile : public UPBFireComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBFlagBaseMessage : public ULocalMessage
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBFlagMessage : public UPBCarriedObjectMessage
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MessageDelayTime;
};

UCLASS()
class UPBMatchMessageWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBMessageLocation, int32> MaxDisplayMessageNumbers;
	UPROPERTY(EditAnywhere)
	TMap<EPBMessageLocation, int32> CurrentDisplayMessageNumbers;
	UPROPERTY(EditAnywhere)
	TArray<FPBMessageInfo> MessageInfos;
};

UCLASS()
class UPBFlagRecycledMessageWidget : public UPBMatchMessageWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBFlippingBook : public UWidget
{
	GENERATED_BODY()
public:



	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	TArray<UObject*> GetBookItems() const;
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	// ---- PBRecomp native getters (task-11 r32) ----
	bool IsFirstPage();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> EntryWidgetClass;
	UPROPERTY(EditAnywhere)
	float EntrySpacing;
	UPROPERTY(EditAnywhere)
	TArray<UObject*> BookItems;
	UPROPERTY(EditAnywhere)
	UObject* DefaultFocusWidget;
	UPROPERTY(EditAnywhere)
	int32 TotalPageCount;
	UPROPERTY(EditAnywhere)
	int32 ActivePage;
	UPROPERTY(EditAnywhere)
	int32 ActivePageNum;
	UPROPERTY(EditAnywhere)
	int32 ItemCountPerPage;
};

UCLASS()
class UPBFloatOptionItemWidget : public UPBOptionItemBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Value;
	UPROPERTY(EditAnywhere)
	float MaxValue;
	UPROPERTY(EditAnywhere)
	float MinValue;
};

UCLASS()
class UPBFloatSettingOption : public UPBSettingOption
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DefaultValue;
	UPROPERTY(EditAnywhere)
	float MinValue;
	UPROPERTY(EditAnywhere)
	float MaxValue;
	UPROPERTY(EditAnywhere)
	float Value;

	// ---- bp-a (task-9) r4: option cluster native surface (SDK decls) ----
	bool IsValidValue();
	void SetUserSetting(float InValue);
};

UCLASS()
class UPBFriendManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FUniqueNetIdRepl> BlockPlayerList;
	UPROPERTY(EditAnywhere)
	TArray<FString> CachedBlockPlayerList;
	UPROPERTY(EditAnywhere)
	TMap<FString, FString> CachedBlockPlayerDisplayNames;
};

UCLASS()
class UPBFriendsListWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FUniqueNetIdRepl> PlatformFriendIDs;
	UPROPERTY(EditAnywhere)
	TArray<FUniqueNetIdRepl> LoginGameFriendIDs;
	UPROPERTY(EditAnywhere)
	int32 LoginGameFriendsNum;
};

UCLASS()
class UPBGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBUserWidget> LoadingScreenWidgetTemplate;
	UPROPERTY(EditAnywhere)
	UPBPersistentUser* GlobalGameSaved;
	UPROPERTY(EditAnywhere)
	float HitTagInvalidTime;
	UPROPERTY(EditAnywhere)
	float AssistTagInvalidTime;
	UPROPERTY(EditAnywhere)
	float MaxDmgPlayerTagInvalidTime;
	UPROPERTY(EditAnywhere)
	float DeathShowTime;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonActivatableWidget> ControlReconnectWidgetClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBConfirmationWidget> ShowMessageWidgetClass;
	UPROPERTY(EditAnywhere)
	EOnlineMode CurrentOnlineMode;
};

UCLASS()
class UPBGameMapsSettings : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBMapName> MapNameAliases;
};

UCLASS()
class UPBGameModeFilter : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBGameObject : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBGameViewportClient : public UCommonGameViewportClient
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	static void SetLayerVisibility(const UObject* WorldContextObject, class APlayerController* Player, EWidgetContainerType Type, ESlateVisibility InVisibility);
	// native +0x418: set by UBlueprintFunctions::StopFlushingKeysWhenLostFocus (0x1784990 writes
	// byte[VC+0x418] = NewStop on the UPBGameViewportClient resolved from the world context).
	bool bStopFlushingKeysWhenLostFocus;
	UPROPERTY(EditAnywhere)
	UPBUserWidget* LoadingScreenWidget;
};

UCLASS()
class UPBGameWarningWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBGameplayAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FGameplayTag, FPBGameplayEffectContainer> EffectContainerMap;
	UPROPERTY(EditAnywhere)
	bool bActivateAbilityOnGranted;
};

UCLASS()
class UPBGameplayEventManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	// E-stage: restored from Dumper SDK (generator omitted field)
	TArray<FScriptDelegate> StateHasChangedEvent;

	// ---- bp-a (task-9): GameMode BP cluster delegates (same TArray<FScriptDelegate> carrier as
	// StateHasChangedEvent; SDK types: KillEvent(FPBEventAttackDetailInfo), DeathOfTheWholeCampEvent(int32),
	// BaseRecycleFlagEvent(APBFlagBase*), CarriedActorLifeStatusChangedEvent(AActor*, reason),
	// ZoneOccupationScoreIncreaseEvent(int32 CampID)) ----
	TArray<FScriptDelegate> KillEvent;
	TArray<FScriptDelegate> DeathOfTheWholeCampEvent;
	TArray<FScriptDelegate> BaseRecycleFlagEvent;
	TArray<FScriptDelegate> CarriedActorLifeStatusChangedEvent;
	TArray<FScriptDelegate> ZoneOccupationScoreIncreaseEvent;
	// ---- bp-a (task-9) r2: PBGameState_BP cluster delegates ----
	TArray<FScriptDelegate> RemainingTimeUpdatedEvent;
	TArray<FScriptDelegate> OccupyZoneEvent;
	// ---- bp-a (task-9) r4: CapFlag GameState delegate (SDK 15212: void(AActor* InObject)) ----
	TArray<FScriptDelegate> CarriedActorStatusChangedEvent;
	// ---- bp-a (task-9) r5: Conquest/Hardcore GameState delegates (SDK 15191/15192) ----
	TArray<FScriptDelegate> UpdateZoneStatusEvent;
	TArray<FScriptDelegate> ActiveCapturableZoneEvent;

};

UCLASS()
class UPBGameplayStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:

	// ---- bp-a (task-9) r3: GameState BP children surface (SDK: static FPBRoundRuleSetting GetCurrentRoundRuleSetting(const UObject*)) ----
	static FPBRoundRuleSetting GetCurrentRoundRuleSetting(const UObject* WorldContextObject);

	// ---- bp-a (task-9) r4: CapFlag GameState surface (SDK 15308) ----
	static EPBCamp GetCampAttitude(const APBPlayerState* PSLeft, const APBPlayerState* PSRight);
};

UCLASS()
class UPBGeneralInventoryItemStyle : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBGeneralInventorySlotStyle : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBGeneralItemStyle : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBGeneralSlotStyle : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBGeneralWeaponPartSlotStyle : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBHeadOrnamentSkin : public UPBCharacterSkinBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBHeadOrnamentBase> HeadOrnamentClass;
};

UCLASS()
class UPBHealthHUD : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OwnedCharacter;
	UPROPERTY(EditAnywhere)
	float CurrentAirPressure;
	UPROPERTY(EditAnywhere)
	float MaxAirPressure;
	UPROPERTY(EditAnywhere)
	float CurrentAirThigtness;
	UPROPERTY(EditAnywhere)
	float MaxAirThigtness;
	UPROPERTY(EditAnywhere)
	float OverallHealth;
	UPROPERTY(EditAnywhere)
	float CurrentHealth;
	UPROPERTY(EditAnywhere)
	float CurrentHealthPercent;
	UPROPERTY(EditAnywhere)
	float CurrentAirPressurePercent;
};

UCLASS()
class UPBHeatComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float CurrentHeat;
	UPROPERTY(EditAnywhere)
	UPBDynamicMarkableComponent* Markable;
};

UCLASS()
class UPBHelmetHUD_Mobility : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBMobilityModule* OwnerMobility;
};

UCLASS()
class UPBHelmetHUD_Braking : public UPBHelmetHUD_Mobility
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBBrakingModule* OwnerBrakingModule;
};

UCLASS()
class UPBHelmetHUD_Catching : public UPBHelmetHUD_Mobility
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCatchingModule* OwnerCatchingModule;
};

UCLASS()
class UPBHelmetHUD_Container : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OwningCharacter;
};

UCLASS()
class UPBHelmetHUD_Dash : public UPBHelmetHUD_Mobility
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBDashModule* OwnerDashModule;
};

UCLASS()
class UPBHelmetHUD_Health : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OwnerCharacter;
	UPROPERTY(EditAnywhere)
	float OwnerCharacterMaxAirTightness;
	UPROPERTY(EditAnywhere)
	float OwnerCharacterMaxAirPressure;
};

UCLASS()
class UPBHelmetHUD_HorizonIndicator : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OwnerCharacter;
};

UCLASS()
class UPBHelmetHUD_MiniMap : public UPBUserWidget
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	float GetFriendAppearDistLimit();
	bool GetIsFriendAppearDistLimit();
	float GetMinimapsHalfSize();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	APBCharacter* OnwerCharacter;
	UPROPERTY(EditAnywhere)
	TArray<UPBMiniMapNode*> DrewMap;
	UPROPERTY(EditAnywhere)
	TArray<UPBMiniMapNode*> NotUsedWidgetArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBMiniMapNode*> WidgetArray;
	UPROPERTY(EditAnywhere)
	TMap<UPBMarkableComponent*, FPBMiniMapIconInfo> MapNodeInfo;
	UPROPERTY(EditAnywhere)
	TMap<UPBMarkableComponent*, FPBMiniMapIconInfo> LastCaptureInfoNodeMap;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBMiniMapNode> UPBMiniMapNodeClass;
	UPROPERTY(EditAnywhere)
	float MiniMapWorldHalfRange;
	UPROPERTY(EditAnywhere)
	bool bIsFriendAppearDistLimit;
	UPROPERTY(EditAnywhere)
	float FriendAppearDistLimit;
	UPROPERTY(EditAnywhere)
	float CompressionRatio_X;
	UPROPERTY(EditAnywhere)
	float CompressionRatio_Y;
};

UCLASS()
class UPBHelmetHUD_Mother : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OwningCharacter;
};

UCLASS()
class UPBHelmetHUD_Mother_BG : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBHelmetHUD_OverBoost : public UPBHelmetHUD_Mobility
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBOverBoostModule* OwnerOverBoostModule;
};

UCLASS()
class UPBHelmetHUD_Pod : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLauncher* OwnerPod;
};

UCLASS()
class UPBHelmetHUD_Velocity : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCharacterMovement* OwnerCharacterMovement;
};

UCLASS()
class UPBHelmetHUD_WeaponDeployed : public UPBUserWidget
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native round33 (task-11) ----
	void SetCurrentDeployedWeapon(APBWeapon* InWeapon);
	// ---- end PBRecomp native round33 (task-11) ----
	UPROPERTY(EditAnywhere)
	APBWeapon* CurrentDeployedWeapon;
};

UCLASS()
class UPBHelmetHUD_WeaponInfo : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OwnerCharacter;
};

UCLASS()
class UPBHelmetHUD_WeaponInventory : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* OwnerCharacter;
	UPROPERTY(EditAnywhere)
	bool bIsOnwingWeaponDeployed;
	UPROPERTY(EditAnywhere)
	int32 CurrentWeaponIndex;
	UPROPERTY(EditAnywhere)
	APBWeapon* OwningWeapon;
};

UCLASS()
class UPBImpulseDamageType : public UPBDamageType
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBIndicator : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DrawRadius;
	UPROPERTY(EditAnywhere)
	UPBMarkableComponent* RelatedMarkable;
	UPROPERTY(EditAnywhere)
	EPBMarkedStatus MarkedStatus;
	UPROPERTY(EditAnywhere)
	EPBCamp Camp;
	UPROPERTY(EditAnywhere)
	float Distance;
	UPROPERTY(EditAnywhere)
	float EdgeArrowRotationDegrees;
	UPROPERTY(EditAnywhere)
	float LocalPawnTargetingRatio;
	UPROPERTY(EditAnywhere)
	EPBIndicatorStatus Status;
};

UCLASS()
class UPBIngameMenuWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBInputComponent : public UInputComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBInputSettings : public UInputSettings
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBInputTips : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBInputTipsImage : public UImage
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float AxisScale;
	UPROPERTY(EditAnywhere)
	bool bControllerTips;
	UPROPERTY(EditAnywhere)
	bool HideInPC;
};

UCLASS()
class UPBInteractionConfig : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBInteractionEventType InteractionEventType;
	UPROPERTY(EditAnywhere)
	TArray<FName> ActionNames;
	UPROPERTY(EditAnywhere)
	uint8 Priority;
	UPROPERTY(EditAnywhere)
	float InteractionDuration;
};

UCLASS()
class UPBInteractionManager : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBInteractiveObjectInfo> InteractiveObjectInfoArray;
	UPROPERTY(EditAnywhere)
	AActor* Interactor;
};

UCLASS()
class UPBInventoryDataCompareWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBInvitableWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* InvitableButton;
};

UCLASS()
class UPBInvitationTipWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float InvitationDuration;
};

UCLASS()
class UPBItemCSTM_Base : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bCanEdit;
	UPROPERTY(EditAnywhere)
	bool bIsEquipped;
	UPROPERTY(EditAnywhere)
	bool bIsLocked;
	UPROPERTY(EditAnywhere)
	bool bHaveNewFlag;
};

UCLASS()
class UPBItemCSTM_Character : public UPBItemCSTM_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemCSTM_CharacterAppearance : public UPBItemCSTM_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBSkinClass AppearanceType;
};

UCLASS()
class UPBItemCSTM_CharacterSkinPainting : public UPBItemCSTM_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemCSTM_Inventory : public UPBItemCSTM_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType CharacterSlotType;
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType EquippedSlot;
	UPROPERTY(EditAnywhere)
	int32 ItemQuota;
	UPROPERTY(EditAnywhere)
	int32 CharacterOwnedQuota;
	UPROPERTY(EditAnywhere)
	bool bCanEquipped;
};

UCLASS()
class UPBItemCSTM_Weapon : public UPBItemCSTM_Inventory
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemCSTM_WeaponOrnament : public UPBItemCSTM_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemCSTM_WeaponPart : public UPBItemCSTM_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPartSlotType WeaponSlotType;
};

UCLASS()
class UPBItemCSTM_WeaponPartAppearance : public UPBItemCSTM_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBSkinClass AppearanceType;
};

UCLASS()
class UPBItemCSTM_WeaponPartSkinPainting : public UPBItemCSTM_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemCSTM_WeaponSuitePainting : public UPBItemCSTM_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemDetailWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsEquipped;
	UPROPERTY(EditAnywhere)
	bool bIsLocked;
	UPROPERTY(EditAnywhere)
	bool bIsCharacter;
	UPROPERTY(EditAnywhere)
	bool bIsWeapon;
	UPROPERTY(EditAnywhere)
	bool bIsEquippedInFirstWeaponSlot;
	UPROPERTY(EditAnywhere)
	bool bIsPod;
	UPROPERTY(EditAnywhere)
	bool bIsLeftPod;
	UPROPERTY(EditAnywhere)
	bool bIsitemDisplayInSlot;
	UPROPERTY(EditAnywhere)
	EPBItemType ItemType;
};

UCLASS()
class UPBItemWidget_Base : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> Texture;
	UPROPERTY(EditAnywhere)
	EPBItemType ItemType;
	UPROPERTY(EditAnywhere)
	EPBItemGradeType GradeType;
	UPROPERTY(EditAnywhere)
	bool bIsLocked;
};

UCLASS()
class UPBItemFieldModWidget_Character : public UPBItemWidget_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 CharacterLevel;
	UPROPERTY(EditAnywhere)
	bool bIsLocking;
	UPROPERTY(EditAnywhere)
	bool bIsSelecting;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UMaterialInstance> CharacterAvatar;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> CharacterIcon;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UMaterialInstance> CharacterImage;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> SignImage;
	UPROPERTY(EditAnywhere)
	TArray<FText> Talents;
	UPROPERTY(EditAnywhere)
	TArray<FPBAbilityDetail> AbilityDetails;
	UPROPERTY(EditAnywhere)
	TArray<EPBCharacterPropertyLevel> CharacterPropertyLevels;
};

UCLASS()
class UPBItemFieldModWidget_Inventory : public UPBItemWidget_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemGradeColor : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBItemGradeType, FColor> ColorMap;
	UPROPERTY(EditAnywhere)
	TMap<EPBItemGradeType, FLinearColor> LinearColorMap;
};

UCLASS()
class UPBItemList_Base : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemType ItemType;
	UPROPERTY(EditAnywhere)
	TArray<FName> ItemList;
};

UCLASS()
class UPBItemListWidget_FieldMod : public UPBItemList_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemList_Character : public UPBItemList_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemList_CharacterAppearance : public UPBItemList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBSkinClass SkinClass;
};

UCLASS()
class UPBItemList_CharacterSkinPainting : public UPBItemList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBNameArray> SkinIDAndSkinPaintingID;
};

UCLASS()
class UPBItemList_WeaponOrnament : public UPBItemList_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemList_WeaponPart : public UPBItemList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPartSlotType WeaponSlotType;
};

UCLASS()
class UPBItemList_WeaponPartSkinPainting : public UPBItemList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBNameArray> WeaponPartSkinAndPainting;
};

UCLASS()
class UPBItemList_WeaponSuite : public UPBItemList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBNameArray> SuiteAndPainting;
};

UCLASS()
class UPBItemQuotaWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 ItemQuota;
};

UCLASS()
class UPBItemSkinPanel : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemSkinWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBItemType ItemType;
};

UCLASS()
class UPBItemWidget_Character : public UPBItemWidget_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> RoleTexture;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> SignTexture;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UMaterialInstance> CharacterAvatar;
};

UCLASS()
class UPBItemWidget_CharacterSkin : public UPBItemWidget_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemWidget_CharacterSkinPainting : public UPBItemWidget_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemWidget_Inventory : public UPBItemWidget_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemWidget_Weapon : public UPBItemWidget_Inventory
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemWidget_WeaponBase : public UPBItemWidget_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemWidget_WeaponPart : public UPBItemWidget_WeaponBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemWidget_WeaponPartPainting : public UPBItemWidget_WeaponBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBItemWidget_WeaponPartSkin : public UPBItemWidget_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBJetpackSkin_Base : public UPBCharacterSkinBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBJetpackSkin_Material : public UPBJetpackSkin_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBJetpackSkin_Mesh* JetpackMesh;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBSkinMaterialDetailV1> SlotAndMaterialInfoMap;
};

UCLASS()
class UPBJetpackSkin_Mesh : public UPBJetpackSkin_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* StaticMesh;
};

UCLASS()
class UPBKeyBindingOptionItemWidget : public UPBOptionItemBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBKeyBindingWidget> PBKeyBindingMaskClass;
	UPROPERTY(EditAnywhere)
	UPBKeyBindingWidget* MaskWidget;
	UPROPERTY(EditAnywhere)
	EInputDevice InputDevice;
	UPROPERTY(EditAnywhere)
	TArray<FKeyBindData> KeyBindDataArray;
	UPROPERTY(EditAnywhere)
	int32 CurrentIndex;
};

UCLASS()
class UPBKeyBindingWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FKey> InvalidKeys;
	UPROPERTY(EditAnywhere)
	EInputDevice InputDevice;
};

UCLASS()
class UPBKeyboardInputSettings : public UPBInputSettings
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBKillerInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerState* KillerState;
	UPROPERTY(EditAnywhere)
	int32 PlayerLevel;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> PlayerDogTag;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> PlayerCard;
};

UCLASS()
class UPBLauncherWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBLauncher* OwningLauncher;
	UPROPERTY(EditAnywhere)
	EPBLauncherPosition LauncherPosition;
};

UCLASS()
class UPBLevelStreamingConditional : public ULevelStreaming
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBLevelUpWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCareerManager* PBCareerManager;
	UPROPERTY(EditAnywhere)
	bool bReachTheHighestLevel;
	UPROPERTY(EditAnywhere)
	int32 GainedEXP;
	UPROPERTY(EditAnywhere)
	int32 OriginalLevel;
	UPROPERTY(EditAnywhere)
	int32 CurrentLevel;
	UPROPERTY(EditAnywhere)
	int32 MaxLevel;
	UPROPERTY(EditAnywhere)
	int32 EXPInOriginalLevel;
	UPROPERTY(EditAnywhere)
	int32 EXPInCurrentLevel;
	UPROPERTY(EditAnywhere)
	TMap<int32, int32> CharacterLevelUpExpMap;
};

UCLASS()
class UPBLimitedTimeLoginActivityPageWidget : public UPBPopupPageWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBListCSTM_Base : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBListCSTM_CharacterAppearance : public UPBItemList_CharacterAppearance
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBListCSTM_CharacterSkinPainting : public UPBItemList_CharacterSkinPainting
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBListCSTM_Inventory : public UPBItemList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType CharacterSlotType;
};

UCLASS()
class UPBListCSTM_WeaponOrnament : public UPBItemList_WeaponOrnament
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBListCSTM_WeaponPart : public UPBItemList_WeaponPart
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBListCSTM_WeaponPartSkinPainting : public UPBItemList_WeaponPartSkinPainting
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPartSlotType WeaponSlotType;
};

UCLASS()
class UPBListCSTM_WeaponSuite : public UPBItemList_WeaponSuite
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBLobbyManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float DeployingTimeOutTime;
	UPROPERTY(EditAnywhere)
	float PrepareToEngageTimeOutTime;
	UPROPERTY(EditAnywhere)
	APBLobbyBeaconListener* PBLobbyBeaconHostListener;
	UPROPERTY(EditAnywhere)
	APBLobbyBeaconHost* PBLobbyBeaconHost;
	UPROPERTY(EditAnywhere)
	APBLobbyBeaconClient* PBLobbyBeaconClient;
	// ---- bp-a r42 online-stack port: SDK delegate surface (beacon pointers above stay dead code:
	// the official protocol does not use beacons -- gap_audit.md 1.2) ----
	TArray<FScriptDelegate> OnLobbyInfoUpdate;
	TArray<FScriptDelegate> OnPlayerJoinedDelegate;
	TArray<FScriptDelegate> OnPlayerLeftDelegate;
	TArray<FScriptDelegate> OnLobbyStartedDelegate;
	TArray<FScriptDelegate> OnLobbyTimeUpdateDelegate;
	TArray<FScriptDelegate> OnLobbyStateUpdateDelegate;
	TArray<FScriptDelegate> OnLobbyPlayersUpdateDelegate;
	TArray<FScriptDelegate> OnStartWaitingPlayerDelegate;
	TArray<FScriptDelegate> OnPrepareToEngageTimeOutDelegate;
	TArray<FScriptDelegate> OnDeployingTimeOutDelegate;
	TArray<FScriptDelegate> OnOutdatedClientDelegate;
	// lobby RPC hooks (main-menu batch is auto-sent by the worker after the handshake; these are the
	// on-demand lattice: operating events / progress / login record / notifications / currency / profile)
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineEnterHall();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineQueryNotifications();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineQueryAssets();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineGetPlayerArchive();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineQueryCurrency();
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	bool PBOnlineIsInHall() const;
	// r43 presence state machine entry points: InShowRoom (weapon customization) / InShootingRange
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineEnterShowRoom();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineEnterShootingRange();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineLeaveShootingRange();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineTravelToGameServer();
};

UCLASS()
class UPBLocalPathWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsFirst;
};

UCLASS()
class UPBLocalPlayer : public ULocalPlayer
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	UPBUserObject* GetLocalUserObject();
	// ---- end PBRecomp native getters (task-11 r32) ----
	// E-stage: restored from Dumper SDK (generator omitted field/methods)
	UPROPERTY(EditAnywhere)
	FConfirmInfo CurrentConfirmInfo;
	void OnlyCloseConfirmPage();
	void ClickButton(bool bClickConfirm);
	UPROPERTY(EditAnywhere)
	UPBPersistentUser* PersistentUser;
	UPROPERTY(EditAnywhere)
	EPBPlayerStatus CurrentPlayerStatus;
	UPROPERTY(EditAnywhere)
	TArray<FString> CacheStatusStrs;
	UPROPERTY(EditAnywhere)
	float SendStatusToServerInterval;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UWorld> MainMenuLevel;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UWorld> RangeLevel;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UWorld> ShowRoomLevel;
	UPROPERTY(EditAnywhere)
	TMap<FName, TSoftObjectPtr<UWorld>> TutorialLevels;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UWorld> BenchmarkLevel;
	UPROPERTY(EditAnywhere)
	TArray<FGameActivityGameMode> TheMappingOfGameActivityToMatchmakingGameModeName;
	UPROPERTY(EditAnywhere)
	UPBUserObject* LocalUserObject;
};

UCLASS()
class UPBLogicServerLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	// ---- bp-a r42 online-stack port: -LogicServerURL + chain status helpers ----
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	static FString PBOnlineGetLogicServerURL();
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	static FString PBOnlineGetPlayerId();
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	static bool PBOnlineIsChainConnected();
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	static FString PBOnlineGetGateEndpoint();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	static bool PBOnlineBeginLogin();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	static void PBOnlineEndLogin();
	// r43: current presence state (InHall/InMatching/InShowRoom/InShootingRange; "" when no chain)
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	static FString PBOnlineGetPresence();
};

UCLASS()
class UPBLoginActivityDateCardWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	uint8 Date;
	UPROPERTY(EditAnywhere)
	EPBLoginActivityRewardState RewardState;
};

UCLASS()
class UPBLoginGateWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBLoginWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBLoginState CurrenLoginState;
};

UCLASS()
class UPBMVPCineCameraComponent : public UCineCameraComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMVPInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerState* MVPState;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> CharacterTexture;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> PlayerDogTag;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> PlayerCard;
};

UCLASS()
class UPBMainMenuBase : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMainMenuLayout : public UPBCommonUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* MenuStack;
	UPROPERTY(EditAnywhere)
	UObject* InGameMenuStack;
	UPROPERTY(EditAnywhere)
	UObject* PromptStack;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonActivatableWidget> MenuGuardianClass;
};

UCLASS()
class UPBMainMenuManager : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native round33 (task-11) ----
	void PushNormalPrompt(TSubclassOf<UCommonActivatableWidget> ActivatableWidgetClass);
	// ---- end PBRecomp native round33 (task-11) ----
	// E-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	void ReturnPrevious(class UCommonActivatableWidget* CurrentWidget);
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	void PushInGameMenu(TSubclassOf<class UCommonActivatableWidget> ActivatableWidgetClass);
	// E-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	void InGameReturnPrevious(class UCommonActivatableWidget* CurrentWidget);
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBPageWidget> MainMenuClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBPageWidget> FinalSettleClass;
	UPROPERTY(EditAnywhere)
	TArray<FName> PageNameArray;
	UPROPERTY(EditAnywhere)
	TMap<FName, TSubclassOf<UPBPageWidget>> PageWidgetMap;
	UPROPERTY(EditAnywhere)
	TArray<FName> PopUpArray;
	UPROPERTY(EditAnywhere)
	UPBPageWidget* TopPage;
	UPROPERTY(EditAnywhere)
	UPBPageWidget* MainMenuBase;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBMainMenuLayout> MainMenuLayOutClass;
	UPROPERTY(EditAnywhere)
	UPBMainMenuLayout* MainMenuLayout;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonActivatableWidget> ActivatablePromptWidgetClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonActivatableWidget> MainMenuWidgetClass;
	UPROPERTY(EditAnywhere)
	UObject* NewWorld;
};

UCLASS()
class UPBMainMenuPathWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> PathNameArray;
	UPROPERTY(EditAnywhere)
	TMap<FName, FText> PathDisplayTextMap;
};

UCLASS()
class UPBMainMenuWarpper : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMainMenuWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impls)
	void BackLastFocus();
	void ToShow();
	UPROPERTY(EditAnywhere)
	UObject* FocusChangeSound;
	UPROPERTY(EditAnywhere)
	UObject* BackSound;
};

UCLASS()
class UPBMarkableComponent_Domination : public UPBDynamicMarkableComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMarkerManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> SensorMarkedArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> SharedMarkedArray;
	UPROPERTY(EditAnywhere)
	TMap<UPBDynamicMarkableComponent*, FPBMarkableData> MarkableSharedDataMap;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> MarkedArray;
	UPROPERTY(EditAnywhere)
	TMap<UPBDynamicMarkableComponent*, FPBMarkableData> MarkableVisionDataMap;
	UPROPERTY(EditAnywhere)
	TArray<UPBMarkableComponent*> LocalMarkedArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBMarkableComponent*> LocalPendingMarkArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBHeatComponent*> HeatComponentArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBMarkableComponent*> MarkableArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> DynamicMarkableArray;
	UPROPERTY(EditAnywhere)
	TMap<APBPlayerState*, float> LastMarkedOtherTime;
	UPROPERTY(EditAnywhere)
	TMap<UPBDynamicMarkableComponent*, FPBMarkableHUDInfo> InfoMap;
	UPROPERTY(EditAnywhere)
	TMap<UPBDynamicMarkableComponent*, UPBIndicator*> ForceMarkedMap;
	UPROPERTY(EditAnywhere)
	TMap<UPBDynamicMarkableComponent*, UPBIndicator*> VisionMarkedMap;
	UPROPERTY(EditAnywhere)
	TMap<UPBMarkableComponent*, UPBIndicator*> IndicatorMap;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> MissileTrackArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> MarkableArray_Async;
};

UCLASS()
class UPBMatchGoalScoreWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMatchStateWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> ModeBadge;
	UPROPERTY(EditAnywhere)
	int32 RemainingTime;
	UPROPERTY(EditAnywhere)
	bool bDisplayRemainingTime;
};

UCLASS()
class UPBMatchmakingPolicy : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMatchmakingGatheringPolicy : public UPBMatchmakingPolicy
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBSearchPass* SearchPass;
};

UCLASS()
class UPBMatchmakingListeningPolicy : public UPBMatchmakingPolicy
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMatchmakingManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FString> RegionNameArrayForMatchmaking;
	UPROPERTY(EditAnywhere)
	UPBMatchmakingPolicy* MatchmakingPolicy;
	// ---- bp-a r42 online-stack port: SDK delegate surface + matchmaking trio ----
	TArray<FScriptDelegate> OnMatchmakingStateChangedDelegate;
	TArray<FScriptDelegate> OnPlayerJoinGameDelegate;
	TArray<FScriptDelegate> OnChangeModeToSearch;
	TArray<FScriptDelegate> OnRegionsForMatchmakingChanged;
	TArray<FScriptDelegate> OnAvailableMatchmakingregionListUpdated;
	// StartUnityMatchmaking always carries Payload.MatchmakingRequestorUserId (audit 5.3 / crash fix 779efab)
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineStartMatchmaking(const FString& GameMode);
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineQueryMatchmaking();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineStopMatchmaking();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineQueryMatchmakingRegion();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineQueryPlayList();
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	int32 PBOnlineLastMatchmakingError() const;
	// last ticket state learned from the server's JSON pushes (CreateTicketServerCall / QueryTicketServerCall)
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	FString PBOnlineGetTicketId() const;
	UFUNCTION(BlueprintPure, Category = "PBRecomp|Online")
	FString PBOnlineGetGameServerIP() const;
	// r43: travel-to-DS after a found ticket (gameServerIP from the QueryTicketServerCall push)
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineTravelToGameServer();
};

UCLASS()
class UPBMatchmakingRegion : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsInQos;
	UPROPERTY(EditAnywhere)
	int32 RegionPing;
};

UCLASS()
class UPBMatchmakingRegionList : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FString> RegionNameArrayForMatchmaking;
};

UCLASS()
class UPBMatchmakingRegionsWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBMatchmakingRegionInfo> AvailableMatchmakingregionInfoArray;
	UPROPERTY(EditAnywhere)
	TArray<FString> MatchmakingRegionNameArrayForMatchmaking;
};

UCLASS()
class UPBMatchmakingSpecifyPolicy : public UPBMatchmakingPolicy
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMaterialModifierAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* OverrideMaterial;
	UPROPERTY(EditAnywhere)
	TMap<FName, float> ScalarParameters;
	UPROPERTY(EditAnywhere)
	TMap<FName, FLinearColor> ColorParameters;
};

UCLASS()
class UPBMatineeCameraShake : public UMatineeCameraShake
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMedalListWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCareerManager* PBCareerManager;
	UPROPERTY(EditAnywhere)
	TArray<FName> GainedMedals;
};

UCLASS()
class UPBMedalWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCareerManager* PBCareerManager;
	UPROPERTY(EditAnywhere)
	int32 Count;
	UPROPERTY(EditAnywhere)
	int32 GainedScore;
	UPROPERTY(EditAnywhere)
	UObject* MedalIcon;
};

UCLASS()
class UPBMeleeWeaponSkin_Base : public UPBEquipmentSkinBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMeleeWeaponSkin_Material : public UPBMeleeWeaponSkin_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBMeleeWeaponSkin_Mesh* MeleeWeaponMesh;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBSkinMaterialDetailV1> SlotAndMaterialInfoMap;
};

UCLASS()
class UPBMeleeWeaponSkin_Mesh : public UPBMeleeWeaponSkin_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SkeletalMesh;
};

UCLASS()
class UPBMemberInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* DefaultAvatarImage;
};

UCLASS()
class UPBMenuItemWidgetStyle : public USlateWidgetStyleContainerBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMenuSoundsWidgetStyle : public USlateWidgetStyleContainerBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMenuWidgetStyle : public USlateWidgetStyleContainerBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMeshAsset : public UDataAsset
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMeshModifierBaseAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, UPBMaterialModifierAsset*> OverrideMaterialsMap;
	UPROPERTY(EditAnywhere)
	UPBMaterialModifierAsset* OverrideMaterial;
	UPROPERTY(EditAnywhere)
	bool bOverrideAllSlot;
};

UCLASS()
class UPBMeshWidget : public UWidget
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	UObject* GetUserWidget();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	TArray<USlateVectorArtData*> TrailMeshAsset;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> WidgetClass;
	UPROPERTY(EditAnywhere)
	UObject* SourceMesh;
	UPROPERTY(EditAnywhere)
	TArray<FVector> SavedSourceMeshPosition;
	UPROPERTY(EditAnywhere)
	UObject* UsedUserWidget;
	UPROPERTY(EditAnywhere)
	UObject* RenderTarget;
	UPROPERTY(EditAnywhere)
	UObject* EMPGlitchInterval;
	UPROPERTY(EditAnywhere)
	float EMPStaticNoiseStrength;
	UPROPERTY(EditAnywhere)
	float EMPColorSplit;
};

UCLASS()
class UPBMessageBaseWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float ZoomHideTime;
};

UCLASS()
class UPBMiniMapNode : public UUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBMobilityHeatComponent : public UPBHeatComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBModeRule : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBGameMode* GameMode;
};

UCLASS()
class UPBNewItemPageWidget : public UPBPopupPageWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBRewardItem> RewardItemArray;
};

UCLASS()
class UPBNiagaraPoolManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBNormalActivityWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBActivityQuestBaseInfo> ActivityQuestArray;
};

UCLASS()
class UPBNormalDamageType : public UPBDamageType
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBNotificationBannerWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* BackgroundImgTexture;
};

UCLASS()
class UPBNotificationCardWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* BackgroundImgTexture;
};

UCLASS()
class UPBNotificationPageWidget : public UPBPopupPageWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBNotification> NotificationArray;
};

UCLASS()
class UPBOnlineSessionClient : public UOnlineSessionClient
{
	GENERATED_BODY()
public:
	// ---- bp-a r42 online-stack port (PBOnlineStack.h/.cpp) ----
	// SDK: no properties/functions on this class (gap_audit.md 1.2 shell table) -> the port hangs the
	// login-chain lifecycle here: Start -> HTTP /connectServer -> gate 6969 JWT handshake -> batch ->
	// 15s QueryPresence heartbeat. Chain state lives in the worker (PBRecompOnline::GetWorker()).
	void PBOnlineStartChain(const FString& LogicServerURL);
	void PBOnlineStopChain();
	bool PBOnlineIsChainAlive() const;
	bool PBOnlineHandshakeSucceeded() const;
	static FString PBOnlineResolveLogicServerURL();
	// r43: travel-to-DS (ClientTravel to the ticket's gameServerIP; game-thread pump)
	bool PBOnlineTravelToGameServer();
};

UCLASS()
class UPBOperatorSkin_Base : public UPBCharacterSkinBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBOperatorSkin_Material : public UPBOperatorSkin_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBOperatorSkin_MeshBase* OperatorMesh;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBSkinMaterialDetailV1> SlotAndMaterialInfoMap;
};

UCLASS()
class UPBOperatorSkin_MeshBase : public UPBOperatorSkin_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBOperatorSkin_Mesh1P : public UPBOperatorSkin_MeshBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* HandLeftSkeletalMesh;
	UPROPERTY(EditAnywhere)
	UObject* HandRightSkeletalMesh;
};

UCLASS()
class UPBOperatorSkin_Mesh3P : public UPBOperatorSkin_MeshBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SkeletalMesh;
};

UCLASS()
class UPBOperatorStoryPage : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBOptionBaseWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bSelected;
	UPROPERTY(EditAnywhere)
	EPBOptionsTypes OptionType;
	UPROPERTY(EditAnywhere)
	bool bIsValid;
	UPROPERTY(EditAnywhere)
	bool bConfigurable;
	UPROPERTY(EditAnywhere)
	bool bIsOptionGroup;
	UPROPERTY(EditAnywhere)
	UPBOptionBaseWidget* ParentOptionWidget;
	UPROPERTY(EditAnywhere)
	TArray<UPBOptionBaseWidget*> ExtraOptionWidgetArray;
	UPROPERTY(EditAnywhere)
	bool bExtraOptionCollapsible;
	UPROPERTY(EditAnywhere)
	bool bShowExtraOption;

	// ---- bp-a (task-9) r4: option cluster native surface (SDK 18303) ----
	void SetConfigurable(bool bInConfigurable);
};

UCLASS()
class UPBOptionGroupSettingOption : public UPBSettingOption
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBOptionalSlotWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBDisplayActor* DisplayActorInSlot;
	UPROPERTY(EditAnywhere)
	int32 SlotIndex;
};

UCLASS()
class UPBOptions : public UEngineSubsystem
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impls)
	EInputDevice GetCurrentActivateInputDevice(bool bOnlyGamepad);
	TArray<FKey> GetKeysOfInput(FName Input, float AxisScale, bool bUseSpecificDevice, EInputDevice SpecificInputDevice);
	void ResetGameUserSettings(FName OptionName, EPBOptionsTypes Type);
	void ResetInputKey(EInputDevice InputDevice, FName InputName);
	// round 24 (fname): shipping UFUNCTION (exec thunk 0x18349C0 -> native 0x169A980):
	// true when any UPBSettingOption in SettingOptionMap has bIsDirty set. Plain method in the
	// recompiled port (no BP ubergraph calls it yet).
	bool HasAnyChanged();
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impls)
	float GetFloatOption(FName OptionName);
	void SetFloatOption(FName OptionName, float Value);
	// native thunk 0x1833ED0 -> 0x16969A0 (GetBoolOption) and 0x18341B0 -> 0x1697630 (GetEnumOption),
	// 0x18339E0?/0x16B2330 (SetBoolOption), 0x16B24A0 (SetEnumOption): FName-literal chains in
	// PBRecompNativeOptions.cpp (see RE/out/native_work/option_chains.tsv).
	bool GetBoolOption(FName OptionName);
	uint8 GetEnumOption(FName OptionName);
	void SetBoolOption(FName OptionName, bool Value);
	void SetEnumOption(FName OptionName, uint8 Value);
	void SaveOptions();
	UPROPERTY(EditAnywhere)
	EInputDevice CurrentInputDevice;
	UPROPERTY(EditAnywhere)
	UObject* XBOXTable;
	UPROPERTY(EditAnywhere)
	UObject* PS4Table;
	UPROPERTY(EditAnywhere)
	UObject* PCTable;
	UPROPERTY(EditAnywhere)
	UObject* XBOXImageTable;
	UPROPERTY(EditAnywhere)
	UObject* PS4ImageTable;
	UPROPERTY(EditAnywhere)
	UObject* PCImageTable;
	UPROPERTY(EditAnywhere)
	UObject* BoolOptionTable;
	UPROPERTY(EditAnywhere)
	UObject* FloatOptionTable;
	UPROPERTY(EditAnywhere)
	UObject* EnumOptionTable;
	UPROPERTY(EditAnywhere)
	UPBKeyboardInputSettings* KeyboardInputSettings;
	UPROPERTY(EditAnywhere)
	UPBXBOXInputSettings* XBOXInputSettings;
	UPROPERTY(EditAnywhere)
	UPBPS4InputSettings* PS4InputSettings;
	UPROPERTY(EditAnywhere)
	UObject* InputSettings;
	UPROPERTY(EditAnywhere)
	UProjectBoundaryUserSettings* PBGameUserSettings;
	UPROPERTY(EditAnywhere)
	TMap<FName, bool> PendingSaveBoolOptionMap;
	UPROPERTY(EditAnywhere)
	TMap<FName, float> PendingSaveFloatOptionMap;
	UPROPERTY(EditAnywhere)
	TMap<FName, uint8> PendingSaveEnumOptionMap;
	UPROPERTY(EditAnywhere)
	TSet<FName> PendingSaveOptions;
	UPROPERTY(EditAnywhere)
	int32 CPULevel;
	UPROPERTY(EditAnywhere)
	int32 GPULevel;
	UPROPERTY(EditAnywhere)
	float SeniorDevice;
	UPROPERTY(EditAnywhere)
	float MediumDevice;
	UPROPERTY(EditAnywhere)
	int32 SeniorGPURank;
	UPROPERTY(EditAnywhere)
	int32 MediumGPURank;
	UPROPERTY(EditAnywhere)
	float SeniorVideoMemory;
	UPROPERTY(EditAnywhere)
	float MediumVideoMemory;
	UPROPERTY(EditAnywhere)
	int32 MediumCoresNum;
	UPROPERTY(EditAnywhere)
	int32 LowCoresNum;
	UPROPERTY(EditAnywhere)
	UPBSettingOptionNode* TreeRoot;
	UPROPERTY(EditAnywhere)
	TMap<FName, UPBSettingOption*> SettingOptionMap;
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPBSettingOptionData> SettingOptionDataAsset;
	UPROPERTY(EditAnywhere)
	UPBSettingOptionData* SettingOptionData;
};

UCLASS()
class UPBOptionsWidgetStyle : public USlateWidgetStyleContainerBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBOriginalSoundTrackWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPS4InputSettings : public UPBInputSettings
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPageButtonWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsUniquePage;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonActivatableWidget> PageClass;
};

UCLASS()
class UPBPanelCSTM_Base : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float OpenRangeDelayTime;
};

UCLASS()
class UPBPanelCSTM_EditCharacterSlot : public UPBPanelCSTM_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType EditingCharacterSlot;
};

UCLASS()
class UPBPanelCSTM_EditWeaponSlot : public UPBPanelCSTM_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPartSlotType EditingWeaponSlotType;
};

UCLASS()
class UPBPartyManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UPBUserObject*> PartyMemberObjects;
	// ---- bp-a r42 online-stack port: SDK delegates + party RPC hooks ----
	// TMulticastInlineDelegate<void()> port approximation (FScriptDelegate arrays, no subscribers yet)
	TArray<FScriptDelegate> OnPromoteMemberInMatchmakingDelegate;
	TArray<FScriptDelegate> OnCreatePartySuccessfullyDelegate;
	TArray<FScriptDelegate> OnJoinPartyFinishedNativeDelegate;
	TArray<FScriptDelegate> OnPromoteMemberFinishedNativeDelegate;
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlinePartyCreate();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlinePartyGet();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineSetPresence(const FString& Presence);
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlineQueryPresence();
	UFUNCTION(BlueprintCallable, Category = "PBRecomp|Online")
	bool PBOnlinePartyReady();
};

UCLASS()
class UPBPartyWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UPBUserObject*> PartyMemberObjects;
};

UCLASS()
class UPBPathFindingDataLoader : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPathFollowingComponent : public UPathFollowingComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPelletManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBPellet*> PelletsPool;
};

UCLASS()
class UPBPersistentUser : public USaveGame
{
	GENERATED_BODY()
public:


	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	bool bDirty;   // native 0x44 (SetDirty: mov byte[rcx+0x44],1; 0x1843DA0; schema missing -> port name)
	void SetDirty();
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	UPROPERTY(EditAnywhere)
	bool bIsFirstEnterGame;
	UPROPERTY(EditAnywhere)
	TMap<FString, FPBGameSavedNotificationData> NotificationMap;
	UPROPERTY(EditAnywhere)
	TMap<FString, FDateTime> LastLoginGateTimeMap;
	UPROPERTY(EditAnywhere)
	TSet<FName> ProgressionReads;
	UPROPERTY(EditAnywhere)
	TArray<FString> ConfirmedMatchmakingRegionInfo;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBModeToSearch> AttemptSearchGameModes;
	UPROPERTY(EditAnywhere)
	int32 BoundaryCoin;
	UPROPERTY(EditAnywhere)
	int32 SpaceCoin;
	UPROPERTY(EditAnywhere)
	int32 SpaceCoinFromMatch;
	UPROPERTY(EditAnywhere)
	int32 SpaceCoinFromMatchLimit;
};

UCLASS()
class UPBPersonalDataWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPlayerInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 PlayerInfoIndex;
	UPROPERTY(EditAnywhere)
	EPBTeamSelectType TeamCamp;
	UPROPERTY(EditAnywhere)
	APBPlayerState* CurrentPlayerState;
};

UCLASS()
class UPBPlayerListWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 MaxPlayerNum;
	UPROPERTY(EditAnywhere)
	EPBSortMethodType SortMethod;
	UPROPERTY(EditAnywhere)
	EPBPlayerlistSortBy SortFactor;
	UPROPERTY(EditAnywhere)
	EPBTeamSelectType TeamID;
};

UCLASS()
class UPBPlayerWidget_PartyMember : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPlayerWidget_RecentPlayer : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPlaylistItemWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPlaylistManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPodSkin_Base : public UPBEquipmentSkinBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPodSkin_Material : public UPBPodSkin_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBPodSkin_Mesh* PodMesh;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBSkinMaterialDetailV1> SlotAndMaterialInfoMap;
};

UCLASS()
class UPBPodSkin_Mesh : public UPBPodSkin_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* StaticMesh;
};

UCLASS()
class UPBPopUpWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FText> OptionTitleTexts;
};

UCLASS()
class UPBPreOrderFailTipWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBPrerequisiteBaseWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBUserWidget* NowDisplayPrerequisitUI;
};

UCLASS()
class UPBPrerequisiteManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBDisplayLogoWidget> DisplayLogoClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBEnterGameWidget> EnterGameClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBUpdateWidget> UpdateClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBEULAWidget> EULAClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPBGameWarningWidget> GameWarningClass;
};

UCLASS()
class UPBProfileInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBProfileCharacterInfoWidget : public UPBProfileInfoWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UTexture2D> RoleIcon;
};

UCLASS()
class UPBProfileGeneralWidget : public UPBProfileInfoWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBProfileWeaponDataWidget : public UPBProfileInfoWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* WeaponIcon;
};

UCLASS()
class UPBProgressActivityWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressActivityReward> ProgressActivityRewardArray;
	UPROPERTY(EditAnywhere)
	TArray<FPBActivityQuestBaseInfo> ProgressActivityQuestArray;
	UPROPERTY(EditAnywhere)
	int32 GainedPoints;
};

UCLASS()
class UPBProgression : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBQuest* Quest;
	UPROPERTY(EditAnywhere)
	EPBProgressionType Type;
	UPROPERTY(EditAnywhere)
	TArray<UPBProgression*> PreProgressionArray;
	UPROPERTY(EditAnywhere)
	bool Inherit;
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressionItem> ItemArray;
	UPROPERTY(EditAnywhere)
	uint8 Index_0;
	UPROPERTY(EditAnywhere)
	TArray<FPBQuestEventInfo> EventArray;
	UPROPERTY(EditAnywhere)
	EPBQuestModuleState ProgressionState;
};

UCLASS()
class UPBProgressionManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UPBProgression*> LastUpdatedProgressionArray;
	UPROPERTY(EditAnywhere)
	TMap<FName, UPBProgression*> ProgressionMap;
	UPROPERTY(EditAnywhere)
	UPBQuestManager* QuestManager;
};

UCLASS()
class UPBProgressionOperatorCardWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* OperatorImage;
	UPROPERTY(EditAnywhere)
	UObject* OperatorIconImage;
	UPROPERTY(EditAnywhere)
	int32 Level;
	UPROPERTY(EditAnywhere)
	int32 Exp;
	UPROPERTY(EditAnywhere)
	int32 MaxEXP;
	UPROPERTY(EditAnywhere)
	EPBProgressionOperatorCardStatus Status;
};

UCLASS()
class UPBProgressionRewardItemWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 ItemAmount;
	UPROPERTY(EditAnywhere)
	UObject* ItemImageTexture;
	UPROPERTY(EditAnywhere)
	EPBProgressionRewardItemStatus Status;
	UPROPERTY(EditAnywhere)
	EPBItemGradeType Grade;
	UPROPERTY(EditAnywhere)
	UObject* SoftCurrencyIcon;
};

UCLASS()
class UPBProgressionRewardWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBProgression* Progression;
	UPROPERTY(EditAnywhere)
	int32 CurrentProgress;
	UPROPERTY(EditAnywhere)
	int32 TotalProgress;
	UPROPERTY(EditAnywhere)
	EPBProgressionRewardStatus Status;
	UPROPERTY(EditAnywhere)
	TArray<FPBProgressionItem> RewardItems;
};

UCLASS()
class UPBProgressionWeaponItemWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* Icon;
	UPROPERTY(EditAnywhere)
	EPBProgressionWeaponItemStatus Status;
};

// native round27 (popup report): prompt queue data-plane types. Plain C++ value types (nothing outside
// our code reads these objects; the recompiled layout does not mirror the 0x58B native entry).
struct FPBRecompPromptOption
{
	FText Text;                  // native option+0x00
	TDelegate<void()> OnClick;   // native option+0x18 (native captures {index, manager})
};

struct FPBRecompPromptEntry
{
	FText Title;                             // native entry+0x08
	FText Description;                       // native entry+0x20
	TArray<FPBRecompPromptOption> Options;   // native entry+0x38 (TArray<Option*>)
	TDelegate<void(class UWidget*)> OnExit;  // native entry+0x48
};

UCLASS()
class UPBPromptManager : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	// F-stage: SDK signature is TDelegate<void(int32)>; FScriptDelegate is the port approximation
	void PopUp(const class FText& MenuTitle, const class FText& MenuDescription, const TArray<class FText>& OptionTexts, const FScriptDelegate& InPromptOptionClick);
	// F-stage round 11: restored from PlayerController_BP ubergraph (generator omitted method)
	void ExitTutorialPopUp();
	// native round27 (popup): native fields at +0x30 / +0x40 / +0x50 (names are conventions; not in the
	// SDK dump). ULocalPlayerSubsystem is 0x30 bytes in UE4.27 -> these land at the native offsets.
	FScriptDelegate InPromptOptionClick;        // 0x30 (PopUp stores its 4th argument here)
	TArray<FPBRecompPromptEntry> PromptEntries; // 0x40 (TArray<Entry>, stride 0x58, Insert at index 0)
	bool bPromptShown = false;                  // 0x50 ("shown/attempted"; set when a manager was found)
};

UCLASS()
class UPBQosManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBQosPolicy* QosPolicy;
};

UCLASS()
class UPBQosPolicy : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBQuest : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBQuestType QuestType;
	UPROPERTY(EditAnywhere)
	TArray<FPBQuestEventInfo> EventArray;
	UPROPERTY(EditAnywhere)
	EEventLogicRelation EventLogicRelation;
};

UCLASS()
class UPBQuestManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, UPBQuest*> QuestMap;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBQuestProgress> ProgressionProgress;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBQuestProgress> LastProgressionProgress;
};

UCLASS()
class UPBRadioButtonPanelWidget : public UCanvasPanel
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UWidget*> OptionWidgetArr;
	UPROPERTY(EditAnywhere)
	UObject* SelectedOptionWidget;
	UPROPERTY(EditAnywhere)
	bool bIsControlledByParent;
	UPROPERTY(EditAnywhere)
	UPBRadioButtonPanelWidget* ParentRadioButtonPanel;
};

UCLASS()
class UPBRealNameVerifyWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBRealNameVerifyState CurrentRealNameVerifyState;
};

UCLASS()
class UPBRecentPlayerListWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FUniqueNetIdRepl> RecentPlayerList;
};

UCLASS()
class UPBRecoilComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float CenterSpeed;
	UPROPERTY(EditAnywhere)
	float CanCenterModifier;
	UPROPERTY(EditAnywhere)
	float SpringVerticalMass;
	UPROPERTY(EditAnywhere)
	float SpringVerticalStiffness;
	UPROPERTY(EditAnywhere)
	float SpringVerticalCriticalDampingFactor;
	UPROPERTY(EditAnywhere)
	float SpringHorizontalMass;
	UPROPERTY(EditAnywhere)
	float SpringHorizontalStiffness;
	UPROPERTY(EditAnywhere)
	float SpringHorizontalCriticalDampingFactor;
	UPROPERTY(EditAnywhere)
	ERecoilCenterType CenterType;
	UPROPERTY(EditAnywhere)
	float FixedDeltaTime;
	UPROPERTY(EditAnywhere)
	float CenteringMinTolerance;
	UPROPERTY(EditAnywhere)
	AActor* OwningPawn;
	UPROPERTY(EditAnywhere)
	UPBCharacterMovement* PBMovement;
	UPROPERTY(EditAnywhere)
	APBWeapon* OwningWeapon;
};

UCLASS()
class UPBRedemptionCodeWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsInProgress;
	UPROPERTY(EditAnywhere)
	TArray<FString> RewardItemIDArray;
};

UCLASS()
class UPBRedemptionNewItemWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBRefreshableActivityQuestWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBQuestModuleState State;
	UPROPERTY(EditAnywhere)
	int32 CompletedCount;
	UPROPERTY(EditAnywhere)
	int32 Requirement;
	UPROPERTY(EditAnywhere)
	TArray<FPBRewardItem> RewardItemArray;
	UPROPERTY(EditAnywhere)
	bool bCanRefresh;
};

UCLASS()
class UPBReplicationGraph : public UReplicationGraph
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UClass*> SpatializedClasses;
	UPROPERTY(EditAnywhere)
	TArray<UClass*> NonSpatializedChildClasses;
	UPROPERTY(EditAnywhere)
	TArray<UClass*> AlwaysRelevantClasses;
	UPROPERTY(EditAnywhere)
	UObject* GridNode;
	UPROPERTY(EditAnywhere)
	UObject* AlwaysRelevantNode;
};

UCLASS()
class UPBReplicationGraphNode_AlwaysRelevant_ForConnection : public UReplicationGraphNode
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	AActor* LastPawn;
};

UCLASS()
class UPBReplicationGraphNode_PlayerStateFrequencyLimiter : public UReplicationGraphNode
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBRichTextDecorator_ActionIcon : public URichTextBlockDecorator
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBRoleCustomizeWidget : public UUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBRoleSettleEXPWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBRoundInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBRuleBase : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBRuleSetsHelperFunctions : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSMConduit_GameEnd_Result : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBGameResult GameResult;
};

UCLASS()
class UPBSMConduit_HitInjuredVelocity : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float InjuredVelocity;
	UPROPERTY(EditAnywhere)
	EPBCondition Condition;
};

UCLASS()
class UPBSMConduit_HitIsADS : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsADS;
};

UCLASS()
class UPBSMConduit_ReceiveEMPDamage : public UPBEventConduit
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 MaxHitCountInOneLife;
};

UCLASS()
class UPBSMShowRoomInstance : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCustomizeLevel CustomizeLevel;
};

UCLASS()
class UPBSMStateShowRoomUI_Base : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> PageClass;
};

UCLASS()
class UPBSMState_EventEnd : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bTriggerEvent;
	UPROPERTY(EditAnywhere)
	bool bShutdown;
};

UCLASS()
class UPBScoreMessage : public ULocalMessage
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBScoreboardWidgetStyle : public USlateWidgetStyleContainerBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBScrollBox : public UScrollBox
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBDragScrollType DragScrollType;
};

UCLASS()
class UPBSearchPass : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSearchPassLocal : public UPBSearchPass
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSearchPassUnity : public UPBSearchPass
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSettingOptionData : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FText> OptionGroupMap;
	UPROPERTY(EditAnywhere)
	TMap<FName, TSubclassOf<UPBSettingOption>> OptionMap;
};

UCLASS()
class UPBSettingOptionNode : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UPBSettingOptionNode*> Children;
};

UCLASS()
class UPBSettingPageBaseWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FBottomTipInfo> BottomTipInfos;
};

UCLASS()
class UPBSettingWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native round33 (task-11) ----
	void HandleConfirmSaveOption(int32 Action);
	// ---- end PBRecomp native round33 (task-11) ----
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impls)
	void TrySave();
	void TryBack();
	void TryReset();
	void HandleLeaveOptionList();
	// F-stage: SDK signature is TDelegate<void()>; FScriptDelegate is the port approximation
	void CheckNeedToSave(const FScriptDelegate& InHoldEvent);
	// native +0x260: FScriptDelegate HoldEvent (stored while the save-confirm popup is pending;
	// cleared when CheckNeedToSave takes the no-dirty path and executes InHoldEvent).
	FScriptDelegate HoldEvent;
};

UCLASS()
class UPBShortChallengeWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bDefaultDisplay;
};

UCLASS()
class UPBShortRoleWidget : public UPBPageButtonWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBRoleName CurrentRoleName;
	UPROPERTY(EditAnywhere)
	bool bDefaultDisplay;
};

UCLASS()
class UPBShowRoomDebugWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FName> SkinIDList;
	UPROPERTY(EditAnywhere)
	TArray<FName> PaintingSkinIDList;
	UPROPERTY(EditAnywhere)
	EPBItemType DebugItemType;
};

UCLASS()
class UPBShowRoomManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<USMInstance> ShowRoomStateMachineClass;
	UPROPERTY(EditAnywhere)
	UObject* ShowRoomStateMachine;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayCharacter> DisplayCharacterClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayWeapon> DisplayWeaponClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayPod> DisplayPodClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayMeleeWeapon> DisplayMeleeWeaponClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayMobilityModule> DisplayMobilityClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayWeaponPart> DisplayWeaponPartClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayHeadOrnament> DisplayHeadOrnamentClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayArmBadge> DisplayArmBadgeClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBDisplayActor> DisplayNoneClass;
	UPROPERTY(EditAnywhere)
	TArray<APBDisplayActor*> CacheActorArray;
	UPROPERTY(EditAnywhere)
	TMap<FName, APBDisplayActor*> CacheActorMap;
	UPROPERTY(EditAnywhere)
	APBDisplayActor* ViewTarget;
	UPROPERTY(EditAnywhere)
	UObject* CurrentVisibleSkinThemeLevel;
};

UCLASS()
class UPBSignificanceManager : public USignificanceManager
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float MustTickRange;
	UPROPERTY(EditAnywhere)
	float InactiveTickInterval;
	UPROPERTY(EditAnywhere)
	TArray<FSignificanceThresholds> SignificanceThresholds;
};

UCLASS()
class UPBSingleRoleInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSkeletalMeshAsset : public UPBMeshAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SkeletalMesh;
};

UCLASS()
class UPBSkeletalMeshModifierAsset : public UPBMeshModifierBaseAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* SkeletalMesh;
};

UCLASS()
class UPBSkinManager : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSkinPaintingAsset : public UPBCustomMeshAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bIsOriginalSkinPainting;
};

UCLASS()
class UPBSkinSystemLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSlotWidget_Base : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 Index_0;
	UPROPERTY(EditAnywhere)
	bool bHaveNewFlag;
};

UCLASS()
class UPBSlotFieldModWidget_Inventory : public UPBSlotWidget_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType SpecifySlotType;
	UPROPERTY(EditAnywhere)
	EPBItemType SlotItemType;
	UPROPERTY(EditAnywhere)
	UObject* PreOrderItemTexture;
};

UCLASS()
class UPBSlotList_Base : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSlotListWidget_FieldMod : public UPBSlotList_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSlotList_Character : public UPBSlotList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<EPBCharacterSlotType> CharacterSlotTypeList;
};

UCLASS()
class UPBSlotList_CharacterSkin : public UPBSlotList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<EPBSkinClass> SkinClassList;
};

UCLASS()
class UPBSlotList_Character_ShowRoom : public UPBSlotList_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSlotList_Weapon : public UPBSlotList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<EPBPartSlotType> SlotList;
};

UCLASS()
class UPBSlotList_WeaponSkin : public UPBSlotList_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<EPBSkinClass> SkinClassList;
};

UCLASS()
class UPBSlotList_Weapon_ShowRoom : public UPBSlotList_Weapon
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FText> PartSlotTypeTextMap;
};

UCLASS()
class UPBSlotOptionsPanel : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSlotWidget_Character : public UPBSlotWidget_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType CharacterSlotType;
	UPROPERTY(EditAnywhere)
	int32 CharacterOwnedQuota;
	UPROPERTY(EditAnywhere)
	int32 EquippedItemQuota;
};

UCLASS()
class UPBSlotWidget_CharacterAppearance : public UPBSlotWidget_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBSkinClass AppearanceType;
};

UCLASS()
class UPBSlotWidget_Weapon : public UPBSlotWidget_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType CharacterSlotType;
	UPROPERTY(EditAnywhere)
	EPBPartSlotType WeaponSlotType;
};

UCLASS()
class UPBSlotWidget_WeaponAppearance : public UPBSlotWidget_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBSkinClass AppearanceType;
};

UCLASS()
class UPBSlotWidget_WeaponPartAppearance : public UPBSlotWidget_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType CharacterSlotType;
	UPROPERTY(EditAnywhere)
	EPBPartSlotType WeaponSlotType;
	UPROPERTY(EditAnywhere)
	EPBSkinClass SkinClass;
};

UCLASS()
class UPBSocialSystemWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSoundManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; record-only impls -
	// the audio backend is absent in this port, documented in docs/k2/progress.md)
	void ClearAllSoundsAndVoices();
	void ContinueToPlayCurrentBGMusic();
	void PauseCurrentBGMusic();
	void StopCurrentBGMusic();
	void StopInGameSoundByEventGroup(FName InEventGroup);
	void TriggerEvent_CharacterSound2D(const FName InSoundEventID);
	void TriggerEvent_CharacterSoundAttached(const FName InSoundEventID, class USceneComponent* AttachComponent, float VolumeMultiplier, float PitchMultiplier);
	void TriggerEvent_GameMusic(FName InMusicID);
	void TriggerEvent_InGameSoundAtLocation(const FName InSoundEventID, FName InEventGroup, const FVector& InLocation);
	void TriggerEvent_InGameSoundAttached(const FName InSoundEventID, FName InEventGroup, class USceneComponent* AttachComponent, EAttachLocation::Type LocationType);
	void TriggerEvent_UISound(const FName InSoundEventID);
	void TriggerOtherSoundEvent(FName InSoundEventID);
	void TriggerRoleSoundEvent(FName InSoundEventID, EPBRole InRoleType, class APBCharacter* InSpeaker);
	static void StopFlushingKeysWhenLostFocus(const UObject* WorldContextObject, bool NewStop);
	UPROPERTY(EditAnywhere)
	TArray<USoundBase*> AllSounds;
	UPROPERTY(EditAnywhere)
	TMap<bool, UAudioComponent*> MusicACMap;
	UPROPERTY(EditAnywhere)
	float FadeOutVolume;
	UPROPERTY(EditAnywhere)
	float FadeOutSpeed;
	UPROPERTY(EditAnywhere)
	float FadeInVolume;
	UPROPERTY(EditAnywhere)
	float FadeInSpeed;
	UPROPERTY(EditAnywhere)
	TMap<FName, UAudioComponent*> InGameSoundEffectMap;
	UPROPERTY(EditAnywhere)
	TMap<EPBCharacterSoundEffectType, UAudioComponent*> CharacterSoundEffectMap;
	UPROPERTY(EditAnywhere)
	UObject* TeammateSoundAttenuation;
	UPROPERTY(EditAnywhere)
	UObject* CommanderIntercomOpenSound;
	UPROPERTY(EditAnywhere)
	UObject* CommanderIntercomCommunicationSound;
	UPROPERTY(EditAnywhere)
	UObject* CommanderIntercomCloseSound;
	UPROPERTY(EditAnywhere)
	UObject* CommanderIntercomAC;
	UPROPERTY(EditAnywhere)
	UObject* TeammateIntercomOpenSound;
	UPROPERTY(EditAnywhere)
	UObject* TeammateIntercomCommunicationSound;
	UPROPERTY(EditAnywhere)
	UObject* TeammateIntercomCloseSound;
	UPROPERTY(EditAnywhere)
	UObject* TeammateIntercomAC;
	UPROPERTY(EditAnywhere)
	UObject* MasterSoundMixModifier;
	UPROPERTY(EditAnywhere)
	UObject* MasterSoundClass;
	UPROPERTY(EditAnywhere)
	UObject* MusicSoundMixModifier;
	UPROPERTY(EditAnywhere)
	UObject* MusicSoundClass;
	UPROPERTY(EditAnywhere)
	UObject* DialogSoundMixModifier;
	UPROPERTY(EditAnywhere)
	UObject* DialogSoundClass;
	UPROPERTY(EditAnywhere)
	UObject* EffectSoundMixModifier;
	UPROPERTY(EditAnywhere)
	UObject* EffectSoundClass;
	// native round13: BG-music fade state touched by ContinueToPlayCurrentBGMusic (0x1751040) /
	// PauseCurrentBGMusic (0x1771F60): offsets 0x104 (float), 0x108 (float), 0x10c (uint8 flags).
	// Not in the dumper schema -> names guessed.
	UPROPERTY(EditAnywhere)
	float CurrentBGMusicFadeVolume;
	UPROPERTY(EditAnywhere)
	float CurrentBGMusicFadeSpeed;
	UPROPERTY(EditAnywhere)
	uint8 BGMusicFadeFlags;

};

UCLASS()
class UPBSoundNodeVoice : public USoundNode
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSpaceSuitSkinBase : public UDataAsset
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSpaceSuitSkin1P : public UPBSpaceSuitSkinBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCustomMeshAsset* LeftHandCustomMeshAsset;
	UPROPERTY(EditAnywhere)
	UPBCustomMeshAsset* RightHandCustomMeshAsset;
};

UCLASS()
class UPBSpaceSuitSkin3P : public UPBSpaceSuitSkinBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBCustomMeshAsset* Mesh3PCustomMeshAsset;
	UPROPERTY(EditAnywhere)
	UPBCustomMeshAsset* JetpackCustomMeshAsset;
};

UCLASS()
class UPBSpectatorCameraComponent : public UCameraComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSphereComponent : public USphereComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<AStaticMeshActor>> SpawnStaticMeshesActors;
	UPROPERTY(EditAnywhere)
	TArray<float> SpawnPercentage;
	UPROPERTY(EditAnywhere)
	int32 SpawnMaxNum;
	UPROPERTY(EditAnywhere)
	float ScaleSizeMin;
	UPROPERTY(EditAnywhere)
	float ScaleSizeMax;
};

UCLASS()
class UPBSpringComponent : public UActorComponent
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native round34 (task-11) ----
	FVector PivotLocation;   // native 0x160 (0x1872740)
	FVector GetPivotLocation() const;
	// ---- end PBRecomp native round34 (task-11) ----
	UPROPERTY(EditAnywhere)
	bool DebugSwitch;
	UPROPERTY(EditAnywhere)
	bool LockSpringPivot;
	UPROPERTY(EditAnywhere)
	float MoveFriction;
	UPROPERTY(EditAnywhere)
	float PivotMass;
	UPROPERTY(EditAnywhere)
	float PivotVelocityZeroTolerance;
	UPROPERTY(EditAnywhere)
	float FixedDeltaTime;
};

UCLASS()
class UPBSquadWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBSquadType SquadType;
};

UCLASS()
class UPBStateMachine_BaseShow : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBStateMachine_Character : public UPBStateMachine_BaseShow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType EditingCharacterSlotType;
	UPROPERTY(EditAnywhere)
	EPBSkinClass EditingCharacterAppearanceType;
};

UCLASS()
class UPBStateMachine_CharacterList : public UPBStateMachine_BaseShow
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBStateMachine_Inventory : public UPBStateMachine_BaseShow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPartSlotType EditingWeaponSlotType;
};

UCLASS()
class UPBStateMachine_InventoryList : public UPBStateMachine_BaseShow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType EditingCharacterSlotType;
};

UCLASS()
class UPBStateMachine_WeaponPart : public UPBStateMachine_BaseShow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPartSlotType EditingWeaponSlotType;
};

UCLASS()
class UPBStateMachine_WeaponPartList : public UPBStateMachine_BaseShow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPartSlotType EditingWeaponSlotType;
};

UCLASS()
class UPBState_BaseShow : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBState_FocusCharacter : public UPBState_BaseShow
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBState_FocusCharacterAppearanceType : public UPBState_BaseShow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBSkinClass EditingCharacterAppearanceType;
	UPROPERTY(EditAnywhere)
	EPBSkinClass PreviewCharacterAppearanceType;
};

UCLASS()
class UPBState_FocusCharacterSlot : public UPBState_BaseShow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType PreviewCharacterSlotType;
};

UCLASS()
class UPBState_FocusInventory : public UPBState_BaseShow
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBState_FocusWeaponPart : public UPBState_BaseShow
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBState_FocusWeaponSlot : public UPBState_BaseShow
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBCharacterSlotType EditingCharacterSlotType;
	UPROPERTY(EditAnywhere)
	EPBPartSlotType PreviewWeaponSlotType;
};

UCLASS()
class UPBStaticMeshAsset : public UPBMeshAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* StaticMesh;
};

UCLASS()
class UPBStaticMeshComponent : public UStaticMeshComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBStaticMeshModifierAsset : public UPBMeshModifierBaseAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* StaticMesh;
};

UCLASS()
class UPBStoreManagerV2 : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 UserBoundaryCoin;
	UPROPERTY(EditAnywhere)
	int32 UserSpaceCoin;
};

UCLASS()
class UPBStorePage_Armory : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBStoreProductInfo> ArmoryProductArray;
};

UCLASS()
class UPBStorePage_Featured : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBStorePage_Special : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<FPBStoreProductInfo> BlackStoreProductArray;
	UPROPERTY(EditAnywhere)
	TArray<EPBProductPoolType> BlackStoreProductPoolArray;
};

UCLASS()
class UPBStunDamageType : public UPBDamageType
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBSystemLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	// E-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	static void SetGameData(class UObject* WorldContextObject, const FString& Key, const FString& Value);
};

UCLASS()
class UPBTargetType : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBTargetType_UseEventData : public UPBTargetType
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBTargetType_UseOwner : public UPBTargetType
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBTeamDisplayAsset : public UPBMaterialModifierAsset
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBTeamInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBTeamSelectType TeamSelectType;
	UPROPERTY(EditAnywhere)
	int32 TeamID;
};

UCLASS()
class UPBTeamManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBTeamDisplayAsset* EnemyTeamDisplayAsset;
	UPROPERTY(EditAnywhere)
	UPBTeamDisplayAsset* FriendTeamDisplayAsset;
	UPROPERTY(EditAnywhere)
	UPBTeamDisplayAsset* NeutralTeamDisplayAsset;
};

UCLASS()
class UPBThreatSystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UPBHeatComponent*> HeatThreats;
	UPROPERTY(EditAnywhere)
	TMap<UPBHeatComponent*, FVector> WeaponThreats;
};

UCLASS()
class UPBTitleCardWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBTopPlayerListWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBGameState* PBGameState;
	UPROPERTY(EditAnywhere)
	EPBTeamSelectType TeamSelectType;
	UPROPERTY(EditAnywhere)
	int32 TeamID;
	UPROPERTY(EditAnywhere)
	TArray<APBPlayerState*> PlayersArray;
};

UCLASS()
class UPBTopPlayerinfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBPlayerState* ListenedPBPlayerState;
	UPROPERTY(EditAnywhere)
	bool bIsSelf;
	UPROPERTY(EditAnywhere)
	EPBCamp CampFlag;
	UPROPERTY(EditAnywhere)
	EPBTeamMemberState TeamMemberState;
};

UCLASS()
class UPBWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	void UpdateMemberIcons();
	UPROPERTY(EditAnywhere)
	APBCharacter* PBCharacter;
};

UCLASS()
class UPBTopScoreBoardWidget : public UPBWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBTransformComponent : public USplineComponent
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	bool IsTransforming();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	UObject* TransformTarget;
	UPROPERTY(EditAnywhere)
	EPBTransformState CurrentTransformState;
	UPROPERTY(EditAnywhere)
	EPBTransformState PendingTransformState;
	UPROPERTY(EditAnywhere)
	UObject* TransformSpeedCurve;
	UPROPERTY(EditAnywhere)
	float IntervalTime;
	UPROPERTY(EditAnywhere)
	EPBTransformCompType TransformCompType;
	UPROPERTY(EditAnywhere)
	EPBHitFeedbackType HitFeedbackType;
	UPROPERTY(EditAnywhere)
	bool bOverrideRotation;
	UPROPERTY(EditAnywhere)
	UObject* RotationCurve;
};

UCLASS()
class UPBTransitionInstance_Base : public UObject
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBTrophyManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBTutorialManager : public UPBStateMachineManagerBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBUIFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBUnityMultiplayQosPolicy : public UPBQosPolicy
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBUnlockPointWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	int32 UnlockPoint;
	UPROPERTY(EditAnywhere)
	UPBArmoryManager* ArmoryManager;
};

UCLASS()
class UPBUpdateWidget : public UPBCommonActivatableWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBUserManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FString, UPBUserObject*> CachedUserObjectMap;
	UPROPERTY(EditAnywhere)
	TMap<FString, UTexture2D*> CacheUserAvatars;
};

UCLASS()
class UPBUserObject : public UPBGameObject
{
	GENERATED_BODY()
public:

	// ---- PBRecomp native getters (task-11 r32) ----
	UObject* GetAvatar();
	EPBOnlineState GetOnlineState();
	EPBPlayerStatus GetPlayerStatus();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	int32 PlayerLevel;
	UPROPERTY(EditAnywhere)
	UObject* PlayerLevelIcon;
	UPROPERTY(EditAnywhere)
	UObject* Avatar;
	UPROPERTY(EditAnywhere)
	EPBOnlineState OnlineState;
	UPROPERTY(EditAnywhere)
	EPBPlayerStatus PlayerStatus;
};

UCLASS()
class UPBVisionMarkingComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> InVisionArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> LocalForceMarkArray;
	UPROPERTY(EditAnywhere)
	TArray<UPBDynamicMarkableComponent*> InSharedArray;
	UPROPERTY(EditAnywhere)
	UObject* MarkingTimeCurve;
	UPROPERTY(EditAnywhere)
	float CylinderStartHeight;
	UPROPERTY(EditAnywhere)
	float CylinderHeight;
	UPROPERTY(EditAnywhere)
	float CylinderRadius;
	UPROPERTY(EditAnywhere)
	float ConeStartHeight;
	UPROPERTY(EditAnywhere)
	float ConeHeight;
	UPROPERTY(EditAnywhere)
	float ConeDegrees;
	UPROPERTY(EditAnywhere)
	float VisionMarkingTime;
	UPROPERTY(EditAnywhere)
	float VisionUnMarkingTime;
	UPROPERTY(EditAnywhere)
	float ShowIndicatorRadius;
	UPROPERTY(EditAnywhere)
	APBPlayerState* PlayerState;
};

UCLASS()
class UPBWarningWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	APBCharacter* Character;
};

UCLASS()
class UPBWeaponAttackSocket : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> WeaponAttackSockets;
};

UCLASS()
class UPBWeaponCrossHairWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponSkinBase : public UPBEquipmentSkinBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponCrosshairSkin : public UPBWeaponSkinBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBSkinMaterialDetailV1> SlotAndMaterialMap;
};

UCLASS()
class UPBWeaponDefaultConfig : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> EquippedPartIDMap;
};

UCLASS()
class UPBWeaponInfoWidget : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<float> SavedWeaponInfo;
};

UCLASS()
class UPBWeaponOrnamentSkin : public UPBWeaponSkinBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBOrnamentBase> WeaponOrnamentClass;
};

UCLASS()
class UPBWeaponPartManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	TMap<EPBPartSlotType, UPartDataHolderComponent*> GetWeaponSlotPartMap(const class APBWeapon* InWeapon);
	UPROPERTY(EditAnywhere)
	TMap<APBWeapon*, FWeaponSlotPartInfo> WeaponSlotMap;
	UPROPERTY(EditAnywhere)
	TArray<UClass*> CachedWeaponPartClassArray;
};

UCLASS()
class UPBWeaponPartOptionsPanel : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPartSlotType PartSlotType;
};

UCLASS()
class UPBWeaponPartOriginalMeshAsset : public UPBMeshAsset
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponPartSkinAsset : public UPBCustomMeshAsset
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponPartSkinPanel : public UPBUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	EPBPartSlotType PartSlotType;
};

UCLASS()
class UPBWeaponPartSkin_Base : public UPBWeaponSkinBase
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponPartSkin_Mesh : public UPBWeaponPartSkin_Base
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponPartSkin_MasterMesh : public UPBWeaponPartSkin_Mesh
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UObject* MeshAsset;
};

UCLASS()
class UPBWeaponPartSkin_Material : public UPBWeaponPartSkin_Base
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	UPBWeaponPartSkin_Mesh* WeaponPartMesh;
	UPROPERTY(EditAnywhere)
	TMap<FName, FPBSkinMaterialDetailV1> SlotAndMaterialInfoMap;
};

UCLASS()
class UPBWeaponPartSkin_OriginalMesh : public UPBWeaponPartSkin_Mesh
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponSkeletalMeshComponent : public UPBSkeletalMeshComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponSlotsPanel : public UPBUserWidget
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponSuit : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> PartSlotAndIDMap;
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> PartSlotAndSkinIDMap;
};

UCLASS()
class UPBWeaponSuitPaintingBase : public UDataAsset
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPBWeaponSuitPaintingCustom : public UPBWeaponSuitPaintingBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EPBPartSlotType, FName> SlotAndWeaponPartSkinPaintingIDMap;
};

UCLASS()
class UPBWidgetSwitcher : public UWidgetSwitcher
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	float Speed;
};

UCLASS()
class UPBWorldManagerV2 : public UWorldSubsystem
{
	GENERATED_BODY()
public:



	// ---- PBRecomp native complex-batch1 (task-11 r36) ----
	TArray<AActor*> GetCarriedComponentArray() const;
	TArray<APBCarriedObject*> GetCarriedObjectArray() const;
	TArray<APBFlagBase*> GetFlagBaseArray() const;
	TArray<APBTeamStart*> GetTeamStartSpotArray() const;
	TArray<APBTeamStartZone*> GetTeamStartZoneArray() const;
	// ---- end PBRecomp native complex-batch1 (task-11 r36) ----
	// ---- PBRecomp native getters (task-11 r32) ----
	AActor* GetOutboundPawn();
	// ---- end PBRecomp native getters (task-11 r32) ----
	UPROPERTY(EditAnywhere)
	APBWorldTimer* WorldTimer;
	UPROPERTY(EditAnywhere)
	TArray<APBProcPlane*> ProcPlanePool;
	UPROPERTY(EditAnywhere)
	TArray<APBCapturableZoneV2*> PBCapturableZoneArray;
	UPROPERTY(EditAnywhere)
	TArray<APBTeamStartZone*> PBTeamStartZoneArray;
	UPROPERTY(EditAnywhere)
	TArray<APBTeamStart*> PBTeamStartSpotArray;
	UPROPERTY(EditAnywhere)
	TArray<APBDynamicObjectSpawnStart*> PBDynamicObjectSpawnStartArray;
	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> MicroMeteorClass;
	UPROPERTY(EditAnywhere)
	AActor* MicroMeteorActor;
	UPROPERTY(EditAnywhere)
	AActor* OutboundPawn;
	UPROPERTY(EditAnywhere)
	TArray<APBCarriedObject*> PBCarriedObjectArray;
	UPROPERTY(EditAnywhere)
	TArray<AActor*> PBCarriedComponentActorsArray;
	UPROPERTY(EditAnywhere)
	TArray<APBFlagBase*> FlagBaseArray;
	UPROPERTY(EditAnywhere)
	TArray<APBBasicBoundaryVolume*> PBBasicBoundaryVolumeArray;

	// ---- bp-a (task-9): GameMode BP cluster dependencies (SDK decls) ----
	TArray<APBCapturableZoneV2*> GetCapturableZoneArray() const;


	// ---- bp-a (task-9) r6: Capture GameState surface (SDK 25164/25165) ----
	bool CheckIsAllZonesCapturedByAlly() const;
	bool CheckIsAllZonesCapturedByEnemy() const;
};

UCLASS()
class UPBXBOXInputSettings : public UPBInputSettings
{
	GENERATED_BODY()
public:
};

UCLASS()
class UPartDataHolderComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	// F-stage: restored from Dumper SDK (generator omitted methods; placeholder impl)
	UMeshComponent* GetPartMesh1P() const;
	UPROPERTY(EditAnywhere)
	UObject* PartMesh1P;
	UPROPERTY(EditAnywhere)
	UObject* PartMesh3P;
	UPROPERTY(EditAnywhere)
	UObject* DuplicatePartMesh1P;
	UPROPERTY(EditAnywhere)
	UObject* DuplicatePartMesh3P;
	UPROPERTY(EditAnywhere)
	bool DebugSwitch;
};

UCLASS()
class UPredictingAimingComponent : public UActorComponent
{
	GENERATED_BODY()
public:
};

UCLASS()
class UProjectBoundaryUserSettings : public UGameUserSettings
{
	GENERATED_BODY()
public:


	// ---- PBRecomp native round34 (task-11) ----
	uint8 GetEnumUserSetting(FName OptionName);
	static UProjectBoundaryUserSettings* GetProjectBoundaryUserSettings();
	// ---- end PBRecomp native round34 (task-11) ----
	// ---- PBRecomp native round33 (task-11) ----
	void SetShadowQualityValue(uint8 Value);
	void SetTextureQualityValue(uint8 Value);
	// ---- end PBRecomp native round33 (task-11) ----
	UPROPERTY(EditAnywhere)
	bool bIsLanMatch;
	UPROPERTY(EditAnywhere)
	bool bIsDedicatedServer;
	UPROPERTY(EditAnywhere)
	float MouseSensitivity;
	UPROPERTY(EditAnywhere)
	float MouseHorizontalSensitivity;
	UPROPERTY(EditAnywhere)
	float MouseVerticalSensitivity;
	UPROPERTY(EditAnywhere)
	float MouseSensitivityADS;
	UPROPERTY(EditAnywhere)
	float MouseHorizontalSensitivityADS;
	UPROPERTY(EditAnywhere)
	float MouseVerticalSensitivityADS;
	UPROPERTY(EditAnywhere)
	float GamepadSpeed;
	UPROPERTY(EditAnywhere)
	float GamepadSpeedX;
	UPROPERTY(EditAnywhere)
	float GamepadSpeedY;
	UPROPERTY(EditAnywhere)
	float GamepadADSSpeed;
	UPROPERTY(EditAnywhere)
	float GamepadADSSpeedX;
	UPROPERTY(EditAnywhere)
	float GamepadADSSpeedY;
	UPROPERTY(EditAnywhere)
	float MotionSpeed;
	UPROPERTY(EditAnywhere)
	float MotionSpeedX;
	UPROPERTY(EditAnywhere)
	float MotionSpeedY;
	UPROPERTY(EditAnywhere)
	float MotionADSSpeed;
	UPROPERTY(EditAnywhere)
	float MotionADSSpeedX;
	UPROPERTY(EditAnywhere)
	float MotionADSSpeedY;
	UPROPERTY(EditAnywhere)
	float LeftDeadZone;
	UPROPERTY(EditAnywhere)
	float RightDeadZone;
	UPROPERTY(EditAnywhere)
	float MainVolumn;
	UPROPERTY(EditAnywhere)
	float MusicVolumn;
	UPROPERTY(EditAnywhere)
	float ConversationVolumn;
	UPROPERTY(EditAnywhere)
	float EffectVolumn;
	UPROPERTY(EditAnywhere)
	float VoiceChatVolume;
	UPROPERTY(EditAnywhere)
	float Brightness;
	UPROPERTY(EditAnywhere)
	float FOV;
	UPROPERTY(EditAnywhere)
	float IMAGEENHANCE;
	UPROPERTY(EditAnywhere)
	float GunFunnel_Red;
	UPROPERTY(EditAnywhere)
	float GunFunnel_Green;
	UPROPERTY(EditAnywhere)
	float GunFunnel_Blue;
	UPROPERTY(EditAnywhere)
	float GunFunnel_LineWidth;
	UPROPERTY(EditAnywhere)
	float GunFunnel_Length;
	UPROPERTY(EditAnywhere)
	float HotLine_Red;
	UPROPERTY(EditAnywhere)
	float HotLine_Green;
	UPROPERTY(EditAnywhere)
	float HotLine_Blue;
	UPROPERTY(EditAnywhere)
	float HotLine_Length;
	UPROPERTY(EditAnywhere)
	float HotLine_LineWidth;
	UPROPERTY(EditAnywhere)
	float HDRBrightness;
	UPROPERTY(EditAnywhere)
	bool InvertY;
	UPROPERTY(EditAnywhere)
	bool GamepadInvertY;
	UPROPERTY(EditAnywhere)
	bool MotionInvertY;
	UPROPERTY(EditAnywhere)
	bool EnableMotion;
	UPROPERTY(EditAnywhere)
	bool EnableAutoAiming;
	UPROPERTY(EditAnywhere)
	bool Vibration;
	UPROPERTY(EditAnywhere)
	bool Mic;
	UPROPERTY(EditAnywhere)
	bool DepthofField;
	UPROPERTY(EditAnywhere)
	bool MotionBlur;
	UPROPERTY(EditAnywhere)
	bool GunFunnel;
	UPROPERTY(EditAnywhere)
	bool Hotline;
	UPROPERTY(EditAnywhere)
	bool RayTracing;
	UPROPERTY(EditAnywhere)
	bool TURNDLSS;
	UPROPERTY(EditAnywhere)
	bool TURNFSR;
	UPROPERTY(EditAnywhere)
	bool TURNXESS;
	UPROPERTY(EditAnywhere)
	bool TextChat;
	UPROPERTY(EditAnywhere)
	bool TextChatFilter;
	UPROPERTY(EditAnywhere)
	bool CustomPlayerName;
	UPROPERTY(EditAnywhere)
	bool DisableChatRoom;
	UPROPERTY(EditAnywhere)
	uint8 AvaliableGamepad;
	UPROPERTY(EditAnywhere)
	uint8 AimMethod_Keyboard;
	UPROPERTY(EditAnywhere)
	uint8 AimMethod_Gamepad;
	UPROPERTY(EditAnywhere)
	uint8 BoostSprintMethod;
	UPROPERTY(EditAnywhere)
	uint8 BrakingMethod;
	UPROPERTY(EditAnywhere)
	uint8 AutoCatchSurface;
	UPROPERTY(EditAnywhere)
	uint8 StickLayout;
	UPROPERTY(EditAnywhere)
	uint8 ManuallyClimbInput;
	UPROPERTY(EditAnywhere)
	uint8 ManuallyDetachInput;
	UPROPERTY(EditAnywhere)
	uint8 VoiceLanguage;
	UPROPERTY(EditAnywhere)
	uint8 Language;
	UPROPERTY(EditAnywhere)
	uint8 MarkMethod;
	UPROPERTY(EditAnywhere)
	uint8 ScoreboardMethod;
	UPROPERTY(EditAnywhere)
	uint8 AntiAliasing;
	UPROPERTY(EditAnywhere)
	uint8 ShadowQuality;
	UPROPERTY(EditAnywhere)
	uint8 PostprocessingQuality;
	UPROPERTY(EditAnywhere)
	uint8 TextureQuality;
	UPROPERTY(EditAnywhere)
	uint8 FrameRate;
	UPROPERTY(EditAnywhere)
	uint8 ColorDeficiency;
	UPROPERTY(EditAnywhere)
	uint8 DLSSQuality;
	UPROPERTY(EditAnywhere)
	uint8 FSRQuality;
	UPROPERTY(EditAnywhere)
	uint8 XESSQuality;
	UPROPERTY(EditAnywhere)
	uint8 ManualClimbMethod;
	UPROPERTY(EditAnywhere)
	uint8 ManualDetachMethod;
	UPROPERTY(EditAnywhere)
	uint8 SuperResolution;
	UPROPERTY(EditAnywhere)
	uint8 SuperResolutionQuality;
	UPROPERTY(EditAnywhere)
	uint8 VoiceChatRecordMode;
	UPROPERTY(EditAnywhere)
	uint8 GraphicsQuality;
	UPROPERTY(EditAnywhere)
	uint8 Resolution;
	// native option chains also read/write two UGameUserSettings base-class fields (the port's class
	// derives from UObject, so the base layout is not present): FName "VSync" -> bUseVSync @0x28 and
	// FName "DisplayMode" -> FullscreenMode @0x98. Added as port fields so 0x175A470/0x177DAF0/
	// 0x175C030/0x177CFF0 chains are complete.
	UPROPERTY(EditAnywhere)
	bool bVSync;
	UPROPERTY(EditAnywhere)
	uint8 DisplayMode;

	// ---- bp-a (task-9) r4: option cluster native surface (SDK decls; GetEnumUserSetting/GetProjectBoundaryUserSettings are native round34) ----
	void ApplyAdjustSoundVolume(const FName OptionName);
	void ApplyAdjustVoiceChatVolume();
	void ApplyAntiAliasing();
	void ApplyBrightness();
	void ApplyColorDeficiency();
	void ApplyDepthOfField();
	void ApplyFrameRate();
	void ApplyGraphicsQuality();
	void ApplyLanguage();
	void ApplyMotionBlur();
	void ApplyPostprocessingQuality();
	void ApplyRayTracing();
	void ApplyScoreboardMethod();
	void ApplyShadowQuality();
	void ApplySuperResolution();
	void ApplyTextChat();
	void ApplyTextureQuality();
	void ApplyVoiceChatRecordMode();
	void ApplyVoiceLanguage();
	void ApplyVSync();
	bool GetBoolGraphicsOptionConfigValue(const FName& OptionName, uint8 Value);
	uint8 GetEnumGraphicsOptionConfigValue(const FName& OptionName, uint8 Value);
	void SetUserSetting(FName OptionName, uint8 Val);
	bool GetBoolUserSetting(FName OptionName) const;
	float GetFloatUserSetting(FName OptionName) const;
	EVoiceChatRecordMode GetVoiceChatRecordMode() const;
};

UCLASS()
class URayProjectileManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<APBRayProjectile*> BulletsPool;
	UPROPERTY(EditAnywhere)
	TSubclassOf<APBRayProjectile> RayProjectileClass;
};

UCLASS()
class USoundNodeLocalPlayer : public USoundNode
{
	GENERATED_BODY()
public:
};

UCLASS()
class UUPBEndGameProgressAnimationLibrary : public UObject
{
	GENERATED_BODY()
public:
};
