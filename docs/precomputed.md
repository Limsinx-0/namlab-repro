---
Created: 2026-12-14
Updated: 2026-12-14
---
# 与作者预计算结果的核对

## 来源

论文第 V 节：

> The C++ implementation of our proposed NAMLab algorithm and the precompiled
> results are available at https://github.com/YunpingZheng/NAMLab.

仓库 main 分支随附以下文件（2026-12 核对）：

| 文件 | 大小（字节） | 说明 |
|---|---:|---|
| `BSDS500.zip` | 23 271 608 | BSDS500 图像 |
| `precomputedResults-Part1.zip` | 23 980 571 | 预计算结果第一卷 |
| `precomputedResults-Part2.zip` | 24 035 460 | 预计算结果第二卷 |
| `precomputedResults-Part3.zip` | 23 545 295 | 预计算结果第三卷 |
| `NAMLab.zip` | 173 045 | 源码（Linux / Windows） |
| `README.md`、`LICENSE` | — | 使用说明与 MIT 许可 |

`README.md` 的用法行：

    ./run_dataset ../BSDS500/images ../BSDS500/precomputedResults 0 60

`run_dataset` 的第 3 个参数 `mode` 取 0 时只写出 `.mat`（不输出标注图），第 4 个参数 `saveHir` 为保存层数；因此 `precomputedResults` 就是作者那次运行的 `.mat` 输出目录。

## 内容与格式

- Part1 含 67 个 `.mat`，文件名 `100007` … `97010`，均为 BSDS500 test 集命名（BSDS500 test 共 200 张，推测三卷合计为其 test 集；Part2、Part3 尚未核对）。
- 每个 `.mat` 含变量 `segs`，**1×60 cell**；cell 内是 uint8 标签图（如 `100007` 为 321×481），索引 0 为区域数最少的一层（1 个区域），索引 59 有 60 个区域。
- 本文转存的是 **60×1 cell**，内容相同，只是保存朝向不同。

## 比对方法与结果（Part1）

脚本 `scripts/compare_precomputed.py` 逐文件、逐层比较标签数组：

- `np.array_equal` 为 True：完全一致；
- 不等时再判断是否只是标签编号不同（同一像素划分）；
- 结果写入 `results/verify_precomputed_part1.csv`。

结果（2026-12-14，67 张图）：

| 项目 | 数值 |
|---|---:|
| 文件数 | 67 |
| 每图层数 | 60（作者与本文相同） |
| 完全一致层 | 4,020 / 4,020 |
| 同划分但编号不同层 | 0 |
| 不一致层 | 0 |

即作者发布的 BSDS500 Part1 预计算结果与本文输出**逐层、逐像素完全一致**（标签编号也相同）。

## 意义与限制

- 说明本仓库的改动（移除 MATLAB 构建依赖、`convertToMat.h` 改为输出 16 位 PNG）没有改变分割结果；这比区域指标的数值吻合更强。
- 预计算结果只覆盖 BSDS500（test）；BSDS300、SBD、MSRCv2、VOC2012、NYUv2 没有可对拍的发布结果，需自行获取图像与标注后在本地重跑。
- 示例图 `1.jpg` 不在 BSDS500 test 中，故该核对不能解释论文 Fig. 4 / Fig. 5 的 27,195 / 9,483 区块数（见报告第 5 章差异分析）。
- Part2、Part3 尚未核对。
