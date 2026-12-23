#!/usr/bin/env python3
"""metaserver_dt_convert.py

Round34 值级导出（CSVConfig/**/*.json）→ metaserver/game/definitions/*.json
目标格式（与现有 13 张样例一致，metaserver/index.js loadRows 兼容）：
  [ { "Type": ..., "Name": ..., "Class": ..., "Properties": {...}, "Rows": { <RowName>: {...} } } ]

- 幂等：重复运行覆盖生成文件；已存在于 definitions/ 的手维护样例（如
  DT_WeaponDefinition / DT_WeaponPartDefinition 复合表）默认跳过不覆盖
  （--force 可覆盖）。
- 用法:
    python tools/metaserver_dt_convert.py [--src <CSVConfig dir>] [--dst <definitions dir>] [--force]
  默认 src = <repo>/../RE/out/assets_work/export/datatables/GameData/CSVConfig
  默认 dst = <repo>/metaserver/game/definitions
"""
import argparse
import json
import os
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEFAULT_SRC = os.path.normpath(os.path.join(
    REPO, "..", "RE", "out", "assets_work", "export", "datatables", "GameData", "CSVConfig"))
DEFAULT_DST = os.path.join(REPO, "metaserver", "game", "definitions")


def convert_one(rel, src_obj):
    """CSVConfig 源对象 → metaserver 定义文件内容（单元素数组）。"""
    cls = src_obj.get("cls", "DataTable")
    name = src_obj.get("table", "").rsplit("/", 1)[-1] or os.path.basename(rel)
    row_struct = src_obj.get("row_struct") or ""
    rows = {}
    for row in src_obj.get("rows", []):
        row_name = row.pop("__row")
        rows[row_name] = row
    doc = [{
        "Type": cls,
        "Name": name,
        "Class": f"UScriptClass'{cls}'",
        "Properties": {
            "RowStruct": {
                "ObjectName": f"ScriptStruct'{row_struct}'",
                "ObjectPath": "/Script/ProjectBoundary",
            }
        },
        "Rows": rows,
    }]
    return doc


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", default=DEFAULT_SRC)
    ap.add_argument("--dst", default=DEFAULT_DST)
    ap.add_argument("--force", action="store_true",
                    help="覆盖已存在的 definitions 文件（含手维护样例）")
    args = ap.parse_args()

    if not os.path.isdir(args.src):
        print(f"source dir not found: {args.src}", file=sys.stderr)
        return 2
    os.makedirs(args.dst, exist_ok=True)

    generated, skipped, empty = [], [], []
    for root, _dirs, files in os.walk(args.src):
        for fn in sorted(files):
            if not fn.endswith(".json"):
                continue
            path = os.path.join(root, fn)
            rel = os.path.relpath(path, args.src)
            with open(path, "r", encoding="utf-8") as f:
                src_obj = json.load(f)
            out_name = fn  # basename 即目标文件名
            dst_path = os.path.join(args.dst, out_name)
            if os.path.exists(dst_path) and not args.force:
                skipped.append(out_name)
                continue
            doc = convert_one(rel, src_obj)
            n_rows = len(doc[0]["Rows"])
            if n_rows == 0:
                empty.append(out_name)
            with open(dst_path, "w", encoding="utf-8", newline="\n") as f:
                json.dump(doc, f, ensure_ascii=False, indent=2)
                f.write("\n")
            generated.append((out_name, n_rows))

    print(f"generated: {len(generated)}  skipped(existing): {len(skipped)}  empty: {len(empty)}")
    for name, n in sorted(generated):
        print(f"  {name}: {n} rows")
    if skipped:
        print("skipped (already present, use --force to overwrite):")
        for s in sorted(skipped):
            print(f"  {s}")
    if empty:
        print("EMPTY tables (0 rows):")
        for e in sorted(empty):
            print(f"  {e}")

    # 关键校验：运行时两张 + round40 审计点名的目标是否存在
    key_targets = [
        "DT_WeaponDefinition.json", "DT_WeaponPartDefinition.json",
        "DT_GameMapDefinition.json", "DT_WeaponPartRedirection.json",
        "DT_WeaponSuitDefinition.json", "DT_StoreProduct.json", "DT_ProductPool.json",
        "DT_Quest.json", "DT_DailyReward.json",
    ]
    missing = [k for k in key_targets if not os.path.exists(os.path.join(args.dst, k))]
    if missing:
        print("MISSING key targets:", ", ".join(missing))
    else:
        print("key targets: all present")
    return 0


if __name__ == "__main__":
    sys.exit(main())
