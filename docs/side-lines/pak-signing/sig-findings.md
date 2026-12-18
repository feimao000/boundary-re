# Boundary pak 签名体系 —— 已解出 + 未解出（2026-12-13 收尾）

## 一、已完全确认（实测，可依赖）

### 1. .sig 文件格式
```
0x000  u32  magic    = 0x73832DAA
0x004  u32  version  = 1
0x008  u32  sigLen   = 512        ← 不是"块大小"，是 RSA 签名长度
0x00C  ...  512 字节 签名
0x20C  u32  crcCount = ceil(pakSize / 65536)
0x210  ...  crcCount × u32 LE CRC32(每个 64KB 块)
总长 = 528 + 4×crcCount
```
12 个官方 sig 全部吻合。

### 2. CRC 表算法
标准 IEEE CRC32（zlib.crc32），每 65536 字节一块。
用此算法重算 pakchunk5 / pakchunk2optional 的 sig，与官方**逐字节差异 0**。
生成器：tools/make_sig.py（Python）/ _dev（Node）

### 3. sig 结构体（0x2F62570 填充）
```
+0x00  u32         version
+0x08  TArray<u8>  签名      ptr / +0x10 count=512 / +0x14 cap
+0x40  TArray<u32> CRC 表    ptr / +0x48 count / +0x4C cap
```

### 4. 验签链
```
0x2F55C08  mov rax,[rbx+8]        ; 签名指针
0x2F55C1F  mov eax,[rbx+0x10]     ; 512
0x2F55C2E  call 0x142F42F90       ; 验签包装
            ├ 0x2F42FA8 call 0x142F43000   ; TLS 单例（gs:[0x58]→+0x1a8）
            ├ 0x2F42FB2 movups xmm0,[rsi]  ; ← 签名先拷到栈副本，故 guard 原缓冲抓不到
            └ 0x2F42FCB call [r10+0x38]    ; ★真正的验签虚方法
0x2F55C33  cmp eax,0x14
0x2F55C36  0F 8E B6 00 00 00      ; jle → 失败
```

### 5. CRC 分块校验（两处）
```
0x2F517DB cmp eax,r13d / 0x2F517DE 0F 84 B6 00 00 00   je 成功
0x2F5DAFA cmp eax,[rcx+rdx*4] / 0x2F5DAFD 75 04        jne 失败
```

## 二、A/B/C 对照实验（句柄判据有效：12/12 官方 pak 持句柄）
| 组 | pak | sig | 结果 |
|---|---|---|---|
| A | 官方 pakchunk5 | 官方 | 挂载 ✅ |
| B | 官方 pakchunk5 | 改 1 字节 | 不挂载 ❌ |
| C | probe_v5 | 官方 | 不挂载 ❌ |
| D | 自造（CRC 正确 + 512 签名全零） | — | 不挂载 ❌ |

→ **512 字节 RSA 签名确实参与校验**，CRC 可算、签名不可伪造。

## 三、已失败的补丁实验（勿重试）
- 只 NOP 0x2F55C36 → 崩
- NOP 0x2F55C02 + 0x2F55C36 → 崩
- 强制 sil=1（0x2F55CED）→ 崩
- NOP 0x2F63241 + 0x2F6324A → 不崩但不挂载
- 运行时改 3 处 sig 比对 jne → 不崩但不挂载
- 运行时改 TLS 单例 vtable +0x38（未做，下次首选）

## 四、已排除方向
0x195A9F0（0 次调用）、0x2F641D1（0 次调用）、挂载点重复、index 格式、
判定层 0x2F63180（14/14 通过）、exe 自修改（6 采样点一致）

## 五、下次首选方案
1. 运行时把 TLS 单例 vtable 的 +0x38 槽替换成"恒返回成功"的桩（不改代码字节，风险最低）
2. 若崩 → 验签返回值被下游当数据消费，需伪造验签产物，回到结构体层面

## 六、环境备忘
- boundary-game 完好；Payload.dll 原始备份放在 `<备份目录>\payload-backup`（历史），实验后必须恢复
- 探针工具链在 _dev\sigprobe（入口钩 + relay + VEH + PAGE_GUARD）
- PAGE_GUARD 有副作用（反复异常会拖慢加载），判定前务必确认上一进程完全退出