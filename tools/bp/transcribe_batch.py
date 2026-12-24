# -*- coding: utf-8 -*-
"""bp-b (task-10, round 39/40): draft-decoded simple-class batch transcriber (v2).

Turns decoded K2 statement drafts of full-only UI classes (BPG classes under Content/UI that are not
in the unpack_ui5 subset) into compilable C++ UCLASS stubs + implementations, using a strict set of
statement templates. Anything that does not match a template is reported as a skip (never guessed).

v2 changes over the preserved v1 (commit e046963):
  - bug fixes: duplicate inherited_member removed; __flow/__sp emitted only when flow ops exist;
    trailing-label bodies get a return; return-value type no longer defaults to FText (skips instead);
    temp locals with unknown type emit `auto`; already-ported classes are skipped instead of redefined;
    re-emitted PBUIRecompGenSimple*.h files no longer poison the known-class set.
  - pattern library extended (all signatures verified against the installed UE 4.27 headers):
    kismet comparisons/arithmetic/bool ops, FVector2D math, IsValid/GetDisplayName/GetPlayerController/
    GetGameState/GetGameMode, USubsystemBlueprintLibrary Get*Subsystem, UWidgetBlueprintLibrary::Create,
    member-call additions (ClearChildren/SetActiveWidgetIndex/SetWidthOverride/SetScalarParameterValue/
    SetBrushFromMaterial/SetIsEnabled/SetToolTipText/...), engine self-calls (PlayAnimation*/StopAnimation/
    GetOwningPlayer/...), parent-chain-verified project self-calls, same-class sibling calls,
    K2Node_Event_X argument handling for custom events + NativeTick override aliasing,
    BreakVector2D multi-out, static Default__* calls, FTimerHandle timer members.

Pipeline
--------
  decode (uasset+uexp export scan, same as decode_full2.py)
    -> raw statements (k2mem.analyze) with owner annotations
    -> conv statements (k2cpp.conv_stmt)
    -> template matching (statement-level whitelist)
    -> member / parameter / return type inference from usage + owner annotations
    -> C++ emit (chunked header + cpp) + report (transcribe_report.tsv / transcribe_skips.tsv)

Usage (defaults point at the bp-b work dir):
  python tools/bp/transcribe_batch.py --analyze                 # classify all draft-decoded classes
  python tools/bp/transcribe_batch.py --pilot --write           # the 5 pilot classes -> repo sources
  python tools/bp/transcribe_batch.py --all --write             # every eligible class
  python tools/bp/transcribe_batch.py --class UMG_VoiceTips_C --dry   # print one class codegen

The decode path needs the RE work tree (--re-out, default C:/Users/33735/Desktop/Daily/RE/out) where
k2disasm/k2mem/k2scan/k2struct/k2cpp live, and uasset_parse/uasset_exports from this repo's tools/.
"""
import os
import re
import sys
import csv
import argparse
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
DEFAULT_RE_OUT = r"C:\Users\33735\Desktop\Daily\RE\out"
DEFAULT_WORK = os.path.join(DEFAULT_RE_OUT, "bp-b_work")
DEFAULT_EMIT = os.path.join(REPO, "ue", "Source", "ProjectBoundary")

PILOT = ["UMG_OptionGroup_C", "UMG_ProfileCareerData_C", "UMG_VoiceTips_C",
         "UMG_ImportantCareerData_C", "UMG_ActivityCenter_NewsContent_C"]

# decode a few seconds each -> the two known pathological assets hang k2mem.analyze; skip them explicitly
SLOW_DECODE = {"UMG_LauncherWidget_C", "UMG_StoreProductInPurchasePage_C"}

# ---------------------------------------------------------------------------------------------
# templates
# ---------------------------------------------------------------------------------------------
# member-call method name -> spec: recv kind, arg cpp types ("" = pass-through arg), include, ret
METHODS = {
    "SetText": dict(recv="text", args=["FText"], inc="Components/TextBlock.h", ret="void"),
    "SetVisibility": dict(recv="widget", args=["ESlateVisibility"], inc="Components/Widget.h", ret="void"),
    "SetRenderOpacity": dict(recv="widget", args=["float"], inc="Components/Widget.h", ret="void"),
    "SetRenderTranslation": dict(recv="widget", args=["FVector2D"], inc="Components/Widget.h", ret="void"),
    "SetRenderTransformAngle": dict(recv="widget", args=["float"], inc="Components/Widget.h", ret="void"),
    "SetIsEnabled": dict(recv="widget", args=["bool"], inc="Components/Widget.h", ret="void"),
    "SetToolTipText": dict(recv="widget", args=["FText"], inc="Components/Widget.h", ret="void"),
    "SetUserFocus": dict(recv="widget", args=["APlayerController*"], inc="Components/Widget.h", ret="void"),
    "SetPercent": dict(recv="percent", args=["float"], inc="Components/ProgressBar.h", ret="void"),
    "SetBrushFromSoftTexture": dict(recv="image", args=["TSoftObjectPtr<UTexture2D>", "bool"], inc="Components/Image.h", ret="void"),
    "SetBrushFromTexture": dict(recv="image", args=["UTexture2D*", "bool"], inc="Components/Image.h", ret="void"),
    "SetBrushFromSoftMaterial": dict(recv="image", args=["TSoftObjectPtr<UMaterialInterface>"], inc="Components/Image.h", ret="void"),
    "SetBrushFromMaterial": dict(recv="image", args=["UMaterialInterface*"], inc="Components/Image.h", ret="void"),
    "SetBrush": dict(recv="image", args=["FSlateBrush"], inc="Components/Image.h", ret="void"),
    "ClearChildren": dict(recv="panel", args=[], inc="Components/PanelWidget.h", ret="void"),
    "GetChildrenCount": dict(recv="panel", args=[], inc="Components/PanelWidget.h", ret="int32"),
    "GetAllChildren": dict(recv="panel", args=[], inc="Components/PanelWidget.h", ret="TArray<UWidget*>"),
    "AddChild": dict(recv="panel", args=["UWidget*"], inc="Components/PanelWidget.h", ret="UPanelSlot*"),
    "GetChildAt": dict(recv="panel", args=["int32"], inc="Components/PanelWidget.h", ret="UWidget*"),
    "SetActiveWidgetIndex": dict(recv="switcher", args=["int32"], inc="Components/WidgetSwitcher.h", ret="void"),
    "GetActiveWidgetIndex": dict(recv="switcher", args=[], inc="Components/WidgetSwitcher.h", ret="int32"),
    "SetWidthOverride": dict(recv="sizebox", args=["float"], inc="Components/SizeBox.h", ret="void"),
    "SetHeightOverride": dict(recv="sizebox", args=["float"], inc="Components/SizeBox.h", ret="void"),
    "SetScalarParameterValue": dict(recv="mid", args=["FName", "float"], inc="Materials/MaterialInstanceDynamic.h", ret="void"),
    "SetTextureParameterValue": dict(recv="mid", args=["FName", "UTexture*"], inc="Materials/MaterialInstanceDynamic.h", ret="void"),
    "GetText": dict(recv="text", args=[], inc="Components/TextBlock.h", ret="FText"),
    "UpdateText": dict(recv="stdtext", args=["FText", "bool"], inc="PBRecompUMGSTDText.h", ret="void"),
}
# recv kind -> cpp member type
RECV_TYPE = {"text": "UTextBlock*", "widget": "UWidget*", "percent": "UProgressBar*",
             "image": "UImage*", "stdtext": "UUMG_STD_Text_C*", "panel": "UPanelWidget*",
             "switcher": "UWidgetSwitcher*", "sizebox": "USizeBox*", "mid": "UMaterialInstanceDynamic*"}

# conv expr funcs: name -> (cpp template, arg cpp types, include, ret)
#   operator templates may use {a}/{b}/{c} placeholders; plain "%s" style gets args appended
EXPR_FUNCS = {
    "Conv_StringToText": ("UKismetTextLibrary::Conv_StringToText", ["FString"], "Kismet/KismetTextLibrary.h", "FText"),
    "Conv_IntToText": ("UKismetTextLibrary::Conv_IntToText", ["int32", "bool", "bool", "int32", "int32"], "Kismet/KismetTextLibrary.h", "FText"),
    "Conv_FloatToText": ("UKismetTextLibrary::Conv_FloatToText", ["float", "enum:ERoundingMode", "bool", "bool", "int32", "int32", "int32", "int32"], "Kismet/KismetTextLibrary.h", "FText"),
    "Conv_ObjectToText": ("UKismetTextLibrary::Conv_ObjectToText", ["UObject*"], "Kismet/KismetTextLibrary.h", "FText"),
    "Conv_BoolToText": ("UKismetTextLibrary::Conv_BoolToText", ["bool"], "Kismet/KismetTextLibrary.h", "FText"),
    "Conv_TextToString": ("UKismetTextLibrary::Conv_TextToString", ["FText"], "Kismet/KismetTextLibrary.h", "FString"),
    "TextToUpper": ("UKismetTextLibrary::TextToUpper", ["FText"], "Kismet/KismetTextLibrary.h", "FText"),
    "TextToLower": ("UKismetTextLibrary::TextToLower", ["FText"], "Kismet/KismetTextLibrary.h", "FText"),
    "Conv_IntToString": ("UKismetStringLibrary::Conv_IntToString", ["int32"], "Kismet/KismetStringLibrary.h", "FString"),
    "Conv_FloatToString": ("UKismetStringLibrary::Conv_FloatToString", ["float"], "Kismet/KismetStringLibrary.h", "FString"),
    "Conv_StringToName": ("UKismetStringLibrary::Conv_StringToName", ["FString"], "Kismet/KismetStringLibrary.h", "FName"),
    "Conv_NameToString": ("UKismetStringLibrary::Conv_NameToString", ["FName"], "Kismet/KismetStringLibrary.h", "FString"),
    "Concat_StrStr": ("UKismetStringLibrary::Concat_StrStr", ["FString", "FString"], "Kismet/KismetStringLibrary.h", "FString"),
    # comparisons (bool)
    "EqualEqual_IntInt": ("(({a}) == ({b}))", ["int32", "int32"], "", "bool"),
    "NotEqual_IntInt": ("(({a}) != ({b}))", ["int32", "int32"], "", "bool"),
    "Less_IntInt": ("(({a}) < ({b}))", ["int32", "int32"], "", "bool"),
    "Greater_IntInt": ("(({a}) > ({b}))", ["int32", "int32"], "", "bool"),
    "LessEqual_IntInt": ("(({a}) <= ({b}))", ["int32", "int32"], "", "bool"),
    "GreaterEqual_IntInt": ("(({a}) >= ({b}))", ["int32", "int32"], "", "bool"),
    "EqualEqual_ByteByte": ("((uint8)({a}) == (uint8)({b}))", ["int32", "int32"], "", "bool"),
    "NotEqual_ByteByte": ("((uint8)({a}) != (uint8)({b}))", ["int32", "int32"], "", "bool"),
    "EqualEqual_FloatFloat": ("(({a}) == ({b}))", ["float", "float"], "", "bool"),
    "NotEqual_FloatFloat": ("(({a}) != ({b}))", ["float", "float"], "", "bool"),
    "Less_FloatFloat": ("(({a}) < ({b}))", ["float", "float"], "", "bool"),
    "Greater_FloatFloat": ("(({a}) > ({b}))", ["float", "float"], "", "bool"),
    "LessEqual_FloatFloat": ("(({a}) <= ({b}))", ["float", "float"], "", "bool"),
    "GreaterEqual_FloatFloat": ("(({a}) >= ({b}))", ["float", "float"], "", "bool"),
    "EqualEqual_StrStr": ("(({a}) == ({b}))", ["FString", "FString"], "", "bool"),
    "NotEqual_StrStr": ("(({a}) != ({b}))", ["FString", "FString"], "", "bool"),
    "EqualEqual_NameName": ("(({a}) == ({b}))", ["FName", "FName"], "", "bool"),
    "NotEqual_NameName": ("(({a}) != ({b}))", ["FName", "FName"], "", "bool"),
    "EqualEqual_ObjectObject": ("(({a}) == ({b}))", ["UObject*", "UObject*"], "", "bool"),
    "NotEqual_ObjectObject": ("(({a}) != ({b}))", ["UObject*", "UObject*"], "", "bool"),
    # arithmetic
    "Add_IntInt": ("(({a}) + ({b}))", ["int32", "int32"], "", "int32"),
    "Subtract_IntInt": ("(({a}) - ({b}))", ["int32", "int32"], "", "int32"),
    "Multiply_IntInt": ("(({a}) * ({b}))", ["int32", "int32"], "", "int32"),
    "Divide_IntInt": ("(({a}) / ({b}))", ["int32", "int32"], "", "int32"),
    "Percent_IntInt": ("(({a}) % ({b}))", ["int32", "int32"], "", "int32"),
    "Add_FloatFloat": ("(({a}) + ({b}))", ["float", "float"], "", "float"),
    "Subtract_FloatFloat": ("(({a}) - ({b}))", ["float", "float"], "", "float"),
    "Multiply_FloatFloat": ("(({a}) * ({b}))", ["float", "float"], "", "float"),
    "Divide_FloatFloat": ("(({a}) / ({b}))", ["float", "float"], "", "float"),
    "Multiply_IntFloat": ("(({a}) * ({b}))", ["int32", "float"], "", "float"),
    "Multiply_FloatInt": ("(({a}) * ({b}))", ["float", "int32"], "", "float"),
    "Add_IntFloat": ("(({a}) + ({b}))", ["int32", "float"], "", "float"),
    "Subtract_IntFloat": ("(({a}) - ({b}))", ["int32", "float"], "", "float"),
    "Conv_IntToFloat": ("(float)({a})", ["int32"], "", "float"),
    "Abs_FloatFloat": ("FMath::Abs({a})", ["float"], "", "float"),
    "SafeDivide": ("UKismetMathLibrary::SafeDivide({a}, {b})", ["float", "float"], "Kismet/KismetMathLibrary.h", "float"),
    "SelectFloat": ("UKismetMathLibrary::SelectFloat({a}, {b}, {c})", ["float", "float", "bool"], "Kismet/KismetMathLibrary.h", "float"),
    "SelectInt": ("UKismetMathLibrary::SelectInt({a}, {b}, {c})", ["int32", "int32", "bool"], "Kismet/KismetMathLibrary.h", "int32"),
    # bool ops
    "Not_PreBool": ("(!({a}))", ["bool"], "", "bool"),
    "BooleanOR": ("(({a}) || ({b}))", ["bool", "bool"], "", "bool"),
    "BooleanAND": ("(({a}) && ({b}))", ["bool", "bool"], "", "bool"),
    # system / world
    "IsValid": ("UKismetSystemLibrary::IsValid({a})", ["UObject*"], "Kismet/KismetSystemLibrary.h", "bool"),
    "GetDisplayName": ("UKismetSystemLibrary::GetDisplayName({a})", ["UObject*"], "Kismet/KismetSystemLibrary.h", "FString"),
    "GetPlayerController": ("UGameplayStatics::GetPlayerController({a}, {b})", ["UObject*", "int32"], "Kismet/GameplayStatics.h", "APlayerController*"),
    "GetGameState": ("UGameplayStatics::GetGameState({a})", ["UObject*"], "Kismet/GameplayStatics.h", "AGameStateBase*"),
    "GetGameMode": ("UGameplayStatics::GetGameMode({a})", ["UObject*"], "Kismet/GameplayStatics.h", "AGameModeBase*"),
    "GetGameInstance": ("UGameplayStatics::GetGameInstance({a})", ["UObject*"], "Kismet/GameplayStatics.h", "UGameInstance*"),
    "GetTimeSeconds": ("UGameplayStatics::GetTimeSeconds({a})", ["UObject*"], "Kismet/GameplayStatics.h", "float"),
    "GetLocalSize": ("({a}).GetLocalSize()", [""], "", "FVector2D"),
    "FFloor": ("UKismetMathLibrary::FFloor({a})", ["float"], "Kismet/KismetMathLibrary.h", "int32"),
    "FTrunc": ("UKismetMathLibrary::FTrunc({a})", ["float"], "Kismet/KismetMathLibrary.h", "int32"),
    "FMax": ("UKismetMathLibrary::FMax({a}, {b})", ["float", "float"], "Kismet/KismetMathLibrary.h", "float"),
    "FMin": ("UKismetMathLibrary::FMin({a}, {b})", ["float", "float"], "Kismet/KismetMathLibrary.h", "float"),
    "Conv_IntToFloat": ("((float)({a}))", ["int32"], "", "float"),
    # FVector2D math
    "MakeVector2D": ("FVector2D({a}, {b})", ["float", "float"], "", "FVector2D"),
    "Add_Vector2DVector2D": ("(({a}) + ({b}))", ["FVector2D", "FVector2D"], "", "FVector2D"),
    "Subtract_Vector2DVector2D": ("(({a}) - ({b}))", ["FVector2D", "FVector2D"], "", "FVector2D"),
    "Multiply_Vector2DFloat": ("(({a}) * ({b}))", ["FVector2D", "float"], "", "FVector2D"),
    "VSize2D": ("(({a}).Size())", ["FVector2D"], "", "float"),
}

# USubsystemBlueprintLibrary accessors: bare-call form GetGameInstanceSubsystem(this, PBEventManager)
# emitted as USubsystemBlueprintLibrary::GetGameInstanceSubsystem(this, UPBEventManager::StaticClass())
SUBSYSTEM_STATIC = {
    "GetGameInstanceSubsystem": ("USubsystemBlueprintLibrary::GetGameInstanceSubsystem", "UGameInstanceSubsystem*"),
    "GetEngineSubsystem": ("USubsystemBlueprintLibrary::GetEngineSubsystem", "UEngineSubsystem*"),
    "GetLocalPlayerSubsystem": ("USubsystemBlueprintLibrary::GetLocalPlayerSubsystem", "ULocalPlayerSubsystem*"),
    "GetWorldSubsystem": ("USubsystemBlueprintLibrary::GetWorldSubsystem", "UWorldSubsystem*"),
}
SUBSYSTEM_INC = "Subsystems/SubsystemBlueprintLibrary.h"

# static calls in Default__<Class>-><Method>(...) form (verified signatures only)
STATIC_FUNCS = {
    ("KismetSystemLibrary", "IsValid"): ("UKismetSystemLibrary::IsValid", ["UObject*"], "bool", "Kismet/KismetSystemLibrary.h"),
    ("KismetSystemLibrary", "GetDisplayName"): ("UKismetSystemLibrary::GetDisplayName", ["UObject*"], "FString", "Kismet/KismetSystemLibrary.h"),
    ("KismetSystemLibrary", "K2_ClearAndInvalidateTimerHandle"): ("UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle", ["UObject*", "ref:FTimerHandle"], "void", "Kismet/KismetSystemLibrary.h"),
    ("KismetSystemLibrary", "K2_SetTimer"): ("UKismetSystemLibrary::K2_SetTimer", ["UObject*", "FString", "float", "bool", "float", "float"], "FTimerHandle", "Kismet/KismetSystemLibrary.h"),
    ("KismetSystemLibrary", "PrintString"): ("UKismetSystemLibrary::PrintString", ["UObject*", "FString", "bool", "bool", "FLinearColor", "float"], "void", "Kismet/KismetSystemLibrary.h"),
    ("KismetSystemLibrary", "PrintText"): ("UKismetSystemLibrary::PrintText", ["UObject*", "FText", "bool", "bool", "FLinearColor", "float"], "void", "Kismet/KismetSystemLibrary.h"),
    ("GameplayStatics", "GetPlayerController"): ("UGameplayStatics::GetPlayerController", ["UObject*", "int32"], "APlayerController*", "Kismet/GameplayStatics.h"),
    ("GameplayStatics", "GetGameState"): ("UGameplayStatics::GetGameState", ["UObject*"], "AGameStateBase*", "Kismet/GameplayStatics.h"),
    ("GameplayStatics", "GetGameMode"): ("UGameplayStatics::GetGameMode", ["UObject*"], "AGameModeBase*", "Kismet/GameplayStatics.h"),
    ("GameplayStatics", "GetGameInstance"): ("UGameplayStatics::GetGameInstance", ["UObject*"], "UGameInstance*", "Kismet/GameplayStatics.h"),
    ("KismetMathLibrary", "SafeDivide"): ("UKismetMathLibrary::SafeDivide", ["float", "float"], "float", "Kismet/KismetMathLibrary.h"),
    ("KismetMathLibrary", "SelectFloat"): ("UKismetMathLibrary::SelectFloat", ["float", "float", "bool"], "float", "Kismet/KismetMathLibrary.h"),
    ("KismetMathLibrary", "SelectInt"): ("UKismetMathLibrary::SelectInt", ["int32", "int32", "bool"], "int32", "Kismet/KismetMathLibrary.h"),
    # TArray helpers (elem type pinned to UWidget*; mismatches surface as type-conflicts)
    ("KismetArrayLibrary", "Array_Length"): ("({a}).Num()", ["TArray<UWidget*>"], "int32", ""),
    ("KismetArrayLibrary", "Array_Clear"): ("({a}).Reset()", ["TArray<UWidget*>"], "void", ""),
    ("KismetArrayLibrary", "Array_IsValidIndex"): ("({a}).IsValidIndex({b})", ["TArray<UWidget*>", "int32"], "bool", ""),
    ("KismetArrayLibrary", "Array_Contains"): ("({a}).Contains({b})", ["TArray<UWidget*>", ""], "bool", ""),
    ("KismetArrayLibrary", "Array_Add"): ("({a}).Add({b})", ["TArray<UWidget*>", ""], "int32", ""),
    ("KismetArrayLibrary", "Array_AddUnique"): ("({a}).AddUnique({b})", ["TArray<UWidget*>", ""], "int32", ""),
    ("KismetArrayLibrary", "Array_RemoveItem"): ("({a}).RemoveItem({b})", ["TArray<UWidget*>", ""], "bool", ""),
    ("KismetArrayLibrary", "Array_Get"): ("({a})[{b}]", ["TArray<UWidget*>", "int32"], "UWidget*", ""),
}
# bare-call forms of static kismet functions (no Default__ prefix in conv output)
BARE_STATIC = {
    "K2_ClearAndInvalidateTimerHandle": ("KismetSystemLibrary", "K2_ClearAndInvalidateTimerHandle"),
    "K2_SetTimer": ("KismetSystemLibrary", "K2_SetTimer"),
    "PrintString": ("KismetSystemLibrary", "PrintString"),
    "PrintText": ("KismetSystemLibrary", "PrintText"),
}

# engine self-call methods (bare Name(args) on this), signature-verified UE 4.27; ret None -> auto temp
SELF_CALLS = {
    "GetOwningPlayer": ("APlayerController*", []),
    "GetOwningPlayerPawn": ("APawn*", []),
    "GetOwningLocalPlayer": ("ULocalPlayer*", []),
    "GetGameInstance": ("UGameInstance*", []),
    "GetDesiredSize": ("FVector2D", []),
    "SlotAsCanvasSlot": ("UCanvasPanelSlot*", ["UWidget*"]),
    "IsVisible": ("bool", []),    "IsAnimationPlaying": ("bool", ["UWidgetAnimation*"]),
    "StopAnimation": ("void", ["UWidgetAnimation*"]),
    "PlayAnimation": ("UUMGSequencePlayer*", ["UWidgetAnimation*", "float", "int32", "enum:EUMGSequencePlayMode::Type", "float", "bool"]),
    "PlayAnimationForward": ("UUMGSequencePlayer*", ["UWidgetAnimation*", "float", "bool"]),
    "PlayAnimationReverse": ("UUMGSequencePlayer*", ["UWidgetAnimation*", "float", "bool"]),
    "RemoveFromParent": ("void", []),
}

# member type -> cpp include needed when a member/self-call of this type is required
TYPE_INC = {"UWidgetAnimation*": "Animation/WidgetAnimation.h"}

# BP names that are engine virtual events (wrong to emit as plain methods -> complex line)
NATIVE_EVENT_FNS = {"OnMouseButtonDown", "OnMouseButtonUp", "OnMouseMove", "OnMouseButtonEnter",
                    "OnMouseButtonLeave", "OnMouseWheel", "OnFocusReceived", "OnFocusLost",
                    "OnKeyDown", "OnKeyUp", "OnKeyChar", "OnAnimationFinished", "OnAnimationStarted",
                    "OnPaint", "OnDragDetected", "OnDragEnter", "OnDragLeave", "OnDragCancelled",
                    "OnDrop", "OnTouchStarted", "OnTouchMoved", "OnTouchEnded", "OnTouchGesture"}

EVENT_OVERRIDES = {
    "PreConstruct": dict(cpp="NativePreConstruct", params=[], super="Super::NativePreConstruct();"),
    "Construct": dict(cpp="NativeConstruct", params=[], super="Super::NativeConstruct();"),
    "Destruct": dict(cpp="NativeDestruct", params=[], super="Super::NativeDestruct();"),
    "Tick": dict(cpp="NativeTick",
                 params=[("const FGeometry &", "MyGeometry"), ("float", "InDeltaTime")],
                 super="Super::NativeTick(MyGeometry, InDeltaTime);"),
}

# non-reflected struct arg types: cannot be UPROPERTY members -> classes whose event args need them
# as persistent state go to the complex line (only when the ubergraph actually reads the value)
NON_REFLECTED = {"FGeometry", "const FGeometry &", "FPointerEvent", "FFocusEvent", "FKeyEvent", "FReply"}

SLATE_VIS = {0: "ESlateVisibility::Visible", 1: "ESlateVisibility::Collapsed", 2: "ESlateVisibility::Hidden",
             3: "ESlateVisibility::HitTestInvisible", 4: "ESlateVisibility::SelfHitTestInvisible"}

# names that are not parameters/locals we need to deal with
TEMP_PREFIXES = ("CallFunc_", "K2Node_", "Temp_", "CallFunc_Array_", "K2Node_Select", "CallFunc_Conv_")

# engine U-classes reachable from PBGenerated.h includes (no forward declaration needed in chunk headers)
ENGINE_PROVIDED = {
    "UTextBlock", "UImage", "UProgressBar", "UWidget", "UPanelWidget", "UWidgetSwitcher",
    "UMaterialInstanceDynamic", "UMaterialInterface", "UTexture", "UTexture2D", "UUserWidget",
    "UCommonActivatableWidget", "UCommonButtonBase", "UCommonUserWidget", "APlayerController", "APawn",
    "UGameInstance", "ULocalPlayer", "UWorld", "AGameStateBase", "AGameModeBase", "UPanelSlot",
    "UUMGSequencePlayer",  # forward-declared via Blueprint/UserWidget.h include chain
}

# BP-native parent names that map to engine A-prefixed classes
A_CLASSES = {"Actor": "AActor", "HUD": "AHUD", "PlayerController": "APlayerController",
             "Pawn": "APawn", "Character": "ACharacter", "GameState": "AGameStateBase",
             "GameStateBase": "AGameStateBase", "Info": "AInfo", "SaveGame": "USaveGame",
             "CameraActor": "ACameraActor", "TriggerBox": "ATriggerBox"}

# dangling BP parents (parent asset not shipped in any pak; see PBBPParentShims.h)
PARENT_SHIMS = {"PBHUD": "UPBHUDShim"}

ENGINE_PARENT_OK = {"UserWidget": "UUserWidget", "CommonActivatableWidget": "UCommonActivatableWidget",
                    "CommonButtonBase": "UCommonButtonBase", "CommonUserWidget": "UCommonUserWidget",
                    "CommonBoundActionButton": "UCommonBoundActionButton", "Widget": "UWidget",
                    "PanelWidget": "UPanelWidget", "ContentWidget": "UContentWidget",
                    "UserListEntry": "UUserListEntry", "UserObjectListEntry": "UUserObjectListEntry"}
# parent cpp name -> extra header include required in chunk headers (None = PBGenerated already provides)
PARENT_EXTRA_INC = {"UCommonBoundActionButton": "CommonBoundActionButton.h",
                    "UUserListEntry": "Common/UI/Widgets?no", "UUserObjectListEntry": None,
                    "UContentWidget": None}


class Skip(Exception):
    pass


# =============================================================================================
# decode (needs RE work tree)
# =============================================================================================
class K2:
    def __init__(self, re_out):
        if re_out and os.path.isdir(re_out) and re_out not in sys.path:
            sys.path.insert(0, re_out)
        rt = os.path.join(REPO, "tools")
        if rt not in sys.path:
            sys.path.append(rt)
        import k2disasm as K, k2mem, k2scan, k2struct, k2cpp
        import uasset_parse as UP, uasset_exports as UE
        self.K = K; self.mem = k2mem; self.scan = k2scan; self.struct = k2struct; self.cpp = k2cpp
        self.UP = UP; self.UE = UE


def decode_scripts(k2, asset_path):
    p = asset_path
    ux = p[:-7] + ".uexp"
    d = open(p, "rb").read()
    o = k2.UP.parse_summary(d)
    names = k2.UP.read_names(d, o)
    exps = k2.UE.read_exports(d, o, names)
    imps = k2.UP.read_imports(d, o, names)
    ue = open(ux, "rb").read()
    k2.K.NAMES = names
    k2.K.IMPORTS = [i[3] for i in imps]
    k2.K.EXPORTS = [(x["name"], x["off"], x["size"]) for x in exps]
    out = {}
    for e in exps:
        seg = ue[e["off"] - len(d): e["off"] - len(d) + e["size"]]
        exact = None   # decode whose memory-size total equals the exported bytecode buffer size
        loose = None   # ENDOFSCRIPT-terminated decode with a size mismatch (still statement-valid; offsets may drift)
        for ep, buf, ser in k2.scan.find_script(seg):
            try:
                ms, _, tot = k2.mem.analyze(seg[ep:ep + ser])
                if ms and "ENDOFSCRIPT" in ms[-1][1]:
                    if tot == buf:
                        if exact is None or len(ms) > len(exact):
                            exact = ms
                    elif loose is None or len(ms) > len(loose):
                        loose = ms
            except Exception:
                pass
        best = exact or loose
        if best is not None:
            out[e["name"]] = best
    return out


# =============================================================================================
# helpers
# =============================================================================================
def owners_of(raw):
    """{ident: (owner, EX_kind)} from a raw k2mem statement string (prefer a non-empty EX kind)."""
    out = {}
    for m in re.finditer(r"([A-Za-z_]\w*)\s+\[owner=([^\]]+)\]\s+(?:/\*EX_(\w+)\*/)?", raw):
        ident, own, kind = m.group(1), m.group(2), m.group(3) or ""
        if ident not in out or (out[ident][1] == "" and kind):
            out[ident] = (own, kind)
    return out


def all_owners(raw):
    """list of (ident, owner, EX_kind) for every occurrence in a raw statement (duplicates kept)."""
    out = []
    for m in re.finditer(r"([A-Za-z_]\w*)\s+\[owner=([^\]]+)\]\s+(?:/\*EX_(\w+)\*/)?", raw):
        out.append((m.group(1), m.group(2), m.group(3) or ""))
    return out


def split_args(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "([<":
            depth += 1
        elif ch in ")]>":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip()); cur = ""
        else:
            cur += ch
    cur = cur.strip()
    if cur or out:
        out.append(cur)
    return out


class Ctx:
    """per-class inference state"""
    def __init__(self, base, parents):
        self.base = base                 # BP class base name (without _C)
        self.parents = parents           # list of ancestor BP names, nearest first (for owner comparison)
        self.req = {}                    # ident -> cpp type (requirement from usage)
        self.member_kind = {}            # ident -> recv kind (text/widget/image/...)
        self.instance = set()            # instance-variable names seen
        self.rename = {}                 # per-function param renames (collision with members)
        self.params = set()              # per-function parameter names (raw BP names)
        self.current_raw = ""            # raw (unsanitized) current function name
        self.links = {}                  # lhs <-> param type-propagation pairs (custom events)
        self.owner_map = {}              # ident -> owning function/class name (class-level prepass)
        self.event_reads = {}            # K2Node_Event_X -> number of read occurrences across scripts
        self.temp_types = {}             # local temp -> known cpp type (dyncast / subsystem casts)
        self.delegates = {}              # delegate member name -> list of (type, argname)
        self.broadcast_uses = []         # (del name, [cpp args])
        self.broadcast_used = set()      # delegates that had at least one Broadcast emission
        self.ufunction_names = set()     # methods referenced by BindUFunction strings
        self.delegate_bind = {}          # local delegate name -> bound UFunction (K2_SetTimerDelegate rewrite)
        self.siblings = set()            # function names translated in this same class
        self.parent_methods = set()      # method names declared on the parent chain (PBGenerated)
        self.includes = set()
        self.ret = None                  # return type
        self.ret_var = None

    def need(self, name, cpptype):
        names = [name]
        if name in self.links:
            names.append(self.links[name])
        for nm in names:
            if cpptype is None:
                continue
            old = self.req.get(nm)
            if old is not None:
                if old == cpptype:
                    continue
                # a pointer requirement is satisfied by any pointer type (e.g. UTextBlock* -> UObject*)
                if cpptype == "UObject*" and old.endswith("*"):
                    continue
                if old == "UObject*" and cpptype.endswith("*"):
                    self.req[nm] = cpptype
                    continue
                # generic widget requirement satisfied by a concrete pointer (UTextBlock* vs UWidget*)
                if cpptype == "UWidget*" and old.endswith("*"):
                    continue
                if old == "UWidget*" and cpptype.endswith("*"):
                    self.req[nm] = cpptype
                    continue
                raise Skip("type-conflict:%s %s vs %s" % (nm, old, cpptype))
            self.req[nm] = cpptype
            inc = TYPE_INC.get(cpptype)
            if inc:
                self.includes.add(inc)


# =============================================================================================
# translation
# =============================================================================================
def _render(tpl, cppargs):
    if "{a}" in tpl:
        return tpl.format(a=cppargs[0] if len(cppargs) > 0 else "",
                          b=cppargs[1] if len(cppargs) > 1 else "",
                          c=cppargs[2] if len(cppargs) > 2 else "")
    return "%s(%s)" % (tpl, ", ".join(cppargs))


def translate_arg(a, at, ctx):
    """one call argument -> cpp text; records type requirements"""
    if at and at.startswith("enum:"):
        et = at[len("enum:"):]
        return "(%s)(%s)" % (et, translate_expr(a, None, ctx))
    if at and at.startswith("ref:"):
        nm = ctx.rename.get(a.strip(), a.strip())
        if not re.fullmatch(r"[A-Za-z_]\w*", a.strip()):
            raise Skip("ref-arg:%s" % a[:40])
        ctx.need(nm, at[len("ref:"):])
        return nm
    m = re.fullmatch(r'softobject\("([^"]*)"\)', a.strip())
    if m:
        et = (at or "TSoftObjectPtr<UTexture2D>").strip()
        mm = re.fullmatch(r"TSoftObjectPtr<([\w:]+)>", et)
        inner = mm.group(1) if mm else "UTexture2D"
        return "TSoftObjectPtr<%s>(FSoftObjectPath(TEXT(\"%s\")))" % (inner, m.group(1))
    return translate_expr(a, at, ctx)


def translate_expr(expr, want, ctx, rawhint=""):
    """conv expression -> cpp expression; records type requirements. want = expected cpp type or None."""
    e = expr.strip()
    br = owners_of(rawhint) if rawhint else {}

    # literals
    if re.fullmatch(r"-?\d+\.\d*f?", e):
        v = e.rstrip("f"); return v + "f"
    if re.fullmatch(r"-?\d+", e):
        return e
    if e in ("true", "false"):
        return e
    if e == "text()":
        return "FText::GetEmpty()"
    m = re.fullmatch(r'FName\("([^"]*)"\)', e)
    if m:
        return 'FName(TEXT("%s"))' % m.group(1)
    m = re.fullmatch(r'FString\("([^"]*)"\)', e)
    if m:
        return 'FString(TEXT("%s"))' % m.group(1)
    m = re.fullmatch(r'"([^"]*)"', e)
    if m:
        return 'TEXT("%s")' % m.group(1)
    m = re.fullmatch(r'text (?:table )?\S*[""]([^""]*)[""]', e)
    if m:
        return 'FText::FromString(TEXT("%s"))' % m.group(1)
    m = re.fullmatch(r'text localised\s+"([^"]*)"(?:\s+key\s+\w+)?', e)
    if m:
        return 'FText::FromString(TEXT("%s"))' % m.group(1)

    # static call on Default__<Class>
    m = re.fullmatch(r"Default__([A-Za-z_]\w*)->(?:<nopath>->)?([A-Za-z_]\w*)\((.*)\)", e)
    if m:
        cname, meth, argstr = m.group(1), m.group(2), m.group(3)
        args = split_args(argstr)
        key = (cname, meth)
        if key in STATIC_FUNCS:
            tpl, atypes, ret, inc = STATIC_FUNCS[key]
            if len(args) != len(atypes):
                raise Skip("static-argc:%s.%s(%d!=%d)" % (cname, meth, len(args), len(atypes)))
            cppargs = [translate_arg(a, at, ctx) for a, at in zip(args, atypes)]
            if inc:
                ctx.includes.add(inc)
            return _render(tpl, cppargs)
        if meth == "Create" and cname in ("WidgetBlueprintLibrary",):
            if len(args) != 3:
                raise Skip("create-argc:%d" % len(args))
            clsarg = args[1].strip()
            if not re.fullmatch(r"[A-Za-z_]\w*", clsarg):
                raise Skip("create-arg:%s" % clsarg[:40])
            ucls = "U" + clsarg
            if ucls not in ctx.pbgen_classes and ucls not in ctx.known_classes:
                raise Skip("create-class:%s" % clsarg)
            ctx.includes.add("Blueprint/WidgetBlueprintLibrary.h")
            cppargs = [translate_expr(args[0], None, ctx), "%s::StaticClass()" % ucls,
                       translate_expr(args[2], None, ctx)]
            return "UWidgetBlueprintLibrary::Create(%s)" % ", ".join(cppargs)
        raise Skip("static:%s.%s" % (cname, meth))

    # bare call: Name(args)
    m = re.fullmatch(r"([A-Za-z_]\w*)\((.*)\)", e)
    if m:
        name, argstr = m.group(1), m.group(2)
        args = split_args(argstr)
        if name in SUBSYSTEM_STATIC:
            if len(args) != (2 if name != "GetEngineSubsystem" else 1):
                raise Skip("subsys-argc:%s" % name)
            tpl, ret = SUBSYSTEM_STATIC[name]
            clsarg = args[-1].strip()
            if not re.fullmatch(r"[A-Za-z_]\w*", clsarg):
                raise Skip("subsys-arg:%s" % clsarg[:40])
            ucls = "U" + clsarg
            if ucls not in ctx.pbgen_classes and ucls not in ctx.known_classes:
                raise Skip("subsys-class:%s" % clsarg)
            ctx.includes.add(SUBSYSTEM_INC)
            cppargs = [translate_expr(a, None, ctx) for a in args[:-1]]
            cppargs.append("%s::StaticClass()" % ucls)
            # the object really is U<cls>; cast so later method calls can be verified against it
            return "Cast<%s>(%s(%s))" % (ucls, tpl, ", ".join(cppargs))
        if name == "Create":
            if len(args) != 3:
                raise Skip("create-argc:%d" % len(args))
            clsarg = args[1].strip()
            if not re.fullmatch(r"[A-Za-z_]\w*", clsarg):
                raise Skip("create-arg:%s" % clsarg[:40])
            ucls = "U" + clsarg
            if ucls not in ctx.pbgen_classes and ucls not in ctx.known_classes:
                raise Skip("create-class:%s" % clsarg)
            ctx.includes.add("Blueprint/WidgetBlueprintLibrary.h")
            cppargs = [translate_expr(args[0], None, ctx), "%s::StaticClass()" % ucls,
                       translate_expr(args[2], None, ctx)]
            return "UWidgetBlueprintLibrary::Create(%s)" % ", ".join(cppargs)
        if name == "K2_SetTimerDelegate":
            fn = ctx.delegate_bind.get(args[0].strip())
            if not fn:
                raise Skip("timer-delegate:%s" % args[0][:30])
            # K2_SetTimerDelegate(Del, Time, bLoop, d1, d2) == K2_SetTimer(this, "Fn", ...)
            args2 = args[1:] + ["0.0f", "0.0f"]
            cppargs = ["this", 'FString(TEXT("%s"))' % fn,
                       "((float)(%s))" % translate_expr(args2[0], None, ctx),
                       "((bool)(%s))" % translate_expr(args2[1], None, ctx),
                       translate_expr(args2[2], None, ctx), translate_expr(args2[3], None, ctx)]
            ctx.includes.add("Kismet/KismetSystemLibrary.h")
            return "UKismetSystemLibrary::K2_SetTimer(%s)" % ", ".join(cppargs)
        if name in BARE_STATIC:
            key = BARE_STATIC[name]
            tpl, atypes, ret, inc = STATIC_FUNCS[key]
            if len(args) != len(atypes):
                raise Skip("static-argc:%s(%d!=%d)" % (name, len(args), len(atypes)))
            cppargs = [translate_arg(a, at, ctx) for a, at in zip(args, atypes)]
            if inc:
                ctx.includes.add(inc)
            return _render(tpl, cppargs)
        if name in EXPR_FUNCS:
            tpl, atypes, inc, ret = EXPR_FUNCS[name]
            if len(args) != len(atypes):
                raise Skip("expr-argc:%s(%d!=%d)" % (name, len(args), len(atypes)))
            cppargs = [translate_arg(a, at, ctx) for a, at in zip(args, atypes)]
            if inc:
                ctx.includes.add(inc)
            return _render(tpl, cppargs)
        if name in SELF_CALLS:
            ret, atypes = SELF_CALLS[name]
            if len(args) != len(atypes):
                raise Skip("self-argc:%s(%d!=%d)" % (name, len(args), len(atypes)))
            cppargs = [translate_arg(a, at, ctx) for a, at in zip(args, atypes)]
            return "%s(%s)" % (name, ", ".join(cppargs))
        if name in ctx.siblings or name in ctx.parent_methods:
            cppargs = [translate_expr(a, None, ctx) for a in args]
            if name == ctx.current_fn and name in ctx.parent_methods:
                return "Super::%s(%s)" % (name, ", ".join(cppargs))
            if name == ctx.current_fn:
                raise Skip("self-recursion:%s" % name)
            return "%s(%s)" % (name, ", ".join(cppargs))
        raise Skip("expr:%s" % e[:60])

    # member call used as value:  Recv->Method(args) / Recv-><nopath>->Method(args)
    m = re.fullmatch(r"([A-Za-z_]\w*)->(?:<nopath>->)?([A-Za-z_]\w*)\((.*)\)", e)
    if m:
        recv, meth, argstr = m.group(1), m.group(2), m.group(3)
        line, _ret = emit_member_call(recv, meth, split_args(argstr), ctx)
        return line

    # struct-field receiver chain:  AttackInfo.VictimPlayerState->GetPlayerName()
    m = re.fullmatch(r"([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)+)->(?:<nopath>->)?([A-Za-z_]\w*)\((.*)\)", e)
    if m:
        recv_expr, meth, argstr = m.group(1), m.group(2), m.group(3)
        parts = recv_expr.split(".")
        ftype = ctx.req.get(parts[0]) or ctx.temp_types.get(parts[0]) or ""
        for f in parts[1:]:
            fs = (getattr(ctx, "struct_fields", {}) or {}).get(ftype, {}).get(f)
            if not fs:
                raise Skip("chain-field:%s.%s" % (ftype or "?", f))
            ftype = fs
        base_cls = ftype[:-1].strip() if ftype.endswith("*") else ftype
        ret = None
        table = getattr(ctx, "rets_all", {})
        m_all = getattr(ctx, "methods_all", {})
        if base_cls in table and meth in table[base_cls]:
            ret = table[base_cls][meth]
        else:
            em = ENGINE_METHODS.get(meth)
            if em and (base_cls == em[0][:-1] if em[0].endswith("*") else False):
                ret = em[1]
        if ret is None:
            raise Skip("chain-meth:%s.%s" % (base_cls or "?", meth))
        cppargs = [translate_expr(a, None, ctx) for a in split_args(argstr)]
        return "%s->%s(%s)" % (recv_expr, meth, ", ".join(cppargs))

    # typed field read passthrough:  TypedRecv->Field  (X->PlayerState)
    m = re.fullmatch(r"([A-Za-z_]\w*)->([A-Za-z_]\w*)", e)
    if m and (m.group(1) in ctx.temp_types or m.group(1) in ctx.req or m.group(1) in ctx.instance):
        return "%s->%s" % (m.group(1), m.group(2))

    # plain identifier (BP var names with spaces sanitize to their member/param form)
    e = re.sub(r"(\d+\.\d+)fe([+-]?\d+)", r"\1e\2f", e)   # conv artifact: "1.0fe-06" -> "1.0e-06f"
    m = re.fullmatch(r"([A-Za-z_]\w*)\[(\w+)\]", e)
    if m and (m.group(1) in ctx.instance or m.group(1) in ctx.temp_types or m.group(1) in ctx.req):
        return "%s[%s]" % (m.group(1), m.group(2))         # array element read (elem type from decl)
    if not re.fullmatch(r"[A-Za-z_]\w*", e):
        e2 = re.sub(r"\W", "_", e)
        if " " in e and re.fullmatch(r"[A-Za-z_]\w*", e2) and not e.startswith(("TEXT(", "FText")):
            e = e2
    if re.fullmatch(r"[A-Za-z_]\w*", e):
        nm = ctx.rename.get(e, e)
        if want:
            ctx.need(nm, want)
        return nm

    # member.field chains (struct field read) - pass through, type unknown
    if re.fullmatch(r"[A-Za-z_]\w*(\.[A-Za-z_]\w*)+", e):
        return e

    raise Skip("expr:%s" % e[:60])


# engine methods commonly called on UObject/UWidget-typed receivers (receiver retyped to the owner class)
ENGINE_METHODS = {
    "RemoveFromParent": ("UUserWidget*", "void"),
    "GetCachedGeometry": ("UWidget*", "FGeometry"),
    "GetPaintSpaceGeometry": ("UWidget*", "FGeometry"),
    "SetText": ("UTextBlock*", "void"),
    "GetText": ("UTextBlock*", "FText"),
    "SetBrushColor": ("UImage*", "void"),
    "SetColorAndOpacity": ("UImage*", "void"),
    "GetDynamicMaterial": ("UImage*", "UMaterialInstanceDynamic*"),
    "SetActiveWidgetIndex": ("UWidgetSwitcher*", "void"),
    "GetAllChildren": ("UPanelWidget*", "TArray<UWidget*>"),
    "ClearChildren": ("UPanelWidget*", "void"),
    "AddChild": ("UPanelWidget*", "UPanelSlot*"),
    "SetWidthOverride": ("USizeBox*", "void"),
    "SetHeightOverride": ("USizeBox*", "void"),
    "SetFocus": ("UWidget*", "void"),
    "IsAnimationPlaying": ("UUserWidget*", "bool"),
    "GetPlayerName": ("APlayerState*", "FString"),
    "IsInViewport": ("UUserWidget*", "bool"),
    "SetScrollOffset": ("UScrollBox*", "void"),
    "GetScrollOffset": ("UScrollBox*", "float"),
    "SetRenderOpacity": ("UWidget*", "void"),
    "SetColorAndOpacity": ("UUserWidget*", "void"),
    "GetDesiredSize": ("UWidget*", "FVector2D"),
    "SetOffsets": ("UCanvasPanelSlot*", "void"),
    "SetFont": ("UTextBlock*", "void"),
    "SetShadowColorAndOpacity": ("UTextBlock*", "void"),
    "SetShadowOffset": ("UTextBlock*", "void"),
    "SetTextTransformPolicy": ("UTextBlock*", "void"),
    "SetPosition": ("UCanvasPanelSlot*", "void"),
    "SetSize": ("UCanvasPanelSlot*", "void"),
    "SetZOrder": ("UCanvasPanelSlot*", "void"),
    "SetAlignment": ("UCanvasPanelSlot*", "void"),
    "SetAutoSize": ("UCanvasPanelSlot*", "void"),
    "IsVisible": ("UUserWidget*", "bool"),
    "PrintString": ("UObject*", "void"),
    "PrintText": ("UObject*", "void"),
    "FlushPersistentDebugLines": ("UObject*", "void"),
}


def emit_member_call(recv, meth, args, ctx):
    """member method call -> (cpp line, return type or None). METHODS table first, then
    PBGenerated-verified methods on typed receivers (project widget/manager calls)."""
    spec = METHODS.get(meth)
    if spec is not None:
        o = ctx.owner_map.get(recv, "")
        if recv in ctx.instance or recv in ctx.temp_types or (o and o != ctx.current_fn and o != ctx.current_raw and not o.startswith("ExecuteUbergraph")):
            ctx.need(recv, RECV_TYPE[spec["recv"]])
            if not is_temp_name(recv):
                ctx.instance.add(recv)
        else:
            raise Skip("recv:%s(%s)" % (recv, o or "?"))
        if len(args) != len(spec["args"]):
            raise Skip("argc:%s %d" % (meth, len(args)))
        cppargs = []
        for a, at in zip(args, spec["args"]):
            if meth == "SetVisibility":
                if not re.fullmatch(r"\d+", a.strip()):
                    raise Skip("visibility:%s" % a)
                n = int(a)
                if n not in SLATE_VIS:
                    raise Skip("visibility-val:%d" % n)
                cppargs.append(SLATE_VIS[n])
            else:
                cppargs.append(translate_arg(a, at, ctx))
        if spec.get("inc"):
            ctx.includes.add(spec["inc"])
        return "%s->%s(%s)" % (recv, meth, ", ".join(cppargs)), spec.get("ret", "void")
    # PBGenerated/repo-verified method on a typed receiver; untyped or UObject-typed receivers
    # get typed via the unique-declarer reverse index (engine receivers via ENGINE_METHODS)
    base = ctx.temp_types.get(recv) or ctx.req.get(recv) or ""
    base_cls = base[:-1].strip() if base.endswith("*") else base
    ret = None
    table = getattr(ctx, "rets_all", {})
    m_all = getattr(ctx, "methods_all", {})
    if base_cls and base_cls in table and meth in table[base_cls]:
        ret = table[base_cls][meth]
    elif base_cls and base_cls in ctx.pbgen_classes and meth in m_all.get(base_cls, set()):
        ret = "void"
    else:
        # engine receiver types (project headers do not declare engine classes)
        em = ENGINE_METHODS.get(meth)
        if em and (base_cls in ("", "UObject", "UWidget") or base_cls.endswith("_C")
                   or (em[0].endswith("*") and base_cls == em[0][:-1])
                   or (base_cls.startswith("U") and base_cls != "UObject" and base_cls not in ctx.pbgen_classes)):
            t_old = ctx.req.get(recv, "")
            if t_old.endswith("*") and t_old != "UObject*":
                pass  # keep the existing concrete type; engine method resolution at build
            else:
                ctx.need(recv, em[0])
            ret = em[1]
        else:
            # untyped receiver: type it from the unique class that declares this method
            cands = getattr(ctx, "by_meth", {}).get(meth, [])
            if len(cands) == 1 and (not base_cls or base_cls == "UObject" or base_cls == "UWidget"):
                ucls = cands[0]
                ctx.need(recv, ucls + "*")
                if not is_temp_name(recv):
                    ctx.instance.add(recv)
                ret = getattr(ctx, "rets_all", {}).get(ucls, {}).get(meth, "void")
            else:
                raise Skip("pbgen-mcall:%s.%s" % (base_cls or "?", meth))
    if recv not in ctx.instance and recv not in ctx.temp_types:
        raise Skip("recv-untyped:%s" % recv)
    cppargs = [translate_expr(a, None, ctx) for a in args]
    return "%s->%s(%s)" % (recv, meth, ", ".join(cppargs)), ret


def translate_stmts(stmts, ctx, fname, decls=None):
    """Translate simple (non-control) statements: list of (conv, raw). -> cpp lines.
    decls: if a list is given, temporal locals are appended as (ctype, name) for hoisting (goto-safe)."""
    ctx.current_fn = fname
    lines = []
    for conv, raw in stmts:
        c = (conv or "").strip()
        if c in ("return;", "; // nothing", "/* ENDOFSCRIPT */", "", "ComputedJump(EntryPoint);"):
            continue
        ow = owners_of(raw or "")

        # ---- ubergraph dispatch call inside a wrapper
        m = re.fullmatch(r"ExecuteUbergraph_(\w+)\((\d+)\);", c)
        if m:
            lines.append("\tExecuteUbergraph_%s(%s);" % (m.group(1), m.group(2)))
            continue

        # ---- multi-out BreakVector2D(V, X, Y)
        m = re.fullmatch(r"BreakVector2D\((.+)\);", c)
        if m:
            args = split_args(m.group(1))
            if len(args) != 3:
                raise Skip("breakv2:%d" % len(args))
            v = translate_expr(args[0], None, ctx, raw)
            for i, outn in enumerate(args[1:]):
                nm = ctx.rename.get(outn, outn)
                ctx.need(nm, "float")
                if is_temp_name(outn):
                    if not any(n == nm for _, n in decls):
                        decls.append(("float", nm))
                else:
                    ctx.instance.add(nm)
                lines.append("\t%s = %s.%s;" % (nm, v, "X" if i == 0 else "Y"))
            continue

        # ---- MakeStruct field init:  K2Node_MakeStruct_Margin.Left = 0.0f;
        m = re.fullmatch(r"(K2Node_MakeStruct_(\w+))\.(\w+) = (.+);", c)
        if m:
            st = MAKE_STRUCT_TYPES.get(re.sub(r"_\d+$", "", m.group(2)))
            if not st:
                raise Skip("makestruct:%s" % m.group(2))
            nm = m.group(1)
            ctx.temp_types[nm] = st
            if decls is not None and not any(n == nm for _, n in decls):
                decls.append((st, nm))
            val = translate_expr(m.group(4), None, ctx, raw)
            lines.append("\t%s.%s = %s;" % (nm, m.group(3), val))
            continue

        # ---- assignment:  X = expr;
        m = re.fullmatch(r"([A-Za-z_]\w*) = (.+);", c)
        if m:
            lhs, rhs = m.group(1), m.group(2)
            o, kd = ow.get(lhs, ("", ""))
            is_member = (o and o != fname and o != ctx.current_raw) and (not is_temp_name(lhs)) \
                and (not lhs.startswith(("K2Node_", "CallFunc_", "Temp_")))

            # BP persistent event-arg locals: K2Node_Event_X / K2Node_CustomEvent_X = Param
            if lhs.startswith("K2Node_Event_") or lhs.startswith("K2Node_CustomEvent_"):
                if rhs == "IsDesignTime" and ctx.current_fn == "PreConstruct":
                    ctx.need(lhs, "bool")
                    ctx.instance.add(lhs)
                    ctx.rename[lhs] = "IsDesignTime()"
                    lines.append("\t%s = IsDesignTime();" % lhs)
                    continue
                if rhs in ctx.params:
                    real = ctx.rename.get(rhs, rhs)
                    if ctx.current_fn in EVENT_OVERRIDES and ctx.req.get(real, "") in NON_REFLECTED:
                        if ctx.event_reads.get(lhs, 0) > 0:
                            raise Skip("event-arg:%s" % lhs)
                        continue        # value never read anywhere -> drop the copy
                    ctx.links[lhs] = real
                    ctx.links[real] = lhs
                    ctx.instance.add(lhs)
                    ctx.rename[lhs] = real      # in-wrapper reads use the parameter
                    lines.append("\t%s = %s;" % (lhs, real))
                    continue
                raise Skip("event-arg-wrapper:%s" % rhs)
            if lhs.startswith("K2Node_DynamicCast_As") and re.fullmatch(r"K2Node_DynamicCast_As\w+ = dyncast<([A-Za-z_]\w+)>\((.+)\);", c):
                m2 = re.fullmatch(r"(K2Node_DynamicCast_As\w+) = dyncast<([A-Za-z_]\w+)>\((.+)\);", c)
                nm, bptype = m2.group(1), m2.group(2)
                ucls = "U" + bptype
                if ucls not in ctx.pbgen_classes and ucls not in ctx.known_classes:
                    raise Skip("dyncast-class:%s" % bptype)
                src = translate_expr(m2.group(3), None, ctx, raw)
                ctx.temp_types[nm] = ucls + "*"
                if decls is not None and not any(n == nm for _, n in decls):
                    decls.append((ucls + "*", nm))
                lines.append("\t%s = Cast<%s>(%s);" % (nm, ucls, src))
                continue
            if lhs.startswith("K2Node_"):
                raise Skip("k2node-assign:%s" % lhs)

            # assignment to a non-temp local that is not a parameter -> return value
            if (not is_member) and (not is_temp_name(lhs)) and (lhs not in ctx.rename) and (lhs not in ctx.params):
                if lhs in ctx.instance:
                    ctx.rename[lhs] = lhs + "_Local"    # would shadow the member (C4458)
                nm = ctx.rename.get(lhs, lhs)
                val = translate_expr(rhs, None, ctx, raw)
                t = infer_expr_type(rhs, ctx, raw)
                if ctx.ret is None:
                    if not t:
                        raise Skip("ret-type:%s" % lhs)
                    ctx.ret = t
                ctx.ret_var = nm
                if decls is not None:
                    if not any(n == nm for _, n in decls):
                        decls.append((ctx.ret, nm))
                    lines.append("\t%s = %s;" % (nm, val))
                else:
                    lines.append("\treturn %s;" % val)
                continue

            if not is_member:
                # a graph temp sharing its name with a class member would shadow it (C4458 is an error here)
                if lhs in ctx.instance and lhs not in ctx.rename:
                    ctx.rename[lhs] = lhs + "_Local"
                nm = ctx.rename.get(lhs, lhs)
                val = translate_expr(rhs, None, ctx, raw)
                t = infer_expr_type(rhs, ctx, raw)
                if t and is_temp_name(lhs):
                    ctx.temp_types[lhs] = t
                if decls is not None:
                    if t is None:
                        # cannot hoist a declaration without a type (goto-safe scoping) -> drop this function
                        raise Skip("local-type:%s" % lhs)
                    if t and nm not in ctx.req:
                        ctx.req[nm] = t
                    if not any(n == nm for _, n in decls):
                        decls.append((t, nm))
                    lines.append("\t%s = %s;" % (nm, val))
                elif t:
                    ctx.req[nm] = t
                    lines.append("\t%s %s = %s;" % (t, nm, val))
                else:
                    lines.append("\tauto %s = %s;" % (nm, val))
                continue

            # member assignment
            want = ctx.req.get(lhs) or infer_literal_type(rhs)
            val = translate_expr(rhs, want, ctx, raw)
            if lhs not in ctx.req:
                t = infer_expr_type(rhs, ctx, raw)
                if t:
                    ctx.need(lhs, t)
            lhs_s = ctx.rename.get(lhs, lhs)
            ctx.instance.add(lhs_s)
            lines.append("\t%s = %s;" % (lhs_s, val))
            continue

        # ---- delegate bind: X.BindUFunction(this, "Fn")
        m = re.fullmatch(r'([A-Za-z_]\w*)\.BindUFunction\(this, "(\w+)"\);', c)
        if m:
            dn, fn = m.group(1), m.group(2)
            fn_s = re.sub(r"\W", "_", fn)
            if fn_s not in ctx.siblings:
                raise Skip("bind-target:%s" % fn)
            ctx.ufunction_names.add(fn_s)
            nm = ctx.rename.get(dn, dn)
            ctx.delegate_bind[nm] = fn
            ctx.includes.add("UObject/ScriptDelegates.h")
            nm = ctx.rename.get(dn, dn)
            if decls is not None and not any(n == nm for _, n in decls):
                decls.append(("FScriptDelegate", nm))
            lines.append('\t%s.BindUFunction(this, FName(TEXT("%s")));' % (nm, fn))
            continue

        # ---- delegate broadcast: Del.Broadcast(args)
        m = re.fullmatch(r"([A-Za-z_]\w*)\.Broadcast\((.*)\);", c)
        if m:
            dn, argstr = m.group(1), m.group(2)
            if dn not in ctx.delegates:
                raise Skip("delegate:%s" % dn)
            args = split_args(argstr)
            cppargs, types, names = [], [], []
            for i, a in enumerate(args):
                e = translate_expr(a, None, ctx, raw)
                cppargs.append(e)
                types.append(infer_expr_type(a, ctx, raw) or "int32")
                an = a.strip()
                names.append(an if re.fullmatch(r"[A-Za-z_]\w*", an) else "Arg%d" % i)
            if not ctx.delegates.get(dn):
                ctx.delegates[dn] = list(zip(types, names))
            ctx.broadcast_used.add(dn)
            ctx.broadcast_uses.append((dn, cppargs))
            lines.append("\t%s.Broadcast(%s);" % (dn, ", ".join(cppargs)))
            continue

        # ---- delegate subscribe: Recv->EventName.Add(DelInst) / Recv.EventName.Add(DelInst)
        m = re.fullmatch(r"([A-Za-z_]\w*)(->|\.)([A-Za-z_]\w*)\.Add\(([A-Za-z_]\w*)\);", c)
        if m:
            recv, _sep, ev, dn = m.group(1), m.group(2), m.group(3), m.group(4)
            base = ctx.temp_types.get(recv) or ctx.req.get(recv) or ""
            base_cls = base[:-1].strip() if base.endswith("*") else base
            ev_fields = (getattr(ctx, "pbgen_fields", {}).get(base_cls) or (None, {}))[1]
            if ev not in ev_fields:
                raise Skip("ev-sub:%s.%s" % (base_cls or "?", ev))
            if not is_temp_name(recv):
                ctx.instance.add(recv)
            nm = ctx.rename.get(dn, dn)
            if decls is not None and not any(n == nm for _, n in decls):
                decls.append(("FScriptDelegate", nm))
            ctx.includes.add("UObject/ScriptDelegates.h")
            lines.append("\t%s->%s.Add(%s);" % (recv, ev, nm))
            continue

        # ---- member call statement: Recv->Method(args) / Recv-><nopath>->Method(args)
        m = re.fullmatch(r"([A-Za-z_]\w*)->(?:<nopath>->)?([A-Za-z_]\w*)\((.*)\);", c)
        if m:
            recv, meth, argstr = m.group(1), m.group(2), m.group(3)
            line, _ret = emit_member_call(recv, meth, split_args(argstr), ctx)
            lines.append("\t%s;" % line)
            continue

        # ---- plain self-call statement: Name(args);
        m = re.fullmatch(r"([A-Za-z_]\w*)\((.*)\);", c)
        if m:
            name, argstr = m.group(1), m.group(2)
            args = split_args(argstr)
            if name in BARE_STATIC:
                key = BARE_STATIC[name]
                tpl, atypes, ret, inc = STATIC_FUNCS[key]
                if len(args) != len(atypes):
                    raise Skip("static-argc:%s(%d!=%d)" % (name, len(args), len(atypes)))
                cppargs = [translate_arg(a, at, ctx) for a, at in zip(args, atypes)]
                if inc:
                    ctx.includes.add(inc)
                lines.append("\t%s;" % _render(tpl, cppargs))
                continue
            if name in SELF_CALLS:
                ret, atypes = SELF_CALLS[name]
                if len(args) != len(atypes):
                    raise Skip("self-argc:%s(%d!=%d)" % (name, len(args), len(atypes)))
                cppargs = [translate_arg(a, at, ctx) for a, at in zip(args, atypes)]
                lines.append("\t%s(%s);" % (name, ", ".join(cppargs)))
                continue
            if name in ctx.siblings or name in ctx.parent_methods:
                cppargs = [translate_expr(a, None, ctx) for a in args]
                if name == fname and name in ctx.parent_methods:
                    lines.append("\tSuper::%s(%s);" % (name, ", ".join(cppargs)))
                elif name == fname:
                    raise Skip("self-recursion:%s" % name)
                else:
                    lines.append("\t%s(%s);" % (name, ", ".join(cppargs)))
                continue
            raise Skip("stmt:%s" % c[:70])

        raise Skip("stmt:%s" % c[:70])
    return lines


def translate_cond(cond, ctx):
    """condition conv text -> cpp bool expression (identifiers / kismet bool funcs / literals)."""
    c = cond.strip()
    if c in ("true", "false"):
        return c
    m = re.fullmatch(r"([A-Za-z_]\w*)\((.*)\)", c)
    if m and m.group(1) in EXPR_FUNCS and EXPR_FUNCS[m.group(1)][3] == "bool":
        return translate_expr(c, "bool", ctx)
    if re.fullmatch(r"[A-Za-z_]\w*", c):
        nm = ctx.rename.get(c, c)
        t = ctx.req.get(nm)
        if t not in ("bool", None):
            raise Skip("cond-type:%s=%s" % (c, t))
        ctx.need(nm, "bool")
        return nm
    raise Skip("cond:%s" % c[:50])


def analyze_ops(stmts):
    """[(off, conv, raw)] -> op dicts; raises Skip for unsupported control constructs"""
    ops = []
    for off, conv, raw in stmts:
        c = (conv or "").strip()
        if c in ("; // nothing", "/* ENDOFSCRIPT */", "", "ComputedJump(EntryPoint);"):
            continue
        if c == "return;":
            ops.append(dict(k="return", off=off)); continue
        m = re.fullmatch(r"L_(\d+):", c)
        if m:
            ops.append(dict(k="label", name="L_" + m.group(1), off=off)); continue
        m = re.fullmatch(r"goto L_(\d+);", c)
        if m:
            ops.append(dict(k="goto", target="L_" + m.group(1), off=off)); continue
        m = re.fullmatch(r"if \(!\((.+)\)\) goto L_(\d+);", c)
        if m:
            ops.append(dict(k="ifgoto", cond=m.group(1), target="L_" + m.group(2), off=off)); continue
        m = re.fullmatch(r"PushExecutionFlow\((\d+)\);", c)
        if m:
            ops.append(dict(k="push", n=int(m.group(1)), off=off)); continue
        if c == "PopExecutionFlow();":
            ops.append(dict(k="pop", off=off)); continue
        m = re.fullmatch(r"if \(!\((.+)\)\) PopExecutionFlow\(\);", c)
        if m:
            ops.append(dict(k="popifnot", cond=m.group(1), off=off)); continue
        if c.startswith("switch ") or " switch " in c or c.startswith("case ") or "\n  case " in c:
            raise Skip("switch")
        ops.append(dict(k="simple", c=c, raw=raw, off=off))
    return ops


def _ensure_labels(ops, targets):
    """make sure every target offset has a label op; insert a label before the first statement at/after it."""
    have = {op["name"] for op in ops if op["k"] == "label"}
    for t in sorted(targets):
        nm = "L_%d" % t
        if nm in have:
            continue
        idx = None
        for i, op in enumerate(ops):
            if op.get("off", -1) >= t:
                idx = i
                break
        if idx is None:
            ops.append(dict(k="label", name=nm, off=t))
        else:
            ops.insert(idx, dict(k="label", name=nm, off=t))
        have.add(nm)


def build_function(funcname, stmts, ctx, param_set, is_ug=False, entries=None):
    """stmts: [(off, conv, raw)] -> (lines, ret_type, params). Whole-body translation with labels/goto/flow-stack."""
    ops = analyze_ops(stmts)
    targets = set()
    push_targets = set()
    for op in ops:
        if op["k"] in ("goto", "ifgoto"):
            targets.add(int(op["target"][2:]))
        elif op["k"] == "push":
            push_targets.add(op["n"])
    targets |= push_targets
    if is_ug and entries:
        targets |= set(entries)
    _ensure_labels(ops, targets)

    needs_flow = any(op["k"] in ("push", "pop", "popifnot") for op in ops)

    decls = []
    out = []
    if is_ug and entries:
        cases = " ".join("case %d: goto L_%d;" % (e, e) for e in sorted(entries))
        out.append("\tswitch (EntryPoint) { %s default: return; }" % cases)
    for op in ops:
        k = op["k"]
        if k == "simple":
            c = op["c"]
            if c.startswith("ExecuteUbergraph_") and is_ug:
                raise Skip("nested-ubergraph")
            out.extend(translate_stmts([(c, op["raw"])], ctx, funcname, decls))
        elif k == "label":
            out.append(op["name"] + ":")
        elif k == "goto":
            out.append("\tgoto %s;" % op["target"])
        elif k == "ifgoto":
            cond = translate_cond(op["cond"], ctx)
            out.append("\tif (!(%s)) goto %s;" % (cond, op["target"]))
        elif k == "push":
            out.append("\t__flow[__sp++] = %d;" % op["n"])
        elif k == "pop":
            out.append(_pop_code(push_targets))
        elif k == "popifnot":
            cond = translate_cond(op["cond"], ctx)
            out.append("\tif (!(%s)) %s" % (cond, _pop_code(push_targets)))
        elif k == "return":
            if ctx.ret and ctx.ret != "void":
                if ctx.ret_var:
                    out.append("\treturn %s;" % ctx.ret_var)
                else:
                    raise Skip("return-without-value")
            else:
                out.append("\treturn;")
    # ensure non-void returns
    if ctx.ret and ctx.ret != "void" and ctx.ret_var and (not out or out[-1] not in ("\treturn %s;" % ctx.ret_var,)):
        out.append("\treturn %s;" % ctx.ret_var)
    # a trailing bare label is invalid C++: give it a statement
    while out and out[-1].startswith("L_"):
        if ctx.ret and ctx.ret != "void" and ctx.ret_var:
            out.append("\treturn %s;" % ctx.ret_var)
        else:
            out.append("\treturn;")

    header = []
    if needs_flow:
        header += ["\tint32 __flow[64];", "\tint32 __sp = 0;"]
    for t, n in decls:
        if n in ctx.instance:
            # instance-variable names are emitted as class members (or inherited from the parent
            # chain) -- a same-name local shadows the member and breaks unity builds with C4458
            # (r43 build-fix: UUI_MenuTitle_C::ExecuteUbergraph CallFunc_GetDynamicMaterial_ReturnValue)
            continue
        header.append("\t%s %s;" % (t, n))
    lines = header + out

    ret = ctx.ret or "void"
    params = collect_params(stmts, ctx, funcname, param_set)
    return lines, ret, params


def _pop_code(targets):
    if not targets:
        raise Skip("pop-without-push")
    cases = " ".join("case %d: goto L_%d;" % (t, t) for t in sorted(targets))
    return "{ const int32 __t = __flow[--__sp]; switch (__t) { %s } }" % cases


def prescan_params(stmts, funcname, rawname=None):
    """names owned by funcname that are not temps and never assigned -> BP parameters"""
    owner_names = {}
    assigned = set()
    for off, conv, raw in stmts:
        if raw:
            for ident, o, kd in all_owners(raw):
                if o == funcname or (rawname and o == rawname):
                    owner_names.setdefault(ident, kd)
        c = (conv or "").strip()
        m = re.match(r"([A-Za-z_]\w*) = ", c)
        if m:
            assigned.add(m.group(1))
    out = set()
    for ident in owner_names:
        if is_temp_name(ident) or ident in assigned or ident == "IsDesignTime":
            continue
        out.add(ident)
    return out


def collect_params(stmts, ctx, funcname, param_set):
    order = []
    for off, conv, raw in stmts:
        for ident in owners_of(raw or ""):
            if ident not in order:
                order.append(ident)
    params = []
    for ident in order:
        if ident not in param_set and ident not in ctx.rename.values():
            continue
        nm = ctx.rename.get(ident, ident)
        t = ctx.req.get(nm) or ctx.req.get(ident) or EVENT_PARAM_TYPES.get(ident)
        if not t:
            raise Skip("param-type:%s" % ident)
        if (nm, t) not in params:
            params.append((nm, t))
    for ident in param_set:
        nm = ctx.rename.get(ident, ident)
        if not any(p[0] == nm for p in params):
            t = ctx.req.get(nm) or ctx.req.get(ident) or EVENT_PARAM_TYPES.get(ident)
            if not t:
                raise Skip("param-type:%s" % ident)
            params.append((nm, t))
    return params


def is_temp_name(n):
    return any(n.startswith(p) for p in TEMP_PREFIXES) or n in ("ReturnValue", "EntryPoint")


# custom (project-plugin) event params whose types the decode cannot reflect; PB voice-chat
# surface (PlayerHUD_BP OnVoiceChatPlayerTalkingUpdated) - assumption, verify at联调
EVENT_PARAM_TYPES = {"ChannelName": "FString", "PlayerName": "FString", "bIsTalking": "bool",
                     "InMessageInfo": "FPBMessageInfo",
                     # NotifyBeKilled mirror of FPBEventAttackDetailInfo fields (PBGenerated 2339)
                     "KillerPlayerState": "APlayerState*", "KilledPlayerState": "APlayerState*",
                     "InstigatorPlayerState": "APlayerState*",
                     "DamageType": "TSubclassOf<UDamageType>", "HitZone": "EPBHitZone",
                     "DamageCauser": "AActor*",
                     "InInstigatorRenderTarget": "UTexture*", "InInstigatorTexture": "UTexture*",
                     "bEnter": "bool", "EndPlayReason": "EEndPlayReason::Type",
                     "MyGeometry": "FGeometry", "InDeltaTime": "float",
                     "CurrentDevice": "EInputDevice", "Killer": "APlayerState*",
                     "Deceased": "APlayerState*", "Icon": "UTexture*", "RenderTarget": "UTexture*",
                     "Text": "FText", "kill name": "FText", "score increse time": "float",
                     "DisappearDelay": "float", "AddedScore": "int32", "EventID": "FName",
                     "TextColor": "FSlateColor", "TextAlignment": "uint8",
                     "IsDoubleText": "bool", "IsPause": "bool", "BoxWidth": "float",
                     "ScrollSpeed": "float", "ScrollOffset": "float", "TitleText": "FText"}

# functions bound to PBGameplayEventManager events (PBGenerated r5 comment: SDK payload types);
# the conv cannot reflect the param type, seed it from the manager's event signature
BOUND_EVENT_PARAMS = {"ShowKillInfo": [("AttackInfo", "FPBEventAttackDetailInfo")]}

# K2Node_MakeStruct_<Name> locals with known reflected struct types
MAKE_STRUCT_TYPES = {"Margin": "FMargin", "Vector": "FVector", "Vector2D": "FVector2D",
                     "Rotator": "FRotator", "Transform": "FTransform",
                     "SlateFontInfo": "FSlateFontInfo", "SlateBrush": "FSlateBrush",
                     "LinearColor": "FLinearColor"}


def infer_literal_type(expr):
    e = expr.strip()
    e = re.sub(r"(\d+\.\d+)fe([+-]?\d+)", r"\1e\2f", e)
    if re.fullmatch(r"-?\d+\.\d*f?", e):
        return "float"
    if re.fullmatch(r"-?\d+", e):
        return "int32"
    if e in ("true", "false"):
        return "bool"
    return None


def infer_expr_type(expr, ctx, raw):
    e = expr.strip()
    t = infer_literal_type(e)
    if t:
        return t
    m = re.fullmatch(r"Cast<([A-Za-z_]\w+)>\(.*\)", e)
    if m:
        return m.group(1) + "*"
    m = re.fullmatch(r"([A-Za-z_]\w*)\((.*)\)", e)
    if m:
        name = m.group(1)
        if name in EXPR_FUNCS:
            return EXPR_FUNCS[name][3]
        if name in SUBSYSTEM_STATIC:
            args2 = split_args(m.group(2))
            clsarg = args2[-1].strip() if args2 else ""
            if re.fullmatch(r"[A-Za-z_]\w*", clsarg):
                return "U" + clsarg + "*"
            return SUBSYSTEM_STATIC[name][1]
        if name == "Create":
            return "UUserWidget*"
        if name == "K2_SetTimerDelegate":
            return "FTimerHandle"
        if name in BARE_STATIC:
            return STATIC_FUNCS[BARE_STATIC[name]][2]
        if name in SELF_CALLS:
            return SELF_CALLS[name][0]
        if name.startswith("Conv_") and name.endswith("ToText"):
            return "FText"
        if name.startswith("Conv_") and name.endswith("ToString"):
            return "FString"
        if name in ("TextToUpper", "TextToLower"):
            return "FText"
        if name == "Concat_StrStr":
            return "FString"
        return None
    m = re.fullmatch(r"([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)+)->(?:<nopath>->)?([A-Za-z_]\w*)\((.*)\)", e)
    if m:
        parts = m.group(1).split(".")
        ftype = ctx.req.get(parts[0]) or ctx.temp_types.get(parts[0]) or ""
        for f in parts[1:]:
            fs = (getattr(ctx, "struct_fields", {}) or {}).get(ftype, {}).get(f)
            if not fs:
                return None
            ftype = fs
        base_cls = ftype[:-1].strip() if ftype.endswith("*") else ftype
        table = getattr(ctx, "rets_all", {})
        if base_cls in table and m.group(2) in table[base_cls]:
            return table[base_cls][m.group(2)]
        em = ENGINE_METHODS.get(m.group(2))
        if em and (base_cls == em[0][:-1] if em[0].endswith("*") else False):
            return em[1]
        return None
    m = re.fullmatch(r"Default__([A-Za-z_]\w*)->(?:<nopath>->)?([A-Za-z_]\w*)\((.*)\)", e)
    if m:
        key = (m.group(1), m.group(2))
        if key in STATIC_FUNCS:
            return STATIC_FUNCS[key][2]
        return None
    m = re.fullmatch(r"([A-Za-z_]\w*)->(?:<nopath>->)?([A-Za-z_]\w*)\((.*)\)", e)
    if m:
        recv, meth = m.group(1), m.group(2)
        if meth in METHODS:
            return METHODS[meth]["ret"]
        base = ctx.temp_types.get(recv) or ctx.req.get(recv) or ""
        base_cls = base[:-1].strip() if base.endswith("*") else base
        table = getattr(ctx, "rets_all", {})
        if base_cls in table and meth in table[base_cls]:
            return table[base_cls][meth]
        em = ENGINE_METHODS.get(meth)
        if em:
            return em[1]
        return None
    m = re.fullmatch(r"FName\(.*\)", e)
    if m:
        return "FName"
    if re.fullmatch(r"[A-Za-z_]\w*", e):
        if e in ctx.temp_types:
            return ctx.temp_types[e]
        return ctx.req.get(e)
    if re.fullmatch(r"[A-Za-z_]\w*(\.[A-Za-z_]\w*)+", e):
        return None
    return None


# =============================================================================================
# planner
# =============================================================================================
class MethodSpec:
    def __init__(self, name, ret, params, body, override=False, super_call=None):
        self.name = name; self.ret = ret; self.params = params; self.body = body
        self.override = override; self.super_call = super_call


def plan_class(cls, row, scripts, k2, pbgen_fields, parent_cpp, pbgen_methods, known_classes,
               pbgen_rets=None, methods_all=None, rets_all=None, by_meth=None, struct_fields=None):
    """-> dict(members, methods, includes, ret_any); raises Skip"""
    base = cls[:-2]
    ug_name = "ExecuteUbergraph_" + base

    # BP function names may contain spaces/punctuation -> sanitize once; keep raw for owner matching
    raw_scripts = scripts
    scripts = {}
    raw_of = {}
    for k, v in raw_scripts.items():
        s = re.sub(r"\W", "_", k)
        scripts[s] = v
        raw_of[s] = k

    def conv_stmts(fname):
        out = []
        for off, r in scripts[fname]:
            c = k2.cpp.conv_stmt(r)
            # collapse chain-destination alias segments:  A->CallFunc_X[_N]->M2(...) == A->M2(...)
            # (conv encodes the assignment target temp as a bogus middle path segment)
            prev = None
            while prev != c:
                prev = c
                c = re.sub(r"->CallFunc_[A-Za-z0-9_]+->", "->", c)
            out.append((off, c, r))
        return out

    ctx = Ctx(base, [row.get("parent", "")])
    ctx.pbgen_classes = set(pbgen_fields.keys())
    ctx.pbgen_fields = pbgen_fields
    ctx.struct_fields = struct_fields or {}
    ctx.known_classes = known_classes
    ctx.pbgen_rets = pbgen_rets or {}
    ctx.pbgen_methods_all = pbgen_methods
    ctx.rets_all = rets_all if rets_all is not None else pbgen_rets or {}
    ctx.methods_all = methods_all if methods_all is not None else pbgen_methods
    ctx.by_meth = by_meth or {}
    for k, v in EVENT_PARAM_TYPES.items():
        ctx.req.setdefault(k, v)   # unreflected event params seeded pre-translate
    for fn_nm, plist in BOUND_EVENT_PARAMS.items():
        if any(f == fn_nm for f in scripts):
            for pn, pt in plist:
                ctx.req.setdefault(pn, pt)

    # multicast delegates declared by this BP (__DelegateSignature exports); parameter types/names
    # are recovered from Broadcast call sites (the signature function bodies are empty in cooked BP)
    for f in scripts:
        m = re.fullmatch(r"([A-Za-z_]\w+?)__DelegateSignature", f)
        if m and not f.startswith("BndEvt__"):
            ctx.delegates.setdefault(m.group(1), [])

    # parent-chain methods (for verified self-calls)
    cur = parent_cpp
    seen = set()
    while cur and cur not in seen:
        seen.add(cur)
        ctx.parent_methods |= pbgen_methods.get(cur, set())
        entry = pbgen_fields.get(cur)
        if entry is None:
            break
        cur = entry[0]

    # prepass: instance-variable names (owner is a class / ancestor, not a function local)
    for fname in scripts:
        for _, r in scripts[fname]:
            for ident, (o, kd) in owners_of(r).items():
                if o and o != fname and not o.startswith("ExecuteUbergraph") and not o.startswith("K2Node") \
                        and not is_temp_name(ident):
                    ident_s = re.sub(r"\W", "_", ident)
                    ctx.instance.add(ident_s)
                    ctx.owner_map[ident_s] = o
                    if ident != ident_s:
                        ctx.rename[ident] = ident_s   # BP var names with spaces ("Kill Distance")

    # prepass: K2Node_Event_X read occurrences (outside their own assignment line)
    assign_re = {}
    for fname in scripts:
        for off, c, r in conv_stmts(fname):
            mm = re.fullmatch(r"(K2Node_(?:Custom)?Event_\w+) = (.+);", (c or "").strip())
            if mm:
                assign_re.setdefault(mm.group(1), set()).add((fname, off))
    for fname in scripts:
        for off, raw in scripts[fname]:
            raw = raw or ""
            for ident in set(re.findall(r"(K2Node_(?:Custom)?Event_\w+)", raw)):
                if (fname, off) not in assign_re.get(ident, set()):
                    ctx.event_reads[ident] = ctx.event_reads.get(ident, 0) + 1

    # wrapper entries (ExecuteUbergraph_X(N) calls)
    entries = set()
    for fname in scripts:
        if fname == ug_name:
            continue
        for off, c, r in conv_stmts(fname):
            m = re.fullmatch(r"ExecuteUbergraph_%s\((\d+)\);" % re.escape(base), (c or "").strip())
            if m:
                entries.add(int(m.group(1)))

    methods = []
    fn_skips = []   # (fname, reason) for functions that could not be translated
    fn_names = [f for f in sorted(scripts)
                if f != ug_name and not f.startswith("DelegateSignature") and not f.endswith("__DelegateSignature")]
    ctx.siblings = set(fn_names) | {ug_name}
    specs = {}      # fname -> MethodSpec (translated)
    for fname in fn_names:
        stmts = conv_stmts(fname)
        param_set = prescan_params(stmts, fname, raw_of.get(fname))
        rename = {}
        for pn in param_set:
            if pn in ctx.instance or (pn in ctx.req):
                rename[pn] = pn + "_Arg"
        ctx.rename = rename
        ctx.params = param_set
        ctx.ret = None
        ctx.ret_var = None
        ctx.current_raw = raw_of.get(fname, "")
        spec = EVENT_OVERRIDES.get(fname)
        if not spec and fname in NATIVE_EVENT_FNS:
            fn_skips.append((fname, "native-event"))
            continue
        if spec:
            for pn, pt in spec["params"]:
                ctx.req.setdefault(pn, pt)
        try:
            lines, ret, params = build_function(fname, stmts, ctx, param_set, is_ug=False)
        except Skip as ex:
            fn_skips.append((fname, str(ex)))
            continue
        cpp_name = fname
        override = False
        super_call = None
        if spec:
            cpp_name = spec["cpp"]
            super_call = spec["super"]
            override = True
        specs[fname] = MethodSpec(cpp_name, ret, params, lines, override, super_call)

    ug_ok = False
    if ug_name in scripts:
        stmts = conv_stmts(ug_name)
        ctx.rename = {}
        ctx.params = set()
        ctx.ret = None
        ctx.ret_var = None
        ctx.current_raw = raw_of.get(ug_name, "")
        try:
            lines, ret, params = build_function(ug_name, stmts, ctx, set(), is_ug=True, entries=entries)
            specs[ug_name] = MethodSpec(ug_name, "void", [("EntryPoint", "int32")], lines, False, None)
            ug_ok = True
        except Skip as ex:
            fn_skips.append((ug_name, str(ex)))

    # ---- dependency pruning: keep only functions whose references all survived
    def spec_calls(sp):
        txt = "\n".join(sp.body)
        return set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", txt))

    def spec_refs(sp, names):
        txt = "\n".join(sp.body)
        return any(re.search(r"\b%s\b" % re.escape(n), txt) for n in names)

    alive = set(specs.keys())
    while True:
        drop = set()
        unknown_members = {n for n in ctx.instance if ctx.req.get(n) is None}
        for f in sorted(alive):
            sp = specs[f]
            body_txt = "\n".join(sp.body)
            calls = spec_calls(sp)
            if any(c in ctx.siblings and c != f and c not in alive for c in calls):
                drop.add(f); continue
            if not ug_ok and "ExecuteUbergraph_" in body_txt:
                drop.add(f); continue
            if unknown_members and spec_refs(sp, unknown_members):
                drop.add(f); continue
            param_names = {nm for nm, _ in sp.params}
            bad = bare_unknown_idents(body_txt, ctx.instance | param_names)
            if bad:
                fn_skips.append((f, "undeclared:%s" % ",".join(sorted(bad)[:3])))
                drop.add(f); continue
        if not drop:
            break
        alive -= drop
        for f in drop:
            if not any(s[0] == f for s in fn_skips):
                fn_skips.append((f, "partial:dep"))
    if not alive:
        reason = next((r for f, r in fn_skips if not r.startswith("partial:dep")), None)
        raise Skip(reason or "empty-plan")

    methods = [specs[f] for f in sorted(alive)]

    # ---- members: only those referenced by surviving functions, with a known type
    live_txt = "\n".join("\n".join(specs[f].body) for f in alive)
    members = {}
    for name in sorted(ctx.instance):
        if not re.search(r"\b%s\b" % re.escape(name), live_txt):
            continue
        t = ctx.req.get(name)
        if t is None:
            raise Skip("member-type:%s" % name)
        if t.rstrip(" &") in NON_REFLECTED:
            raise Skip("member-type:%s" % t.split("<")[0])
        if inherited_member(pbgen_fields, parent_cpp, name):
            continue
        members[name] = t
    return dict(members=members, methods=methods, includes=set(ctx.includes), ret_any=ctx.ret,
                fn_skips=fn_skips, partial=len(fn_skips) > 0,
                delegates={k: v for k, v in ctx.delegates.items() if k in ctx.broadcast_used},
                ufunction_names=set(ctx.ufunction_names))


def inherited_member(pbgen_fields, parent_cpp, name):
    """if PBGenerated parent chain has this member -> return its type (str) else None"""
    cur = parent_cpp
    seen = set()
    while cur and cur not in seen:
        seen.add(cur)
        if cur not in pbgen_fields:
            return None
        par, fs = pbgen_fields[cur]
        if name in fs:
            return fs[name]
        cur = par
    return None


# =============================================================================================
# emit
# =============================================================================================
# tokens that are always legal bare identifiers in generated bodies (C++/UE keywords, types, internals)
KNOWN_TOKENS = {
    "if", "else", "for", "while", "return", "goto", "switch", "case", "default", "const", "true",
    "false", "nullptr", "this", "break", "continue", "sizeof", "void", "bool", "int32", "float",
    "double", "auto", "int", "uint8", "Super", "TEXT", "__flow", "__sp",
    "FText", "FString", "FName", "FVector2D", "FTimerHandle", "FGeometry", "FReply",
    "UUMGSequencePlayer", "UObject", "UWidgetAnimation", "UClass", "UTexture", "UTexture2D",
    "UTextBlock", "UWidget", "UPanelWidget", "UWidgetSwitcher", "USizeBox",
    "UMaterialInstanceDynamic", "UImage", "UPanelSlot", "UUserWidget", "UMaterialInterface",
    "APlayerController", "UUMG_STD_Text_C", "UKismetTextLibrary", "UKismetStringLibrary",
    "UKismetSystemLibrary", "UKismetMathLibrary", "UGameplayStatics",
    "USubsystemBlueprintLibrary", "UWidgetBlueprintLibrary",
}


def bare_unknown_idents(txt, known):
    """bare identifiers in a generated body that would be undeclared in C++."""
    txt = re.sub(r'TEXT\("([^"]*)"\)', "TEXT", txt)
    txt = re.sub(r'"[^"]*"', "STR", txt)
    declared = set()
    for line in txt.splitlines():
        m0 = re.match(r"\s*([A-Za-z_][\w:]*\*?)\s+([A-Za-z_]\w*)\s*(;|=)", line)
        if m0 and (m0.group(1).rstrip("*& ") in KNOWN_TOKENS
                   or re.fullmatch(r"[AU][\w:]*\*?", m0.group(1))):
            declared.add(m0.group(2))
    out = set()
    for line in txt.splitlines():
        for m in re.finditer(r"[A-Za-z_]\w*", line):
            t = m.group(0)
            if t in KNOWN_TOKENS or t in known or t in declared:
                continue
            post = line[m.end():]
            pre = line[:m.start()]
            if re.match(r"\s*\(", post):
                continue                    # call/function name
            if re.match(r"\s*::", post):
                continue                    # scoped name (enum type, namespace)
            if re.match(r"\s*\.", post):
                continue                    # object of a member access
            if pre.rstrip().endswith(("::", "->", ".")):
                continue                    # member/scoped access on the left of the token
            if re.fullmatch(r"L_\d+", t):
                continue                    # label
            out.add(t)
    return out


def cpp_class_name(cls, parent_cpp):
    """BP class -> C++ class name; actor-parented BPs use the A prefix (UHT requirement)."""
    prefix = "A" if parent_cpp.startswith("A") else "U"
    return prefix + cls


class Emitter:
    def __init__(self, emit_dir, pbgen_classes):
        self.emit_dir = emit_dir
        self.pbgen_classes = pbgen_classes
        # cpp class name -> defining header (for external parent includes in chunk headers)
        self.parent_hdr = {}
        # U-class -> defining header (for Default__X_C static-call includes in chunk cpps)
        self.cls_hdr = {}
        for fn in os.listdir(emit_dir):
            if not fn.endswith(".h"):
                continue
            try:
                t = open(os.path.join(emit_dir, fn), encoding="utf-8", errors="ignore").read()
            except Exception:
                continue
            for m in re.finditer(r"^class\s+([AU]\w+)\s*:\s*public", t, re.M):
                self.parent_hdr.setdefault(m.group(1), fn)
                self.cls_hdr.setdefault(m.group(1), fn)
            for m in re.finditer(r"^class\s+(?:[A-Z0-9_]+_API\s+)?([AU]\w+)\s*:", t, re.M):
                self.cls_hdr.setdefault(m.group(1), fn)

    def header_class(self, cls, parent_cpp, members, methods, plan=None):
        base = cls[:-2]
        cpp = cpp_class_name(cls, parent_cpp)
        L = ["// bp-b (task-10, round 40): auto-generated by tools/bp/transcribe_batch.py from K2 drafts.",
             "// class: %s   base: %s" % (cls, parent_cpp)]
        if plan and plan.get("partial"):
            L.append("// partial: %d function(s) not patternable -> see transcribe_fn_skips.tsv"
                     % len(plan.get("fn_skips", [])))
        L += ["UCLASS()",
             "class %s : public %s" % (cpp, parent_cpp),
             "{",
             "\tGENERATED_BODY()",
             "",
             "public:"]
        for n, t in members.items():
            L.append("\tUPROPERTY(EditAnywhere, BlueprintReadWrite)")
            L.append("\t%s %s = nullptr;" % (t, n) if t.endswith("*") else "\t%s %s;" % (t, n))
        ufs = set((plan or {}).get("ufunction_names") or ())
        for m in methods:
            if m.name in ufs:
                L.append("\tUFUNCTION()")
            sig = "%s %s(%s)" % (m.ret, m.name, ", ".join("%s %s" % (t, nm) for nm, t in m.params))
            if m.override:
                L.append("\tvirtual %s override;" % sig)
            else:
                L.append("\t%s;" % sig)
        for dn, params in sorted(((plan or {}).get("delegates") or {}).items()):
            if not params:
                continue
            L.append("\tUPROPERTY(BlueprintAssignable)")
            L.append("\tF%s_%s %s;" % (base, dn, dn))
        L.append("};")
        L.append("")
        return "\n".join(L)

    def cpp_class(self, cls, parent_cpp, members, methods):
        cpp = cpp_class_name(cls, parent_cpp)
        L = []
        for m in methods:
            plist = ", ".join("%s %s" % (t, nm) for nm, t in m.params)
            L.append("%s %s::%s(%s)" % (m.ret, cpp, m.name, plist))
            L.append("{")
            if m.super_call:
                L.append("\t" + m.super_call)
            L.extend(m.body)
            if m.ret != "void" and (not m.body or "return " not in "\n".join(m.body)):
                L.append("\treturn %s();" % m.ret)
            L.append("}")
            L.append("")
        return "\n".join(L)

    def chunk_extras(self, chunk, chunk_fname=None, cls_chunk=None):
        """(fwd_decls, header_includes, cpp_includes) for a chunk of planned records."""
        provided = set(ENGINE_PROVIDED) | self.pbgen_classes
        fwd, hinc, cinc = [], set(), set()

        def dep_hdr(t):
            # BP-class member/param types need the defining chunk's generated.h (UHT requirement)
            base = t[:-1].strip() if t.endswith("*") else t
            if base.endswith("_C") and cls_chunk:
                h = cls_chunk.get(base[:-2] + "_C")
                if h and h != chunk_fname:
                    hinc.add(h)
        for rec in chunk:
            # external parent class -> include its defining header in this chunk (never our own
            # chunks: the topological sort guarantees same/earlier-chunk definitions precede use)
            p = rec["parent_cpp"]
            if p not in provided and p in self.parent_hdr:
                h = self.parent_hdr[p]
                if h != chunk_fname:
                    hinc.add(h)
            plan = rec["plan"]
            for t in plan["members"].values():
                dep_hdr(t)
                inc = TYPE_INC.get(t)
                if inc:
                    cinc.add(inc)
                if t.endswith("*"):
                    base = t[:-1]
                    if base not in provided and not re.fullmatch(r"[AU]\w+", base):
                        continue
                    if base not in provided and base not in fwd:
                        fwd.append(base)
            for m in plan["methods"]:
                for _pn, t in m.params:
                    dep_hdr(t)
                if m.override and m.params:
                    sig = " ".join(t for t, _ in m.params)
                    if "FGeometry" in sig:
                        hinc.add("Layout/Geometry.h")
        return fwd, hinc, cinc


# =============================================================================================
# main driver
# =============================================================================================
def load_pbgen():
    """-> (fields, methods, rets, structs) for PBGenerated.h only (parent-chain walking)"""
    p = os.path.join(DEFAULT_EMIT, "PBGenerated.h")
    text = open(p, encoding="utf-8").read()
    fields, methods, rets, structs = {}, {}, {}, {}
    field_line = re.compile(r"(?:UPROPERTY\([^)]*\)\s*\n\s*)?([\w<>\*:]+)\s+(\w+)\s*;$", re.M)
    def _scan_fields(body):
        fs = {}
        for fm in field_line.finditer(body):
            # methods carry parens -> never match; skip obvious non-fields (arrays with size, etc.)
            fs[fm.group(2)] = fm.group(1).strip()
        return fs
    for m in re.finditer(r"class\s+(\w+)\s*:\s*public\s+(\w+)\s*\n\{(.*?)\n\};", text, re.S):
        fs = _scan_fields(m.group(3))
        ms, rs = parse_class_body(m.group(3))
        fields[m.group(1)] = (m.group(2), fs)
        methods[m.group(1)] = ms
        rets[m.group(1)] = rs
    for m in re.finditer(r"struct\s+(\w+)\s*(?::\s*public\s+\w+\s*)?\n\{(.*?)\n\};", text, re.S):
        structs[m.group(1)] = _scan_fields(m.group(2))
    return fields, methods, rets, structs


def parse_class_body(body):
    """-> ({method}, {method: ret}) parsed from a UCLASS body text"""
    ms, rs = set(), {}
    for line in body.splitlines():
        lm = re.match(r"\s*(?:virtual\s+|static\s+|inline\s+|FORCEINLINE\s+|FORCEINLINE_DEBUGGABLE\s+)*"
                      r"([\w:<>\*&]+[\s*&]+)(\w+)\s*\(", line)
        if lm and ";" in line:
            ms.add(lm.group(2))
            ret = lm.group(1).strip()
            if ret not in ("const",):
                rs[lm.group(2)] = ret
    return ms, rs


def load_repo_types(emit_dir, exclude_re=None):
    """scan every repo header -> ({class: {method}}, {class: {method: ret}}, {method: [declaring classes]})"""
    ms_all, rets_all, by_meth = {}, {}, {}
    for fn in os.listdir(emit_dir):
        if not fn.endswith(".h") or (exclude_re and re.fullmatch(exclude_re, fn)):
            continue
        try:
            t = open(os.path.join(emit_dir, fn), encoding="utf-8", errors="ignore").read()
        except Exception:
            continue
        for m in re.finditer(r"class\s+([AU]\w+)\s*:\s*public\s+(\w+)\s*\n\{(.*?)\n\};", t, re.S):
            ms, rs = parse_class_body(m.group(3))
            ms_all.setdefault(m.group(1), set()).update(ms)
            rets_all.setdefault(m.group(1), {}).update(rs)
    for cls, ms in ms_all.items():
        for meth in ms:
            by_meth.setdefault(meth, []).append(cls)
    return ms_all, rets_all, by_meth


def resolve_parent(parent, pbgen_fields, known_cpp):
    if parent in A_CLASSES:
        return A_CLASSES[parent]
    if parent in PARENT_SHIMS:  # dangling BP parents -> bp-b shim headers (PBBPParentShims.h)
        return PARENT_SHIMS[parent]
    if parent in ENGINE_PARENT_OK:
        cand = ENGINE_PARENT_OK[parent]
        if cand in ("UUserWidget", "UCommonButtonBase", "UCommonActivatableWidget", "UCommonUserWidget"):
            return cand
        return None  # engine classes without PBGenerated coverage need manual port (complex line)
    cand = "U" + parent
    if cand in pbgen_fields or cand in known_cpp:
        return cand
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work", default=DEFAULT_WORK)
    ap.add_argument("--re-out", default=DEFAULT_RE_OUT)
    ap.add_argument("--emit", default=DEFAULT_EMIT)
    ap.add_argument("--out", default=None)
    ap.add_argument("--class", dest="one", default=None)
    ap.add_argument("--classes", default=None, help="comma separated class list")
    ap.add_argument("--pilot", action="store_true")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--analyze", action="store_true")
    args = ap.parse_args()
    out_dir = args.out or os.path.join(args.work, "transcribe_out")
    os.makedirs(out_dir, exist_ok=True)

    k2 = K2(args.re_out)
    rows = {r["cls"]: r for r in csv.DictReader(open(os.path.join(args.work, "full_ui_index.tsv"), encoding="utf-8"), delimiter="\t")}
    cov = {r["cls"]: r for r in csv.DictReader(open(os.path.join(args.work, "ui_full_coverage.tsv"), encoding="utf-8"), delimiter="\t")}
    pbgen_fields, pbgen_methods, pbgen_rets, pbgen_structs = load_pbgen()
    methods_all, rets_all, by_meth = load_repo_types(args.emit, exclude_re=None)  # GenSimple included: cross-chunk method verify
    known_cpp = set()
    for fn in os.listdir(args.emit):
        if fn.endswith(".h") and not re.fullmatch(r"PBUIRecompGenSimple\d+\.h", fn):
            try:
                t = open(os.path.join(args.emit, fn), encoding="utf-8", errors="ignore").read()
                known_cpp |= set(re.findall(r"class\s+(?:[A-Z0-9_]+_API\s+)?(U\w+)\s*:", t))
            except Exception:
                pass

    if args.one:
        targets = [args.one if args.one.endswith("_C") else args.one + "_C"]
    elif args.classes:
        targets = [c if c.endswith("_C") else c + "_C" for c in args.classes.split(",")]
    elif args.pilot:
        targets = PILOT
    else:
        targets = sorted([c for c, r in cov.items() if r["status"] == "draft-decoded"])

    results = {}   # cls -> record
    pending = list(targets)
    for pass_i in range(4):
        progressed = False
        still = []
        for cls in pending:
            rec = dict(cls=cls, parent=(rows.get(cls) or {}).get("parent", ""), status="skip", reason="",
                       members=0, methods=0, plan=None, parent_cpp="")
            try:
                row = rows.get(cls)
                if row is None:
                    raise Skip("not-in-index")
                if cls in SLOW_DECODE:
                    raise Skip("decode-timeout-known")
                if cpp_class_name(cls, "A") in known_cpp or cpp_class_name(cls, "U") in known_cpp:
                    raise Skip("already-ported")
                parent_cpp = resolve_parent(row["parent"], pbgen_fields, known_cpp)
                if parent_cpp is None:
                    parent = row["parent"]
                    raise Skip("bfl-unsupported" if "FunctionLibrary" in parent else "parent-unknown:%s" % parent)
                asset = row["file"]
                if not os.path.exists(asset):
                    raise Skip("asset-missing")
                scripts = decode_scripts(k2, asset)
                nf = int(row["nf"])
                if len(scripts) < nf:
                    raise Skip("incomplete-drafts:%d/%d" % (len(scripts), nf))
                plan = plan_class(cls, row, scripts, k2, pbgen_fields, parent_cpp, pbgen_methods, known_cpp,
                                  pbgen_rets, methods_all, rets_all, by_meth, pbgen_structs)
                status = "partial" if plan.get("partial") else "transcribed"
                rec.update(status=status, parent_cpp=parent_cpp, plan=plan,
                           members=len(plan["members"]), methods=len(plan["methods"]))
                known_cpp.add(cpp_class_name(cls, parent_cpp))
                known_cpp.add("U" + cls)  # also block widget-prefix re-checks
                progressed = True
                tag = "PART" if status == "partial" else "OK  "
                print("%s %-44s %-26s methods=%d members=%d fn_skips=%d" % (
                    tag, cls, parent_cpp, len(plan["methods"]), len(plan["members"]),
                    len(plan.get("fn_skips", []))), flush=True)
            except Skip as ex:
                rec["reason"] = str(ex)
                if rec["reason"].startswith("parent-unknown"):
                    still.append(cls)
                print("SKIP %-44s %s" % (cls, rec["reason"]), flush=True)
            except Exception as ex:
                rec["reason"] = "error:%r" % (ex,)
                print("ERR  %-44s %r" % (cls, ex), flush=True)
                if os.environ.get("TB_TRACE"):
                    import traceback
                    traceback.print_exc()
            results[cls] = rec
        pending = still
        if not progressed or not pending:
            break

    ordered = [results[c] for c in targets if c in results]
    for c in targets:
        if c not in results:
            ordered.append(dict(cls=c, parent="", status="skip", reason="not-attempted", members=0,
                                methods=0, plan=None, parent_cpp=""))

    # ---- reports
    rep = os.path.join(out_dir, "transcribe_report.tsv")
    with open(rep, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t")
        w.writerow(["cls", "parent", "status", "reason", "members", "methods"])
        for rec in ordered:
            w.writerow([rec["cls"], rec["parent_cpp"] or rec["parent"], rec["status"], rec["reason"], rec["members"], rec["methods"]])
    sk = os.path.join(out_dir, "transcribe_skips.tsv")
    with open(sk, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t")
        w.writerow(["cls", "parent", "reason"])
        for rec in ordered:
            if rec["status"] == "skip":
                w.writerow([rec["cls"], rec["parent"], rec["reason"]])
    # function-level skip list (partial classes + complex-line handoff)
    fsk = os.path.join(out_dir, "transcribe_fn_skips.tsv")
    with open(fsk, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t")
        w.writerow(["cls", "fn", "reason"])
        for rec in ordered:
            plan = rec.get("plan")
            if plan:
                for fname, reason in plan.get("fn_skips", []):
                    w.writerow([rec["cls"], fname, reason])
    n_tr = sum(1 for r in ordered if r["status"] == "transcribed")
    n_pt = sum(1 for r in ordered if r["status"] == "partial")
    n_fn = sum(len(r["plan"].get("fn_skips", [])) for r in ordered if r.get("plan"))
    hist = Counter(r["reason"].split(":")[0] for r in ordered if r["status"] == "skip")
    print("targets=%d transcribed=%d partial=%d skip=%d fn_skips=%d -> %s" % (
        len(ordered), n_tr, n_pt, len(ordered) - n_tr - n_pt, n_fn, rep))
    print("skip reasons: %s" % dict(hist.most_common()))

    good = [r for r in ordered if r["plan"] is not None]
    # parent classes must be emitted before children (same or earlier chunk)
    bycls = {r["cls"]: r for r in good}
    visited = set()
    topo = []
    def _visit(c):
        if c in visited or c not in bycls:
            return
        visited.add(c)
        p = bycls[c]["parent"]
        if p in bycls:
            _visit(p)
        topo.append(bycls[c])
    for r in good:
        _visit(r["cls"])
    good = topo
    if args.dry or args.analyze:
        if args.dry:
            em = Emitter(args.emit, set(pbgen_fields.keys()))
            for rec in good:
                plan = rec["plan"]
                print("=" * 30, rec["cls"])
                print(em.header_class(rec["cls"], rec["parent_cpp"], plan["members"], plan["methods"], plan))
                print("\n".join('#include "%s"' % h for h in ["CoreMinimal.h", "PBGenerated.h"] + sorted(plan["includes"])))
                print(em.cpp_class(rec["cls"], rec["parent_cpp"], plan["members"], plan["methods"]))
        return

    if not args.write or not good:
        return

    # ---- emit chunked header/cpp pairs
    em = Emitter(args.emit, set(pbgen_fields.keys()))
    CHUNK = 24
    stem = "PBUIRecompGenSimple"
    for fn in os.listdir(args.emit):
        if re.fullmatch(re.escape(stem) + r"\d+\.(h|cpp)", fn):
            os.remove(os.path.join(args.emit, fn))
    chunks = [good[i:i + CHUNK] for i in range(0, len(good), CHUNK)]
    DELEGATE_MACROS = {1: "OneParam", 2: "TwoParams", 3: "ThreeParams", 4: "FourParams",
                       5: "FiveParams", 6: "SixParams", 7: "SevenParams", 8: "EightParams", 9: "NineParams"}
    cls_chunk = {}
    for ci, chunk in enumerate(chunks, 1):
        for rec in chunk:
            cls_chunk[rec["cls"]] = "%s%d" % (stem, ci)
    for ci, chunk in enumerate(chunks, 1):
        fname = "%s%d" % (stem, ci)
        fwd, hinc, cinc = em.chunk_extras(chunk, fname, cls_chunk)
        incs = set()
        for rec in chunk:
            incs |= set(rec["plan"]["includes"])
        # dynamic multicast delegate typedefs used by this chunk's classes
        tds, seen_del = [], set()
        for rec in chunk:
            for dn, params in sorted((rec["plan"].get("delegates") or {}).items()):
                nm = "F%s_%s" % (rec["cls"][:-2], dn)
                if nm in seen_del or not params:
                    continue
                seen_del.add(nm)
                if len(params) in DELEGATE_MACROS:
                    CPP_KEYWORDS = {"false", "true", "bool", "int32", "float", "class", "void", "new", "delete", "return"}
                    safe = [(t, an if (re.fullmatch(r"[A-Za-z_]\w*", an) and an not in CPP_KEYWORDS) else "Arg%d" % i)
                            for i, (t, an) in enumerate(params)]
                    dparams = ", ".join("%s, %s" % (t, an) for t, an in safe)
                    tds.append("DECLARE_DYNAMIC_MULTICAST_DELEGATE_%s(%s, %s);" % (DELEGATE_MACROS[len(params)], nm, dparams))
        h = ["// bp-b (task-10, round 40): auto-generated by tools/bp/transcribe_batch.py - do not hand-edit.",
             "// chunk %d/%d: %d classes (see RE/out/bp-b_work/transcribe_out/transcribe_report.tsv)" % (ci, len(chunks), len(chunk)),
             "#pragma once", "", '#include "CoreMinimal.h"', '#include "PBGenerated.h"']
        for inc in sorted(hinc):
            h.append('#include "%s"' % inc)
        for b in fwd:
            h.append("class %s;" % b)
        h.append('#include "%s.generated.h"' % fname)
        if tds:
            h.append("")
            h.extend(tds)
        h.append("")
        for rec in chunk:
            h.append(em.header_class(rec["cls"], rec["parent_cpp"], rec["plan"]["members"], rec["plan"]["methods"], rec["plan"]))
        c = ["// bp-b (task-10, round 40): auto-generated by tools/bp/transcribe_batch.py - do not hand-edit.",
             '#include "%s.h"' % fname]
        for inc in sorted(incs | cinc):
            c.append('#include "%s"' % inc)
        c.append("")
        for rec in chunk:
            c.append(em.cpp_class(rec["cls"], rec["parent_cpp"], rec["plan"]["members"], rec["plan"]["methods"]))
        # Default__<X>_C static calls need the defining repo header (C2027 used-but-undefined)
        body = "\n".join(c)
        for ucls in sorted(set(re.findall(r"Default__((?:U)?\w+_C)->", body))):
            hdr = em.cls_hdr.get(ucls) or em.cls_hdr.get(ucls[1:] if ucls.startswith("U") else "U" + ucls)
            if hdr and hdr != fname + ".h":
                c.insert(2, '#include "%s"' % hdr)
        open(os.path.join(args.emit, fname + ".h"), "w", encoding="utf-8").write("\n".join(h) + "\n")
        open(os.path.join(args.emit, fname + ".cpp"), "w", encoding="utf-8").write("\n".join(c) + "\n")
        print("wrote %s.h/.cpp (%d classes)" % (fname, len(chunk)))
    # manifest
    man = os.path.join(out_dir, "emitted.tsv")
    with open(man, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t")
        w.writerow(["cls", "parent_cpp", "chunk", "members", "methods", "status"])
        for ci, chunk in enumerate(chunks, 1):
            for rec in chunk:
                w.writerow([rec["cls"], rec["parent_cpp"], "%s%d" % (stem, ci), rec["members"], rec["methods"], rec["status"]])


if __name__ == "__main__":
    main()
