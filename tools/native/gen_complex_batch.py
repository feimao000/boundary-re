#!/usr/bin/env python
"""task-11 round36: complex getter batch generator.

The 154 kind=complex thunk-only rows of getter_plan.tsv are mostly NOT field getters:
  * ~99 are real RPC / gameplay handlers (calls, loops, allocations) -> skip list
  * 37 are UFUNCTION exec thunks that dispatch through the object's vtable ([rax+slot]) -> skip
  * ~17 are mechanical: TArray return-by-value copy, struct/FTransform return copy, imm setters
These 16 are emitted here with native evidence; plus tracked 0x18992D0 GetCapturableZoneArray
(already implemented in PBCoreRecompGameModes.cpp, only tracker sync).
"""
import os, sys, json, collections
sys.path.insert(0, os.path.dirname(__file__))
import classify_getters as cg

from _paths import work_dir, src_dir, repo_root
WORK = work_dir()
SRC = src_dir()
REPO = repo_root()

MARK = "// ---- PBRecomp native complex-batch1 (task-11 r36) ----"
ENDMARK = "// ---- end PBRecomp native complex-batch1 (task-11 r36) ----"

# ---- curated mechanical batch (all addresses verified against getter_plan.tsv complex rows) ----
# kind: tarray | struct | setter
BATCH = [
    dict(rva="0x17D7120", pc="UPBDataTableManager", method="GetDefaultCharacterDefinitionTableIDScope",
         ret="TArray<FName>", kind="tarray", field="DefaultCharacterDefinitionTableIDScope", body=["return DefaultCharacterDefinitionTableIDScope;"],
         note="native 0x17D7120: TArray return copy from this+0xc38 (add rcx,0xc38; cmp r8,rcx elision; movsxd rdi,[rcx+8]; elem refcount) -> PBGenerated TArray<FName> DefaultCharacterDefinitionTableIDScope"),
    dict(rva="0x17F4FD0", pc="UPBFlippingBook", method="GetBookItems",
         ret="TArray<UObject*>", kind="tarray", field="BookItems", body=["return BookItems;"],
         note="native 0x17F4FD0: TArray return copy from this+0x138 -> PBGenerated TArray<UObject*> BookItems"),
    dict(rva="0x18031E0", pc="APBGameState", method="GetMemberIconList",
         ret="TArray<FPBTeamMemberIconInfo>", kind="tarray", field="MemberIconInfoList", body=["return MemberIconInfoList;"],
         note="native 0x18031E0: TArray return copy from this+0x5a8 -> PBGenerated MemberIconInfoList (schema APBGameState.MemberIconInfoList)"),
    dict(rva="0x17BAA10", pc="APBCharacter", method="GetInteractibleObjectArray",
         ret="TArray<APBInteractibleObjectBase*>", kind="tarray", field="InteractibleObjectArray", body=["return InteractibleObjectArray;"],
         note="native 0x17BAA10: TArray copy from this+0x20e8 (data) / +0x20f0 (count) -> PBGenerated InteractibleObjectArray (schema APBCharacter.InteractibleObjectArray)"),
    dict(rva="0x17BB0D0", pc="APBCharacter", method="GetWeaponArray",
         ret="TArray<APBWeapon*>", kind="tarray", field="Inventory", body=["return Inventory;"],
         note="native 0x17BB0D0: TArray copy from this+0xd00 (data) / +0xd08 (count) -> PBGenerated Inventory (schema APBCharacter.Inventory : TArray<APBWeapon*>)"),
    dict(rva="0x1899360", pc="UPBWorldManagerV2", method="GetCarriedComponentArray",
         ret="TArray<AActor*>", kind="tarray", field="PBCarriedComponentActorsArray", body=["return PBCarriedComponentActorsArray;"],
         note="native 0x1899360: TArray copy from this+0xb8 -> PBGenerated PBCarriedComponentActorsArray"),
    dict(rva="0x18993F0", pc="UPBWorldManagerV2", method="GetCarriedObjectArray",
         ret="TArray<APBCarriedObject*>", kind="tarray", field="PBCarriedObjectArray", body=["return PBCarriedObjectArray;"],
         note="native 0x18993F0: TArray copy from this+0xa8 -> PBGenerated PBCarriedObjectArray"),
    dict(rva="0x18994B0", pc="UPBWorldManagerV2", method="GetFlagBaseArray",
         ret="TArray<APBFlagBase*>", kind="tarray", field="FlagBaseArray", body=["return FlagBaseArray;"],
         note="native 0x18994B0: TArray copy from this+0xc8 -> PBGenerated FlagBaseArray"),
    dict(rva="0x1899600", pc="UPBWorldManagerV2", method="GetTeamStartSpotArray",
         ret="TArray<APBTeamStart*>", kind="tarray", field="PBTeamStartSpotArray", body=["return PBTeamStartSpotArray;"],
         note="native 0x1899600: TArray copy from this+0x70 -> PBGenerated PBTeamStartSpotArray"),
    dict(rva="0x1899690", pc="UPBWorldManagerV2", method="GetTeamStartZoneArray",
         ret="TArray<APBTeamStartZone*>", kind="tarray", field="PBTeamStartZoneArray", body=["return PBTeamStartZoneArray;"],
         note="native 0x1899690: TArray copy from this+0x60 -> PBGenerated PBTeamStartZoneArray"),
    dict(rva="0x18191A0", pc="APBLauncher", method="GetSavedData",
         ret="FPBLauncherNetworkConfig", kind="struct", field="SavedData", body=["return SavedData;"],
         add_fields=[("APBLauncher", "FPBLauncherNetworkConfig SavedData;   // native 0x280 (16B = ID+SkinID FName pairs, 0x18191A0)")],
         note="native 0x18191A0: movups xmm0,[rcx+0x280]; movups [r8],xmm0; ret -> FPBLauncherNetworkConfig (2 FName = 16B) SavedData@0x280; PBGenerated field added (plain)"),
    dict(rva="0x18778B0", pc="APBTankBase", method="GetInitialTransform",
         ret="FTransform", kind="struct", field="InitialTransform", body=["return InitialTransform;"],
         add_fields=[("APBTankBase", "FTransform InitialTransform;   // native 0x310 (3x movups 0x310/0x320/0x330, 0x18778B0)")],
         note="native 0x18778B0: movups xmm2,[rcx+0x310]; movups xmm1,[rcx+0x320]; movups xmm0,[rcx+0x330]; store [r8..+0x20] -> FTransform InitialTransform@0x310; PBGenerated field added (plain)"),
    dict(rva="0x185A150", pc="APBRayProjectile", method="GetMuzzleWorldTransform",
         ret="FTransform", kind="struct", field="MuzzleWorldTransform", body=["return MuzzleWorldTransform;"],
         add_fields=[("APBRayProjectile", "FTransform MuzzleWorldTransform;   // native 0x260 (3x movups 0x260/0x270/0x280, 0x185A150; schema missing -> method-derived port name)")],
         note="native 0x185A150: movups xmm2,[rcx+0x260]; movups xmm1,[rcx+0x270]; movups xmm0,[rcx+0x280]; store [r8..+0x20] -> FTransform at 0x260; schema has no prop -> port field MuzzleWorldTransform"),
    dict(rva="0x17DA9D0", pc="APBDisplayActor", method="ClearReserveFlag",
         ret="void", kind="setter", field="bReserveFlag", body=["bReserveFlag = false;"],
         add_fields=[("APBDisplayActor", "bool bReserveFlag;   // native 0x288 (ClearReserveFlag=0 / MarkReserveFlag=1, 0x17DA9D0/0x17DABE0; schema missing -> port name)")],
         note="native 0x17DA9D0: mov byte ptr [rcx+0x288], 0; ret -> bReserveFlag=false (port field; schema has no prop at 0x288)"),
    dict(rva="0x17DABE0", pc="APBDisplayActor", method="MarkReserveFlag",
         ret="void", kind="setter", field="bReserveFlag", body=["bReserveFlag = true;"],
         note="native 0x17DABE0: mov byte ptr [rcx+0x288], 1; ret -> bReserveFlag=true"),
    dict(rva="0x1843DA0", pc="UPBPersistentUser", method="SetDirty",
         ret="void", kind="setter", field="bDirty", body=["bDirty = true;"],
         add_fields=[("UPBPersistentUser", "bool bDirty;   // native 0x44 (SetDirty: mov byte[rcx+0x44],1; 0x1843DA0; schema missing -> port name)")],
         note="native 0x1843DA0: mov byte ptr [rcx+0x44], 1; ret -> bDirty=true (port field; schema has no prop at 0x44)"),
]


def main():
    plan = [l.rstrip("\n").split("\t") for l in open(os.path.join(WORK, "getter_plan.tsv"), encoding="utf-8")][1:]
    complex_rows = {r[0]: r for r in plan if r[6] == "complex"}
    # parse PBGenerated with our own marked block stripped so re-runs after apply don't self-conflict
    import re as _re
    raw = open(os.path.join(SRC, "PBGenerated.h"), encoding="utf-8", errors="ignore").read()
    clean = _re.sub(r"\n?[ \t]*" + _re.escape(MARK) + r".*?" + _re.escape(ENDMARK) + r"[ \t]*\n", "\n", raw, flags=_re.S)
    td = os.path.join(WORK, "_pbgen_clean")
    os.makedirs(td, exist_ok=True)
    open(os.path.join(td, "PBGenerated.h"), "w", encoding="utf-8", newline="\n").write(clean)
    old_src = cg.SRC
    cg.SRC = td
    try:
        cm = cg.parse_pbgenerated()
    finally:
        cg.SRC = old_src
    errors = []
    for e in BATCH:
        r = complex_rows.get(e["rva"])
        if not r:
            errors.append("rva not a complex plan row: %s" % e["rva"]); continue
        if r[2] != e["pc"][1:] or r[3] != e["method"]:
            errors.append("plan mismatch %s: %s::%s vs %s::%s" % (e["rva"], r[2], r[3], e["pc"], e["method"]))
        if e["pc"] not in cm:
            errors.append("class missing %s" % e["pc"])
        if e["method"] in cm.get(e["pc"], {}).get("methods", set()):
            errors.append("method already declared %s::%s" % (e["pc"], e["method"]))
        added = set()
        for (fc, fdecl) in e.get("add_fields", []):
            added.add((fc, fdecl.split(";")[0].strip().split()[-1]))
        if e["kind"] in ("tarray", "struct"):
            if e["field"] not in cm[e["pc"]]["fields"] and (e["pc"], e["field"]) not in added:
                errors.append("read field missing %s::%s" % (e["pc"], e["field"]))
        for (fc, fdecl) in e.get("add_fields", []):
            fname = fdecl.split(";")[0].strip().split()[-1]
            if fname in cm.get(fc, {}).get("fields", {}):
                errors.append("field already exists %s::%s" % (fc, fname))
    if errors:
        print("ERRORS:")
        for x in errors:
            print(" ", x)
        sys.exit(1)

    # ---- build pb edits (fields + declarations), skipping already-declared methods ----
    edits = collections.OrderedDict()
    def edit(pc):
        return edits.setdefault(pc, {"fields": [], "decls": []})
    for e in BATCH:
        for (fc, fdecl) in e.get("add_fields", []):
            if fdecl not in edit(fc)["fields"]:
                edit(fc)["fields"].append(fdecl)
        decl = "%s %s()%s;" % (e["ret"], e["method"], "" if e["ret"] == "void" or e["kind"] == "setter" else " const")
        if e["kind"] == "setter":
            decl = "void %s();" % e["method"]
        if decl not in edit(e["pc"])["decls"]:
            edit(e["pc"])["decls"].append(decl)

    with open(os.path.join(WORK, "complex_pb_edits.json"), "w", encoding="utf-8", newline="\n") as f:
        json.dump(edits, f, ensure_ascii=False, indent=1)

    cols = ["rva", "pc", "method", "ret", "kind", "field", "body", "note"]
    with open(os.path.join(WORK, "complex_batch.tsv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\t".join(cols) + "\n")
        for e in BATCH:
            f.write("\t".join([e["rva"], e["pc"], e["method"], e["ret"], e["kind"], e.get("field", ""), " ".join(e["body"]), e["note"]]) + "\n")

    with open(os.path.join(WORK, "complex_decls.txt"), "w", encoding="utf-8", newline="\n") as f:
        for pc in sorted(edits):
            f.write("== %s (fields=%d decls=%d)\n" % (pc, len(edits[pc]["fields"]), len(edits[pc]["decls"])))
            for x in edits[pc]["fields"]:
                f.write("\t" + x + "\n")
            for x in edits[pc]["decls"]:
                f.write("\t" + x + "\n")

    # ---- generated cpp ----
    L = []
    A = L.append
    A("// PBRecompNativeComplexBatch.cpp -- generated by RE/out/native_work/gen_complex_batch.py (task-11 round36).")
    A("//")
    A("// Complex (non-single-field) thunk-only getters/setters picked from getter_plan.tsv kind=complex (154).")
    A("// Mechanical patterns only: TArray return-by-value copies (this+off -> return slot), struct/FTransform")
    A("// copies, and immediate flag setters; every entry cites the shipping RVA + instruction summary.")
    A("// Rows that do real logic / RPCs or dispatch through the vtable are left in complex_skipped.tsv.")
    A("// Declarations + the 5 plain port fields live in PBGenerated.h's complex-batch1 marked block.")
    A("#include \"CoreMinimal.h\"")
    A("#include \"PBGenerated.h\"")
    A("#include \"Engine/World.h\"")
    A("")
    A("int32 GPBRecompNativeComplexBatchCalls = 0;")
    A("")
    for pc in sorted(edits):
        es = [e for e in BATCH if e["pc"] == pc]
        A("// ---- %s (%d) ----" % (pc, len(es)))
        for e in es:
            if e["kind"] == "setter":
                A("void %s::%s()" % (pc, e["method"]))
            else:
                A("%s %s::%s() const" % (e["ret"], pc, e["method"]))
            A("{")
            A("\t// %s" % e["note"])
            for b in e["body"]:
                A("\t" + b)
            A("}")
            A("")
    A("// ---- selftest (called from PBRecompSmokeCommandlet.cpp, -world) ----")
    A("template <typename T> static T* PBRecompComplexNewObj() { return NewObject<T>(GetTransientPackage(), NAME_None, RF_Transient); }")
    A("template <typename T> static T* PBRecompComplexSpawn(UWorld* W)")
    A("{")
    A("\tT* O = W ? W->SpawnActor<T>() : nullptr;")
    A("\tif (!O) { O = NewObject<T>(GetTransientPackage(), NAME_None, RF_Transient); }")
    A("\treturn O;")
    A("}")
    A("bool PBRecompNativeComplexBatchSelfTest(UWorld* W, FString& Out)")
    A("{")
    A("\tint32 Tested = 0, Failed = 0;")
    A("\tauto Check = [&](const TCHAR* Name, bool bOK)")
    A("\t{")
    A("\t\t++Tested;")
    A("\t\tif (!bOK) { ++Failed; Out += FString::Printf(TEXT(\"FAIL native-complex %s\\n\"), Name); }")
    A("\t};")
    A("")
    # TArray checks
    A("\t// TArray return-by-value copies")
    A("\tif (UPBDataTableManager* DT = PBRecompComplexNewObj<UPBDataTableManager>())")
    A("\t{")
    A("\t\tDT->DefaultCharacterDefinitionTableIDScope.Add(FName(TEXT(\"TID_A\")));")
    A("\t\tconst TArray<FName> R = DT->GetDefaultCharacterDefinitionTableIDScope();")
    A("\t\tCheck(TEXT(\"UPBDataTableManager::GetDefaultCharacterDefinitionTableIDScope\"), R.Num() == 1 && R[0] == FName(TEXT(\"TID_A\")));")
    A("\t}")
    A("\telse { Check(TEXT(\"UPBDataTableManager NewObject\"), false); }")
    A("\tif (UPBFlippingBook* FB = PBRecompComplexNewObj<UPBFlippingBook>())")
    A("\t{")
    A("\t\tFB->BookItems.Add(nullptr);")
    A("\t\tCheck(TEXT(\"UPBFlippingBook::GetBookItems\"), FB->GetBookItems().Num() == 1);")
    A("\t}")
    A("\telse { Check(TEXT(\"UPBFlippingBook NewObject\"), false); }")
    A("\tif (APBGameState* GS = PBRecompComplexSpawn<APBGameState>(W))")
    A("\t{")
    A("\t\tGS->MemberIconInfoList.AddDefaulted(1);")
    A("\t\tGS->MemberIconInfoList[0].PlayerIndex = 3;")
    A("\t\tconst TArray<FPBTeamMemberIconInfo> R = GS->GetMemberIconList();")
    A("\t\tCheck(TEXT(\"APBGameState::GetMemberIconList\"), R.Num() == 1 && R[0].PlayerIndex == 3);")
    A("\t\tGS->Destroy();")
    A("\t}")
    A("\telse { Check(TEXT(\"APBGameState spawn\"), false); }")
    A("\tif (APBCharacter* C = PBRecompComplexSpawn<APBCharacter>(W))")
    A("\t{")
    A("\t\tC->InteractibleObjectArray.Add(nullptr);")
    A("\t\tC->Inventory.Add(nullptr);")
    A("\t\tCheck(TEXT(\"APBCharacter::GetInteractibleObjectArray\"), C->GetInteractibleObjectArray().Num() == 1);")
    A("\t\tCheck(TEXT(\"APBCharacter::GetWeaponArray\"), C->GetWeaponArray().Num() == 1);")
    A("\t\tC->Destroy();")
    A("\t}")
    A("\telse { Check(TEXT(\"APBCharacter spawn\"), false); }")
    A("\tif (UPBWorldManagerV2* WM = PBRecompComplexNewObj<UPBWorldManagerV2>())")
    A("\t{")
    A("\t\tWM->PBCarriedComponentActorsArray.Add(nullptr);")
    A("\t\tWM->PBCarriedObjectArray.Add(nullptr);")
    A("\t\tWM->FlagBaseArray.Add(nullptr);")
    A("\t\tWM->PBTeamStartSpotArray.Add(nullptr);")
    A("\t\tWM->PBTeamStartZoneArray.Add(nullptr);")
    A("\t\tCheck(TEXT(\"UPBWorldManagerV2::GetCarriedComponentArray\"), WM->GetCarriedComponentArray().Num() == 1);")
    A("\t\tCheck(TEXT(\"UPBWorldManagerV2::GetCarriedObjectArray\"), WM->GetCarriedObjectArray().Num() == 1);")
    A("\t\tCheck(TEXT(\"UPBWorldManagerV2::GetFlagBaseArray\"), WM->GetFlagBaseArray().Num() == 1);")
    A("\t\tCheck(TEXT(\"UPBWorldManagerV2::GetTeamStartSpotArray\"), WM->GetTeamStartSpotArray().Num() == 1);")
    A("\t\tCheck(TEXT(\"UPBWorldManagerV2::GetTeamStartZoneArray\"), WM->GetTeamStartZoneArray().Num() == 1);")
    A("\t}")
    A("\telse { Check(TEXT(\"UPBWorldManagerV2 NewObject\"), false); }")
    # struct returns
    A("\t// struct / FTransform return copies")
    A("\tif (APBLauncher* Ln = PBRecompComplexSpawn<APBLauncher>(W))")
    A("\t{")
    A("\t\tLn->SavedData.ID = FName(TEXT(\"LauncherA\"));")
    A("\t\tLn->SavedData.SkinID = FName(TEXT(\"SkinB\"));")
    A("\t\tconst FPBLauncherNetworkConfig R = Ln->GetSavedData();")
    A("\t\tCheck(TEXT(\"APBLauncher::GetSavedData\"), R.ID == FName(TEXT(\"LauncherA\")) && R.SkinID == FName(TEXT(\"SkinB\")));")
    A("\t\tLn->Destroy();")
    A("\t}")
    A("\telse { Check(TEXT(\"APBLauncher spawn\"), false); }")
    A("\tif (APBTankBase* TB = PBRecompComplexSpawn<APBTankBase>(W))")
    A("\t{")
    A("\t\tTB->InitialTransform = FTransform(FRotator(0.f, 90.f, 0.f), FVector(1.f, 2.f, 3.f));")
    A("\t\tCheck(TEXT(\"APBTankBase::GetInitialTransform\"), TB->GetInitialTransform().GetLocation() == FVector(1.f, 2.f, 3.f));")
    A("\t\tTB->Destroy();")
    A("\t}")
    A("\telse { Check(TEXT(\"APBTankBase spawn\"), false); }")
    A("\tif (APBRayProjectile* RP = PBRecompComplexSpawn<APBRayProjectile>(W))")
    A("\t{")
    A("\t\tRP->MuzzleWorldTransform = FTransform(FRotator::ZeroRotator, FVector(4.f, 5.f, 6.f));")
    A("\t\tCheck(TEXT(\"APBRayProjectile::GetMuzzleWorldTransform\"), RP->GetMuzzleWorldTransform().GetLocation() == FVector(4.f, 5.f, 6.f));")
    A("\t\tRP->Destroy();")
    A("\t}")
    A("\telse { Check(TEXT(\"APBRayProjectile spawn\"), false); }")
    # setters
    A("\t// immediate flag setters")
    A("\tif (APBDisplayActor* DA = PBRecompComplexSpawn<APBDisplayActor>(W))")
    A("\t{")
    A("\t\tDA->bReserveFlag = true;")
    A("\t\tDA->ClearReserveFlag();")
    A("\t\tconst bool bCleared = !DA->bReserveFlag;")
    A("\t\tDA->MarkReserveFlag();")
    A("\t\tCheck(TEXT(\"APBDisplayActor::ClearReserveFlag/MarkReserveFlag\"), bCleared && DA->bReserveFlag);")
    A("\t\tDA->Destroy();")
    A("\t}")
    A("\telse { Check(TEXT(\"APBDisplayActor spawn\"), false); }")
    A("\tif (UPBPersistentUser* PU = PBRecompComplexNewObj<UPBPersistentUser>())")
    A("\t{")
    A("\t\tPU->bDirty = false;")
    A("\t\tPU->SetDirty();")
    A("\t\tCheck(TEXT(\"UPBPersistentUser::SetDirty\"), PU->bDirty == true);")
    A("\t}")
    A("\telse { Check(TEXT(\"UPBPersistentUser NewObject\"), false); }")
    A("")
    A("\tOut += FString::Printf(TEXT(\"WORLD native-complex-batch1 tested=%d failed=%d (want failed 0)\\n\"), Tested, Failed);")
    A("\treturn Failed == 0;")
    A("}")
    cpp = "\n".join(L) + "\n"
    with open(os.path.join(WORK, "PBRecompNativeComplexBatch.cpp"), "w", encoding="utf-8", newline="\n") as f:
        f.write(cpp)

    # ---- skip list for the rest ----
    handled = set(e["rva"] for e in BATCH) | {"0x18992D0"}
    skip = []
    for rva, r in complex_rows.items():
        if rva in handled:
            continue
        # categorize by body shape
        import re
        try:
            import ninfo
            cut = []
            for i in ninfo.disasm(int(rva, 16), 500):
                cut.append(i)
                if i.mnemonic == "ret":
                    break
            txt = " ; ".join("%s %s" % (i.mnemonic, i.op_str) for i in cut)
        except Exception:
            txt = ""
        if re.search(r"(call|jmp) qword ptr \[rax \+ 0x[0-9a-f]+\]", txt) and len(cut) <= 20:
            cat, why = "vdispatch", "UFUNCTION exec thunk dispatches a virtual through this->vtable[slot]; real body is the virtual impl elsewhere"
        elif "call" in txt or "[" in txt:
            cat, why = "real-logic", "RPC/gameplay handler with calls/loops/allocations; not a mechanical getter"
        else:
            cat, why = "unclassified", "not mapped mechanically"
        skip.append((rva, r[2] + "::" + r[3], cat, len(cut) if txt else r[14], why))
    with open(os.path.join(WORK, "complex_skipped.tsv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("rva\tname\tcategory\tn_ins\treason\n")
        for s in skip:
            f.write("\t".join(str(x) for x in s) + "\n")
    print("batch", len(BATCH), "edits classes", len(edits), "skip", len(skip))
    print("skip cats", collections.Counter(s[2] for s in skip))
    if "--write-src" in sys.argv:
        dst = os.path.join(SRC, "PBRecompNativeComplexBatch.cpp")
        open(dst, "w", encoding="utf-8", newline="\n").write(cpp)
        print("wrote", dst)


if __name__ == "__main__":
    main()
