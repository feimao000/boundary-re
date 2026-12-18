# Boundary 自制 pak 解决方案 · 分支成果包

> 目标：让《边境》(Boundary, UE 4.27.2, Steam Build 14530908) 挂载并读取
> 用我们自己的 RSA-4096 密钥签名的自制 pak。
> 状态：**已实测验证**（A/B/A 内容级闭环 + 13/13 写锁句柄）。

## 交付物

| 路径 | 说明 |
|---|---|
| `exe/patched_final10.exe` | 12 字节补丁后的游戏 exe（本地文件夹内提供）|
| `exe/apply_patch.py` | 从你自己的原版 exe 生成补丁版（SHA256 校验）|
| `tools/sign_pak.py` | 通用签名器：任意 pak → 游戏认可的 .sig |
| `tools/verify_sig.py` | 签名数学自检（结构/CRC/PKCS#1/摘要）|
| `tools/verify_deploy.py` | 部署验收：exe 哈希 + sig 有效性 + 写锁句柄探测 |
| `keys/ours-key.xml` | 我们的 RSA-4096 密钥对（.NET XML 格式）|
| `deploy/deploy.ps1` | 一键部署（备份 → 换 exe → 放 pak/sig）|
| `SIG_FORMAT.md` | .sig 文件格式规范 |
| `PATCHES.md` | 12 字节补丁逐条语义 + 验签链地图 |

## 快速开始

前提：原版游戏 + 我们的 `patched_final10.exe`（或自己跑 `apply_patch.py`）。

```powershell
# 1) 准备一个 pak（内容任意；可用官方 pak 做模板改名）
#    例如把 pakchunk1002 复制为 pakchunk99999-WindowsClient.pak

# 2) 签名（在 pak 同目录生成 .sig）
python tools/sign_pak.py <你的pak>.pak --key keys/ours-key.xml

# 3) 部署：pak + sig 放入 Content\Paks\，exe 换成 patched_final10.exe
#    （或直接运行 deploy/deploy.ps1）

# 4) 验收
python tools/verify_deploy.py --paks-dir <Content\Paks> --exe <游戏exe>
```

## 判据（重要，勿再用旧方法）

- **句柄判据 = 写锁探测**：运行中 `open(pak,'r+b')` 抛 PermissionError → 已挂载。
  - 改名测试无效（UE 用 FILE_SHARE_DELETE，改名在持句柄时也会成功）。
  - psutil.open_files 有漏报，弃用。
- **内容级判据 = A/B/A**：同 exe 同配置，只换 pak 内容：
  干净 → 稳定运行；破坏 → 引擎读取我们的坏数据并故障；还原 → 恢复稳定。

## 已知限制

1. 需要 12 字节 exe 补丁（原版 exe 会拒绝我们的签名——不是伪造了官方签名，
   而是让引擎在"恢复失败"时走接受分支并打开读取门）。
2. 若自制 pak 是官方 pak 的**完整副本**（同路径遮蔽），会出现 8 条
   `Roboto` CDO 警告——属目录遮蔽副作用；服务器不受影响，客户端渲染待复查。
   真实 mod 建议使用**唯一内容路径**。
3. 只测试了专用服务器（`-server -nullrhi`）；客户端渲染链路待验。
4. `pakchunk99999` 这类高编号 chunk 的优先级最高，会覆盖同路径的官方内容
   （这正是"覆盖类 mod"需要的）。

## 目录

```
docs/side-lines/pak-signing/branch-package/
  README.md
  exe/        patched_final10.exe, apply_patch.py, PRISTINE_SHA256.txt
  tools/      sign_pak.py, verify_sig.py, verify_deploy.py
  keys/       ours-key.xml
  deploy/     deploy.ps1
  docs/       SIG_FORMAT.md, PATCHES.md
```


---

# 工程质量更新 (v2, 2026-12-13) — 回应外部代码审查

## 1) 验收工具改为五层状态，SKIP 绝不汇总为 OK

`verify_deploy.py` 现在按层输出，任何 SKIP 都会使结论变为 `INCOMPLETE`：

| 层 | 内容 | 触发条件 |
|---|---|---|
| package-structure | 每个 pak 的 sig 存在、magic/ver/sigLen 正确、总长 = 528+4×crcCount | 总是执行 |
| pak-integrity | CRC 表与 pak 逐块比对（流式） | `--deep-pak <name>` |
| signature-math | RSA-4096 恢复 + PKCS#1 v1.5 + DigestInfo + 尾部 20 字节比对 | `--deep-pak <name>` |
| patched-exe-identity | 5 个补丁位逐字节校验 | `--bin-dir`（pefile 缺失时 SKIP 而非 OK）|
| runtime-load | 写锁句柄探测 + `--expect-held` 断言 | `--lock-probe` |

退出码：`0=PASS 1=FAIL 2=INCOMPLETE`。
实测：浅检（无参数）= INCOMPLETE(4 skipped)；全层 = PASS（13 句柄含 pakchunk99999）。

## 2) 部署脚本改为事务式

`deploy.ps1` v2 流程：**预检全部输入（含补丁 exe 的 SHA256 白名单）→ 暂存到目标卷并校验 → 备份 → 替换 → 逐个校验 → 失败自动回滚**。
实测：缺 sig 时在预检阶段即中止，目标 exe 哈希未变（零改动）。

## 3) 签名器强化

- 严格解析 .NET XML：校验 n 为 4096 位、e=65537、p×q=n、DP/DQ/InverseQ 一致性；不合法即拒绝。
- 输出用临时文件 + `os.replace` 原子替换。
- 签名前后对比 pak 的 size/mtime，期间被改动则中止。
- 实测：坏密钥被明确拒绝（"modulus is 17-bit, need 4096"）。

## 4) 校验器强化

- CRC 逐块**流式**读取，不再整包载入内存。
- 所有长度不足/畸形输入返回结构化 FAIL（不再抛 traceback）。
- PKCS#1 v1.5 完整结构校验：`00 01 FF…FF 00 || DigestInfo(SHA1, 3021300906052b0e03021a05000414) || 20B`，
  并单独校验"恢复消息尾部 20 字节 == SHA1(CRC 表)"（引擎实际使用的判据）。

## 5) 回归测试矩阵

`tests/run_tests.py`（结果自动写入 `tests/RESULTS.md`）：

| 类别 | 用例 |
|---|---|
| 边界尺寸 | 0 / 1 / 65535 / 65536 / 65537 / 131195 字节：签名+校验全链 |
| 畸形 sig | 截断、错误 magic、错误 version、错误 sigLen、错误 crcCount、空文件 —— 全部结构化拒绝，无崩溃 |
| 完整性 | pak 签名后被改 1 字节 -> CRC 不匹配被拒 |
| 补丁器 | 对已打补丁的 exe 二次打补丁被字节断言拒绝；生成物哈希 == 已验证的 final10 |
| 部署 | 缺 sig 时预检中止且目标零改动 |

**当前结果：15/15 PASS**（见 `tests/RESULTS.md`）。

## 6) 仍然存在的验收缺口（诚实声明）

1. 写锁探测只证明"文件句柄被持有"，**不单独证明资源被读取/生效**；
   A/B/A 的内容级证据是**行为级**的（tick 存活 vs tick 停摆），非资源级。
   下一步可做：在 pak 中加入可观测内容（替换渲染资源/日志可打印的资产）做资源级闭环。
2. 客户端（非专用服务器）渲染链路未验证。
3. 本包未包含"从零构建 pak（无 repak）"的打包器，只提供签名+部署；
   内容修改目前依赖外部 pak 工具。
