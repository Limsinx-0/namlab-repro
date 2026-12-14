# NAMLab Reproduction

复现 Zheng 等人发表于 IEEE TIP 2021 的工作：

> Hierarchical Image Segmentation Based on Nonsymmetry and Anti-Packing Pattern Representation Model

原文实现：<https://github.com/YunpingZheng/NAMLab>（MIT）

## 状态声明

**本仓库对应论文撰写时的状态，工作尚未全部完成。**

- 定量复现（区域指标、计算速度、内存占用）已完成，数据见 `results/`；区域指标覆盖 BSDS300、BSDS500（表 3.1 / `results/table2_region.csv`）以及 SBD、MSRCv2、VOC2012、NYUv2 四个外部数据集（报告表 3.3）；
- 独立重实现 `src/` **仅覆盖流程的第一阶段（图像表示）**，尚未与官方实现完成端到端对拍，且该部分代码尚未经过编译验证；
- 其余三个阶段依赖作者发布的原始实现，以及本仓库 `patches/` 中的改动；
- 已核对作者仓库随附的 BSDS500 预计算结果：首卷（67 张图 × 60 层）与本文输出逐层完全一致，详见 `docs/precomputed.md`。

## 结果摘要

| 项目 | 结果 |
|---|---|
| 区域指标（BSDS300 + BSDS500，12 项 ODS/OIS） | 与原文三位小数内逐项一致，最大偏差 0.0004 |
| 区域指标（SBD、MSRCv2、NYUv2、VOC2012，报告表 3.3） | SBD、MSRCv2 各 6 项全部一致；NYUv2 4 项精确、VI 差 0.008 / 0.004；VOC2012 较弱（ground truth 构造差异） |
| Average P（BSDS500） | 1450，原文 1473（-1.6%） |
| 内存标度律 | 斜率 0.692 KB/px，原文 0.727（相差 4.8%） |
| 实现层面的不一致 | 9 处，见 `docs/discrepancies.md` |
| 与作者预计算结果的核对（BSDS500 test 首卷 67 张） | 67 张 × 60 层逐层完全一致（4,020 / 4,020，0 差异） |

## 作者仓库的实际内容

论文第 V 节称实现与预计算结果发布于 <https://github.com/YunpingZheng/NAMLab>。仓库 main 分支共 8 个文件：

| 文件 | 大小 | 内容 |
|---|---|---|
| `NAMLab.zip` | 173 KB | 源码（Linux / Windows） |
| `BSDS500.zip` | 23.3 MB | BSDS500 图像 |
| `precomputedResults-Part1/2/3.zip` | 各约 24 MB | `run_dataset` mode 0 在 BSDS500 上的输出（`.mat` 层级标签），按 GitHub 单文件 25 MB 上限分卷 |
| `README.md`、`LICENSE` | — | 使用说明与 MIT 许可 |

**预计算结果只覆盖 BSDS500**：Part1 含 67 个 `.mat`，文件名均为 BSDS500 test 集图像（`100007` … `97010`）；推测三卷合计为 test 集 200 张（Part2、Part3 尚未核对）。其余数据集（BSDS300、SBD、MSRCv2、VOC2012、NYUv2）在作者仓库中既无图像也无结果，需自行从原始来源获取并在本地重跑。详见 `docs/precomputed.md`。

## 环境

- gcc 13.3.0，Release（`-O3`）
- OpenCV 4.6.0（仅图像编解码）
- MATLAB R2025b + Image Processing Toolbox（**仅用于 BSDS 官方评测**）
- Ubuntu（WSL2）
- 数据集：BSDS500、BSDS300、SBD、MSRCv2、VOC2012、NYUv2

## 复现步骤

1. 应用 `patches/` 中的改动后编译原始实现；
2. 批量运行，输出逐层标签 PNG；
3. 使用 `scripts/` 中的脚本完成 PNG 到 `.mat` 的转换、官方评测与结果汇总；
4. 将结果与原文表格比对，数据见 `results/`；
5. 可选的交叉核对：用 `scripts/compare_precomputed.py` 将本文的 `.mat` 与作者发布的预计算结果逐层比对，记录见 `results/verify_precomputed_part1.csv`。

## 目录

    src/          独立重实现（仅第一阶段）
    scripts/      数据转换、评测与比对脚本
    patches/      对官方实现的改动
    docs/         差异记录、参数表与预计算结果核对记录
    results/      复现数据（CSV）
    figs/         报告用图表

## 作者

Chen Weixing
