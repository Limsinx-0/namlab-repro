# NAMLab Reproduction

复现 Zheng 等人发表于 IEEE TIP 2021 的工作：

> Hierarchical Image Segmentation Based on Nonsymmetry and Anti-Packing Pattern Representation Model

原文实现：<https://github.com/YunpingZheng/NAMLab>（MIT）

## 状态声明

**本仓库对应论文撰写时的状态，工作尚未全部完成。**

- 定量复现（区域指标、计算速度、内存占用）已完成，数据见 `results/`；
- 独立重实现 `src/` **仅覆盖流程的第一阶段（图像表示）**，尚未与官方实现完成端到端对拍，且该部分代码尚未经过编译验证；
- 其余三个阶段依赖作者发布的原始实现，以及本仓库 `patches/` 中的改动；
- 四个外部数据集（MSRCv2、SBD、VOC2012、NYUv2）未复现。

## 结果摘要

| 项目 | 结果 |
|---|---|
| 区域指标（BSDS300 + BSDS500，12 项 ODS/OIS） | 与原文三位小数内逐项一致，最大偏差 0.0004 |
| Average P（BSDS500） | 1450，原文 1473（-1.6%） |
| 内存标度律 | 斜率 0.692 KB/px，原文 0.727（相差 4.8%） |
| 实现层面的不一致 | 8 处，见 `docs/discrepancies.md` |

## 环境

- gcc 13.3.0，Release（`-O3`）
- OpenCV 4.6.0（仅图像编解码）
- MATLAB R2025b + Image Processing Toolbox（**仅用于 BSDS 官方评测**）
- Ubuntu（WSL2），BSDS500 数据集

## 复现步骤

1. 应用 `patches/` 中的改动后编译原始实现；
2. 批量运行，输出逐层标签 PNG；
3. 使用 `scripts/` 中的脚本完成 PNG 到 `.mat` 的转换、官方评测与结果汇总；
4. 将结果与原文表格比对，数据见 `results/`。

## 目录

    src/          独立重实现（仅第一阶段）
    scripts/      数据转换与评测脚本
    patches/      对官方实现的改动
    docs/         差异记录与参数表
    results/      复现数据（CSV）
    figs/         报告用图表

## 作者

Chen Weixing
