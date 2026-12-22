# -*- coding: utf-8 -*-
p = r"C:\Users\33735\Desktop\Daily\boundary-re\tools\bp\transcribe_batch.py"
s = open(p, encoding="utf-8").read()
s = s.replace("def translate_stmts(stmts, ctx, decls=None):", "def translate_stmts(stmts, ctx, fname, decls=None):")
s = s.replace('is_member = (o and o != "__fn__") and (not is_temp_name(lhs)) and (not lhs.startswith("K2Node_"))',
              'is_member = (o and o != fname) and (not is_temp_name(lhs)) and (not lhs.startswith("K2Node_"))')
s = s.replace('if recv in ctx.instance or (o and o != "__fn__" and not o.startswith("ExecuteUbergraph")):',
              'if recv in ctx.instance or (o and o != fname and not o.startswith("ExecuteUbergraph")):')
s = s.replace('out.extend(translate_stmts([(c, op["raw"])], ctx, decls))',
              'out.extend(translate_stmts([(c, op["raw"])], ctx, funcname, decls))')
s = s.replace('methods.append(MethodSpec(ug_name, "void", [], lines, False, None))',
              'methods.append(MethodSpec(ug_name, "void", [("EntryPoint", "int32")], lines, False, None))')
open(p, "w", encoding="utf-8").write(s)
import ast
ast.parse(s)
print("patched ok")
