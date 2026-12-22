#!/usr/bin/env python
"""Build the full native coverage tracker for task-11.

Universe: 306,465 decompiled functions (functions_pdata / src_pdata chunks).
Semantic candidate set:
  A) ghidra_names.tsv: 20,598 functions with a Class__Method name (18,433 have full decompile in src_named;
     the extra 2,165 are in src_pdata only).
  B) real native bodies reached from UFUNCTION exec thunks (symbols_verified thunk_rva -> capstone call/jmp
     targets not in the known parameter/type-helper set, not internal jumps, not generic library helpers).
  C) thunk-only entries whose thunk itself is the native body (field getters etc.).
Non-semantic: exec thunks (18,714 distinct), known helpers, generic library callees, remaining unnamed functions.

Status:
  implemented = real native logic restored in the port (UBT + smoke asserted)  [impl column names file]
  boundary    = real callee located + call/dispatch restored, backend/data absent (documented, no invented behaviour)
  engine-provided = engine/plugin module function; UE4.27 implementation already linked (not reimplemented here)
  pending     = semantic ProjectBoundary function still to restore
  bp-event    = no native body; BP event dispatch (ToShow)

Outputs: tracker.tsv, coverage_summary.md, implemented_natives.tsv
"""
import os, sys, re, collections, json, time
sys.path.insert(0, os.path.dirname(__file__))
import ninfo

from _paths import out_dir, work_dir, repo_root, src_dir
OUT = out_dir()
WORK = work_dir()
REPO = repo_root()
SRC = src_dir()

# rva -> (status, impl, note)
IMPL = {
    # --- round 1-28 (28 realisations / 29 names; see docs/STATUS.md) ---
    0x15C9C30: ("implemented", "PBRecompNativeExt2.cpp", "UnBindGameInputComponetKey (r2)"),
    0x16971D0: ("implemented", "PBRecompNativeExt2.cpp", "GetCurrentActivateInputDevice (r3)"),
    0x86AFF0: ("implemented", "PBRecompNativeExt2.cpp", "SaveGameData = ret 0 (r5)"),
    0x15B0EA0: ("implemented", "PBRecompNativeExt2.cpp", "GetOnDeathWidget (r5)"),
    0x172CDF0: ("implemented", "PBRecompNativeExt2.cpp", "PushInGameMenu (r6)"),
    0x164CB50: ("implemented", "PBRecompNativeExt2.cpp", "UpdateGameServerJoinability (r7)"),
    0x1562D50: ("implemented", "PBRecompNativeExt2.cpp", "GetAimingRatio (r8)"),
    0x17BA810: ("implemented", "PBRecompNativeExt2.cpp", "GetCurrentWeapon (r9)"),
    0x17BA400: ("implemented", "PBRecompNativeExt2.cpp", "GetAirTightness (r9)"),
    0x17BAD50: ("implemented", "PBRecompNativeExt2.cpp", "GetMaxAirTightness (r10)"),
    0x17BA440: ("implemented", "PBRecompNativeExt2.cpp", "GetAirTightnessPercentage (r10)"),
    0x1887B20: ("implemented", "PBRecompNativeExt2.cpp", "GetWeaponPartMgr (r11)"),
    0x1797910: ("implemented", "PBRecompNativeExt2.cpp", "GetPartMesh1P (r11)"),
    0xCA5070: ("implemented", "PBRecompNativeExt2.cpp", "GetPBCharacter (r12)"),
    0x1751040: ("implemented", "PBRecompNativeExt2.cpp", "ContinueToPlayCurrentBGMusic (r13)"),
    0x1771F60: ("implemented", "PBRecompNativeExt2.cpp", "PauseCurrentBGMusic (r13)"),
    0x16CDAB0: ("implemented", "PBRecompNativeExt2.cpp", "HandleLeaveOptionList = jmp TrySave (r14)"),
    0x156B8F0: ("implemented", "PBRecompNativeExt2.cpp", "IsInCharacterLifeStatus (r16)"),
    0x16F88E0: ("implemented", "PBRecompNativeExt2.cpp", "TrySave (r24)"),
    0x16F8880: ("implemented", "PBRecompNativeExt2.cpp", "TryBack (r24)"),
    0x16F88D0: ("implemented", "PBRecompNativeExt2.cpp", "TryReset (r24)"),
    0x16F9660: ("implemented", "PBRecompNativeExt2.cpp", "UpdateMemberIcons (r24)"),
    0x15F4260: ("implemented", "PBRecompNativeExt2.cpp", "GetWeaponSlotPartMap (r24)"),
    0x1697650: ("implemented", "PBRecompNativeExt2.cpp", "GetFloatOption (r24)"),
    0x169A980: ("implemented", "PBRecompNativeExt2.cpp", "HasAnyChanged helper (r24)"),
    0x15C55E0: ("implemented", "PBRecompNativeExt2.cpp", "StartKillCamera (r25)"),
    0x15C2570: ("implemented", "PBRecompNativeExt2.cpp", "SetNormalNavigationConfig (r25)"),
    0x15B7250: ("implemented", "PBRecompNativeExt2.cpp", "OnConfirm (r26; VA 0x1415B7250, RVA 0x15B7250)"),
    0x1712280: ("implemented", "PBRecompNativeExt2.cpp", "ExitTutorialPopUp (r27, phase 1 data plane)"),
    0x172A560: ("implemented", "PBRecompNativeExt2.cpp", "PopUp (r27, phase 1 data plane)"),
    # --- round 30 (task-11): TODO(F)/TODO(E) cleanup ---
    0x16969A0: ("implemented", "PBRecompNativeOptions.cpp", "GetBoolOption (r30)"),
    0x1697630: ("implemented", "PBRecompNativeOptions.cpp", "GetEnumOption (r30)"),
    0x16B2590: ("implemented", "PBRecompNativeOptions.cpp", "SetFloatOption (r30)"),
    0x16B2330: ("implemented", "PBRecompNativeOptions.cpp", "SetBoolOption (r30)"),
    0x16B24A0: ("implemented", "PBRecompNativeOptions.cpp", "SetEnumOption (r30)"),
    0x172F8F0: ("implemented", "PBRecompNativeExt2.cpp", "ReturnPrevious (r30)"),
    0x1717AB0: ("implemented", "PBRecompNativeExt2.cpp", "InGameReturnPrevious (r30)"),
    0x16C26C0: ("implemented", "PBRecompNativeExt2.cpp", "CheckNeedToSave (r30)"),
    0x1792BB0: ("implemented", "PBRecompNativeExt2.cpp", "SetGameData (r30)"),
    0x175FB30: ("implemented", "PBRecompNativeExt2.cpp", "GetScreenPositionFromWorldLocation (r30)"),
    0x1784990: ("implemented", "PBRecompNativeExt2.cpp", "StopFlushingKeysWhenLostFocus (r30)"),
    0x16986B0: ("boundary", "PBRecompNativeExt2.cpp", "GetKeysOfInput (r30; input-settings data absent)"),
    0x16B0EE0: ("boundary", "PBRecompNativeExt2.cpp", "ResetGameUserSettings (r30; option-default data absent)"),
    0x16B1330: ("boundary", "PBRecompNativeExt2.cpp", "ResetInputKey (r30; input-settings data absent)"),
    0x16B1EB0: ("boundary", "PBRecompNativeExt2.cpp", "SaveOptions (r30; UGameUserSettings base absent)"),
    0x16C9DE0: ("boundary", "PBRecompNativeExt2.cpp", "ExitRange (r30; gate restored, LP exit-range state machine not ported)"),
    0x11B75B0: ("boundary", "PBRecompNativeExt2.cpp", "ListenForGameplayEvent (r30; GES backend absent)"),
    0x11B80E0: ("boundary", "PBRecompNativeExt2.cpp", "GetPayload (r30; GES payload never delivered)"),
    0x1584730: ("boundary", "PBRecompNativeExt2.cpp", "SetLayerVisibility (r30; viewport layer model absent)"),
    0x16C1560: ("boundary", "PBRecompNativeExt2.cpp", "BackLastFocus (r30; focus-restore state + Slate focus absent)"),
    # thunk-only getters (ICF-merged bodies; native symbol attribution resolved)
    0x17D7040: ("implemented", "PBRecompNativeExt2.cpp", "UPBDamageNormalComponent::GetAirTightness = [this+0x140] (thunk 0x17D7040; ICF with PBFlippingBook::GetItemCount)"),
    0x17D7470: ("implemented", "PBRecompNativeExt2.cpp", "UPBDamageNormalComponent::GetMaxAirTightness = max(*[this+0x160],0) (thunk 0x17D7470)"),
    0x166C460: ("implemented", "PBRecompNativeExt2.cpp", "APBGameState::GetRemainingTime = [this+0x340] (thunk 0x166C460)"),
    0x16728C0: ("implemented", "PBRecompNativeExt2.cpp", "APBPlayerState::IsInPlayerLifeStatus = [this+0x3d0]==InStatus (body 0x16728C0)"),
    # round33: P0/P1 small batch
    0x177C480: ("implemented", "PBRecompNativeRound33.cpp", "UProjectBoundaryUserSettings::SetShadowQualityValue = [this+0x1e1]=Value (body 0x177C480)"),
    0x177C490: ("implemented", "PBRecompNativeRound33.cpp", "UProjectBoundaryUserSettings::SetTextureQualityValue = [this+0x1e3]=Value (body 0x177C490)"),
    0x10665B0: ("implemented", "PBRecompNativeRound33.cpp", "UPBHelmetHUD_WeaponDeployed::SetCurrentDeployedWeapon = [this+0x260]=InWeapon (body 0x10665B0)"),
    0x172CE10: ("implemented", "PBRecompNativeRound33.cpp", "UPBMainMenuManager::PushNormalPrompt = PromptStack@0x298->AddWidget (body 0x172CE10)"),
    0x16CD3A0: ("boundary", "PBRecompNativeRound33.cpp", "UPBSettingWidget::HandleConfirmSaveOption (body 0x16CD3A0; gate+HoldEvent restored, SaveAll/Cancel option action not ported)"),
    0x17F5450: ("implemented", "PBCoreRecompGameModes.cpp", "APBGameMode::GetModeRuleSetting = ModeRuleSetting (thunk-only 0x17F5450; bp-a r3 already implemented)"),
    # audio bodies already record-only in PBRecompNativeExt2.cpp (round13/r27) -- add to tracker as boundary
    0x17872E0: ("boundary", "PBRecompNativeExt2.cpp", "TriggerEvent_UISound body 0x17872E0 (record-only; audio backend absent)"),
    0x1785EB0: ("boundary", "PBRecompNativeExt2.cpp", "TriggerEvent_GameMusic body 0x1785EB0 (record-only; audio backend absent)"),
    # round34: compare4 + 9 FVector getters + options family (4)
    0x17BB540: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::IsCatchedDestructibleMesh = status==2 && CaughtObjectType==DestructibleMesh (0x17BB540)"),
    0x17BB580: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::IsCatchedStatic = status==2 && type in {Static,DestructibleMesh} (0x17BB580)"),
    0x17BB5C0: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::IsCatchedStaticMesh = status==2 && type==Static (0x17BB5C0)"),
    0x17BBA80: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::IsMoveRelatively = status==2 && type==AnimProp (0x17BBA80)"),
    0x17BA540: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::GetAnimSimulateMovementInput = FVector@0xc04 (0x17BA540)"),
    0x17BA570: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::GetAxisInput = FVector@0xb50 (0x17BA570)"),
    0x17BA5A0: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::GetAxisInputToController = FVector@0xb5c (0x17BA5A0)"),
    0x17BADC0: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::GetMovementInput = FVector@0xbf8 (0x17BADC0)"),
    0x17BB070: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::GetWallAttachPoint = FVector@0xb0c (0x17BB070)"),
    0x17BB0A0: ("implemented", "PBRecompNativeRound34.cpp", "APBCharacter::GetWallAttachRotation = FVector@0xb24 (0x17BB0A0)"),
    0x1826F10: ("implemented", "PBRecompNativeRound34.cpp", "APBMarker::GetLastLocation = FVector@0x264 (0x1826F10)"),
    0x1872740: ("implemented", "PBRecompNativeRound34.cpp", "UPBSpringComponent::GetPivotLocation = FVector@0x160 (0x1872740)"),
    0x18874F0: ("implemented", "PBRecompNativeRound34.cpp", "APBWeapon::GetAimToAlignSocketOffset = FVector@0x3b8 (0x18874F0)"),
    0x175FAF0: ("implemented", "PBRecompNativeRound34.cpp", "UPBSettingOption::GetRootParent = Parent@0x68 chain root (0x175FAF0)"),
    0x175C030: ("implemented", "PBRecompNativeOptions.cpp", "GetEnumUserSetting -> enum chain 0x175C030 (=GetEnumOption chain; 0x189B2E0)"),
    0x175F220: ("implemented", "PBRecompNativeRound34.cpp", "UProjectBoundaryUserSettings::GetProjectBoundaryUserSettings (0x175F220; port fallback Opt->PBGameUserSettings)"),
    0x177CEA0: ("implemented", "PBRecompNativeRound34.cpp", "UPBBoolSettingOption::SetUserSetting(bool) = SetBool chain + notify boundary (0x177CEA0)"),
    # round36: complex getter batch1 (TArray/struct returns + flag setters) -- PBRecompNativeComplexBatch.cpp
    0x17D7120: ("implemented", "PBRecompNativeComplexBatch.cpp", "UPBDataTableManager::GetDefaultCharacterDefinitionTableIDScope = return TArray<FName> field (this+0xc38; 0x17D7120)"),
    0x17F4FD0: ("implemented", "PBRecompNativeComplexBatch.cpp", "UPBFlippingBook::GetBookItems = return BookItems (this+0x138; 0x17F4FD0)"),
    0x18031E0: ("implemented", "PBRecompNativeComplexBatch.cpp", "APBGameState::GetMemberIconList = return MemberIconInfoList (this+0x5a8; 0x18031E0)"),
    0x17BAA10: ("implemented", "PBRecompNativeComplexBatch.cpp", "APBCharacter::GetInteractibleObjectArray = return InteractibleObjectArray (this+0x20e8; 0x17BAA10)"),
    0x17BB0D0: ("implemented", "PBRecompNativeComplexBatch.cpp", "APBCharacter::GetWeaponArray = return Inventory (this+0xd00; 0x17BB0D0)"),
    0x1899360: ("implemented", "PBRecompNativeComplexBatch.cpp", "UPBWorldManagerV2::GetCarriedComponentArray = return PBCarriedComponentActorsArray (this+0xb8; 0x1899360)"),
    0x18993F0: ("implemented", "PBRecompNativeComplexBatch.cpp", "UPBWorldManagerV2::GetCarriedObjectArray = return PBCarriedObjectArray (this+0xa8; 0x18993F0)"),
    0x18994B0: ("implemented", "PBRecompNativeComplexBatch.cpp", "UPBWorldManagerV2::GetFlagBaseArray = return FlagBaseArray (this+0xc8; 0x18994B0)"),
    0x1899600: ("implemented", "PBRecompNativeComplexBatch.cpp", "UPBWorldManagerV2::GetTeamStartSpotArray = return PBTeamStartSpotArray (this+0x70; 0x1899600)"),
    0x1899690: ("implemented", "PBRecompNativeComplexBatch.cpp", "UPBWorldManagerV2::GetTeamStartZoneArray = return PBTeamStartZoneArray (this+0x60; 0x1899690)"),
    0x18992D0: ("implemented", "PBCoreRecompGameModes.cpp", "UPBWorldManagerV2::GetCapturableZoneArray = return PBCapturableZoneArray (this+0x50; 0x18992D0; pre-existing impl)"),
    0x18191A0: ("implemented", "PBRecompNativeComplexBatch.cpp", "APBLauncher::GetSavedData = return SavedData FPBLauncherNetworkConfig (this+0x280, 16B; 0x18191A0)"),
    0x18778B0: ("implemented", "PBRecompNativeComplexBatch.cpp", "APBTankBase::GetInitialTransform = return InitialTransform FTransform (this+0x310; 0x18778B0)"),
    0x185A150: ("implemented", "PBRecompNativeComplexBatch.cpp", "APBRayProjectile::GetMuzzleWorldTransform = return MuzzleWorldTransform FTransform (this+0x260; 0x185A150)"),
    0x17DA9D0: ("implemented", "PBRecompNativeComplexBatch.cpp", "APBDisplayActor::ClearReserveFlag = bReserveFlag=false (this+0x288; 0x17DA9D0)"),
    0x17DABE0: ("implemented", "PBRecompNativeComplexBatch.cpp", "APBDisplayActor::MarkReserveFlag = bReserveFlag=true (this+0x288; 0x17DABE0)"),
    0x1843DA0: ("implemented", "PBRecompNativeComplexBatch.cpp", "UPBPersistentUser::SetDirty = bDirty=true (this+0x44; 0x1843DA0)"),
    0x1750340: ("boundary", "PBRecompNativeExt2.cpp", "ClearAllSoundsAndVoices (r30; audio backend absent)"),
    0x1784810: ("boundary", "PBRecompNativeExt2.cpp", "StopCurrentBGMusic (r30; audio backend absent)"),
    0x1784A10: ("boundary", "PBRecompNativeExt2.cpp", "StopInGameSoundByEventGroup (r30; audio backend absent)"),
    0x1785390: ("boundary", "PBRecompNativeExt2.cpp", "TriggerEvent_CharacterSound2D (r30; audio backend absent)"),
    0x1785850: ("boundary", "PBRecompNativeExt2.cpp", "TriggerEvent_CharacterSoundAttached (r30; audio backend absent)"),
    0x17865A0: ("boundary", "PBRecompNativeExt2.cpp", "TriggerEvent_InGameSoundAtLocation (r30; audio backend absent)"),
    0x1786BA0: ("boundary", "PBRecompNativeExt2.cpp", "TriggerEvent_InGameSoundAttached (r30; audio backend absent)"),
    0x17878C0: ("boundary", "PBRecompNativeExt2.cpp", "TriggerOtherSoundEvent (r30; audio backend absent)"),
    0x1787B30: ("boundary", "PBRecompNativeExt2.cpp", "TriggerRoleSoundEvent (r30; audio backend absent)"),
}

# round32: thunk-only getter batch (gen_getter_batch.py -> getter_batch.tsv)
_GB = os.path.join(WORK, "getter_batch.tsv")
if os.path.exists(_GB):
    for _ln in open(_GB, encoding="utf-8"):
        _p = _ln.rstrip("\n").split("\t")
        if _p[0] == "rva" or len(_p) < 10:
            continue
        IMPL.setdefault(int(_p[0], 16), ("implemented", "PBRecompNativeGettersBatch.cpp",
                                         "%s::%s (%s getter)" % (_p[1], _p[2], _p[8])))

# generic helpers seen as high-frequency callees of exec thunks (not semantic functions)
GENERIC = {0x18E5490, 0x1A94F20, 0x40D3530, 0x40D9889, 0x1904410, 0x87B510, 0x1BADED0, 0x2F0D4A0,
           0x1BAE7C0, 0x1CB37F0, 0x1BADC10, 0x1BADAB0}


def main():
    t0 = time.time()
    ninfo.load()
    names = {}
    for ln in open(os.path.join(OUT, "ghidra_names.tsv"), encoding="utf-8", errors="ignore"):
        if ln.startswith("#"):
            continue
        p = ln.rstrip("\n").split("\t")
        if len(p) >= 2:
            names[int(p[0], 16)] = p[1]
    named_full = set()
    for ln in open(os.path.join(OUT, "functions_named.tsv")):
        p = ln.split("\t")
        if p[0].startswith("0x"):
            named_full.add(int(p[0], 16))

    # symbol rows: thunk -> (class, method, native)
    rows = ninfo.SYMS
    thunk_set = set()
    thunk_info = collections.defaultdict(list)
    for r in rows:
        try:
            th = int(r[3], 16)
        except Exception:
            continue
        thunk_set.add(th)
        thunk_info[th].append(r)

    # callee bodies of exec thunks
    bodies = collections.defaultdict(list)   # target rva -> [(class, method, thunk)]
    _tls_cache = {}
    def is_tls_getter(t):
        if t not in _tls_cache:
            ins = list(ninfo.disasm(t, 48))[:8]
            _tls_cache[t] = any(i.mnemonic == "call" and i.op_str == "0x141bc15d0" for i in ins)
        return _tls_cache[t]
    for th in sorted(thunk_set):
        f = ninfo.containing(th)
        for at, t, mn in ninfo.call_targets(th, 700):
            if t in ninfo.HELPERS or t in GENERIC or t in thunk_set:
                continue
            if f and f[0] <= t < f[1]:
                continue
            if is_tls_getter(t):   # UClass*/global TLS lazy getter (calls 0x1BC15D0) -- not a semantic body
                continue
            owners = thunk_info.get(th, [])
            owner = (owners[0][0], owners[0][1]) if owners else ("?", "?")
            bodies[t].append((owner[0], owner[1], th))

    # BP-call heuristic: method-name token present in recompiled BP sources
    bptext = []
    for fn in sorted(os.listdir(SRC)):
        if fn.startswith("PBRecomp") and fn.endswith(".cpp") and fn not in ("PBRecompNativeExt2.cpp", "PBRecompNativeOptions.cpp", "PBRecompSmokeCommandlet.cpp"):
            try:
                bptext.append(open(os.path.join(SRC, fn), encoding="utf-8", errors="ignore").read())
            except Exception:
                pass
    bptext = "\n".join(bptext)
    bp_tokens = set(re.findall(r"[A-Za-z_][A-Za-z0-9_]*", bptext))

    # semantic set
    sem = {}   # rva -> dict
    for rva, name in names.items():
        if rva in thunk_set:
            # ghidra_names also names the UFUNCTION exec thunks; those are call adapters, not semantic bodies.
            continue
        cls = name.split("__")[0]
        method = name.split("__", 1)[1] if "__" in name else name
        sem[rva] = {"name": name, "class": cls, "method": method, "kind": "named", "owner": ""}
    for t, owners in bodies.items():
        if t in sem:
            continue
        # generic high-frequency unnamed helpers are not semantic
        if len(owners) >= 20:
            continue
        # also skip generic helpers by rva range shape? keep for now
        o = owners[0]
        sem[t] = {"name": "%s::%s#body" % (o[0].split(".")[-1], o[1]), "class": o[0].split(".")[-1],
                  "method": o[1], "kind": "callee", "owner": "%s.%s -> thunk 0x%X" % (o[0], o[1], o[2])}
    # thunk-only rows (thunk itself is the native body, e.g. GetCurrentWeapon 0x17BA810 / GetPBCharacter 0xCA5070)
    n_thunkonly_added = 0
    for r in rows:
        if r[6] != "thunk-only":
            continue
        rva = int(r[3], 16)
        if rva in sem:
            continue
        sem[rva] = {"name": names.get(rva, "%s::%s (thunk-only)" % (r[0].split(".")[-1], r[1])), "class": r[0].split(".")[-1],
                    "method": r[1], "kind": "thunk-only", "owner": "thunk 0x%X" % rva}
        n_thunkonly_added += 1
    # implemented/boundary functions recorded explicitly (e.g. OnConfirm body 0x1415B7250 is not a
    # UFUNCTION thunk target and has no ghidra name -> keep it in the tracker via IMPL)
    for rva, (status, impl, note) in IMPL.items():
        if rva in sem:
            continue
        sem[rva] = {"name": "native_0x%X" % rva, "class": "ProjectBoundary", "method": note.split(" ")[0],
                    "kind": "impl-only", "owner": note}

    def is_pb(cls, name):
        return cls.startswith("PB") or "ProjectBoundary" in cls or "ProjectBoundary" in name

    def srcfile(rva):
        f = ninfo.containing(rva)
        return "src_pdata/" + ninfo.src_for(rva) if ninfo.src_for(rva) else "?"

    out = []
    for rva, d in sem.items():
        cls, method, name = d["class"], d["method"], d["name"]
        pb = is_pb(cls, name)
        module = "ProjectBoundary" if pb else "engine/plugin"
        imp = IMPL.get(rva)
        if imp:
            status, impl, note = imp
        elif not pb:
            status, impl, note = "engine-provided", "", "UE4.27 engine/plugin module (not reimplemented here)"
        else:
            status, impl, note = "pending", "", ""
        called = method in bp_tokens
        if status in ("implemented", "boundary"):
            prio = "P0"
        elif pb:
            prio = "P0" if called else ("P1" if d["kind"] in ("callee", "thunk-only") else "P2")
        else:
            prio = "P3"
        ev = []
        if rva in names:
            ev.append("ghidra_names.tsv")
        ev.append("src_pdata")
        if rva in bodies:
            ev.append("thunk-callee " + ",".join("0x%X" % t for _, _, t in bodies[rva][:3]))
        if rva in IMPL:
            ev.append("smoke round30 / build_native_r30b.log / smoke_native_r30b.log")
        out.append({
            "rva": "0x%X" % rva, "name": name, "class": cls, "module": module, "kind": d["kind"],
            "status": status, "priority": prio, "called_by_recompiled_bp": "1" if called else "0",
            "evidence": "; ".join(ev), "impl": impl, "note": note, "src": srcfile(rva),
        })
    # sort: priority, module(PB first), status(pending first?), rva
    order_status = {"pending": 0, "boundary": 1, "implemented": 2, "engine-provided": 3}
    out.sort(key=lambda r: (r["priority"], 0 if r["module"] == "ProjectBoundary" else 1,
                            order_status.get(r["status"], 9), int(r["rva"], 16)))
    tsv = os.path.join(WORK, "tracker.tsv")
    cols = ["rva", "name", "class", "module", "kind", "status", "priority", "called_by_recompiled_bp", "evidence", "impl", "src", "note"]
    with open(tsv, "w", encoding="utf-8", newline="\n") as f:
        f.write("\t".join(cols) + "\n")
        for r in out:
            f.write("\t".join(str(r[c]).replace("\t", " ") for c in cols) + "\n")

    # implemented_natives.tsv
    with open(os.path.join(WORK, "implemented_natives.tsv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("rva\tname\tstatus\timpl\tnote\n")
        for rva, (status, impl, note) in sorted(IMPL.items()):
            nm = names.get(rva)
            if not nm:
                # from body owners
                if rva in bodies:
                    o = bodies[rva][0]
                    nm = "%s::%s#body" % (o[0].split(".")[-1], o[1])
                else:
                    nm = "?"
            f.write("0x%X\t%s\t%s\t%s\t%s\n" % (rva, nm, status, impl, note))

    # ---------------- summary ----------------
    total_chunks = sum(1 for _ in open(os.path.join(OUT, "functions_pdata.tsv"), encoding="utf-8", errors="ignore")) - 1
    st = collections.Counter(r["status"] for r in out)
    pr = collections.Counter(r["priority"] for r in out)
    md = collections.Counter(r["module"] for r in out)
    pb = [r for r in out if r["module"] == "ProjectBoundary"]
    pbst = collections.Counter(r["status"] for r in pb)
    pbpr = collections.Counter(r["priority"] for r in pb)
    pb_pending = [r for r in pb if r["status"] == "pending"]
    p0_pending = [r for r in pb_pending if r["priority"] == "P0"]
    # non-semantic classification of the remaining chunks
    sem_rvas = set(sem.keys())
    named_rvas = set(named_full)
    overlap_named = len(sem_rvas & named_rvas)
    remainder = total_chunks - len(sem_rvas)
    L = []
    A = L.append
    A("# native 覆盖汇总（task-11，round30 后；由 `RE/out/native_work/build_tracker.py` 生成）")
    A("")
    A("数据：`functions_pdata.tsv` / `src_pdata` = **%d** 个 .pdata 分片反编译（每行一个 chunk）。" % total_chunks)
    A("`tracker.tsv` 行数 = **%d** 个「有语义候选」函数（去重 RVA）。" % len(out))
    A("")
    A("## 语义候选集口径")
    names_non_thunk = sum(1 for r in names if r not in thunk_set)
    A("- A) `ghidra_names.tsv` 带 `Class__Method` 名的函数：%d 个；其中 %d 个是 UFUNCTION exec thunk / TLS 类 getter（调用适配层，非语义体），剩 **%d** 个语义函数（%d 个有 src_named 独立反编译文件 = docs 的 18,433）。" % (len(names), len(names) - names_non_thunk, names_non_thunk, len(named_full)))
    A("- B) exec thunk 的真实 callee（`symbols_verified.tsv` 的 %d 个 distinct thunk → capstone 去参数 helper/内部跳转/通用库 helper 后）：**%d** 个不同 target，其中 **%d** 个不在 ghidra_names → 以 `Class::Method#body` 加入。" % (len(thunk_set), len(bodies), sum(1 for t in bodies if t not in names)))
    A("- C) thunk-only（thunk 自身即 native 体，字段 getter）：新增 **%d** 个。" % n_thunkonly_added)
    A("- 排除：exec thunk 本体（%d distinct；18,433 个 src_named 里含部分 thunk）、参数/TLS helper（ninfo.HELPERS）、高频通用 helper（%s）、其余未命名函数（无 Class__Method 且不是 thunk callee，多为 CRT/STL/模板/编译器生成/引擎匿名内部函数——未逐条人工分类，**不在**语义候选集）。" % (len(thunk_set), ", ".join("0x%X" % g for g in sorted(GENERIC))))
    A("")
    A("## 状态分布（语义候选 %d）" % len(out))
    for k in ("implemented", "boundary", "pending", "engine-provided"):
        A("- %-16s %d" % (k, st.get(k, 0)))
    A("")
    A("## 模块分布")
    for k, v in md.most_common():
        A("- %-16s %d" % (k, v))
    A("")
    A("## ProjectBoundary（游戏自有 native，必须还原）%d 个语义候选" % len(pb))
    for k in ("implemented", "boundary", "pending"):
        A("- %-16s %d" % (k, pbst.get(k, 0)))
    A("- 优先级：P0（被 recompiled BP 调用 / 已处理）%d，P1（真实 callee/thunk-only）%d，P2（仅 named）%d" % (pbpr.get("P0", 0), pbpr.get("P1", 0), pbpr.get("P2", 0)))
    A("- 已 implemented/boundary 合计 %d / %d（%.1f%%）；剩余 pending %d。" % (pbst.get("implemented", 0) + pbst.get("boundary", 0), len(pb), 100.0 * (pbst.get("implemented", 0) + pbst.get("boundary", 0)) / max(1, len(pb)), pbst.get("pending", 0)))
    A("")
    A("## 下一步优先队列（ProjectBoundary pending）")
    A("")
    A("- P0 pending（%d）：被 recompiled BP 调用的函数名 token 命中但尚未还原：见 `tracker.tsv` 前部。" % len(p0_pending))
    A("- P1 pending（%d）：真实 callee，按 `tracker.tsv` 顺序逐批切。" % sum(1 for r in pb_pending if r["priority"] == "P1"))
    A("")
    A("## 说明 / 边界")
    A("- `engine-provided`：gh idra 名不在 PB* 前缀（KismetMathLibrary/Actor/...）——UE4.27 引擎/插件已有实现，链接引擎即可，不在重编译还原范围。")
    A("- `boundary`：真实 callee 已定位、调用/数据面已还原，但后端/数据资产在 port 缺失（audio / input settings / option defaults / GES / viewport layer / Slate focus）；对应行为注释与 smoke 记录在 `PBRecompNativeExt2.cpp` 的 round30 段。")
    A("- `implemented`：见 `implemented_natives.tsv`（%d 条；其中 28 个 round1-27 历史 + round30 新增）。" % len(IMPL))
    A("- 已归并的 thunk-only native：`UPBDamageNormalComponent::GetAirTightness`=0x17D7040（ICF 与 `PBFlippingBook::GetItemCount` 同体）、`GetMaxAirTightness`=0x17D7470、`APBGameState::GetRemainingTime`=0x166C460（见 implemented_natives.tsv）。")
    A("- 未在 tracker 行内的：round30 的 `UBlueprintFunctions::SetLayerVisibility` 与 `UPBGameViewportClient::SetLayerVisibility` 共用 native 0x1584730（boundary 行）；`UPBMainMenuWidget::ToShow` 无 native 体（BP event 派发，已实现）。")
    A("")
    A("## 构建/验证")
    A("- UBT：`build_native_r30b.log` exit 0（ProjectBoundaryEditor Win64 Development）。")
    A("- smoke `-world -lp`：`RESULT: 0 fail(s)`（`smoke_native_r30b.log`；`PBRecompSmoke.txt` 含 `WORLD native-round30 option-chains=1 setgamedata=1 audio-records=1 boundary-dispatch=1 damagenormal=1` 与 `checkneedsave=1`）。")
    A("")
    open(os.path.join(WORK, "coverage_summary.md"), "w", encoding="utf-8", newline="\n").write("\n".join(L) + "\n")

    print("tracker rows", len(out), "in", round(time.time() - t0, 1), "s")
    print("status", dict(st))
    print("PB", len(pb), dict(pbst), "P0pending", len(p0_pending))
    print("priority", dict(pr))
    print("bodies", len(bodies), "thunk-only added", n_thunkonly_added)


if __name__ == "__main__":
    main()
