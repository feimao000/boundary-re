# -*- coding: utf-8 -*-
import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
"""
把游戏 exe 里的 `PBArmoryManager::HasItem` 改成"永远返回 true"，使所有物品（含新增的 NOVA-01）
在 UI 里都显示为已解锁。

原理（已通过实机验证）：
  UMG_ItemCSTM_Weapon 等控件的原生刷新函数做的是：
      bIsLocked = !HasItem(ItemId)          // FUN_1416cdda0 = HasItem 实现
  HasItem 遍历 ArmoryManager->Armorys.OwnedItems 找 ItemId。
  默认的 OwnedItems（清档后依然存在的 40480 条）里没有 NOVA-01，所以它一直"未解锁"。
  把 HasItem 入口改成 `mov al,1; ret`（b0 01 c3）后，UI 判定全部解锁。

用法（游戏需先关闭）：
    python patch_unlock_hasitem.py [exe 路径]
  不带参数默认用: <BOUNDARY_GAME_DIR>/ProjectBoundary/Binaries/Win64/ProjectBoundarySteam-Win64-Shipping.exe
  （BOUNDARY_GAME_DIR 默认 = <仓库>/../boundary-game；也可用环境变量指定）
  脚本会先备份 exe 为 <exe>.orig（只备份一次），再打补丁；可重复运行（幂等）。

备注：这会让所有"未解锁"物品（皮肤/涂装等）也都显示为可用。
"""
import os
import shutil
import sys

DEFAULT_EXE = os.path.join(_GAME, "ProjectBoundary", "Binaries", "Win64", "ProjectBoundarySteam-Win64-Shipping.exe")
# HasItem 实现（FUN_1416cdda0）在 .text 的文件偏移
PATCH_OFFSET = 0x16CD3A0
ORIG_PREFIX = bytes.fromhex("48895c2408")   # mov [rsp+8], rbx ; 原函数入口
PATCHED = bytes.fromhex("b001c3")            # mov al,1 ; ret


def main():
    exe = sys.argv[1] if len(sys.argv) > 1 else DEFAULT_EXE
    if not os.path.exists(exe):
        print("找不到 exe:", exe)
        return 1
    with open(exe, "rb") as f:
        f.seek(PATCH_OFFSET)
        cur = f.read(5)
    print("exe:", exe)
    print("当前入口字节:", cur.hex())
    if cur[:3] == PATCHED:
        print("已经打过补丁，无需修改")
        return 0
    if cur != ORIG_PREFIX:
        print("入口字节与预不一致，可能游戏版本不同，拒绝修改")
        print("期望:", ORIG_PREFIX.hex(), "实际:", cur.hex())
        return 1
    bak = exe + ".orig"
    if not os.path.exists(bak):
        shutil.copyfile(exe, bak)
        print("已备份原 exe ->", bak)
    else:
        print("已有备份:", bak)
    with open(exe, "r+b") as f:
        f.seek(PATCH_OFFSET)
        f.write(PATCHED)
    with open(exe, "rb") as f:
        f.seek(PATCH_OFFSET)
        print("写入后字节:", f.read(5).hex())
    print("已打补丁。启动游戏即可看到物品全部解锁。")
    return 0


if __name__ == "__main__":
    sys.exit(main())
