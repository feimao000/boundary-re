# PBGameState_BP — UE4.27 K2 字节码反汇编

来源：`ProjectBoundary/Content/Online/GameState/PBGameState_BP.uasset` (+ `.uexp`)，pakchunk0。
（该资产是 `UnversionedProperties` cook：头里 LegacyUE3Version=0、UE4Version=0；见 `../bytecode-reversing.md`）

## 文件

- `NN_<FunctionName>.dis.txt` — 28 个 UFunction 导出的反汇编（`NN` = 导出表 1-based 序号）
- `ExecuteUbergraph.dis.txt` — 主 ubergraph（3111 字节）
- `00_summary.txt` — 每个函数的导出大小 / script 大小 / 解析结果

## 反汇编器

`tools/k2disasm.py`（解析器/Dis）+ `tools/k2disasm_all.py`（全部 UFunction 批量）。

复现需要：
1. repak 解出 PBGameState_BP.uasset/.uexp（AES key 见 `../../side-lines/pak-signing/pak-decryption.md`）
2. 对 uasset 副本打两个补丁（仅内存/副本，原 asset 不动）：
   - `0x08` LegacyUE3Version = 864
   - `0x0C` UE4Version = 518
   （否则 UELib 读不了 summary；518 是为了绕过 UELib 4.27 假设的额外 import 字段）
3. 导出表 offset/size 需要 `PBGameState_BP.v518.exportsizes.txt`（UELibDump6 的产物）
4. `python tools/k2disasm_all.py`（脚本里 `OUT`/`UASSET`/`UEXP`/`SIZES` 是开发机的绝对路径，按需改）

## 已读到的关键点

- `K2_StartWaitingToJoin` stub → `ExecuteUbergraph_PBGameState_BP(1789)`（其余入口同表，见 `../bytecode-reversing.md`）
- **`Prohibit Players from Joining the Match`** → `GetGameMode → dyncast<PBGameMode> → UpdateGameServerJoinability(false)`
- ubergraph 主体 = 对局状态 UI / 音效 / 倒计时（ServerInit/ClientInit/ShowCountDownWidget/...）
- ⚠️ 未解：jump/entry 的 CodeOffset 不落在本解析出的语句边界上（见文档 §5）；**不要**把这里的 offset
  当成可用的跳转目标去读。
