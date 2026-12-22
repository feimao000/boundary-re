# -*- coding: utf-8 -*-
p = r"C:\Users\33735\Desktop\Daily\boundary-re\tools\bp\transcribe_batch.py"
s = open(p, encoding="utf-8").read()
new = open(r"C:\Users\33735\Desktop\Daily\boundary-re\tools\bp\_new_plan.txt", encoding="utf-8").read()

i = s.index("def translate_body(")
j = s.index("def is_temp_name(n):")
partA_end = new.index("def plan_class(")
partA = new[:partA_end]
partB = new[partA_end:]

s = s[:i] + partA + s[j:]

i = s.index("class MethodSpec:")
j = s.index("def inherited_member(")
ms = '''class MethodSpec:
    def __init__(self, name, ret, params, body, override=False, super_call=None):
        self.name = name; self.ret = ret; self.params = params; self.body = body
        self.override = override; self.super_call = super_call


'''
s = s[:i] + ms + partB + s[j:]
open(p, "w", encoding="utf-8").write(s)
import ast
ast.parse(s)
print("patched ok", len(s))
