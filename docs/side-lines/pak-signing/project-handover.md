# 《边境》(Boundary) pak 分支任务 · 项目现状交接

> 生成时间：2026-12-13
> 用途：项目现状交接，自包含，无需其它上下文
> 主线项目：逆向还原《边境》"100% 原始代码"（本文不展开）
> 本文档范围：**分支任务——让游戏接受自制 pak**

---

## 0. 目标

游戏（UE 4.27.2，Steam Build 14530908）对 pak 有两道门槛：

1. **容器门槛**：pak 格式、index 加密、挂载流程 —— **已完全通过**
2. **签名门槛**：`.sig` 文件的 RSA 验签 —— **当前唯一卡点**

最终验收标准：自制 pak（如 pakchunk99-WindowsClient.pak）放入 Content\Paks 后，
游戏运行时**持有该 pak 的文件句柄**（官方 12 个 pak 全部持句柄，此判据实测有效）
且能加载其中的资源。

---

## 1. 环境

| 项 | 值 |
|---|---|
| 游戏 | `C:\Users\USER\Desktop\边境项目\boundary-game\ProjectBoundary\` |
| 主 exe | `Binaries\Win64\ProjectBoundarySteam-Win64-Shipping.exe`（102,362,112 B，SHA256 `181C49FF…5843`）|
| pak 目录 | `Content\Paks\`（12 官方 pak + 12 官方 sig）|
| BRT DLL | `Binaries\Win64\Payload.dll`（1,703,936 B，BRT 联机房间系统，非反作弊，但 hook 大量函数）|
| exe 备份 | `边境项目\_work\pb\exe-pristine.bak` |
| sig 备份 | `C:\sig-backup\*.sig`（12 个官方）、`C:\bk\…\Paks\` |
| Payload 备份 | `C:\payload-backup\Payload.dll` |
| 我们的 RSA-4096 密钥 | `边境项目\_work\pb\ours-key.xml`；模数（小端 512B）`C:\BRT\ourmod.bin` |
| 我们重签的 12 个 sig | `边境项目\_work\pb\*.sig` |
| 逆向工作区 | `C:\Users\USER\Desktop\Daily\RE\`（纯 ASCII 路径）|
| 上一任 AI 交接 | `边境项目\HANDOFF-换公钥-交接.md` |

分析工具：Ghidra 12.2 + JDK25、capstone、keystone、lief、pefile、Python 3.12、MSVC 14.44、x64dbg、rizin。

---

## 2. 已 100% 解明的事实（全部实测，可采信）

### 2.1 pak 容器（已通过，自制 pak 可正常构建）

```
版本 UE 4.27.2 / pak V11
挂载点 ../../../ProjectBoundary/Content/
path-hash-seed 0x5153023B
index 加密 AES-256-ECB
key = 3E7BD41F8400267816B5949C2C19B300200F4CC256C39D6252C06F53D5231F6E
footer 位于 EOF-204；indexSize 必须保持 repak 原值；bEncryptedIndex 在 EOF-205
```
工具：`RE\tools\verify_pak.py`（可完整自检一个 pak）。

### 2.2 `.sig` 文件格式（完全解出）

```
0x000  u32  magic    = 0x73832DAA
0x004  u32  version  = 1
0x008  u32  sigLen   = 512          ← RSA 签名字节数（RSA-4096）
0x00C  512 字节 RSA-4096 签名
0x20C  u32  crcCount = ceil(pakFileSize / 65536)
0x210  crcCount × u32 LE  CRC32（标准 IEEE zlib.crc32，每 64KB 块一个）
总长 = 528 + 4×crcCount
```
12 个官方 sig 全部吻合；用 zlib.crc32 重算 CRC 表与官方**逐字节差异 0**。

### 2.3 公钥

```
位置    exe 文件偏移 0x49B8A80 → RVA 0x49B9480（.rdata，512 字节，小端存储）
字节序  反转后当大端模数 N；e = 65537
验证    对官方 sig 的 512 字节签名做 s^65537 mod N
        → 得到 00 01 FF…FF 00 || DigestInfo || SHA1（标准 PKCS#1 v1.5 块）
        尾部 20 字节 == SHA1(sig 内 CRC 表)  逐字节命中
```
exe 内无第二份公钥拷贝；公钥仅被一处 `lea`（0x16C22EC，密钥对象构造函数）引用。

### 2.4 验签语义

```
签名内容 = SHA1( CRC 表 )          ← 不是整个 pak
算法     = RSA-4096 + PKCS#1 v1.5 + SHA-1
引擎行为:
  1. RSA 公钥"解密"512 字节签名 → 恢复出消息（长度 ≤ 501 = 512-11）
  2. 取消息最后 20 字节
  3. 与 SHA1(sig 内 CRC 表) 比对，3 处 cmp（8+8+4 字节）
```

### 2.5 验签调用链与关键地址（RVA）

```
sig 解析     0x2F62570   读 magic→version→签名TArray→crcCount→CRC表；失败置 version=0
挂载判定     0x2F55B7C   call 解析
             0x2F55C00   cmp [rbx],edi / je 失败        （version==0 → 拒）
             0x2F55C08   mov rax,[rbx+8]                 （签名指针）
             0x2F55C2E   call 0x2F42F90                  （验签包装）
               └ 0x2F42FCB  call [r10+0x38]              （虚调用；r10=vtable 0x48EBF10）
                  └ 0x131B120 → 0x131B4D0 → provider 0x143C72AE0
             0x2F55C33   cmp eax,0x14                    （eax=恢复消息长度）
             0x2F55C36   0F 8E B6 00 00 00  jle 失败    ★关键分支
             0x2F55C3C   取消息尾部 20 字节 → [rbx+0x18..0x2B]
             0x2F55CB0   SHA1(CRC表) → [rbp+0x20]        （call 0x19A59D0）
             0x2F55CD5/DF/E8  3 处 cmp + jne 失败        （2 字节短跳 75 xx）
             0x2F55CED   xor sil,sil = 成功
sig 结构体   +0x00 version / +0x08+0x10+0x14 签名TArray
             +0x18..+0x2B 恢复出的摘要(20B) / +0x30+0x38+0x3C RSA输出TArray
             +0x40+0x48+0x4C CRC表TArray
块CRC校验    0x2F5172A（循环版 0x2F517DB cmp）/ 0x2F5D77A（单块 0x2F5DAFA cmp）
             ——CRC 表本身正确，无需补丁
挂载链       0x2F4E970（目录循环）→ 0x2F56470（线程缓存）→ 0x2F63180（判定层）
             → 0x2F484E0 → 0x2F557C0 → 0x2F5598B → 登记 0x2F55D8B
```

### 2.6 我们的重签能力（数学上完全正确）

自建 RSA-4096 密钥对，对 12 个官方 pak 重签 sig：
**12/12 通过 PKCS#1 结构检查 + 摘要匹配检查**（`RE\tools\verify_oursigs.py` 可复现）。

---

## 3. 这次实验矩阵（全部无探针、单变量、先基线）

| # | exe 改动 | sig/pak | 结果 |
|---|---|---|---|
| A | 无（原版） | 官方 | ✅ 12 句柄、Map loaded、stdout ~2347B |
| B | 公钥区原样重写(no-op) | 官方 | ✅ 正常 |
| C | 公钥首字节 ^0xFF（模数变偶） | 官方 | ❌ 秒崩 stdout=0 |
| G | 公钥首字节 ^0x02（保持奇数） | 官方 | ✅ 正常 |
| H | 公钥末字节 ^0x02 | 官方 | ✅ 正常 |
| D/J | 我们的完整模数（4096 位奇数） | 官方 | ❌ 秒崩 |
| I | 随机奇数 4096 位模数 | 官方 | ❌ 秒崩 |
| — | 公钥区 64/128/256 字节随机改 | 官方 | ❌ 全崩 |
| E | 无关字符串改 1 字节 | 官方 | ✅ 正常 → **无全局完整性校验** |
| — | 移除 Payload.dll + 我们的模数 | 官方 | ❌ 仍崩 → **非 BRT 校验** |
| — | 加 PE 区段(.stub) + 改槽 | 官方 | ❌ 崩（PE 结构变化不可接受）|
| — | .text 0xCC 洞(RVA 0x583640) 只写洞不改槽 | 官方 | ✅ 正常（**写洞无害**）|
| — | vtable+0x40 槽 → 洞内跳板 | 官方 | ✅ 正常（其它槽可改！）|
| — | vtable+0x38 槽 → 洞内纯等价跳板 | 官方 | ❌ 崩于 **Payload.dll+0x6D52** |
| — | jne3 = NOP 0x2F55CD9/CE3/CEB（各 2 字节） | 官方 | ✅ 正常 12 句柄 |
| — | jne3 + 我们 pak(官方 pakchunk5 内容+重签 sig) | 官方+ours | ⚠️ 游戏正常但 12 句柄（**ours 被拒**：RSA 失败 → eax≤0x14 → jle → 失败分支）|
| — | jne3 + jle(6B) 全 NOP | 官方+ours | ❌ 崩（RSA 失败时 out->ptr 已释放 → 空指针读 [ptr-20]）|
| — | jle → E9 跳洞 → jmp 0x2F55CB0（无条件） | 官方 | ❌ 崩（12 个官方 sig 全被强制跳过恢复块 → 全部校验失败 → 0 pak 挂载 → 早崩）|
| — | jle 翻转成 jg（1 字节） | 官方 | ❌ 崩（同上：官方全走失败分支）|
| — | **仅 NOP jle（6 字节）** | 官方 | ✅ 正常（当前部署态）|

**当前部署**：`RE\out\patched_jleonly.exe`（仅 NOP jle，哈希 564DB72F…），官方 sig ×12，无 pakchunk99，无残留进程。

---

## 4. 四类崩溃现象及解释

| 现象 | 解释 | 状态 |
|---|---|---|
| 换公钥（大改）秒崩 | 启动期（UE 日志初始化之前）即崩；非完整性校验、非 BRT。1-bit 奇数保持不崩，≥64 字节必崩 | **未解之谜**。猜测：该 512 字节参与某种启动期运算，大改后结果被当长度/指针用 |
| vtable+0x38 重定向崩于 Payload.dll | BRT 的 Payload.dll 对该槽有 hook/校验；改 +0x40 等其它槽没事 | 已定性：**放弃 vtable 路线** |
| 全部 sig 校验失败 → 崩 | 12 个官方 sig 全失败 → 0 pak 挂载 → 引擎早期 fatal | 由 cave2/jg 两个实验归纳 |
| jle NOP 后走恢复块 → 崩 | RSA 失败路径上 out->ptr 已释放，恢复块读 [ptr-20] 空指针 | 已定性，是"jne3+jle 全 NOP"崩的原因 |

**教训**：改短跳转必须按实际指令长度（2 字节 75 xx ≠ 6 字节 0F 8x）；上一任 AI 的"jne 三处 NOP"字节长度就是错的（写了 6 字节，覆盖了后续指令），这次已修正为 2 字节并验证。

---

## 5. 唯一可行方案（下一步，未完成）

**思路**：不动 vtable、不换公钥。保留 jne3（摘要比对作废），把 `0x2F55C36` 的 `jle`
（**只在 RSA 失败时才跳**）改为跳到代码洞里的桩；桩直接把正确摘要写进比较字段，再跳回
比较块。官方 sig 走原路径（eax>0x14 不跳 jle）完全不受影响；我们的 sig 走桩 → 比对通过。

```
桩（放 RVA 0x583640 的 0xCC 洞，仅 40 字节）:
  mov  rcx, [rbx+0x40]        ; CRC 表指针
  movsxd rdx, dword ptr [rbx+0x48]  ; crcCount
  shl  rdx, 2
  lea  r8, [rbx+0x18]         ; ★直接写进 sig 结构体的摘要字段
  mov  rax, 0x1419A59D0       ; SHA-1
  call rax
  jmp  0x142F55CB0            ; 跳回比较块（rcx/rdx/r8/rax 会被立即重置，安全）

jle 补丁: 0F 8E B6 00 00 00 → E9 <rel32 到洞>（5 字节 + 1 NOP）
```

**为什么之前类似的洞跳失败、这次应该成功**：cave2 实验是把 jle 改成**无条件** jmp，
导致官方 sig 也被劫持 → 全部校验失败 → 崩。这次保留 jle 的条件性（只改目标地址），
只有 RSA 失败的 sig（我们的）才进桩。官方 12 个走原路径，与已验证的"仅 NOP jle"基线
行为一致。

**完整补丁集（针对真正自制 pak）**：
1. `0x2F552D9/2E3/EB` 3-NOP（index trailer 校验，自制 index 才需要）
2. `0x2F55CD9/CE3/CEB` jne3 各 2 字节 NOP（摘要比对作废）
3. `0x2F55C36` jle → 洞桩（RSA 失败时喂正确摘要）

**预期验收**：pakchunk99（官方 pakchunk5 副本 + 重签 sig）→ **13 个句柄**。

---

## 6. 判据与测试规程

```powershell
# 1) 确保上一进程完全退出（句柄判据会被残留进程污染，假阳性教训）
Get-Process -Name "ProjectBoundarySteam-Win64-Shipping" -EA SilentlyContinue | Stop-Process -Force
Start-Sleep -Seconds 3

# 2) 部署并启动（专用参数，专用日志）
Start-Process -FilePath <exe> -ArgumentList '-log','-stdout','-server','-nullrhi',
  '-nosplash','-NoWindow','-map=Warehouse','-port=7777','-external=7777','-pve'
  -WorkingDirectory <Binaries\Win64> -RedirectStandardOutput out.log -RedirectStandardError err.log

# 3) 35 秒后判定
存活？ stdout 字节数？ 是否含 "[SERVER] Map loaded: Warehouse"？
pak 句柄数（psutil open_files 过滤 .pak）→ 健康基线 = 12，目标 = 13
```

---

## 7. 目录结构

### `C:\Users\USER\Desktop\Daily\RE\`（逆向主工作区，纯 ASCII）

```
├─ _handoff\06-exe\ProjectBoundarySteam-Win64-Shipping.exe   分析用副本
├─ out\
│  ├─ src_pdata\            逐函数反编译 .cpp（中断于 ~201,728 个，可续跑）
│  ├─ src_pdata_51859.zip   首批留档（51,859 函数 / 9.19M 行 / 80MB）
│  ├─ functions_pdata.tsv   306,465 条权威函数边界（.pdata）
│  ├─ symbols_verified.tsv  19,213 条 类::方法 符号
│  ├─ symbol_map.tsv        2,034 条已命名映射
│  ├─ xrefs.tsv             871,733 条 RIP 相对引用
│  ├─ index_pakchunk5.bin / toc_pakchunk5.bin   官方 index 明文
│  └─ patched_*.exe         这次各种补丁 exe（jleonly 为当前部署版）
├─ tools\                   verify_pak.py / make_sig.py / verify_key.py /
│                           verify_oursigs.py / build_stub.py / patch_cave.py /
│                           stub.bin / vt_check.py / dump_pubkey.py …
├─ scripts\                 Ghidra 导出脚本（PdataExport.java 等，可续跑导出）
├─ work\                    Ghidra 工程、日志、临时
├─ thirdparty\              Ghidra 12.2 / JDK 25 / rizin / x64dbg
├─ docs/side-lines/pak-signing/toc-findings.md     pak 容器结论
├─ docs/side-lines/pak-signing/sig-findings.md     sig 格式与验签链结论
├─ docs/side-lines/pak-signing/key-swap-result.md  换公钥失败实验记录
└─ db\ orig\ reports\       空/备用
```

### `C:\Users\USER\Desktop\边境项目\`（游戏侧，中文路径）

```
├─ boundary-game\ProjectBoundary\
│  ├─ Binaries\Win64\       Shipping.exe（当前=patched_jleonly）+ Payload.dll
│  └─ Content\Paks\         12 官方 pak + 12 官方 sig
├─ _work\
│  ├─ pb\                   ours-key.xml / 重签 sig ×12 / exe-pristine.bak
│  ├─ packtest\ stageprobe\ 上一任的自制 pak 试验场
│  └─ *.log / *.err         历次运行日志（数百个）
├─ _dev\sigprobe\           上一任的探针工具链（Payload 代理 DLL）
├─ HANDOFF-换公钥-交接.md   上一任交接
├─ PLAN-换公钥方案.md       （该方案已被这次实验证伪）
└─ docs/k2/task-full-opensource.md         主线任务书
```

### 其它盘符

```
C:\payload-backup\Payload.dll      原版 BRT DLL
C:\sig-backup\*.sig                12 官方 sig
C:\bk\ProjectBoundary\Content\Paks\  原始备份（勿动）
C:\BRT\ourmod.bin                  我们的模数（小端 512B）
C:\BRT\openlog.txt / bypass.flag   探针日志/开关
```

---

## 8. 环境恢复命令（每次实验后必做）

```powershell
$g="C:\Users\USER\Desktop\边境项目\boundary-game\ProjectBoundary\Binaries\Win64"
$p="C:\Users\USER\Desktop\边境项目\boundary-game\ProjectBoundary\Content\Paks"
$pb="C:\Users\USER\Desktop\边境项目\_work\pb"
Get-Process -Name "ProjectBoundarySteam-Win64-Shipping" -EA SilentlyContinue | Stop-Process -Force
Start-Sleep -Seconds 3
Remove-Item "$g\Payload_real.dll" -Force -EA SilentlyContinue
Copy-Item "C:\payload-backup\Payload.dll" "$g\Payload.dll" -Force
Get-ChildItem "C:\sig-backup\*.sig" | ForEach-Object { Copy-Item $_.FullName "$p\$($_.Name)" -Force }
Copy-Item "$pb\exe-pristine.bak" "$g\ProjectBoundarySteam-Win64-Shipping.exe" -Force
Remove-Item "$p\pakchunk99-*" -Force -EA SilentlyContinue
# 校验: exe SHA256 == 181C49FFB522B3EB01014C84FD9D3A2A5C0B66AE80A6A6ADDFF4BDD6F8125843
```

---

## 9. 坑清单（血泪教训）

1. **探针污染**：上一任多次"2 秒崩"结论是探针自身导致；任何"崩"必须先跑无探针基线对照。
2. **句柄假阳性**：上一进程未完全退出时句柄判据会骗人；每次测试前强杀 + sleep 3s。
3. **字节长度**：短跳 75 xx 是 2 字节；按 6 字节 NOP 会覆盖后续指令（上一任犯过）。
4. **PE 结构变更**（加区段）会崩；只能用 .text 内已有 0xCC 洞（RVA 0x583640，2511B）。
5. **vtable+0x38 被 Payload.dll 盯着**；改其它槽没事。别碰 +0x38。
6. **公钥区大改必崩**且与验签无关（启动期），"崩"不能作为验签失败的判据。
7. 硬链接文件禁止 `Copy-Item -Force` 覆盖；先 Remove 再 Copy。
8. 中文路径下勿用 PowerShell Set-Content 改源码（编码损坏）。
9. 后台辅助进程（watcher/计划任务）用完必须清干净（曾出现每分钟弹窗）。
10. 后台 Ghidra 全量导出曾跑到 ~201,728 个 cpp 被打断；续跑脚本会跳过已存在文件。

---

## 10. 三个待确认的问题

1. 第 5 节的"jle 条件跳转目标改为洞桩"方案，是否遗漏了什么副作用？
   （尤其是 r8 写 `[rbx+0x18]` 后跳 0x2F55CB0，rbx/rbp 在失败路径上是否仍持有期望值？）
2. "公钥大改秒崩、1-bit 不崩"——有什么机制能同时解释这两点？
3. 桩成功后，自制 pak 还会撞上块 CRC 校验（0x2F5172A）或挂载层其它检查吗？
   （我们的 CRC 表是正确的，理论上块校验应自然通过）