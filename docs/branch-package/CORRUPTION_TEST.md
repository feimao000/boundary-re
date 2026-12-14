# B 试验（内容级 A/B/A）破坏清单与方法

## 破坏对象
- 物理文件: `pakchunk99999-WindowsClient.pak`（官方 `pakchunk1002` 的完整副本，1,768,854,054 B）
- 破坏后: CRC 表按新内容重算并重签（`verify_sig` 六项全过）——**签名与文件自洽，唯一变量是内容字节**

## 破坏方法（非路径定向）
1. 对整个 pak 原始字节扫描 UE 包魔数 `C1 83 2A 9E`（小端 u32 0x9E2A83C1）
2. 每命中一处，把其后 64 字节清零
3. 结果: 命中 1340 处

## 归属结果（100% 归属）
- pak 内条目总数: 1495（目录索引实测）
- 受影响条目: **759**（50.8%），其中
  - .uasset 650、.uexp 89、.umap 20
- 按顶层目录: Environments 656 / Maps 41 / Test 18 / CustomizableGrid 9 / Effects 7 / Materials 6 / Blueprints 5 / Systems 5 / Utilitys 3 / Props 2 等
- 完整逐条清单: `docs/corruption_paths.tsv`（path + hit_count）

## 路径命名空间说明
pak 内路径是**相对挂载点**的路径。挂载点 = `../../../ProjectBoundary/Content/`，
因此 pak 路径 `Environments/Circula/...` 对应引擎命名空间 `/Game/Environments/Circula/...`。

## 观测方式（引擎确实读取了坏数据）
专用服务器 stdout（`-stdout -server -nullrhi`）：
- A（干净内容）: 每 ~2s `[HEARTBEAT] PlayerCount = 0`，150 秒不间断
- B（破坏内容）: 启动走到 `Server is now listening.` 后出现
  `[HEALTH] Heartbeat suppressed: game tick is stale or shutdown is pending.`，
  ~15 秒内退出；**无 crash dump、无 WER 事件**（是线程停摆后退出，非异常崩溃）
- A2（恢复干净内容）: 恢复稳定，13/13 写锁句柄

## 复现
- 破坏: `tools/make_corrupt_override.py` 的逻辑（魔数扫描+清零+重签）
- 重签: `tools/sign_pak.py`
- 清单重建: 解析 pakchunk1002 索引（详见 docs/SIG_FORMAT.md 与 work\ 下的解析脚本）
