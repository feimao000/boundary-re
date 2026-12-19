#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""pb_structs.py -- 从 ue/Source/ProjectBoundary/PBGenerated.h 解析结构体字段表 (给 DataTable 值级导出当列名).

输出 <work>/manifests/pb_structs.json: {struct_name: {"parent": parent_name, "fields": [field names...]}}
(只做 DataTable row struct 的列名用; 字段类型不解析.)
"""
import json
import os
import re

import _paths

W = _paths.assets_work()
REPO = _paths.REPO_ROOT


def main():
    src = os.path.join(REPO, "ue", "Source", "ProjectBoundary", "PBGenerated.h")
    text = open(src, encoding="utf-8", errors="replace").read()
    out = {}
    for m in re.finditer(r"struct\s+(\w+)\s*:\s*public\s+(\w+)\s*\{", text):
        name, parent = m.group(1), m.group(2)
        i = m.end()
        depth = 1
        j = i
        while j < len(text) and depth > 0:
            if text[j] == "{":
                depth += 1
            elif text[j] == "}":
                depth -= 1
            j += 1
        body = text[i:j - 1]
        # 取顶层(非嵌套大括号内)的语句
        fields = []
        cur = []
        d = 0
        for ch in body:
            if ch == "{":
                d += 1
                if d == 1:
                    cur = []  # 丢弃嵌套块内容
                continue
            if ch == "}":
                d -= 1
                continue
            if d != 0:
                continue
            if ch != ";":
                cur.append(ch)
                continue
            stmt = "".join(cur).strip()
            cur = []
            # 去掉 UPROPERTY(...) / GENERATED_BODY() (括号可嵌套, 如 meta=(...))
            out_chars = []
            ii = 0
            while ii < len(stmt):
                if stmt.startswith("UPROPERTY", ii) or stmt.startswith("GENERATED_BODY", ii):
                    jj = stmt.find("(", ii)
                    if jj < 0:
                        break
                    depth = 0
                    kk = jj
                    while kk < len(stmt):
                        if stmt[kk] == "(":
                            depth += 1
                        elif stmt[kk] == ")":
                            depth -= 1
                            if depth == 0:
                                kk += 1
                                break
                        kk += 1
                    ii = kk
                    continue
                out_chars.append(stmt[ii])
                ii += 1
            stmt = "".join(out_chars).strip()
            stmt = re.sub(r"^(public|private|protected)\s*:\s*", "", stmt).strip()
            if not stmt or "(" in stmt:
                continue
            mm = re.search(r"(\w+)\s*(\[[^\]]*\])?\s*$", stmt)
            if mm:
                if mm.group(1) not in fields:
                    fields.append(mm.group(1))
        out[name] = {"parent": parent, "fields": fields}
    dst = os.path.join(W, "manifests", "pb_structs.json")
    json.dump(out, open(dst, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    print("pb_structs: %d structs, with fields: %d -> %s" % (
        len(out), sum(1 for v in out.values() if v["fields"]), dst))
    for k in ("PBBackgroundPictureRow", "FPBWeaponDefinitionRow"):
        print("  ", k, out.get(k))


if __name__ == "__main__":
    main()
