# C 阶段（字节级 matching）总结

## 一、成果

| 项 | 数值 |
|---|---|
| **字节级 MATCH 总数** | **27,982** |
| 真函数总数（prologue..ret）| 58,397 |
| **覆盖率** | **47.9%**（严格口径 69.0%，见下）|

## 二、按形状分解

| 形状 | 数量 | 重建源码要点 |
|---|---|---|
| StaticClass | 19,453 | `static void* s; if(!s) Init(&s, L"Name"); return s;` |
| Reg5 | 4,313 | `Fn(g1, g2, g3, nullptr, nullptr);` |
| Reg7 | 3,571 | `Fn(g4, g3, g2, g1, false, nullptr, nullptr);` |
| ExecThunk | 283 | `*(char*)out = ExecFn(self, f, out);` |
| ExecThunk64 | 138 | `*(void**)out = ExecFn(self, f, out);` |
| ExecThunkInt | 98 | `*(int*)out = ExecFn(self, f, out);` |
| AllocVtbl | 76 | `if(p) { *(void**)p=vtbl; return p; } return nullptr;` |
| Alloc16Vtbl | 13 | Alloc(0x10) + vtable + zero |
| ScalarDtor | 6 | `*(void**)self=vtbl; if(flags&1) Free(self); return self;` |
| 其他 | 30 | unified/zeroinit/manual |

## 三、验证方法

```
1. cl.exe /O2 /GS- 编译重建源码
2. dumpbin /disasm 提取 .text 字节
3. 掩码三类重定位后逐字节比对:
   - E8/E9 rel32 (call/jmp)
   - 48/4C 8D/8B rel32 (rip 相对 lea/mov)
4. 长度必须相等
```

### 复现性抽查
```
StaticClass   40/40 (100%)
Reg5          40/40 (100%)
Reg7          40/40 (100%)
AllocVtbl     40/40 (100%)
ExecThunk64   40/40 (100%)
```

## 四、方法论

```
1. 形状聚类（按助记符序列分组）
2. 取最大类，手工读反汇编
3. 推导 C++ 源码形状
4. 编译 + 掩码比对单样本
5. 成功后批量比对全类（编译一次，比对极快）
6. 不匹配时先查掩码是否覆盖所有重定位形式
7. 特别注意: 条件正反写会改变尾声布局
```

## 五、关键经验

| 模式类型 | 覆盖率 |
|---|---|
| 固定模式（懒初始化、注册调用、exec thunk、Alloc+vtable）| 100% |
| 随数据结构变化的模式 | 0.2%–14% |

## 六、诚实边界

### 覆盖率的口径敏感性
"真函数"的定义会显著影响覆盖率:

| 口径 | 数量 | MATCH 覆盖率 |
|---|---|---|
| 宽松（首指令 push/sub + 末 ret + 任意长度）| 58,397 | **47.9%** |
| 严格（12-60 字节 + 首 push/sub + 末 ret）| 40,539 | **69.0%** |

宽松口径包含了大量尾声片段/边角函数；严格口径更接近"真正的完整函数"。
**两个数字都如实列出，不挑选好看的那个。**

### 未覆盖部分
剩余函数需要针对各自的数据结构逐个重建——这已超出模板化方法的范围。
