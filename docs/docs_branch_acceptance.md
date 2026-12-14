# 分支任务验收 · 自制 pak 挂载成功（2026-12-13）

## 结论

**游戏已接受我们自签的 pak 并实际使用其内容。**
验收配置：`patched_final7.exe`（仅 9 字节差异）+ `pakchunk99999-WindowsClient.pak`
（官方 pakchunk1002 副本）+ `pakchunk99999-WindowsClient.sig`（**我们自己的 RSA-4096
密钥重签**，非官方签名）。

实测（work\clean120.log）：
- 150 秒持续存活，心跳正常
- `[SERVER] Map loaded: Warehouse`
- 流式关卡 Warehouse_Sequence / Warehouse_Art_OP / Warehouse_MODE_Rush_PVE_Hard 全部加载
- NetDriver 创建、Listen 成功

内容级使用证据（work\f7.log，损坏版实验）：
- pakchunk99999 内容被故意破坏后，引擎读到我们的损坏字节并报
  `CDO Constructor: Failed to find /Engine/EngineFonts/Roboto` ——
  **引擎解析路径命中我们 pak 的条目并读取了我们的字节**。

## 最终补丁集（全部 in-place，无代码洞、无绝对地址、ASLR 免疫）

| # | 位置(RVA) | 原字节 | 新字节 | 作用 |
|---|---|---|---|---|
| 1 | 0x2F55C38 | B6 | B1 | jle 目标 0x2F55CF2→0x2F55CED：RSA 返回 -1（解码失败）时置 sil=0 走成功路径 |
| 2 | 0x2F5758E | 0F 85 A2 00 00 00 | E9 A3 00 00 00 90 | FPakFile 初始化第二验签点(0x2F591C0 之1) 强制通过 |
| 3 | 0x2F575A1 | 0F 85 8F 00 00 00 | E9 90 00 00 00 90 | 第二验签点(0x2F591C0 之2) 强制通过 |

语义：
- 补丁 1：官方 pak（eax=恢复长度 35）不走该分支，逐指令与原版一致；
  我们的自签 sig（RSA 对官方公钥恢复失败 → provider 返回 -1）被接受。
- 补丁 2/3：PakFile.cpp:5182 处 `LowLevelFatalError`——FPakFile 初始化 archive 时
  的第二道独立校验（我们 sig 不过 → fatal），强制跳过。
  官方 pak 本来就通过，跳过无副作用。

**注意：不需要 3-NOP（index trailer）、不需要 jne3、不需要任何代码洞。**

## 修正的关键认知（本轮推翻的旧结论）

1. **句柄判据对"重复内容 pak"无效**：句柄在引擎首次查询 pak 内文件时才打开；
   pakchunk99/99999 的内容与官方重复时永远不会被查询 → 无句柄 ≠ 未挂载。
   内容级行为测试（破坏内容看反应）才是正确判据。
2. **ASLR 开启**（DYNAMIC_BASE）：任何含绝对地址的注入代码都会指向旧基址。
   v1-v5 桩失败的根本原因。补丁必须只用 rel32/in-place 修改。
3. **代码洞跳转 = 静默退出**：执行流进入 .text 的 0xCC 洞区域会被检测
   （嫌疑：Payload.dll，它 hook 着验签 vtable）。所有洞方案（v1-v5）死于此，
   与补丁逻辑无关。in-place 修改（jleonly/jne3/final6/final7）全部安全。
4. **存在第二处验签点**（0x2F57320 内 2×0x2F591C0，fatal 于 PakFile.cpp:5182）：
   FPakFile 初始化 archive 时触发。只在 pak 被"查询"时执行——
   所以重复内容的 pakchunk99 从未触发它，pakchunk99999（内容被查询）触发了。
5. **provider 对 RSA 填充解析失败返回 -1**（minidump 实证：
   out={count=0, ptr=NULL} 是 r==-1 分支的唯一产物）。
6. **CRC 表 = 每 64KB 块一个 zlib.crc32**，数量 = sig 文件里写的 crcCount
   （引擎按 cnt 循环校验，不自行计算块数；官方 pakchunk0 的 cnt=203,349
   不覆盖最后 22KB 属官方 sig 生成器的行为）。

## 已知副作用（诚实清单）

- pakchunk99999 挂载后出现 8 条 `Failed to find /Engine/EngineFonts/Roboto*`
  CDO Constructor 警告（服务器模式无渲染，不影响运行；客户端模式需复查）。
  猜测：patch-pak（1002）以 99999 身份重复挂载导致目录合并异常。
  **真实 mod 应使用唯一内容而非官方 pak 副本**，预计可避免。
- 移除官方 pakchunk1002 仅留我们的 pakchunk99999 时，服务器完整启动后
  30-90 秒内异常退出（无 dump 无 WER）——待查（嫌疑：BRT 定期校验 pak 集合）。
  全官方 pak 在位时无此问题。

## 复现步骤（当前部署即为验收态）

```powershell
# exe: out\patched_final7.exe 部署到 Binaries\Win64（SHA256 见 work\f7 部署）
# pak: pakchunk99999-WindowsClient.pak   = pakchunk1002 完整副本（未损坏）
# sig: pakchunk99999-WindowsClient.sig   = 我们的 RSA-4096 重签
#       (tools\make_clean_override.py 可复现)
# 启动参数: -log -stdout -server -nullrhi -nosplash -NoWindow -map=Warehouse
#           -port=7777 -external=7777 -pve
# 预期: 90s/150s 存活 + "Map loaded: Warehouse" + 心跳
#       + 8 条 Roboto CDO 警告（已知副作用）
```

## 工具资产

- `tools\build_final7.py`     生成 9 字节补丁 exe（out\patched_final7.exe）
- `tools\make_clean_override.py`  复制+重签 pakchunk99999（可改参数化做任意 mod）
- `tools\make_corrupt_override.py` 损坏版（内容级使用证据的实验工具）
- `tools\verify_oursigs.py`   重签 sig 数学自检
- `tools\parse_dump.py`       UE minidump 寄存器解析
- `tools\make_sig.py`         sig 格式生成器（官方兼容验证用）

## 环境现状

- exe = patched_final7（工作状态）
- 13 个 pak + 13 个 sig（12 官方 + 我们的 pakchunk99999）
- 官方 pakchunk1002 已从备份恢复原位（work\backup_pakchunk1002 已清空移动回去）
- 无残留进程

---

# 【验收修正案 · 2026-12-13 晚】最终工作配置 = patched_final10（12 字节）

> 修正本文档上方两处误判，并以更完整的 A/B/A 实验闭环重新验收。

## 修正一：句柄判据的正确姿势

- ~~改名测试~~ **错误**：UE 以 FILE_SHARE_DELETE 打开 pak，改名在持有句柄时也会成功 → 假阴性。
- **正确判据 = 写锁探测**：`open(path,'r+b')` 被拒（PermissionError）= 句柄被持有。
- psutil.open_files 也有漏报，弃用。
- 附带发现：**99999 从 final7 时代起就一直挂载着**，之前的"未挂载"全是判据错误。

## 修正二：f7 的"内容级证据"表述有误

- f7（损坏版）的字体错误 = **路径遮蔽 + 读取被拒**，不是"读到了我们的损坏字节"。
- 真正的内容级证据 = final10 的 A/B/A 闭环（见下）。

## 真正的读取门：FPakFile+0x249（不是 +0x24A）

0x2F57320 的 OK 续接（0x2F57636）内含第二重校验：
```
cmp dword [rax+0x38], 0x14      ; sig->out.count 必须恰为 20
...out.ptr / out.count / out.cap 与 FPakFile+0xC8/D0/D8 三重一致性...
mov byte [rdi+0x249], al        ; ★ 读取门标志（1=允许）
```
v6 跳过尾部拷贝 → out={0,NULL} → 三重比对必败 → **+0x249=0 → 该 pak 全部读取被拒**
（表现为"Failed to find"；官方 pakchunk1002 缺席时无回退 → tick 断供 → 30-90 秒退出）。

## 最终补丁集（patched_final10，共 12 字节）

| # | RVA | 原字节 | 新字节 | 作用 |
|---|---|---|---|---|
| 1 | 0x2F55C38 | B6 | B1 | 挂载流：RSA=-1 时 jle 改跳成功置位（sil=0）|
| 2 | 0x2F5758E | 0F 85 A2… | E9 A3… 90 | FPakFile 初始化第二验签 fatal ① 跳过 |
| 3 | 0x2F575A1 | 0F 85 8F… | E9 90… 90 | 第二验签 fatal ② 跳过 |
| 4 | 0x2F5A03C | 00 | 01 | 验签失败路径的 flag 写入 0→1（保持已验证态）|
| 5 | 0x2F576AB | 32 C0 | B0 01 | xor al,al → mov al,1：读取门标志强制置 1 |

## A/B/A 闭环验收（同 exe=final10、同配置，仅 pak 内容不同）

| 步 | pakchunk99999 内容 | 结果 |
|---|---|---|
| A1 | 干净副本（重签） | 150 秒稳定，地图+流式关卡+心跳 ✓ |
| B  | 1340 包数据破坏（重签） | 15 秒死亡：`Heartbeat suppressed: game tick is stale or shutdown is pending`——引擎消费了我们的坏数据 |
| A2 | 干净副本（重签） | 90 秒稳定，**13/13 写锁探测全部命中**（12 官方 + 99999）|

单变量对照成立：**引擎读取并依赖我们自签 pak 的内容。**

## 交付配置（当前部署态）

```
exe  = patched_final10.exe（12B 差异）
paks = 12 官方 + pakchunk99999（pakchunk1002 的干净副本）
sig  = pakchunk99999-WindowsClient.sig（我们的 RSA-4096 重签）
运行 = -map=Warehouse 专用服务器，90-150 秒稳定，13/13 句柄
```

## 已知副作用（不阻塞）

- 8 条 Roboto CDO 警告：99999（=1002 副本）挂载后遮蔽字体路径解析所致；
  服务器无渲染不受影响；客户端模式与真实 mod（唯一内容）待复查。
- 移除官方 pakchunk1002 仅留 99999 的配置：final10 下已可稳定运行
  （final7 时代会死——因为读取门未开）。