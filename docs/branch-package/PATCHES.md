# 12 字节补丁逐条语义（patched_final10）

> 全部为**原地（in-place）**修改：无代码洞、无绝对地址、ASLR 免疫、
> 不触碰 BRT(Payload.dll) 监控的函数入口。

| # | RVA | 原字节 | 新字节 | 语义 |
|---|---|---|---|---|
| 1 | 0x2F55C38 | `B6` | `B1` | 挂载流：RSA 恢复返回 -1（解码失败）时，jle 跳转目标由失败(0x2F55CF2)改为成功置位(0x2F55CED) |
| 2 | 0x2F5758E | `0F 85 A2 00 00 00` | `E9 A3 00 00 00 90` | FPakFile 初始化第二验签（fatal 5182）分支① → 强制走成功续接 |
| 3 | 0x2F575A1 | `0F 85 8F 00 00 00` | `E9 90 00 00 00 90` | 同上，分支② |
| 4 | 0x2F5A03C | `00` | `01` | LoadAndVerifySignature 失败路径的 bIsSignatureVerified(+0x24A) 写 1 |
| 5 | 0x2F576AB | `32 C0` | `B0 01` | **读取门**：FPakFile+0x249 强制置 1（`xor al,al` → `mov al,1`）|

## 为什么是这几处（验签链地图）

```
挂载流（每个 pak 一次）
  0x2F5598B  mount 主体
    0x2F55B7C  sig 解析 (0x2F62570: magic→version→签名TArray→crcCount→CRC表)
    0x2F55C2E  验签包装 (0x2F42F90 → vtable[+0x38] → 0x131B120 → provider)
    0x2F55C33  cmp eax,0x14          ; eax = 恢复消息长度
    0x2F55C36  jle 失败              ; ← 补丁 1（我们 sig 恢复失败=-1）
    0x2F55CED  xor sil,sil (成功) → 汇合 → 登记 (0x2F55D8B)

FPakFile 初始化（首次查询该 pak 时）
  0x2F57320  调 0x2F591C0 两次 (LoadAndVerifySignature)
    失败 → LowLevelFatalError (PakFile.cpp:5182)   ; ← 补丁 2/3
  0x2F591C0 内部：SHA1(CRC表) vs RSA恢复摘要三比对
    成功 → [sig+0x24A]=1
    失败 → [sig+0x24A] 保持 0                      ; ← 补丁 4
  0x2F57636  (成功续接) 挂载循环 + 读取门判定
    sig.out 三重一致性比对 → [FPakFile+0x249]     ; ← 补丁 5（强制 1）
```

读取门 = `FPakFile+0x249`。它为 0 时，该 pak 的所有文件读取被拒
（表现为 asset "Failed to find"；若没有同路径的官方 pak 兜底，
服务器 tick 断供 → `game tick is stale` → 退出）。

## 与 BRT 的共存

- 补丁全部位于"函数中段"，未触碰 `0x2F591C0` 入口（BRT 的 inline hook 位置）。
  实测：改该函数入口 → BRT 反篡改断言（Line 153）15 秒杀死进程；
  改中段字节 → 无影响。
- 原版 exe 校验 SHA256 = `181C49FFB522B3EB01014C84FD9D3A2A5C0B66AE80A6A6ADDFF4BDD6F8125843`
  `apply_patch.py` 会逐字节断言原始字节，防止对错误版本打补丁。
