# -*- coding: utf-8 -*-
"""常量：游戏 exe 版本指纹、补丁表、路径约定。

与 `patches/apply_patch.py` 的 5 处挂载补丁 + `tools/patch_unlock_hasitem.py` 的
HasItem 补丁保持一致。RVA 相对 exe 映像基址（当前基址 0x140000000）。
"""

EXE_NAME = "ProjectBoundarySteam-Win64-Shipping.exe"
GAME_BUILD = "14530908"

# 原版 exe 指纹（Steam Build 14530908）
EXE_SHA256 = "181c49ffb522b3eb01014c84fd9d3a2a5c0b66ae80a6a6addff4bdd6f8125843"
EXE_SIZE = 102362112

# --- 挂载/验签旁路补丁（5 处，原地、ASLR 无关） -------------------------
# (rva, 原字节 hex, 补丁后字节 hex, 说明)
MOUNT_PATCHES = [
    (0x2F55C38, "b6", "b1",
     "挂载流：RSA 恢复失败(-1)时 jle 改跳成功置位"),
    (0x2F5758E, "0f85a2000000", "e9a300000090",
     "FPakFile 初始化第二验签 fatal(1) 跳过"),
    (0x2F575A1, "0f858f000000", "e99000000090",
     "FPakFile 初始化第二验签 fatal(2) 跳过"),
    (0x2F5A03C, "00", "01",
     "LoadAndVerifySignature 失败路径 bIsSignatureVerified 写 1"),
    (0x2F576AB, "32c0", "b001",
     "读取门标志 FPakFile+0x249 强制 = 1"),
]

# --- HasItem 解锁补丁 ------------------------------------------------------
# PBArmoryManager::HasItem 实现 0x1416cdda0（文件偏移 0x16CD3A0）：
#   原入口: 48 89 5c 24 08 ...  ->  补丁: b0 01 c3 (mov al,1; ret)
HASITEM_RVA = 0x16CDDA0
HASITEM_OLD = "48895c2408"
HASITEM_NEW = "b001c3"

# pak 分块号分配规则（mod 默认从 1000 起；官方 pak 为 0~6）
MOD_CHUNK_BASE = 1000

PAK_NAME = "pakchunk{chunk}-WindowsClient.pak"
SIG_NAME = "pakchunk{chunk}-WindowsClient.sig"
