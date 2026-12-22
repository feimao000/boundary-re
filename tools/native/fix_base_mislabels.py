#!/usr/bin/env python3
"""Round40: fix base-class mislabels in PBGenerated.h from the assets-line audit.

Input : tools/assets/base_mislabel_audit.tsv (145 rows: class/wrong_base/right_base/...)
Target: ue/Source/ProjectBoundary/PBGenerated.h (repo copy is the source of truth)
Output: fix report TSV (status per row) + appended engine includes for new bases.

Rules:
- One textual rewrite per class: `class X : public <wrong>` -> `class X : public <right>`.
- Bases whose defining module/plugin is unavailable in this trimmed UE 4.27 install
  are marked skip (LSM state machine plugin, UE5CancellableAsyncAction plugin,
  ASkyAtmosphere actor removed from trimmed Engine) and left untouched.
- Idempotent: re-running reports already_ok and rewrites nothing.
"""
from __future__ import annotations

import csv
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
AUDIT = REPO / "tools" / "assets" / "base_mislabel_audit.tsv"
HEADER = REPO / "ue" / "Source" / "ProjectBoundary" / "PBGenerated.h"
OUT_DIR = Path(r"C:\Users\33735\Desktop\Daily\RE\out\native_work")
REPORT = OUT_DIR / "base_mislabel_fix_report.tsv"

ENGINE = Path(r"C:\Users\33735\Epic Games\UE_4.27\Engine\Source")

# right_base -> (include path, existence check path relative to ENGINE, reason if unavailable)
INCLUDE_MAP: dict[str, tuple[str, str]] = {
    # Engine module (Classes)
    "USoundNode":                 ("Sound/SoundNode.h", "Runtime/Engine/Classes/Sound/SoundNode.h"),
    "UCharacterMovementComponent":("GameFramework/CharacterMovementComponent.h", "Runtime/Engine/Classes/GameFramework/CharacterMovementComponent.h"),
    "UDamageType":                ("GameFramework/DamageType.h", "Runtime/Engine/Classes/GameFramework/DamageType.h"),
    "UGameUserSettings":          ("GameFramework/GameUserSettings.h", "Runtime/Engine/Classes/GameFramework/GameUserSettings.h"),
    "AGameMode":                  ("GameFramework/GameMode.h", "Runtime/Engine/Classes/GameFramework/GameMode.h"),
    "AGameModeBase":              ("GameFramework/GameModeBase.h", "Runtime/Engine/Classes/GameFramework/GameModeBase.h"),
    "APlayerController":          ("GameFramework/PlayerController.h", "Runtime/Engine/Classes/GameFramework/PlayerController.h"),
    "AGameStateBase":             ("GameFramework/GameStateBase.h", "Runtime/Engine/Classes/GameFramework/GameStateBase.h"),
    "AGameSession":               ("GameFramework/GameSession.h", "Runtime/Engine/Classes/GameFramework/GameSession.h"),
    "AInfo":                      ("GameFramework/Info.h", "Runtime/Engine/Classes/GameFramework/Info.h"),
    "APawn":                      ("GameFramework/Pawn.h", "Runtime/Engine/Classes/GameFramework/Pawn.h"),
    "APlayerStart":               ("GameFramework/PlayerStart.h", "Runtime/Engine/Classes/GameFramework/PlayerStart.h"),
    "ATargetPoint":               ("Engine/TargetPoint.h", "Runtime/Engine/Classes/Engine/TargetPoint.h"),
    "AStaticMeshActor":           ("Engine/StaticMeshActor.h", "Runtime/Engine/Classes/Engine/StaticMeshActor.h"),
    "ASpectatorPawn":             ("GameFramework/SpectatorPawn.h", "Runtime/Engine/Classes/GameFramework/SpectatorPawn.h"),
    "AVolume":                    ("GameFramework/Volume.h", "Runtime/Engine/Classes/GameFramework/Volume.h"),
    "APhysicsVolume":             ("GameFramework/PhysicsVolume.h", "Runtime/Engine/Classes/GameFramework/PhysicsVolume.h"),
    "AHUD":                       ("GameFramework/HUD.h", "Runtime/Engine/Classes/GameFramework/HUD.h"),
    "UCheatManager":              ("GameFramework/CheatManager.h", "Runtime/Engine/Classes/GameFramework/CheatManager.h"),
    "UInputSettings":             ("GameFramework/InputSettings.h", "Runtime/Engine/Classes/GameFramework/InputSettings.h"),
    "ULocalMessage":              ("GameFramework/LocalMessage.h", "Runtime/Engine/Classes/GameFramework/LocalMessage.h"),
    "USaveGame":                  ("GameFramework/SaveGame.h", "Runtime/Engine/Classes/GameFramework/SaveGame.h"),
    "UBlueprintAsyncActionBase":  ("Kismet/BlueprintAsyncActionBase.h", "Runtime/Engine/Classes/Kismet/BlueprintAsyncActionBase.h"),
    "ULocalPlayer":               ("Engine/LocalPlayer.h", "Runtime/Engine/Classes/Engine/LocalPlayer.h"),
    "ULevelStreaming":            ("Engine/LevelStreaming.h", "Runtime/Engine/Classes/Engine/LevelStreaming.h"),
    "UGameEngine":                ("Engine/GameEngine.h", "Runtime/Engine/Classes/Engine/GameEngine.h"),
    "UAssetManager":              ("Engine/AssetManager.h", "Runtime/Engine/Classes/Engine/AssetManager.h"),
    # Engine module (Public, subsystems)
    "UWorldSubsystem":            ("Subsystems/WorldSubsystem.h", "Runtime/Engine/Public/Subsystems/WorldSubsystem.h"),
    "UTickableWorldSubsystem":    ("Subsystems/WorldSubsystem.h", "Runtime/Engine/Public/Subsystems/WorldSubsystem.h"),
    "UGameInstanceSubsystem":     ("Subsystems/GameInstanceSubsystem.h", "Runtime/Engine/Public/Subsystems/GameInstanceSubsystem.h"),
    "ULocalPlayerSubsystem":      ("Subsystems/LocalPlayerSubsystem.h", "Runtime/Engine/Public/Subsystems/LocalPlayerSubsystem.h"),
    "UEngineSubsystem":           ("Subsystems/EngineSubsystem.h", "Runtime/Engine/Public/Subsystems/EngineSubsystem.h"),
    # AIModule
    "AAIController":              ("AIController.h", "Runtime/AIModule/Classes/AIController.h"),
    "UPathFollowingComponent":    ("Navigation/PathFollowingComponent.h", "Runtime/AIModule/Classes/Navigation/PathFollowingComponent.h"),
    # UMG
    "UWidget":                    ("Components/Widget.h", "Runtime/UMG/Public/Components/Widget.h"),
    "UWidgetSwitcherSlot":        ("Components/WidgetSwitcherSlot.h", "Runtime/UMG/Public/Components/WidgetSwitcherSlot.h"),
    # SlateCore
    "USlateWidgetStyleContainerBase": ("Styling/SlateWidgetStyleContainerBase.h", "Runtime/SlateCore/Public/Styling/SlateWidgetStyleContainerBase.h"),
    # CinematicCamera (engine module in 4.27)
    "UCineCameraComponent":       ("CineCameraComponent.h", "Runtime/CinematicCamera/Public/CineCameraComponent.h"),
    # GameplayAbilities engine plugin (already dep'd)
    "UAttributeSet":              ("AttributeSet.h", "Plugins/Runtime/GameplayAbilities/Source/GameplayAbilities/Public/AttributeSet.h"),
    "UAbilitySystemComponent":    ("AbilitySystemComponent.h", "Plugins/Runtime/GameplayAbilities/Source/GameplayAbilities/Public/AbilitySystemComponent.h"),
    # CommonUI engine plugin (already dep'd)
    "UCommonGameViewportClient":  ("CommonGameViewportClient.h", "Plugins/Experimental/CommonUI/Source/CommonUI/Public/CommonGameViewportClient.h"),
    # OnlineSubsystemUtils engine plugin (EnabledByDefault=True)
    "AOnlineBeaconHost":          ("OnlineBeaconHost.h", "Plugins/Online/OnlineSubsystemUtils/Source/OnlineSubsystemUtils/Public/OnlineBeaconHost.h"),
    "UOnlineSessionClient":       ("OnlineSessionClient.h", "Plugins/Online/OnlineSubsystemUtils/Source/OnlineSubsystemUtils/Classes/OnlineSessionClient.h"),
    # OnlineFramework engine plugin -> Lobby module
    "ALobbyBeaconClient":         ("LobbyBeaconClient.h", "Plugins/Online/OnlineFramework/Source/Lobby/Public/LobbyBeaconClient.h"),
    "ALobbyBeaconHost":           ("LobbyBeaconHost.h", "Plugins/Online/OnlineFramework/Source/Lobby/Public/LobbyBeaconHost.h"),
    "ALobbyBeaconPlayerState":    ("LobbyBeaconPlayerState.h", "Plugins/Online/OnlineFramework/Source/Lobby/Public/LobbyBeaconPlayerState.h"),
    "ALobbyBeaconState":          ("LobbyBeaconState.h", "Plugins/Online/OnlineFramework/Source/Lobby/Public/LobbyBeaconState.h"),
    # ReplicationGraph engine plugin
    "UReplicationGraph":          ("ReplicationGraph.h", "Plugins/Runtime/ReplicationGraph/Source/Public/ReplicationGraph.h"),
    "UReplicationGraphNode":      ("ReplicationGraph.h", "Plugins/Runtime/ReplicationGraph/Source/Public/ReplicationGraph.h"),
    # SignificanceManager engine plugin
    "USignificanceManager":       ("SignificanceManager.h", "Plugins/Runtime/SignificanceManager/Source/SignificanceManager/Public/SignificanceManager.h"),
    # GameplayCameras engine plugin (EnabledByDefault=True)
    "UMatineeCameraShake":        ("MatineeCameraShake.h", "Plugins/Cameras/GameplayCameras/Source/GameplayCameras/Public/MatineeCameraShake.h"),
}

# right_base -> skip reason (module/plugin unavailable in this install)
SKIP_BASES: dict[str, str] = {
    "USMStateInstance":          "LSM plugin (LifecycleStateMachine) not installed on this machine",
    "USMConduitInstance":        "LSM plugin (LifecycleStateMachine) not installed on this machine",
    "USMStateMachineInstance":   "LSM plugin (LifecycleStateMachine) not installed on this machine",
    "USMNodeInstance":           "LSM plugin (LifecycleStateMachine) not installed on this machine",
    "USMInstance":               "LSM plugin (LifecycleStateMachine) not installed on this machine",
    "USMTransitionInstance":     "LSM plugin (LifecycleStateMachine) not installed on this machine",
    "UUE5CancellableAsyncAction":"UE5CancellableAsyncAction plugin not installed on this machine",
    "ASkyAtmosphere":            "ASkyAtmosphere removed from trimmed UE_4.27 install (no header anywhere)",
}

# includes already present in PBGenerated.h (engine classes covered by existing includes)
ALREADY_COVERED = {
    "ACameraActor": "Camera/CameraActor.h",
    "APlayerCameraManager": "Camera/PlayerCameraManager.h",
    "UCameraComponent": "Camera/CameraComponent.h",
    "UAnimInstance": "Animation/AnimInstance.h",
    "UAnimNotify_PlaySound": "Animation/AnimNotifies/AnimNotify_PlaySound.h",
    "UBTService": "BehaviorTree/BTService.h",
    "UBTTask_BlackboardBase": "BehaviorTree/Tasks/BTTask_BlackboardBase.h",
    "UBTTask_BlueprintBase": "BehaviorTree/Tasks/BTTask_BlueprintBase.h",
    "UGameplayAbility": "Abilities/GameplayAbility.h",
    "UCommonButtonBase": "CommonButtonBase.h",
    "UCommonRichTextBlock": "CommonRichTextBlock.h",
    "UButton": "Components/Button.h",
    "UCanvasPanel": "Components/CanvasPanel.h",
    "UImage": "Components/Image.h",
    "UInputComponent": "Components/InputComponent.h",
    "URichTextBlockDecorator": "Components/RichTextBlockDecorator.h",
    "UScrollBox": "Components/ScrollBox.h",
    "USphereComponent": "Components/SphereComponent.h",
    "USplineComponent": "Components/SplineComponent.h",
    "UStaticMeshComponent": "Components/StaticMeshComponent.h",
}


def main() -> int:
    with AUDIT.open(encoding="utf-8-sig", newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    assert len(rows) == 145, f"expected 145 audit rows, got {len(rows)}"

    seen: dict[str, int] = {}
    for r in rows:
        seen[r["class"]] = seen.get(r["class"], 0) + 1
    dupes = {k: v for k, v in seen.items() if v > 1}
    assert not dupes, f"duplicate class rows in audit: {dupes}"

    lines = HEADER.read_text(encoding="utf-8").splitlines()
    existing_includes = {
        m.group(1)
        for line in lines
        if (m := re.match(r'#include\s+"([^"]+)"', line))
    }
    print(f"header: {len(lines)} lines, {len(existing_includes)} includes")

    results: list[dict[str, str]] = []
    new_includes: set[str] = set()
    changed_lines = 0

    for r in rows:
        cls, wrong, right = r["class"], r["wrong_base"], r["right_base"]
        status, detail = "", ""
        if right in SKIP_BASES:
            status, detail = "skip", SKIP_BASES[right]
        else:
            pat = re.compile(rf"^class {re.escape(cls)} : public (?P<base>\w+)\s*$")
            hits = [i for i, line in enumerate(lines) if pat.match(line)]
            if not hits:
                status, detail = "not_found", "no 'class <name> : public <base>' line matched"
            elif len(hits) > 1:
                status, detail = "ambiguous", f"{len(hits)} declaration lines matched: {hits}"
            else:
                i = hits[0]
                cur = pat.match(lines[i]).group("base")  # type: ignore[union-attr]
                if cur == right:
                    status, detail = "already_ok", f"already {right}"
                elif cur == wrong:
                    lines[i] = f"class {cls} : public {right}"
                    changed_lines += 1
                    status, detail = "applied", f"{wrong} -> {right} (L{i + 1})"
                else:
                    status, detail = "mismatch", f"audit said {wrong}, header has {cur}; not touched"

        if status in ("applied", "already_ok"):
            inc = ALREADY_COVERED.get(right) or (INCLUDE_MAP[right][0] if right in INCLUDE_MAP else None)
            if inc is None:
                raise SystemExit(f"FATAL: no include mapping for base {right}")
            if inc not in existing_includes:
                new_includes.add(inc)
        results.append({
            "class": cls, "wrong_base": wrong, "right_base": right,
            "status": status, "detail": detail,
            "affected_rows": r["affected_rows"], "affected_clusters": r["affected_clusters"],
        })

    if changed_lines and new_includes:
        last_inc = max(i for i, line in enumerate(lines) if line.startswith("#include"))
        block = [
            "",
            "// round40: includes for corrected base classes (assets-line base_mislabel_audit)",
        ]
        block += [f'#include "{inc}"' for inc in sorted(new_includes)]
        lines[last_inc + 1:last_inc + 1] = block

    if changed_lines:
        HEADER.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"rewrites applied: {changed_lines}; includes appended: {len(new_includes)}")

    OUT_DIR.mkdir(parents=True, exist_ok=True)
    with REPORT.open("w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(results[0].keys()), delimiter="\t")
        w.writeheader()
        w.writerows(results)

    from collections import Counter
    tally = Counter(r["status"] for r in results)
    print("status tally:", dict(tally))
    for r in results:
        if r["status"] not in ("applied", "already_ok"):
            print(f"  [{r['status']}] {r['class']}: {r['detail']}")
    print(f"report -> {REPORT}")
    return 0 if tally.get("not_found", 0) + tally.get("ambiguous", 0) + tally.get("mismatch", 0) == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
