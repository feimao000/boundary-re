#!/usr/bin/env python
"""Generate the batch of ProjectBoundary thunk-only getters (field reads / simple compares).

Reads getter_plan.tsv; selects:
  A) pure field reads whose sdk_schema prop + PBGenerated field + method mapping are all clean;
  B) the one already-declared getter (PBPlayerState::GetCampID, declared by bp-a);
  C) two name-heuristic fields (APBCharacter Mesh1P/Mesh3P, PBGenerated fields exist, schema missing);
  D) simple single-field compares (hard-coded from disasm, 8 entries).
Outputs:
  RE/out/native_work/getter_batch.tsv       (rva, prog_cls, method, ret, field, expr, decl, kind)
  RE/out/native_work/getter_decls.txt       (per-class declaration snippets; for bp-a's PBGenerated.h)
  RE/out/native_work/PBRecompNativeGettersBatch.cpp (generated; copy to repo source when PBGenerated decls are in)
"""
import os, sys, re, json, collections
sys.path.insert(0, os.path.dirname(__file__))
import classify_getters as cg

from _paths import out_dir, work_dir, repo_root, src_dir
OUT = out_dir()
WORK = work_dir()
REPO = repo_root()
SRC = src_dir()

# read_type compatibility: what read kind a field C++ type can serve as a direct `return Field;`
def type_kind(t):
    t = t.strip()
    if t in ("float", "double"):
        return t
    if t in ("bool",):
        return "bool"
    if re.search(r"\b(int32|int16|int8|uint32|uint16|uint8|int64|uint64)\b", t) and "*" not in t and "<" not in t:
        return "int"
    if "*" in t:
        return "qword"
    if t.startswith("FName") or t.startswith("TWeakObjectPtr") or t.startswith("TObjectPtr") or t.startswith("TSoftObjectPtr") or t.startswith("TSubclassOf") or t.startswith("FText") or t.startswith("FString"):
        return "qword" if t.startswith("FName") or t.startswith("TWeakObjectPtr") or t.startswith("TObjectPtr") or t.startswith("TSoftObjectPtr") or t.startswith("TSubclassOf") else "struct"
    return "struct"  # FVector/FVector2D/structs/enums/arrays

def field_expr(r, pc, field, ftype, method, read_type):
    """return (ret_type, expr) or None if incompatible"""
    # bool-ish methods: Is*/Has*/Can* or GetIs*/GetHas* -> bool
    boolish = re.match(r"^(Is|Has|Can)[A-Z]", method) or re.match(r"^Get(Is|Has|Can)[A-Z]", method)
    if boolish:
        if ftype == "bool":
            return "bool", "return %s;" % field
        return "bool", "return (int32)%s != 0;" % field
    if read_type == "float" and ftype in ("float", "double"):
        return ftype, "return %s;" % field
    if read_type in ("uint8", "int8") and (ftype in ("bool", "uint8", "int8") or re.match(r"^E\w+$", ftype) or "enum" in ftype.lower()):
        return ftype, "return %s;" % field
    if read_type in ("int32", "uint16", "int16") and (ftype in ("int32", "int16", "uint16", "uint8", "float", "double")
                                                       or re.match(r"^E\w+$", ftype)):
        return ftype, "return %s;" % field
    if read_type == "qword":
        if "*" in ftype or ftype.startswith("TWeakObjectPtr") or ftype.startswith("TObjectPtr") or ftype.startswith("TSoftObjectPtr") or ftype.startswith("TSubclassOf") or ftype.startswith("FName"):
            return ftype, "return %s;" % field
    return None


def main():
    plan = [l.rstrip("\n").split("\t") for l in open(os.path.join(WORK, "getter_plan.tsv"), encoding="utf-8")][1:]
    cm = cg.parse_pbgenerated()
    batch = []
    skipped = []
    # FName-collision rows: thunk-only symbols row attributes a body to Method X although the body reads a
    # different component pointer field; the true bodies of these methods live elsewhere (e.g. DNC's
    # GetAirPressure = 0x17D6FF0 reads DNC+0x144). They are NOT method==field getters -> excluded here.
    COLLISION = {
        "0x17BA660",  # APBCarriedObject::GetCurrentActorStatus -> CarriedComponent*
        "0x17BA370",  # APBCharacter::GetAirPressure -> DamageNormalComponent*
        "0x17BA3B0",  # APBCharacter::GetAirPressurePercentage -> DamageNormalComponent*
        "0x17BA6C0",  # APBCharacter::GetCurrentEMPTolerance -> DamageEMPComponent*
        "0x17BA750",  # APBCharacter::GetCurrentStunEndurace -> DamageStunComponent*
        "0x17BA790",  # APBCharacter::GetCurrentStunEnduracePercentage -> DamageStunComponent*
        "0x17BACA0",  # APBCharacter::GetIsStunned -> DamageStunComponent*
        "0x17BADA0",  # APBCharacter::GetMedic -> Savior*
        "0x17BAD00",  # APBCharacter::GetMaxAirPressure -> DamageNormalComponent*
        "0x17BB6F0",  # APBCharacter::IsEMPEffectState -> DamageEMPComponent*
        "0x17BB8F0",  # APBCharacter::IsInEMPStaggerEffect -> DamageEMPComponent*
    }
    for r in plan:
        d = dict(zip(["rva", "name", "prefix", "method", "schema_cls", "prog_cls", "kind", "off", "read_type", "field", "field_type", "schema_ok", "pbfield_ok", "method_exists", "n_ins"], r))
        if d["kind"] != "field":
            continue
        if d["rva"] in COLLISION:
            skipped.append((d["rva"], d["name"], "FName-collision: method name != read field"))
            continue
        if d["method_exists"] == "1":
            continue
        if not (d["schema_ok"] == "1" and d["pbfield_ok"] == "1"):
            continue
        pc = d["prog_cls"]
        ftype = cm[pc]["fields"].get(d["field"])
        if ftype is None:
            skipped.append((d["rva"], d["name"], "no pb field"))
            continue
        got = field_expr(r, pc, d["field"], ftype, d["method"], d["read_type"])
        if not got:
            skipped.append((d["rva"], d["name"], "type mismatch %s vs %s (%s)" % (d["read_type"], ftype, d["field"])))
            continue
        ret, expr = got
        batch.append({"rva": d["rva"], "pc": pc, "method": d["method"], "ret": ret, "field": d["field"],
                      "expr": expr, "read": d["read_type"], "ftype": ftype, "kind": "field", "note": "native thunk-only body %s" % d["rva"]})

    # --- special cases ---
    def add(rva, pc, method, ret, field, expr, kind, note):
        batch.append({"rva": rva, "pc": pc, "method": method, "ret": ret, "field": field, "expr": expr,
                      "read": "", "ftype": field, "kind": kind, "note": note})

    # B) APBPlayerState::GetCampID is already declared+implemented by bp-a -> not in this batch (avoid dup).
    # C) name-heuristic fields (schema missing; PBGenerated has the field; method==field name)
    add("0x18876E0", "APBWeapon", "GetMesh1P", cm["APBWeapon"]["fields"].get("Mesh1P", "UObject*"), "Mesh1P", "return Mesh1P;", "heuristic",
        "native thunk-only 0x18876E0: reads [this+0x2B8] -> PBGenerated Mesh1P")
    add("0x1887700", "APBWeapon", "GetMesh3P", cm["APBWeapon"]["fields"].get("Mesh3P", "UObject*"), "Mesh3P", "return Mesh3P;", "heuristic",
        "native thunk-only 0x1887700: reads [this+0x2B0] -> PBGenerated Mesh3P")
    # D) simple compares (hard-coded from capstone, see ninfo --dis <rva>)
    adds = [
        ("0x17A3200", "UPBArmorManagerComponent", "IsNormal", "bool", "CurrentState", "return (int32)CurrentState == 0;", "compare", "cmp byte[rcx+0x238],0; sete al"),
        ("0x17ACFF0", "UPBCapFlagWidget", "IsInFlagBase", "bool", "OverlapFlagBase", "return OverlapFlagBase != nullptr;", "compare", "cmp qword[rcx+0x268],0; setne al"),
        ("0x17BB600", "APBCharacter", "IsCaught", "bool", "SurfaceCatchingStatus", "return (int32)SurfaceCatchingStatus == 2;", "compare", "cmp byte[rcx+0x1240],2; sete al"),
        ("0x17BBB20", "APBCharacter", "IsSnapping", "bool", "SurfaceCatchingStatus", "return (int32)SurfaceCatchingStatus == 1;", "compare", "cmp byte[rcx+0x1240],1; sete al"),
        ("0x17F59A0", "UPBFlippingBook", "IsFirstPage", "bool", "ActivePage", "return ActivePage <= 1;", "compare", "cmp dword[rcx+0x154],1; setle al"),
        ("0x1819420", "APBLauncher", "IsDeploying", "bool", "CurrentState", "return (int32)CurrentState == 1;", "compare", "cmp byte[rcx+0x2c1],1; sete al"),
        ("0x1819480", "APBLauncher", "IsStandby", "bool", "CurrentState", "return (int32)CurrentState == 0;", "compare", "cmp byte[rcx+0x2c1],0; sete al"),
        ("0x18194B0", "APBLauncher", "IsUndeploying", "bool", "CurrentState", "return (int32)CurrentState == 2;", "compare", "cmp byte[rcx+0x2c1],2; sete al"),
    ]
    for rva, pc, m, ret, field, expr, kind, note in adds:
        # verify field exists
        if field not in cm[pc]["fields"]:
            skipped.append((rva, pc + "::" + m, "field missing " + field))
            continue
        add(rva, pc, m, ret, field, expr, kind, "native " + note)

    # uniqueness
    seen = set()
    uniq = []
    for b in batch:
        k = (b["pc"], b["method"])
        if k in seen:
            skipped.append((b["rva"], b["pc"] + "::" + b["method"], "duplicate method"))
            continue
        seen.add(k)
        uniq.append(b)
    batch = uniq
    # sort by class/method
    batch.sort(key=lambda b: (b["pc"], b["method"]))
    cols = ["rva", "pc", "method", "ret", "field", "expr", "read", "ftype", "kind", "note"]
    with open(os.path.join(WORK, "getter_batch.tsv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\t".join(cols) + "\n")
        for b in batch:
            f.write("\t".join(str(b[c]) for c in cols) + "\n")

    # declarations by class
    bycls = collections.defaultdict(list)
    for b in batch:
        bycls[b["pc"]].append(b)
    with open(os.path.join(WORK, "getter_decls.txt"), "w", encoding="utf-8", newline="\n") as f:
        for pc in sorted(bycls):
            f.write("== %s (%d)\n" % (pc, len(bycls[pc])))
            for b in bycls[pc]:
                const = "" if b["kind"] == "declared-const" else ""
                f.write("\t%s %s()%s;\n" % (b["ret"], b["method"], " const" if b["kind"] == "declared-const" else ""))

    # generated cpp
    L = []
    A = L.append
    A("// PBRecompNativeGettersBatch.cpp -- generated by RE/out/native_work/gen_getter_batch.py (task-11 round32).")
    A("//")
    A("// ProjectBoundary native thunk-only getters. The shipping UFUNCTION exec thunks ARE the native bodies")
    A("// (MethodName() is inlined in the exec thunk: FFrame param advance -> field read -> store to return slot).")
    A("// Each entry below is a direct field read / single-field compare at the stated native RVA; field names")
    A("// come from sdk_schema.json + PBGenerated.h (the port layout is not native-offset compatible, so the")
    A("// named field is used, never a raw offset). Evidence addresses are in native-round32 smoke records.")
    A("// Declarations live in PBGenerated.h (task-11 block inside each class; inserted with bp-a's agreement).")
    A("#include \"CoreMinimal.h\"")
    A("#include \"PBGenerated.h\"")
    A("")
    A("int32 GPBRecompNativeGettersBatchCalls = 0;")
    A("")
    for pc in sorted(bycls):
        A("// ---- %s (%d getters) ----" % (pc, len(bycls[pc])))
        for b in bycls[pc]:
            sig = "%s %s::%s()%s" % (b["ret"], pc, b["method"], " const" if b["kind"] == "declared-const" else "")
            A("%s" % sig)
            A("{")
            A("\t// %s" % b["note"])
            if b["kind"] == "declared-const":
                A("\treturn %s;" % b["field"])
            else:
                A("\t%s" % b["expr"])
            A("}")
            A("")
    with open(os.path.join(WORK, "PBRecompNativeGettersBatch.cpp"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(L) + "\n")

    print("batch", len(batch), "by kind", collections.Counter(b["kind"] for b in batch))
    print("classes", len(bycls))
    print("skipped", len(skipped))
    for s in skipped[:20]:
        print("  skip", s)
    print("sample decls:")
    print("\n".join(open(os.path.join(WORK, "getter_decls.txt"), encoding="utf-8").read().splitlines()[:12]))


if __name__ == "__main__":
    main()
