# -*- coding: utf-8 -*-
"""bp-b (task-10, round 39): draft-decoded simple-class batch transcriber.

Turns decoded K2 statement drafts of full-only UI classes (BPG classes under Content/UI that are not
in the unpack_ui5 subset) into compilable C++ UCLASS stubs + implementations, using a strict set of
statement templates. Anything that does not match a template is reported as a skip (never guessed).

Pipeline
--------
  decode (uasset+uexp export scan, same as decode_full2.py)
    -> raw statements (k2mem.analyze) with owner annotations
    -> conv statements (k2cpp.conv_stmt)
    -> template matching (statement-level whitelist)
    -> member / parameter / return type inference from usage + owner annotations
    -> C++ emit (header + cpp) + report (transcribe_report.tsv / transcribe_skips.tsv)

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
import json
import argparse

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
# method name -> spec: recv kind, arg cpp types, include
METHODS = {
    "SetText": dict(recv="text", args=["FText"], inc="Components/TextBlock.h"),
    "SetVisibility": dict(recv="widget", args=["ESlateVisibility"], inc="Components/Widget.h"),
    "SetRenderOpacity": dict(recv="widget", args=["float"], inc="Components/Widget.h"),
    "SetPercent": dict(recv="percent", args=["float"], inc="Components/ProgressBar.h"),
    "SetBrushFromSoftTexture": dict(recv="image", args=["TSoftObjectPtr<UTexture2D>", "bool"], inc="Components/Image.h"),
    "SetBrushFromTexture": dict(recv="image", args=["UTexture2D*", "bool"], inc="Components/Image.h"),
    "SetBrushFromSoftMaterial": dict(recv="image", args=["TSoftObjectPtr<UMaterialInterface>"], inc="Components/Image.h"),
    "SetBrush": dict(recv="image", args=["FSlateBrush"], inc="Components/Image.h"),
    "UpdateText": dict(recv="stdtext", args=["FText", "bool"], inc="PBRecompUMGSTDText.h"),
}
# recv kind -> cpp member type
RECV_TYPE = {"text": "UTextBlock*", "widget": "UWidget*", "percent": "UProgressBar*",
             "image": "UImage*", "stdtext": "UUMG_STD_Text_C*"}

# conv expr funcs: name -> (cpp template, arg cpp types, include)
EXPR_FUNCS = {
    "Conv_StringToText": ("UKismetTextLibrary::Conv_StringToText", ["FString"], "Kismet/KismetTextLibrary.h"),
    "Conv_IntToText": ("UKismetTextLibrary::Conv_IntToText", ["int32", "bool", "bool", "int32", "int32"], "Kismet/KismetTextLibrary.h"),
    "Conv_ObjectToText": ("UKismetTextLibrary::Conv_ObjectToText", ["UObject*"], "Kismet/KismetTextLibrary.h"),
    "Conv_TextToString": ("UKismetTextLibrary::Conv_TextToString", ["FText"], "Kismet/KismetTextLibrary.h"),
    "TextToUpper": ("UKismetTextLibrary::TextToUpper", ["FText"], "Kismet/KismetTextLibrary.h"),
    "TextToLower": ("UKismetTextLibrary::TextToLower", ["FText"], "Kismet/KismetTextLibrary.h"),
    "Conv_IntToString": ("UKismetStringLibrary::Conv_IntToString", ["int32"], "Kismet/KismetStringLibrary.h"),
    "Conv_FloatToString": ("UKismetStringLibrary::Conv_FloatToString", ["float"], "Kismet/KismetStringLibrary.h"),
    "Concat_StrStr": ("UKismetStringLibrary::Concat_StrStr", ["FString", "FString"], "Kismet/KismetStringLibrary.h"),
}

SLATE_VIS = {0: "ESlateVisibility::Visible", 1: "ESlateVisibility::Collapsed", 2: "ESlateVisibility::Hidden",
             3: "ESlateVisibility::HitTestInvisible", 4: "ESlateVisibility::SelfHitTestInvisible"}

EVENT_OVERRIDES = {"PreConstruct": ("NativePreConstruct", "Super::NativePreConstruct();"),
                   "Construct": ("NativeConstruct", "Super::NativeConstruct();")}

# names that are not parameters/locals we need to deal with
TEMP_PREFIXES = ("CallFunc_", "K2Node_", "Temp_", "CallFunc_Array_", "K2Node_Select", "CallFunc_Conv_")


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
        self.includes = set()
        self.ret = None                  # return type
        self.ret_var = None

    def need(self, name, cpptype):
        if name in self.req and self.req[name] != cpptype:
            old = self.req[name]
            # a pointer requirement is satisfied by any pointer type (e.g. UTextBlock* -> UObject*)
            if cpptype == "UObject*" and old.endswith("*"):
                return
            if old == "UObject*" and cpptype.endswith("*"):
                self.req[name] = cpptype
                return
            raise Skip("type-conflict:%s %s vs %s" % (name, old, cpptype))
        self.req[name] = cpptype


# =============================================================================================
# translation
# =============================================================================================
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

    # call: Name(args)
    m = re.fullmatch(r"([A-Za-z_]\w*)\((.*)\)", e)
    if m and m.group(1) in EXPR_FUNCS:
        tpl, atypes, inc = EXPR_FUNCS[m.group(1)]
        args = split_args(m.group(2))
        if len(args) != len(atypes):
            raise Skip("expr-argc:%s(%d!=%d)" % (m.group(1), len(args), len(atypes)))
        cppargs = []
        for a, t in zip(args, atypes):
            cppargs.append(translate_expr(a, t, ctx))
        ctx.includes.add(inc)
        return "%s(%s)" % (tpl, ", ".join(cppargs))

    # plain identifier
    if re.fullmatch(r"[A-Za-z_]\w*", e):
        nm = ctx.rename.get(e, e)
        if want:
            ctx.need(nm, want)
        return nm

    # member.field (struct field read) - pass through, type unknown
    if re.fullmatch(r"[A-Za-z_]\w*\.[A-Za-z_]\w*", e):
        return e

    raise Skip("expr:%s" % e[:60])


def translate_stmts(stmts, ctx, fname, decls=None):
    """Translate simple (non-control) statements: list of (conv, raw). -> cpp lines.
    decls: if a list is given, temporal locals are appended as (ctype, name) for hoisting (goto-safe)."""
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

        # ---- assignment:  X = expr;
        m = re.fullmatch(r"([A-Za-z_]\w*) = (.+);", c)
        if m:
            lhs, rhs = m.group(1), m.group(2)
            o, kd = ow.get(lhs, ("", ""))
            is_member = (o and o != fname) and (not is_temp_name(lhs)) and (not lhs.startswith("K2Node_"))

            # BP persistent event-arg locals: K2Node_Event_X = Param
            if lhs.startswith("K2Node_Event_"):
                if rhs == "IsDesignTime":
                    ctx.need(lhs, "bool")
                    ctx.instance.add(lhs)
                    lines.append("\t%s = IsDesignTime();" % lhs)
                else:
                    raise Skip("event-arg-wrapper:%s" % rhs)
                continue
            if lhs.startswith("K2Node_"):
                raise Skip("k2node-assign:%s" % lhs)

            # assignment to a non-temp local that is not a parameter -> return value
            if (not is_member) and (not is_temp_name(lhs)) and (lhs not in ctx.rename):
                val = translate_expr(rhs, None, ctx, raw)
                if ctx.ret is None:
                    ctx.ret = infer_expr_type(rhs, ctx, raw) or "FText"
                ctx.ret_var = lhs
                if decls is not None:
                    if not any(n == lhs for _, n in decls):
                        decls.append((ctx.ret, lhs))
                    lines.append("\t%s = %s;" % (lhs, val))
                else:
                    lines.append("\treturn %s;" % val)
                continue

            if not is_member:
                val = translate_expr(rhs, None, ctx, raw)
                t = infer_expr_type(rhs, ctx, raw)
                if decls is not None:
                    if t is None:
                        raise Skip("local-type:%s" % lhs)
                    if not any(n == lhs for _, n in decls):
                        decls.append((t, lhs))
                    lines.append("\t%s = %s;" % (lhs, val))
                elif t:
                    ctx.req[lhs] = t
                    lines.append("\t%s %s = %s;" % (t, lhs, val))
                else:
                    lines.append("\tauto %s = %s;" % (lhs, val))
                continue

            # member assignment
            want = ctx.req.get(lhs) or infer_literal_type(rhs)
            val = translate_expr(rhs, want, ctx, raw)
            if lhs not in ctx.req:
                t = infer_expr_type(rhs, ctx, raw)
                if t:
                    ctx.need(lhs, t)
            ctx.instance.add(lhs)
            lines.append("\t%s = %s;" % (lhs, val))
            continue

        # ---- member call:  Recv-><nopath>->Method(args);
        m = re.fullmatch(r"([A-Za-z_]\w*)-><nopath>->(\w+)\((.*)\);", c)
        if m:
            recv, meth, argstr = m.group(1), m.group(2), m.group(3)
            if meth not in METHODS:
                raise Skip("method:%s" % meth)
            spec = METHODS[meth]
            owr = ow.get(recv, ("", ""))
            o = owr[0]
            if recv in ctx.instance or (o and o != fname and not o.startswith("ExecuteUbergraph")):
                ctx.need(recv, RECV_TYPE[spec["recv"]])
                ctx.instance.add(recv)
            else:
                raise Skip("recv:%s(%s)" % (recv, o or "?"))
            args = split_args(argstr)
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
                    cppargs.append(translate_expr(a, at, ctx))
            ctx.includes.add(spec["inc"])
            lines.append("\t%s->%s(%s);" % (recv, meth, ", ".join(cppargs)))
            continue

        raise Skip("stmt:%s" % c[:70])
    return lines


def translate_cond(cond, ctx):
    """condition conv text -> cpp bool expression (identifiers / simple literals only)."""
    c = cond.strip()
    if c in ("true", "false"):
        return c
    if re.fullmatch(r"[A-Za-z_]\w*", c):
        nm = ctx.rename.get(c, c)
        t = ctx.req.get(nm)
        if t not in ("bool", None):
            raise Skip("cond-type:%s=%s" % (c, t))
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
        # find insertion point: first op with off >= t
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

    decls = []
    out = []
    if is_ug and entries:
        cases = " ".join("case %d: goto L_%d;" % (e, e) for e in sorted(entries))
        out.append("\tswitch (EntryPoint) { %s default: return; }" % cases)
    # translate statements in order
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

    header = ["\tint32 __flow[64];", "\tint32 __sp = 0;"]
    for t, n in decls:
        header.append("\t%s %s;" % (t, n))
    lines = header + out

    ret = ctx.ret or "void"
    # params: from param_set + rename (rename created by caller)
    params = collect_params(stmts, ctx, funcname, param_set)
    return lines, ret, params


def _pop_code(targets):
    if not targets:
        raise Skip("pop-without-push")
    cases = " ".join("case %d: goto L_%d;" % (t, t) for t in sorted(targets))
    return "\t{ const int32 __t = __flow[--__sp]; switch (__t) { %s } }" % cases


def prescan_params(stmts, funcname):
    """names owned by funcname that are not temps and never assigned -> BP parameters"""
    owner_names = {}
    assigned = set()
    for off, conv, raw in stmts:
        if raw:
            for ident, o, kd in all_owners(raw):
                if o == funcname:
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
        t = ctx.req.get(nm) or ctx.req.get(ident)
        if not t:
            raise Skip("param-type:%s" % ident)
        if (nm, t) not in params:
            params.append((nm, t))
    for ident in param_set:
        nm = ctx.rename.get(ident, ident)
        if not any(p[0] == nm for p in params):
            t = ctx.req.get(nm) or ctx.req.get(ident)
            if not t:
                raise Skip("param-type:%s" % ident)
            params.append((nm, t))
    return params


def is_temp_name(n):
    return any(n.startswith(p) for p in TEMP_PREFIXES) or n in ("ReturnValue", "EntryPoint")


def infer_literal_type(expr):
    e = expr.strip()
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
    m = re.fullmatch(r"([A-Za-z_]\w*)\((.*)\)", e)
    if m and m.group(1) in EXPR_FUNCS:
        name = m.group(1)
        if name.startswith("Conv_") and name.endswith("ToText"):
            return "FText"
        if name.startswith("Conv_") and name.endswith("ToString"):
            return "FString"
        if name in ("TextToUpper", "TextToLower"):
            return "FText"
        if name == "Concat_StrStr":
            return "FString"
    m = re.fullmatch(r"FName\(.*\)", e)
    if m:
        return "FName"
    if re.fullmatch(r"[A-Za-z_]\w*", e):
        ow = owners_of(raw or "")
        # look up requirement recorded elsewhere; else None (caller may still infer)
        return ctx.req.get(e)
    if re.fullmatch(r"[A-Za-z_]\w*\.[A-Za-z_]\w*", e):
        return None
    return None


# =============================================================================================
# planner
# =============================================================================================
class MethodSpec:
    def __init__(self, name, ret, params, body, override=False, super_call=None):
        self.name = name; self.ret = ret; self.params = params; self.body = body
        self.override = override; self.super_call = super_call


def plan_class(cls, row, scripts, k2, pbgen_fields, parent_cpp):
    """-> dict(members, methods, includes, ret_any); raises Skip"""
    base = cls[:-2]
    ug_name = "ExecuteUbergraph_" + base

    def conv_stmts(fname):
        out = []
        for off, r in scripts[fname]:
            c = k2.cpp.conv_stmt(r)
            out.append((off, c, r))
        return out

    # prepass: instance-variable names (owner is a class / ancestor, not a function local)
    ctx = Ctx(base, [row.get("parent", "")])
    for fname in scripts:
        for _, r in scripts[fname]:
            for ident, (o, kd) in owners_of(r).items():
                if o and o != fname and not o.startswith("ExecuteUbergraph") and not o.startswith("K2Node"):
                    ctx.instance.add(ident)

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
    fn_names = [f for f in sorted(scripts)
                if f != ug_name and not f.startswith("DelegateSignature") and not f.endswith("__DelegateSignature")]
    for fname in fn_names:
        stmts = conv_stmts(fname)
        param_set = prescan_params(stmts, fname)
        rename = {}
        for pn in param_set:
            if pn in ctx.instance or (pn in ctx.req):
                rename[pn] = pn + "_Arg"
        ctx.rename = rename
        ctx.ret = None
        ctx.ret_var = None
        lines, ret, params = build_function(fname, stmts, ctx, param_set, is_ug=False)
        cpp_name = fname
        override = False
        super_call = None
        if fname in EVENT_OVERRIDES:
            cpp_name, super_call = EVENT_OVERRIDES[fname]
            override = True
        methods.append(MethodSpec(cpp_name, ret, params, lines, override, super_call))

    if ug_name in scripts:
        stmts = conv_stmts(ug_name)
        ctx.rename = {}
        ctx.ret = None
        ctx.ret_var = None
        lines, ret, params = build_function(ug_name, stmts, ctx, set(), is_ug=True, entries=entries)
        methods.append(MethodSpec(ug_name, "void", [("EntryPoint", "int32")], lines, False, None))

    members = {}
    for name in sorted(ctx.instance):
        t = ctx.req.get(name)
        if t is None:
            raise Skip("member-type:%s" % name)
        if inherited_member(pbgen_fields, parent_cpp, name):
            continue
        members[name] = t
    return dict(members=members, methods=methods, includes=set(ctx.includes), ret_any=ctx.ret)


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
class Emitter:
    def __init__(self, emit_dir):
        self.emit_dir = emit_dir

    def header_class(self, cls, parent_cpp, members, methods):
        base = cls[:-2]
        cpp = "U" + cls
        L = ["// bp-b (task-10, round 39): auto-generated by tools/bp/transcribe_batch.py from K2 drafts.",
             "// class: %s   base: %s" % (cls, parent_cpp),
             "UCLASS()",
             "class %s : public %s" % (cpp, parent_cpp),
             "{",
             "\tGENERATED_BODY()",
             "",
             "public:"]
        for n, t in members.items():
            L.append("\tUPROPERTY(EditAnywhere, BlueprintReadWrite)")
            L.append("\t%s %s = nullptr;" % (t, n) if t.endswith("*") else "\t%s %s;" % (t, n))
        for m in methods:
            sig = "%s %s(%s)" % (m.ret, m.name, ", ".join("%s %s" % (t, nm) for nm, t in m.params))
            if m.override:
                L.append("\tvirtual %s override;" % sig)
            else:
                L.append("\t%s;" % sig)
        L.append("};")
        L.append("")
        return "\n".join(L)

    def cpp_class(self, cls, members, methods):
        cpp = "U" + cls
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


# =============================================================================================
# main driver
# =============================================================================================
def load_pbgen_fields():
    p = os.path.join(DEFAULT_EMIT, "PBGenerated.h")
    text = open(p, encoding="utf-8").read()
    d = {}
    for m in re.finditer(r"class\s+(\w+)\s*:\s*public\s+(\w+)\s*\n\{(.*?)\n\};", text, re.S):
        fs = {}
        for fm in re.finditer(r"UPROPERTY\([^)]*\)\s*\n\s*([\w<>\*:]+)\s+(\w+)\s*;", m.group(3)):
            fs[fm.group(2)] = fm.group(1).strip()
        d[m.group(1)] = (m.group(2), fs)
    return d


def resolve_parent(parent, pbgen_fields, known_cpp):
    cand = "U" + parent
    if cand in pbgen_fields or cand in known_cpp or cand in ("UUserWidget", "UCommonButtonBase"):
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
    pbgen_fields = load_pbgen_fields()
    known_cpp = set()
    for fn in os.listdir(args.emit):
        if fn.endswith(".h"):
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

    results = []   # list of dict(cls,parent,status,reason,members,methods,plan,parent_cpp)
    for cls in targets:
        row = rows.get(cls)
        rec = dict(cls=cls, parent=(row or {}).get("parent", ""), status="skip", reason="", members=0,
                   methods=0, plan=None, parent_cpp="")
        try:
            if row is None:
                raise Skip("not-in-index")
            if cls in SLOW_DECODE:
                raise Skip("decode-timeout-known")
            parent_cpp = resolve_parent(row["parent"], pbgen_fields, known_cpp)
            if parent_cpp is None:
                raise Skip("parent-unknown:%s" % row["parent"])
            asset = row["file"]
            if not os.path.exists(asset):
                raise Skip("asset-missing")
            scripts = decode_scripts(k2, asset)
            nf = int(row["nf"])
            if len(scripts) < nf:
                raise Skip("incomplete-drafts:%d/%d" % (len(scripts), nf))
            plan = plan_class(cls, row, scripts, k2, pbgen_fields, parent_cpp)
            rec.update(status="transcribed", parent_cpp=parent_cpp, plan=plan,
                       members=len(plan["members"]), methods=len(plan["methods"]))
            print("OK   %-44s %-26s methods=%d members=%d" % (cls, parent_cpp, len(plan["methods"]), len(plan["members"])), flush=True)
        except Skip as ex:
            rec["reason"] = str(ex)
            print("SKIP %-44s %s" % (cls, rec["reason"]), flush=True)
        except Exception as ex:
            rec["reason"] = "error:%r" % (ex,)
            print("ERR  %-44s %r" % (cls, ex), flush=True)
        results.append(rec)

    # ---- reports
    rep = os.path.join(out_dir, "transcribe_report.tsv")
    with open(rep, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t")
        w.writerow(["cls", "parent", "status", "reason", "members", "methods"])
        for rec in results:
            w.writerow([rec["cls"], rec["parent_cpp"] or rec["parent"], rec["status"], rec["reason"], rec["members"], rec["methods"]])
    sk = os.path.join(out_dir, "transcribe_skips.tsv")
    skips_only = getattr(args, "skips_only", False)
    with open(sk, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t")
        w.writerow(["cls", "parent", "reason"])
        for rec in results:
            if rec["status"] == "skip":
                w.writerow([rec["cls"], rec["parent"], rec["reason"]])
    n_tr = sum(1 for r in results if r["status"] == "transcribed")
    print("targets=%d transcribed=%d skip=%d  -> %s" % (len(results), n_tr, len(results) - n_tr, rep))

    good = [r for r in results if r["plan"] is not None]
    if args.dry or args.one:
        em = Emitter(args.emit)
        for rec in good:
            plan = rec["plan"]
            print("=" * 30, rec["cls"])
            print(em.header_class(rec["cls"], rec["parent_cpp"], plan["members"], plan["methods"]))
            print("\n".join('#include "%s"' % h for h in ["CoreMinimal.h", "PBGenerated.h"] + sorted(plan["includes"])))
            print(em.cpp_class(rec["cls"], plan["members"], plan["methods"]))
        return

    if not args.write or not good:
        return

    # ---- emit chunked header/cpp pairs
    em = Emitter(args.emit)
    CHUNK = 24
    stem = "PBUIRecompGenSimple"
    # remove previous chunks to keep the emitted set in sync
    for fn in os.listdir(args.emit):
        if re.fullmatch(re.escape(stem) + r"\d+\.(h|cpp)", fn):
            os.remove(os.path.join(args.emit, fn))
    chunks = [good[i:i + CHUNK] for i in range(0, len(good), CHUNK)]
    for ci, chunk in enumerate(chunks, 1):
        fname = "%s%d" % (stem, ci)
        incs = set()
        for rec in chunk:
            incs |= set(rec["plan"]["includes"])
        h = ["// bp-b (task-10, round 39): auto-generated by tools/bp/transcribe_batch.py - do not hand-edit.",
             "// chunk %d/%d: %d classes (see RE/out/bp-b_work/transcribe_out/transcribe_report.tsv)" % (ci, len(chunks), len(chunk)),
             "#pragma once", "", '#include "CoreMinimal.h"', '#include "PBGenerated.h"',
             '#include "%s.generated.h"' % fname, ""]
        for rec in chunk:
            h.append(em.header_class(rec["cls"], rec["parent_cpp"], rec["plan"]["members"], rec["plan"]["methods"]))
        c = ["// bp-b (task-10, round 39): auto-generated by tools/bp/transcribe_batch.py - do not hand-edit.",
             '#include "%s.h"' % fname]
        for inc in sorted(incs):
            c.append('#include "%s"' % inc)
        c.append("")
        for rec in chunk:
            c.append(em.cpp_class(rec["cls"], rec["plan"]["members"], rec["plan"]["methods"]))
        open(os.path.join(args.emit, fname + ".h"), "w", encoding="utf-8").write("\n".join(h) + "\n")
        open(os.path.join(args.emit, fname + ".cpp"), "w", encoding="utf-8").write("\n".join(c) + "\n")
        print("wrote %s.h/.cpp (%d classes)" % (fname, len(chunk)))
    # manifest
    man = os.path.join(out_dir, "emitted.tsv")
    with open(man, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t")
        w.writerow(["cls", "parent_cpp", "chunk", "members", "methods"])
        for ci, chunk in enumerate(chunks, 1):
            for rec in chunk:
                w.writerow([rec["cls"], rec["parent_cpp"], "%s%d" % (stem, ci), rec["members"], rec["methods"]])


if __name__ == "__main__":
    main()
