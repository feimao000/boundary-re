# -*- coding: utf-8 -*-
# ue_dump_datatables.py -- 在 UE4.27 (PBAssets) 里把 DataTable 的「值级」导出成 JSON.
#   DataTable/PBDataTable/CompositeDataTable (saved 的那些) → 每表:
#     rows = get_data_table_row_names(table)
#     columns = from PBGenerated.h struct fields (manifests/pb_structs.json; struct name 去掉 F 前缀匹配)
#     each column → DataTableFunctionLibrary.get_data_table_column_as_string(table, col)  (引擎自带字符串化)
#   输出 export/datatables/<rel>.json: {table,row_struct,columns:[...],rows:[{col:val,...},...]}
#   清单 manifests/datatables.tsv: game_path, cls, row_struct, n_rows, n_cols, json, status
#   断点续跑: 已存在 json 的跳过. 运行: PBASSETS_WORK=<assets_work>
import csv
import json
import os
import unreal

W = os.environ.get("PBASSETS_WORK", "C:/Users/33735/Desktop/Daily/RE/out/assets_work")
MAN = os.path.join(W, "manifests")
OUTDIR = os.path.join(W, "export", "datatables")
OUT_TSV = os.path.join(MAN, "datatables.tsv")
STRUCTS = json.load(open(os.path.join(MAN, "pb_structs.json"), encoding="utf-8"))
KINDS = ("DataTable", "PBDataTable", "CompositeDataTable")


def fields_of(name):
    for k in (name, "F" + name):
        if k in STRUCTS:
            out = []
            cur = k
            seen = set()
            chain = []
            while cur and cur in STRUCTS and cur not in seen:
                seen.add(cur)
                chain.append(cur)
                cur = STRUCTS[cur].get("parent")
                if cur in ("FTableRowBase", "FObject", "UObject"):
                    break
            for c in reversed(chain):
                for f in STRUCTS[c]["fields"]:
                    if f not in out:
                        out.append(f)
            return out
    return []


def main():
    os.makedirs(OUTDIR, exist_ok=True)
    rows = list(csv.DictReader(open(os.path.join(MAN, "ue_resave.tsv"), encoding="utf-8"), delimiter="\t"))
    todo = []
    for r in rows:
        if r["cls"] in KINDS and r["status"] == "saved":
            gp = r["game_path"]
            rel = gp[len("/Game/"):]
            jp = os.path.join(OUTDIR, rel.replace("/", os.sep) + ".json")
            todo.append((gp, r["cls"], rel, jp))
    unreal.log("UE_DT start total=%d" % len(todo))
    new = not os.path.exists(OUT_TSV)
    man = open(OUT_TSV, "a", encoding="utf-8", newline="")
    if new:
        man.write("game_path\tcls\trow_struct\tn_rows\tn_cols\tjson\tstatus\n")
    done = 0
    for gp, cls, rel, jp in todo:
        if os.path.exists(jp):
            continue
        status, rsn, nr, nc = "ok", "", 0, 0
        try:
            t = unreal.load_asset(gp)
            if t is None:
                status, rsn = "load_none", ""
            else:
                rs = t.get_editor_property("row_struct")
                rsn = rs.get_name() if rs else ""
                rn = [str(x) for x in unreal.DataTableFunctionLibrary.get_data_table_row_names(t)]
                nr = len(rn)
                cols = fields_of(rsn)
                if not cols and rn:
                    # 结构体不在 PBGenerated.h: 试常见列名探测没有意义 → 记 fail 但写 rows 名
                    status = "no_columns"
                data = []
                for i in range(nr):
                    data.append({"__row": rn[i]})
                ncol_ok = 0
                for c in cols:
                    try:
                        vals = unreal.DataTableFunctionLibrary.get_data_table_column_as_string(t, c)
                        vals = [str(v) for v in vals]
                        if len(vals) != nr:
                            rsn2 = "(col %s len %d != rows %d)" % (c, len(vals), nr)
                        ncol_ok += 1
                        for i in range(min(nr, len(vals))):
                            data[i][c] = vals[i]
                    except Exception as e:  # noqa: BLE001
                        for i in range(nr):
                            data[i][c] = ""
                        rsn += " colerr:%s" % c
                nc = ncol_ok
                doc = {"table": gp, "cls": cls, "row_struct": rsn, "columns": cols, "n_rows": nr,
                       "rows": data}
                os.makedirs(os.path.dirname(jp), exist_ok=True)
                with open(jp, "w", encoding="utf-8") as f:
                    json.dump(doc, f, ensure_ascii=False)
                done += 1
                if done % 20 == 0:
                    unreal.log("UE_DT progress %d (last %s rows=%d cols=%d)" % (done, rel, nr, nc))
        except Exception as e:  # noqa: BLE001
            status, rsn = "exc", str(e)[:160].replace("\t", " ").replace("\n", " ")
        man.write("%s\t%s\t%s\t%d\t%d\t%s\t%s\n" % (
            gp, cls, rsn.replace("\t", " "), nr, nc, ("export/datatables/" + rel + ".json") if status == "ok" else "", status))
        man.flush()
    man.close()
    unreal.log("UE_DT done written=%d" % done)


main()
