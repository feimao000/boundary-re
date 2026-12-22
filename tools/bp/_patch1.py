# -*- coding: utf-8 -*-
import re
p = r"C:\Users\33735\Desktop\Daily\boundary-re\tools\bp\transcribe_batch.py"
s = open(p, encoding="utf-8").read()
new_tr = open(r"C:\Users\33735\Desktop\Daily\boundary-re\tools\bp\_new_translate.txt", encoding="utf-8").read()
i = s.index("def translate_body(")
j = s.index("def is_temp_name(")
s = s[:i] + new_tr + s[j:]

# Ctx: add instance / rename
s = s.replace("        self.member_kind = {}            # ident -> recv kind (text/widget/image/...)\n",
              "        self.member_kind = {}            # ident -> recv kind (text/widget/image/...)\n"
              "        self.instance = set()            # instance-variable names seen\n"
              "        self.rename = {}                 # per-function param renames (collision with members)\n")

# translate_expr identifier: apply rename
old = """    # plain identifier
    if re.fullmatch(r"[A-Za-z_]\\w*", e):
        if want:
            ctx.need(e, want)
        # enum int-like literal names (e.g. Visible) are not used here
        return e
"""
new = """    # plain identifier
    if re.fullmatch(r"[A-Za-z_]\\w*", e):
        nm = ctx.rename.get(e, e)
        if want:
            ctx.need(nm, want)
        return nm
"""
assert old in s
s = s.replace(old, new)

# plan_class: prepass instance + per-func param_set & rename
old = """    ctx = Ctx(base, [row.get("parent", "")])
    methods = []
    for fname in sorted(scripts):
        if fname == ug_name or fname.startswith("DelegateSignature") or fname.endswith("__DelegateSignature"):
            continue
        raw = scripts[fname]
        convs = [k2.cpp.conv_stmt(s) for _, s in raw]
        body_stmts = []
        is_wrapper = False
        for (off, r), c in zip(raw, convs):
            c = c.strip()
            if c in ("return;", "; // nothing", "/* ENDOFSCRIPT */", ""):
                continue
            m = re.fullmatch(r"ExecuteUbergraph_%s\\((\\d+)\\);" % re.escape(base), c)
            if m:
                is_wrapper = True
                continue
            body_stmts.append((c, r))
        if is_wrapper:
            if ug is None:
                raise Skip("no-ubergraph")
            # wrapper: [persistent event-arg stores] + straight ubergraph body
            body_stmts = body_stmts + list(ug_body)

        ctx.ret = None
        ctx.ret_var = None
        before = dict(ctx.req)
        body_out = translate_body(None, fname, body_stmts, ctx)
        ret = ctx.ret or "void"
        params = collect_params(body_stmts, ctx, fname, before)

        cpp_name = fname
        override = False
        super_call = None
        if fname in EVENT_OVERRIDES:
            cpp_name, super_call = EVENT_OVERRIDES[fname]
            override = True
        spec = MethodSpec(cpp_name, ret, params, body_out, override, super_call)
        methods.append(spec)
"""
new = """    ctx = Ctx(base, [row.get("parent", "")])
    # prepass: instance-variable names (owner is a class / ancestor, not a function local)
    for fname in scripts:
        for _, r in scripts[fname]:
            for ident, (o, kd) in owners_of(r).items():
                if o and o != fname and not o.startswith("ExecuteUbergraph") and not o.startswith("K2Node"):
                    ctx.instance.add(ident)

    methods = []
    for fname in sorted(scripts):
        if fname == ug_name or fname.startswith("DelegateSignature") or fname.endswith("__DelegateSignature"):
            continue
        raw = scripts[fname]
        convs = [k2.cpp.conv_stmt(s) for _, s in raw]
        body_stmts = []
        is_wrapper = False
        for (off, r), c in zip(raw, convs):
            c = c.strip()
            if c in ("return;", "; // nothing", "/* ENDOFSCRIPT */", ""):
                continue
            m = re.fullmatch(r"ExecuteUbergraph_%s\\((\\d+)\\);" % re.escape(base), c)
            if m:
                is_wrapper = True
                continue
            body_stmts.append((c, r))
        if is_wrapper:
            if ug is None:
                raise Skip("no-ubergraph")
            # wrapper: [persistent event-arg stores] + straight ubergraph body
            body_stmts = body_stmts + list(ug_body)

        param_set = prescan_params(body_stmts, fname)
        rename = {}
        for pn in param_set:
            if pn in ctx.instance or (pn in ctx.req):
                rename[pn] = pn + "_Arg"
        ctx.rename = rename

        ctx.ret = None
        ctx.ret_var = None
        body_out = translate_body(None, fname, body_stmts, ctx, param_set)
        ret = ctx.ret or "void"
        params = collect_params(body_stmts, ctx, fname, param_set, rename)

        cpp_name = fname
        override = False
        super_call = None
        if fname in EVENT_OVERRIDES:
            cpp_name, super_call = EVENT_OVERRIDES[fname]
            override = True
        spec = MethodSpec(cpp_name, ret, params, body_out, override, super_call)
        methods.append(spec)
"""
assert old in s, "plan block not found"
s = s.replace(old, new)

# members block: use ctx.instance
old = """    # ---- members: instance vars referenced but not params/locals
    params_all = set()
    for m in methods:
        for p in m.params:
            params_all.add(p[0])
    members = {}
    for name, t in ctx.req.items():
        if name in params_all:
            continue
        if name.startswith("K2Node_") or name.startswith("CallFunc_") or name.startswith("Temp_"):
            # persistent frame vars needed by PreConstruct etc: declare as member too
            pass
        # inherited from parent chain in PBGenerated?
        if inherited_member(pbgen_fields, parent_cpp, name):
            continue
        members[name] = t
    return dict(members=members, methods=methods, includes=set(ctx.includes), ret_any=ctx.ret)
"""
new = """    # ---- members: instance vars referenced (not params/locals, not inherited from PBGenerated)
    members = {}
    for name in sorted(ctx.instance):
        t = ctx.req.get(name)
        if t is None:
            raise Skip("member-type:%s" % name)
        if inherited_member(pbgen_fields, parent_cpp, name):
            continue
        members[name] = t
    return dict(members=members, methods=methods, includes=set(ctx.includes), ret_any=ctx.ret)
"""
assert old in s, "members block not found"
s = s.replace(old, new)

open(p, "w", encoding="utf-8").write(s)
print("patched", len(s))
