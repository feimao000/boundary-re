# analyze_pie_log.py -- rank missing/failed-to-load classes from a UE editor log.
# Usage: python analyze_pie_log.py <ue_log_file> [out_md]
# Emits: PIEH marker timeline, LoadErrors class frequency ranking, first fatal location.
import re
import sys
from collections import Counter

LOG_PATTERNS = [
    # ProjectBoundary rebuild specific shapes (calibrated on baseline_lpconfirm.log)
    ("malformed_pkg", re.compile(r"Package (\S+?\.uasset) has malformed tag")),
    ("tiny_pkg", re.compile(r"Failed to read package file summary, the file \"([^\"]+)\" is too small")),
    ("prop_not_init", re.compile(r"ObjectProperty ([\w:]+) is not initialized properly")),
    ("find_object_failed", re.compile(r"Failed to find object (\w+) ([\w./:'\" -]+)")),
    ("failed_load_asset", re.compile(r"(?:Failed to load|Can't find file(?: for)?|Unable to load)[:\s]+/?([A-Za-z0-9_./'-]+\.(?:umap|uasset))")),
    ("failed_load_class", re.compile(r"(?:Failed to load class|Can't find class|Class not found|no class by that name)[:\s'\"/]*([A-Za-z0-9_./:'-]+)")),
    ("bp_load_fail", re.compile(r"LogStreaming: Warning: .*?(/Game/[\w./'-]+)")),
    ("gamemode_issue", re.compile(r"(GameMode[\w.:/'\" -]*(?:failed|missing|not found|invalid))")),
]

CRASH_PATTERNS = [
    re.compile(r"Assertion failed"),
    re.compile(r"Fatal error"),
    re.compile(r"Fatal handled"),
    re.compile(r"Assertion on:"),
    re.compile(r"Access violation"),
    re.compile(r"Unhandled Exception"),
]


def main():
    path = sys.argv[1]
    out_md = sys.argv[2] if len(sys.argv) > 2 else None
    with open(path, "r", errors="replace") as f:
        lines = f.readlines()

    pieh = [ln.rstrip() for ln in lines if "PIEH:" in ln]
    counters = {label: Counter() for label, _ in LOG_PATTERNS}
    first_err_line = {}
    crash = []
    for i, ln in enumerate(lines):
        for lab, rx in LOG_PATTERNS:
            m = rx.search(ln)
            if m:
                counters[lab][m.group(1).strip()] += 1
                first_err_line.setdefault(lab + "|" + m.group(1).strip(), i + 1)
        for cp in CRASH_PATTERNS:
            if cp.search(ln):
                crash.append((i + 1, ln.rstrip()))
                break

    merged = Counter()
    for lab in counters:
        for k, v in counters[lab].items():
            merged[k] += v

    def fmt_table(rows, caption):
        if not rows:
            return f"_{caption}: none_\n"
        out = ["| %s | count | first line |" % caption, "|---|---|---|"]
        for k, v in rows:
            out.append("| `%s` | %d | %d |" % (k, v, first_err_line.get(lab_dummy(k), -1)))
        return "\n".join(out) + "\n"

    def lab_dummy(k):
        for lab in counters:
            if k in counters[lab]:
                return lab + "|" + k
        return ""

    sections = []
    sections.append("## PIEH marker timeline\n```")
    sections.extend(pieh if pieh else ["(no PIEH markers)"])
    sections.append("```\n")

    sections.append("## Missing/failed-load ranking (merged)\n")
    top = merged.most_common(40)
    sections.append(fmt_table(top, "path_or_class"))

    for lab, _ in LOG_PATTERNS:
        top_lab = counters[lab].most_common(12)
        if top_lab:
            sections.append(f"## {lab}\n")
            sections.append(fmt_table(top_lab, "match"))

    sections.append("## Crash / fatal lines (first 15)\n```")
    crash_lines = [ln for _, ln in crash[:15]] or ["(none)"]
    sections.extend(crash_lines)
    sections.append("```\n")
    if crash:
        sections.append("first fatal at log line %d\n" % crash[0][0])

    text = "\n".join(sections)
    print(text)
    if out_md:
        with open(out_md, "w", encoding="utf-8") as f:
            f.write(text)


if __name__ == "__main__":
    main()
