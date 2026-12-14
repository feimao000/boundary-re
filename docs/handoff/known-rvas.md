# 已定位的关键 RVA（可直接在 IDA 中下断）

| RVA | 含义 | 依据 |
|---|---|---|
| 0x19ee7ab | 打开 pak 的调用者（命中 25 次） | CreateFileW 返回地址 |
| 0x19ee98f | 打开 pak 的调用者（命中 2 次） | 同上 |
| 0x4f97580 | UTF-16 字符串 "Corrupted index offset in pak file." | 字符串搜索 |
| 0x4b6e30c | "Failed to decrypt TOC" | 字符串搜索 |
| 0x4b6e350 | "Failed to decrypt block" | 字符串搜索 |
| 0x4b6e380 | "Invalid TOC" | 字符串搜索 |
| 0x4b6e3b4 | "Invalid block" | 字符串搜索 |
| 0x4b6e618 | "Missing signature" | 字符串搜索 |
| 0x545f140 | AES 逆 S 盒（invsbox）表 | 字节特征 |
| 0x544c60 | AESKeyExpansion | hook 验证（会调用，但 key 与 pak 无关）|
| 0x5409a0 | AESEncryptDecrypt | hook 验证（从不被调用）|
| 0x2f591cd | 疑似 FPakFile::LoadIndex | 字符串 xref（运行时零触发，疑死代码）|
| 0x2f5a00c | 疑似 LoadIndex 第二处 | 同上 |
| 0x55b28a | cmp eax, 0x9E2A83C1（代码立即数）| 内存扫描 |
| 0x39eabe | cmp eax, 0xC1832A9E（代码立即数）| 内存扫描 |

## 建议的下断位置（找签名校验）

1. 在 `0x19ee7ab` 所在函数下断 → 观察 pak 打开后的调用链
2. 在 `Missing signature` 字符串的**间接引用**处下断（xref 为 0，需从数据段找指针）
3. 在 `.sig` 文件被 `CreateFileW` 打开后，立刻对 pak 内存下**硬件写断点**，找验签函数

## 已验证的实机偏移

| 偏移 | 用途 | 验证方式 |
|---|---|---|
| APBWeapon + 0x3E8 | FPBWeaponNetworkConfig（配件网络配置）| 写入后游戏内 HUD 弹药 000 → 062/380 |
| AController + 0x250 | Pawn | SDK static_assert |
