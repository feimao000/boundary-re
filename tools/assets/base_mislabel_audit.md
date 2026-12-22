# PBGenerated.h vs sdk_schema.json 基类错标审计（round 40）

- PBGenerated.h 类声明 760；能在 sdk_schema 找到的 741；**基类不一致 145**（19.6%）。
- 其中被 bad_assets_triage 的 structure JSON 引用的类：89（affected_rows>0）。
- `affected_rows` = 3,132 坏资产行中 structure exports[].class / imports[].class|name 引用该类的行数；`bp_chain_rows` = BP 资产按 sdk 继承链经过该类的行数（参考）。

| 类名 | 错标基类 | 正确基类 | 受影响资产行数 | bp_chain_rows | 受影响簇 |
|---|---|---|---:|---:|---|
| UPBSoundNodeVoice | UObject | USoundNode | 289 | 0 | soundcue_pblayout:289 |
| UPBStaticMeshComponent | UObject | UStaticMeshComponent | 176 | 0 | bp_crash:176 |
| UPBSMState_EventEnd | UObject | USMStateInstance | 115 | 0 | bp_load_none:115 |
| UPBEventConduit | UObject | USMConduitInstance | 105 | 0 | bp_load_none:105 |
| UPBCharacterMovement | UObject | UCharacterMovementComponent | 92 | 0 | bp_crash:92 |
| UPBDamageType | UObject | UDamageType | 38 | 3 | bp_load_none:38 |
| UPBInputTipsImage | UObject | UImage | 38 | 0 | bp_load_none:36;bp_crash:2 |
| UPBGameplayEventManager | UObject | UWorldSubsystem | 28 | 0 | bp_crash:24;bp_load_none:4 |
| UPBCustomizeUIManager | UObject | ULocalPlayerSubsystem | 27 | 1 | bp_load_none:25;bp_crash:2 |
| UProjectBoundaryUserSettings | UObject | UGameUserSettings | 26 | 0 | bp_load_none:26 |
| UPBWorldManagerV2 | UObject | UWorldSubsystem | 20 | 1 | bp_crash:18;bp_load_none:2 |
| UPBScrollBox | UObject | UScrollBox | 18 | 0 | bp_load_none:17;bp_crash:1 |
| APBGameMode | AActor | AGameMode | 17 | 1 | bp_crash:17 |
| UPBMatchmakingManager | UObject | UGameInstanceSubsystem | 14 | 0 | bp_crash:7;bp_load_none:7 |
| UPBAdvancedSwitcherSlot | UObject | UWidgetSwitcherSlot | 13 | 0 | bp_crash:7;bp_load_none:6 |
| UPBLocalPlayer | UObject | ULocalPlayer | 12 | 1 | bp_load_none:9;bp_crash:3 |
| UPBFieldModManager | UObject | UWorldSubsystem | 10 | 1 | bp_load_none:7;bp_crash:3 |
| UPBArmorComponent | UObject | UStaticMeshComponent | 10 | 0 | bp_crash:10 |
| UPBPartyManager | UObject | UGameInstanceSubsystem | 10 | 0 | bp_crash:5;bp_load_none:5 |
| UPBProgressionManager | UObject | UGameInstanceSubsystem | 9 | 0 | bp_load_none:9 |
| APBGameMode_Menu | AActor | AGameModeBase | 8 | 1 | bp_crash:6;bp_load_none:2 |
| UPBCareerManager | UObject | ULocalPlayerSubsystem | 8 | 0 | bp_load_none:8 |
| UPBDataTableManager | UObject | UEngineSubsystem | 8 | 0 | bp_load_none:7;bp_crash:1 |
| UPBLobbyManager | UObject | UGameInstanceSubsystem | 8 | 0 | bp_load_none:8 |
| UPBPathFollowingComponent | UObject | UPathFollowingComponent | 8 | 0 | bp_crash:4;bp_load_none:4 |
| UPBTransformComponent | UObject | USplineComponent | 7 | 0 | bp_load_none:7 |
| UPBStateMachine_BaseShow | UObject | USMStateMachineInstance | 6 | 6 | bp_load_none:6 |
| USMStateInstance_Base | UObject | USMNodeInstance | 6 | 6 | bp_load_none:6 |
| UPBSoundManager | UObject | UGameInstanceSubsystem | 6 | 1 | bp_crash:4;bp_load_none:2 |
| UPBStoreManagerV2 | UObject | UGameInstanceSubsystem | 6 | 0 | bp_crash:4;bp_load_none:2 |
| UGESAsyncAction_ListenForGameplayEvent | UObject | UUE5CancellableAsyncAction | 5 | 0 | bp_crash:4;bp_load_none:1 |
| UPBArmoryManager | UObject | UGameInstanceSubsystem | 5 | 0 | bp_load_none:3;bp_crash:2 |
| UPBDestructibleMeshComponent | UObject | UStaticMeshComponent | 5 | 0 | bp_crash:5 |
| UPBEventTrackingManager | UObject | UGameInstanceSubsystem | 5 | 0 | bp_crash:5 |
| UPBRichTextDecorator_ActionIcon | UObject | URichTextBlockDecorator | 5 | 0 | bp_load_none:5 |
| UPBWeaponPartManager | UObject | UGameInstanceSubsystem | 5 | 0 | bp_crash:4;bp_load_none:1 |
| UPBCustomizeManager | UObject | ULocalPlayerSubsystem | 4 | 1 | bp_load_none:4 |
| UPBActivityManager | UObject | UGameInstanceSubsystem | 4 | 0 | bp_crash:2;bp_load_none:2 |
| UPBMatineeCameraShake | UObject | UMatineeCameraShake | 3 | 2 | bp_load_none:3 |
| APBPlayerController_Menu | AActor | APlayerController | 3 | 1 | bp_load_none:2;bp_crash:1 |
| UPBTeamManager | UObject | UWorldSubsystem | 3 | 1 | bp_crash:2;bp_load_none:1 |
| APBLobbyPlayerState | AActor | ALobbyBeaconPlayerState | 3 | 0 | bp_load_none:3 |
| APBPlayerController_ShowRoom | AActor | APlayerController | 3 | 0 | bp_load_none:3 |
| UPBFlippingBook | UObject | UWidget | 3 | 0 | bp_load_none:3 |
| UPBFriendManager | UObject | UGameInstanceSubsystem | 3 | 0 | bp_load_none:3 |
| UPBQuestManager | UObject | UGameInstanceSubsystem | 3 | 0 | bp_load_none:3 |
| UPBRadioButtonPanelWidget | UObject | UCanvasPanel | 3 | 0 | bp_crash:3 |
| UPBAnimInstance_MachArm | UObject | UAnimInstance | 2 | 2 | bp_crash:2 |
| UPBCharacterAnimInstance_Post | UObject | UAnimInstance | 2 | 2 | bp_load_none:2 |
| APBGameEventManager | AActor | AInfo | 2 | 1 | bp_crash:1;bp_load_none:1 |
| APBPlayerCameraManager | AActor | APlayerCameraManager | 2 | 1 | bp_crash:2 |
| UPBAuthManager | UObject | ULocalPlayerSubsystem | 2 | 1 | bp_load_none:2 |
| UPBCharacterAnimInstance_FP | UObject | UAnimInstance | 2 | 1 | bp_crash:2 |
| UPBPersistentUser | UObject | USaveGame | 2 | 1 | bp_load_none:2 |
| APBDynamicObjectSpawnStart | AActor | APlayerStart | 2 | 0 | bp_crash:1;bp_load_none:1 |
| APBGameMode_ShowRoom | AActor | AGameModeBase | 2 | 0 | bp_crash:1;bp_load_none:1 |
| APBShowRoomCameraActor | AActor | ACameraActor | 2 | 0 | bp_load_none:2 |
| APBSimpleCollisionZone | AActor | AStaticMeshActor | 2 | 0 | bp_crash:2 |
| APBTeamStartZone | AActor | AVolume | 2 | 0 | bp_load_none:2 |
| UPBButton | UObject | UButton | 2 | 0 | bp_load_none:2 |
| UPBCarouselPanelWidget | UObject | UCanvasPanel | 2 | 0 | bp_load_none:2 |
| UPBMeshWidget | UObject | UWidget | 2 | 0 | bp_crash:2 |
| UPBPlaylistManager | UObject | UGameInstanceSubsystem | 2 | 0 | bp_crash:2 |
| UPBSphereComponent | UObject | USphereComponent | 2 | 0 | bp_load_none:2 |
| APBAIController | AActor | AAIController | 1 | 1 | bp_load_none:1 |
| APBCameraActor | AActor | ACameraActor | 1 | 1 | bp_load_none:1 |
| APBGameMode_Range | AActor | AGameModeBase | 1 | 1 | bp_crash:1 |
| APBGameState_Menu | AActor | AGameStateBase | 1 | 1 | bp_crash:1 |
| APBGameState_Range | AActor | AGameStateBase | 1 | 1 | bp_load_none:1 |
| APBHUD | AActor | AHUD | 1 | 1 | bp_crash:1 |
| UPBAnimNotify_PlaySound | UObject | UAnimNotify_PlaySound | 1 | 1 | bp_load_none:1 |
| UPBCharacterAnimInstance_TP | UObject | UAnimInstance | 1 | 1 | bp_crash:1 |
| UPBMVPCineCameraComponent | UObject | UCineCameraComponent | 1 | 1 | bp_crash:1 |
| UPBPrerequisiteManager | UObject | UGameInstanceSubsystem | 1 | 1 | bp_load_none:1 |
| UPBSMShowRoomInstance | UObject | USMInstance | 1 | 1 | bp_load_none:1 |
| UPBSpectatorCameraComponent | UObject | UCameraComponent | 1 | 1 | bp_crash:1 |
| APBEarthAndSunV2 | AActor | ASkyAtmosphere | 1 | 0 | bp_load_none:1 |
| APBPawn_ShowRoom | AActor | APawn | 1 | 0 | bp_load_none:1 |
| UPBCheatManager | UObject | UCheatManager | 1 | 0 | bp_load_none:1 |
| UPBCommonRichTextBlock | UObject | UCommonRichTextBlock | 1 | 0 | bp_load_none:1 |
| UPBFeedbackManager | UObject | ULocalPlayerSubsystem | 1 | 0 | bp_load_none:1 |
| UPBFlagBaseMessage | UObject | ULocalMessage | 1 | 0 | bp_load_none:1 |
| UPBGameViewportClient | UObject | UCommonGameViewportClient | 1 | 0 | bp_crash:1 |
| UPBInteractionManager | UObject | ULocalPlayerSubsystem | 1 | 0 | bp_crash:1 |
| UPBMarkerManager | UObject | UWorldSubsystem | 1 | 0 | bp_crash:1 |
| UPBScoreMessage | UObject | ULocalMessage | 1 | 0 | bp_load_none:1 |
| UPBShowRoomManager | UObject | UWorldSubsystem | 1 | 0 | bp_load_none:1 |
| UPBState_BaseShow | UObject | USMStateInstance | 1 | 0 | bp_load_none:1 |
| UPBUserManager | UObject | UGameInstanceSubsystem | 1 | 0 | bp_load_none:1 |
| UPBEvent | UObject | USMInstance | 0 | 115 |  |
| APBAttachedSoundVolume | AActor | APhysicsVolume | 0 | 0 |  |
| APBBasicBoundaryVolume | AActor | AVolume | 0 | 0 |  |
| APBDemoSpectator | AActor | APlayerController | 0 | 0 |  |
| APBGameMode_Server | AActor | AGameMode | 0 | 0 |  |
| APBGameSession | AActor | AGameSession | 0 | 0 |  |
| APBLobbyBeaconClient | AActor | ALobbyBeaconClient | 0 | 0 |  |
| APBLobbyBeaconHost | AActor | ALobbyBeaconHost | 0 | 0 |  |
| APBLobbyBeaconListener | AActor | AOnlineBeaconHost | 0 | 0 |  |
| APBLobbyState | AActor | ALobbyBeaconState | 0 | 0 |  |
| APBSimplePhysicsProp | AActor | AStaticMeshActor | 0 | 0 |  |
| APBSpectatorPawn | AActor | ASpectatorPawn | 0 | 0 |  |
| APBSpectatorPawn_Elimination | AActor | ASpectatorPawn | 0 | 0 |  |
| APBTeamStart | AActor | APlayerStart | 0 | 0 |  |
| AWSWaypoint | AActor | ATargetPoint | 0 | 0 |  |
| UAsyncTaskAttributeChanged | UObject | UBlueprintAsyncActionBase | 0 | 0 |  |
| UAsyncTaskGameplayTagAddedRemoved | UObject | UBlueprintAsyncActionBase | 0 | 0 |  |
| UPBAbilitySystemComponent | UObject | UAbilitySystemComponent | 0 | 0 |  |
| UPBActorPoolManager | UObject | UWorldSubsystem | 0 | 0 |  |
| UPBAnimInstance_BackPcak_Jet | UObject | UAnimInstance | 0 | 0 |  |
| UPBAssetManager | UObject | UAssetManager | 0 | 0 |  |
| UPBAttributeSet | UObject | UAttributeSet | 0 | 0 |  |
| UPBBTService_Base | UObject | UBTService | 0 | 0 |  |
| UPBBTTask_3DPathFinding | UObject | UBTTask_BlueprintBase | 0 | 0 |  |
| UPBBTTask_Base | UObject | UBTTask_BlackboardBase | 0 | 0 |  |
| UPBCarriedObjectMessage | UObject | ULocalMessage | 0 | 0 |  |
| UPBChatManager | UObject | UGameInstanceSubsystem | 0 | 0 |  |
| UPBChatWidgetStyle | UObject | USlateWidgetStyleContainerBase | 0 | 0 |  |
| UPBCommonButton | UObject | UCommonButtonBase | 0 | 0 |  |
| UPBEngine | UObject | UGameEngine | 0 | 0 |  |
| UPBGameplayAbilityBase | UObject | UGameplayAbility | 0 | 0 |  |
| UPBInputComponent | UObject | UInputComponent | 0 | 0 |  |
| UPBInputSettings | UObject | UInputSettings | 0 | 0 |  |
| UPBLevelStreamingConditional | UObject | ULevelStreaming | 0 | 0 |  |
| UPBMainMenuWarpper | UObject | ULocalPlayerSubsystem | 0 | 0 |  |
| UPBMenuItemWidgetStyle | UObject | USlateWidgetStyleContainerBase | 0 | 0 |  |
| UPBMenuSoundsWidgetStyle | UObject | USlateWidgetStyleContainerBase | 0 | 0 |  |
| UPBMenuWidgetStyle | UObject | USlateWidgetStyleContainerBase | 0 | 0 |  |
| UPBNiagaraPoolManager | UObject | UWorldSubsystem | 0 | 0 |  |
| UPBOnlineSessionClient | UObject | UOnlineSessionClient | 0 | 0 |  |
| UPBOptionsWidgetStyle | UObject | USlateWidgetStyleContainerBase | 0 | 0 |  |
| UPBPelletManager | UObject | UWorldSubsystem | 0 | 0 |  |
| UPBQosManager | UObject | UGameInstanceSubsystem | 0 | 0 |  |
| UPBReplicationGraph | UObject | UReplicationGraph | 0 | 0 |  |
| UPBReplicationGraphNode_AlwaysRelevant_ForConnection | UObject | UReplicationGraphNode | 0 | 0 |  |
| UPBReplicationGraphNode_PlayerStateFrequencyLimiter | UObject | UReplicationGraphNode | 0 | 0 |  |
| UPBSMStateShowRoomUI_Base | UObject | USMStateInstance | 0 | 0 |  |
| UPBScoreboardWidgetStyle | UObject | USlateWidgetStyleContainerBase | 0 | 0 |  |
| UPBSignificanceManager | UObject | USignificanceManager | 0 | 0 |  |
| UPBStateMachineManagerBase | UObject | UGameInstanceSubsystem | 0 | 0 |  |
| UPBThreatSystem | UObject | UWorldSubsystem | 0 | 0 |  |
| UPBTransitionInstance_Base | UObject | USMTransitionInstance | 0 | 0 |  |
| UPBTrophyManager | UObject | UGameInstanceSubsystem | 0 | 0 |  |
| URayProjectileManager | UObject | UWorldSubsystem | 0 | 0 |  |
| USoundNodeLocalPlayer | UObject | USoundNode | 0 | 0 |  |
| UWSWaypointManager | UObject | UTickableWorldSubsystem | 0 | 0 |  |
