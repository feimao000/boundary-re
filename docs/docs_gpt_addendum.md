# 交接文档补充证据 · 回应 GPT 第 5 节三点质疑

> 2026-12-13。针对 GPT 指出"第 5 节不足以证明桩安全"，以下为补齐的实测证据。
> 结论先行：**桩路径与官方成功路径在 0x2F55CFF 之后状态完全一致**，而官方成功路径
> 已被基线实验反复验证正常（12 句柄、Map loaded）。

---

## 0. 环境声明（GPT 要求明确）

- 游戏《边境》(Boundary) 官方服务器已停运，属"死游戏"。
- 我们使用**自己购买的 Steam 副本**，在**自己的机器上**以 `-server -nullrhi` 参数启动
  **本地专用服务器**做测试，全程离线，无任何在线服务交互。
- 目的是社区开源维护 / mod 支持。所有分析在本机完成。

---

## 1. SHA-1 函数 0x19A59D0 的真实调用约定（反汇编实证）

```asm
0x19A59D0  mov  r11, rsp
0x19A59D3  push rbx
0x19A59D4  sub  rsp, 0x100
...(cookie)...
0x19A59F1  mov  rbx, r8                  ; ★rbx = r8 = 输出指针
0x19A59F8  mov  r8,  rdx                 ; r8 = rdx = 长度
0x19A5A05  mov  rdx, rcx                 ; rdx = rcx = 数据指针
0x19A59FD  mov  dword ptr [rsp+0x20], 0x67452301   ┐
0x19A5A12  mov  dword ptr [rsp+0x24], 0xEFCDAB89   │ 标准 SHA-1 初始向量
0x19A5A1A  mov  dword ptr [rsp+0x28], 0x98BADCFE   │ (大端 h0..h4)
0x19A5A22  mov  dword ptr [rsp+0x2C], 0x10325476   │
0x19A5A2A  mov  dword ptr [rsp+0x30], 0xC3D2E1F0   ┘
0x19A5A0D  lea  rcx, [rsp+0x20]
0x19A5A32  call 0x1419B51C0              ; SHA1 transform
0x19A5A3C  call 0x1419A0570              ; finalize
0x19A5A41  movaps xmm0, [rsp+0x80]
0x19A5A49  mov  eax, [rsp+0x90]
0x19A5A50  movups [rbx], xmm0            ; ★写 16 字节到输出
0x19A5A53  mov  [rbx+0x10], eax          ; ★写 4 字节 → 共 20 字节
0x19A5A66  add  rsp, 0x100
0x19A5A6D  pop  rbx
0x19A5A6E  ret
```

**约定：`SHA1(rcx=数据, rdx=长度, r8=输出20字节)`，返回值无意义（void）。**
原始调用点 0x2F55CBC 的用法（rcx=[rbx+0x40], rdx=[rbx+0x48]<<2, r8=lea [rbp+0x20]）
与此完全吻合。桩采用相同约定（r8=lea [rbx+0x18]）。

---

## 2. 失败分支 → 摘要比较块的完整控制流（0x2F55C00..0x2F55D95）

```asm
; ---- 判定 ----
0x2F55C33  cmp eax, 0x14                  ; eax = RSA 恢复长度（0x131B4D0 返回）
0x2F55C36  0F 8E B6 00 00 00  jle 0x2F55CF2   ; ←★桩只改这条的目标地址
; ---- 成功续接：取恢复消息尾部 20 字节 ----
0x2F55C3C  movsxd rcx, [rbx+0x38]
0x2F55C40  mov rax, [rbx+0x30]
0x2F55C44  movups xmm0, [rcx+rax-0x14]
0x2F55C49  movups [rbx+0x18], xmm0        ; 摘要 → 结构体 +0x18
0x2F55C4D  mov eax, [rcx+rax-4]
0x2F55C51  mov [rbx+0x28], eax
0x2F55C54..CAF                   ; out 数组截断到 len-20（shrink）
; ---- 比较块 ----
0x2F55CB0  movsxd rdx, [rbx+0x48]         ; ★rcx/rdx/r8/rax 从此全部重新赋值
0x2F55CB4  lea r8, [rbp+0x20]             ;   （桩污染的寄存器在此全部无害）
0x2F55CB8  mov rcx, [rbx+0x40]
0x2F55CC1  shl rdx, 2
0x2F55CC5  movups [rbp+0x20], xmm0        ; 清零输出缓冲
0x2F55CCC  call 0x19A59D0                 ; SHA1(CRC表) → [rbp+0x20..0x30]
0x2F55CD1  mov rax, [rbx+0x18]
0x2F55CD5  cmp rax, [rbp+0x20]
0x2F55CD9  75 17  jne 0x2F55CF2           ; 8 字节
0x2F55CDB  mov rax, [rbx+0x20]
0x2F55CDF  cmp rax, [rbp+0x28]
0x2F55CE3  75 0D  jne 0x2F55CF2           ; 8 字节
0x2F55CE5  mov eax, [rbx+0x28]
0x2F55CE8  cmp eax, [rbp+0x30]
0x2F55CEB  75 05  jne 0x2F55CF2           ; 4 字节
0x2F55CED  xor sil, sil                   ; 成功标志 = 0
0x2F55CF0  jmp 0x2F55CFF
; ---- 失败块（桩路径不经过）----
0x2F55CF2  lea rcx, [rsp+0x50]
0x2F55CF7  call 0x142F4E120               ; 构造错误信息（写 [rsp+0x50]）
0x2F55CFC  mov sil, 1
; ---- 汇合点 ----
0x2F55CFF  mov rcx, [rsp+0x50]            ; 见第 3 节：两条路径都已在 0x2F55B8E 初始化
0x2F55D04  test rcx, rcx
0x2F55D07  je 0x2F55D0E
0x2F55D09  call 0x18E5490                 ; free
0x2F55D0E  test sil, sil                  ; ★成功/失败分叉
0x2F55D11  je 0x2F55D5F                   ; sil=0 → 跳过释放，直接登记
0x2F55D13..D5A                   ; 失败：释放引用计数对象 [rsp+0x28]
0x2F55D5F  mov rcx, [rsp+0x28]            ; pak 对象
0x2F55D64  movaps xmm0, [rsp+0x20]
0x2F55D69  movdqa [rbp-0x30], xmm0
0x2F55D73  lock inc [rcx+8]               ; addref
0x2F55D7C  lea r8, [rbp-0x30]
0x2F55D80  lea rdx, [rbp-0x80]
0x2F55D84  lea rcx, [rip+0x2AFAEC5]       ; 全局注册表 (0x5A50C50)
0x2F55D8B  call 0x18FF160                 ; 登记（哈希插入）
```

---

## 3. 生命周期问题逐条回答

### 3.1 `[rsp+0x50]`（汇合点 free 的对象）是否安全？

**是。** 全函数仅一处写入：

```
0x2F55B8E  mov qword ptr [rsp+0x50], rdi
```

该指令位于 sig 解析调用（0x2F55B7C）之后、version 判定（0x2F55C00）之前——
**无论成功失败都会执行**。桩路径与官方成功路径在此后的状态完全一致
（都不经过 0x2F55CF2），而官方成功路径已在基线实验中反复验证正常。

### 3.2 rbx / rbp 在桩执行点是否仍有效？

**是。**
- `rbx` = sig 结构体指针，0x2F55C00 之前设置，比较块（0x2F55CD1..CE8）和
  汇合点（0x2F55D5F 经栈中转）持续使用；桩**只读不写** rbx。
- `rbp` = 帧指针（[rbp+0x20]/[rbp-0x30]/[rbp-0x80]），桩不触碰。
- 桩只污染 `rcx/rdx/r8/rax`，四者在 0x2F55CB0..CCC **全部被重新赋值**后才使用。

### 3.3 桩对 `[rbx+0x18..0x2B]` 的写入是否与后续消费一致？

比较块读取的正是这 20 字节（8+8+4），桩写入的值 = SHA1(CRC表) =
比较块自己在 [rbp+0x20] 算出的值 → 三比全过 → sil=0。
写入的是结构体内部的普通字节字段，无生命周期问题。

### 3.4 RSA 输出数组 `[rbx+0x30..3C]` 的状态差异是否致命？

RSA 失败（返回 -1）时，0x131B4D0 已将其置 `{count=0, ptr=NULL}`（内部已释放）。
桩跳过 0x2F55C3C..CAF 的"取尾+截断"块后，**0x2F55CB0 之后的代码不再读 +0x30**：
登记块只用 `[rsp+0x20]/[rsp+0x28]`（pak 引用指针）；后续运行期的块 CRC 校验
（0x2F5172A / 0x2F5D77A）只读 `+0x40/+0x48`（CRC 表）。无悬空消费。

### 3.5 栈对齐

桩由 `jle` **jmp** 进入（无 push），rsp 与 0x2F55C36 处完全相同；
从 0x2F55C36 到原成功路径的 `call SHA1`（0x2F55CCC）之间无任何 push/sub rsp，
故桩内 `call` 与原调用点栈深度一致，符合 win x64 ABI 32 字节留白要求
（SHA-1 自己 sub rsp,0x100 并使用 [rsp+0x20] 传参区，与原调用相同）。

### 3.6 行为等价论证（最强证据）

桩路径在 `0x2F55CB0` 之后执行的指令序列，与"官方 sig 成功路径"从 0x2F55CB0
开始的序列**逐指令相同**，仅有的差异是 `[rbx+0x18]` 的来源（桩写入 vs RSA 恢复），
而两者值相等（都是 SHA1(CRC表)）。官方成功路径 = 已验证的基线行为。

---

## 4. 桩机器码（最终版，40 字节）

```asm
mov  rcx, [rbx+0x40]              ; 48 8B 4B 40
movsxd rdx, dword ptr [rbx+0x48]  ; 48 63 53 48
shl  rdx, 2                       ; 48 C1 E2 02
lea  r8, [rbx+0x18]               ; 4C 8D 43 18
mov  rax, 0x1419A59D0             ; 48 B8 D0 59 9A 41 01 00 00 00
call rax                          ; FF D0
mov  rax, 0x142F55CB0             ; 48 B8 B0 5C F5 42 01 00 00 00
jmp  rax                          ; FF E0
```

放置点：`.text` 段 0xCC 填充洞 RVA `0x583640`（洞实测 2511 字节，写入无害已验证）。
补丁点：`0x2F55C36` 的 `0F 8E B6 00 00 00` → `E9 <rel32>` + `90`（5+1 字节）。

配套补丁（已在独立实验中各自验证无害）：
- `0x2F55CD9 / 0x2F55CE3 / 0x2F55CEB`：三处 `75 xx` → `90 90`（各 2 字节）
  ——桩方案下其实可不打（桩喂的摘要能让比对自然通过），但保留可增加鲁棒性。
  **推荐：不打**，保持最小改动；仅当实测发现摘要比对仍失败时才加。

---

## 5. 剩余风险清单（诚实声明）

1. `0x2F55CF7 call 0x142F4E120`（错误构造）被跳过——它只在原失败路径执行，
   桩路径不执行，无副作用。但它原本可能承担的"失败计数/遥测"未审计。
2. sig 结构体此后以"已验证"状态随 pak 对象存活；运行期块 CRC 校验读 +0x40/+0x48
   （我们的 CRC 表正确，应自然通过）——此为推断，待挂载成功后实测确认。
3. 登记后的资源读取路径（index 解密等）与签名无关，此前已用 A/B/C 实验隔离证明。