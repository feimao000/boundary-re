# 阶段 E：AssetRegistry（2026-12-14）

## 一、AssetRegistry.bin 是什么

`pakchunk0/ProjectBoundary/AssetRegistry.bin`，**13,712,100 字节**，是 cook 时自动生成的
**全项目资产索引**：每个资产的包路径、类、依赖关系、Tags。

用编辑器 cook 出来的对照物（79,484 字节）验证格式：
- 头部 16 字节（版本/hash）
- 随后是 FName 字符串池（`\x00` + uint16 长度 + 字符串 交替）
- 资产记录里是**明文包路径**（如 `/Game/GameData/CSVConfig/Item/Release/DT_WeaponDefinition_Release`）

## 二、实测数据

| | 明文包路径数 | Script 模块数 | 大小 |
|---|---|---|---|
| 游戏 pakchunk0 | 23,395 | 32 | 13.7 MB |
| 我们的 cook 产物 | 5 | 5 | 79 KB |

我们 cook 的 registry 里**含有**我们改动的 4 个资产（grep 全部命中）。

## 三、结论（依据现有实测）

1. **修改已有资产的内容（改行/改字符串）不需要改 AssetRegistry**
   —— 包路径不变，registry 条目依然有效。
   **已有硬证据**：把 GSW-AR 改名成 NOVA-1，cook → pak → 游戏内显示 NOVA-1 ✓

2. **新增资产需要 AssetRegistry 里有条目**
   —— 否则任何"按类枚举资产"的逻辑（AssetManager、资产浏览器、按类型扫描）都看不到它。
   靠路径 LoadObject 的硬引用可能仍能加载，但 UI/系统枚举不行。

3. **AssetRegistry 由 cook 自动生成，不需要手工维护**
   —— 只要把 cook 产物里的 `AssetRegistry.bin` 一起打进 mod pak 即可。
   游戏加载 pak 时会把它合并进全局 registry。

4. **当前我们的 mod pak 没有包含 AssetRegistry.bin**（只打了 8 个 uasset/uexp）。
   因为只做了"改已有资产行"，所以没影响；一旦要**新增资产**，必须加上。

## 四、待实测项（下一步）

- [ ] 往 mod pak 里加入 cook 生成的 AssetRegistry.bin，验证游戏是否合并
      （观察客户端日志中 AssetRegistry 的条目数变化，或用一个新资产路径做可观测验证）
- [ ] 确认游戏是否使用 AssetManager / PrimaryAssetId
      （若使用，新增资产还需要在 AssetManager 的 PrimaryAssetType 配置里登记 —— 那是另一层）
- [ ] 确认 pak 的 mount 顺序：pakchunk1000 与 pakchunk0 的 AssetRegistry 合并优先级

## 五、对"加武器"的意义

加武器是**在已有表里加行**，不新增资产 → **不需要动 AssetRegistry**。
这排除了一个嫌疑。

但若将来要做"新武器蓝图 / 新模型 / 新材质"（新增资产），E 阶段的结论就直接适用：
**必须把 AssetRegistry.bin 打进 pak**。


## 六、AssetManager 检查（实测）

| 检查项 | 结果 |
|---|---|
| exe 里 `AssetManager` 字符串 | 5 次（引擎通用） |
| exe 里 `PrimaryAssetType` | 9 次（引擎通用） |
| exe 里 `PrimaryAssetTypesToScan` | **1 次**（引擎配置反射字符串） |
| `Config/DefaultGame.ini`（pak 内，16,349 字节 / 475 行） | **无 `AssetManager` / `PrimaryAsset` 配置段** |

结论：游戏**没有配置项目级 PrimaryAssetType 扫描规则**。
AssetManager 只是引擎默认状态，不是项目用来枚举资产的机制。

**因此新增资产不需要在 AssetManager 里额外登记**，只要：
1. 资产被 cook
2. cook 生成的 `AssetRegistry.bin` 一起打进 mod pak

游戏加载 pak 时合并 registry → 新资产即被所有系统看到。
