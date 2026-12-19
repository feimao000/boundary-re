# SceneBatch 场景批处理

双击 `SceneBatch.exe`，选择 **运行 96,991 实例示例**。示例会生成一份原创测试场景并自动处理。结果行出现 **已连通** 后，点击 **试玩巡检路线**，按编号依次抵达检查点。点击相邻的浅色三角面前进，遇到岔路可以点 **提示下一步**。双击结果行可打开输出目录或查看失败原因。

运行时无需安装 Python、UE 或网络服务。程序在本机处理自己制作或获准编辑的 glTF 2.0 明文场景。原始文件留在原位，每次运行单独创建结果目录。默认输出目录在用户主目录的 `SceneBatch-Results`。

## 处理自己的场景

1. 选择一个或多个 `.gltf`、`.glb`，或选择一个目录。目录模式读取目录顶层的场景。不同场景可分批放在独立目录，避免同名资源混淆。
2. 把外部缓冲区和贴图放在该场景的目录内。如需自动查找贴图，放进同级 `textures/` 或其子目录。支持 PNG、JPEG。缺图时会按文件名唯一匹配，同名候选冲突会写进错误报告。
3. 为场景 `Island.glb` 或 `Island.gltf` 准备可选的 `Island.scene.json`。没有配置时仍会修复可匹配的贴图并展开实例，导航显示 **未配置**。
4. 选择输出目录并点击 **开始批处理**。个别文件失败时，其余文件会继续处理。

下方示例假定场景已有名称为 Deck 的材质或希望新建它，网格 0 的第一个图元是平台，节点 2 指向独立的可行走三角网格。请按实际场景修改编号、文件名和坐标。所有编号从 0 开始。没有对应资源时可省略整项。

```json
{
  "images": {"old/deck.png": "textures/deck.png"},
  "materials": {"Deck": {"baseColor": "textures/deck.png", "normal": "textures/Deck_normal.png"}},
  "bindings": [{"mesh": 0, "primitive": 0, "material": "Deck"}],
  "navigation": {
    "node": 2, "minWidth": 0.55, "maxSlope": 35,
    "checkpoints": [
      {"name": "起点", "xyz": [1.1, 0, 1.2]},
      {"name": "中继站", "xyz": [4.2, 0, 1.9]},
      {"name": "灯塔", "xyz": [5.7, 0, 3.4]}
    ]
  }
}
```

- `images` 把已有图片 URI 精确映射到项目内的新路径。保留模型中可用的材质引用。
- `materials` 按材质名称指定通道，可用 `baseColor`、`metallicRoughness`、`normal`、`occlusion`、`emissive`。缺失的通道可按「材质名_通道名」自动匹配，例如 `Deck_normal.png`。金属粗糙度图使用 glTF 约定，绿色为粗糙度，蓝色为金属度。图元应有相应的 UV。
- `bindings` 按网格和图元编号分配材质。无法确认的材质槽列在 `unassignedPrimitives`，便于检查。
- 实例来自标准扩展 `EXT_mesh_gpu_instancing`。每个实例变为独立子节点，保留父节点坐标、旋转、缩放和共享几何。旧的实例数据可能仍保留在缓冲区中。每个场景最多展开 500,000 个实例，不支持自定义实例属性、骨骼实例、稀疏实例数据及 Draco、Meshopt、KTX2 压缩。
- `navigation` 读取指定的静态可行走表面，坐标使用 glTF 世界空间，Y 轴向上，单位米。检查点与表面高度差最多 0.25 米。三角面以重合整边相连，过陡或过窄处不连通，坡度单位是度。坡度与共享边宽度是近似筛选，不能替代碰撞测试、动态障碍或引擎内寻路。试玩使用 XZ 俯视图，最多显示 16,000 个可行走面，适用于单层关卡。

## 输出和诊断

每次批处理产生一份 `summary-*.csv`，逐项记录输入、输出、实例数、贴图修复数、通道数、路线状态和异常。每个成功场景有独立的 `名称.result` 文件夹。

| 文件 | 内容 |
|---|---|
| `scene.glb` | 包含几何和贴图的场景 |
| `report.json` | 材质绑定、实例组、缺失项和分段连通结果 |
| `route.json` | 配置导航时生成，含三角面、相邻关系和巡检路线 |

`blocked` 表示至少一段断路，检查 `report.json` 中的 `checkpoints` 与 `segments`。检查点的 `face` 为空表示没有匹配到表面。检测不到引擎内的移动逻辑、跳跃或碰撞体。原始关卡文件不会被修改。

## 命令行和源码

在当前目录打开 PowerShell。Windows 图形版请等待进程退出后检查输出。

```powershell
Start-Process -FilePath .\SceneBatch.exe -ArgumentList '--demo','--out','.\Demo' -Wait
```

源码版使用带 Tk 的 Python 3.12 标准库。

```powershell
python scene_batch.py --demo --out Demo
python scene_batch.py --play Demo/Lighthouse.result/route.json
python scene_batch.py Island.gltf Harbor.glb --out Results
python -B -m unittest -v test_scene_batch
```

退出码 0 表示批处理完成，1 表示有场景失败，2 表示检测到断路或命令行参数无效。再次运行会自动为同名结果添加数字后缀。可使用 `python -m PyInstaller --onefile --noconsole --noupx --name SceneBatch scene_batch.py` 重新打包。
