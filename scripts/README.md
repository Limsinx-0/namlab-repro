---
Created: 2026-12-14
Updated: 2026-12-14
---
# 脚本说明

## table.py

把 `results/` 里的 CSV 渲染成报告用的表。用法:

    python3 table.py results/table2_region.csv                 # markdown
    python3 table.py results/table4_speed.csv --fmt tsv        # 贴进 WPS
    python3 table.py results/table5_memory.csv --fmt tex       # 生成 LaTeX

`--fmt tsv` 的输出去掉分隔线,直接选中粘贴到 WPS 表格里即可成表。

## compare_precomputed.py

把作者发布的预计算结果（解压后的 `precomputedResults-PartN/*.mat`）与本文的
`.mat` 逐层比对。用法:

    python3 scripts/compare_precomputed.py <作者目录> <本文目录> -o results/verify_precomputed_part1.csv

需要 numpy、scipy。判定口径与结果说明见 `docs/precomputed.md`。

## 未随仓库提供的脚本

以下步骤在本机上是用命令行直接完成的,没有沉淀成脚本,列出以便复现:

1. **批量跑数据集**:官方附带的 `run_dataset` 接受图像列表,
   逐张调用 `run_demo` 的同一套流程,每张图输出一层目录的 PNG。
   本工作用它跑完 BSDS500 全部的 500 张图(200 张 test + 100 张 val +
   200 张 train),共 30 000 张标签 PNG；后又跑完 BSDS300、SBD、MSRCv2、
   VOC2012、NYUv2 五个数据集。

2. **PNG → `.mat` cell**:读入 `*_Hier_*_Label.png`,按层号拼成
   `segs` cell 数组(MATLAB,每张图一个 `.mat`)。

3. **BSDS 官方评测**:用 BSDS500 自带的 `bench` 包
   (`/path/to/BSR/bench/bench_bow.m` 及其依赖),按论文的
   ODS/OIS 与 Average Precision 口径统计。

4. **内存采样**:`watch -n 0.1 'grep VmRSS /proc/<pid>/status'`,
   取全过程最大值。

这几步本身是"调用现有工具",脚本化收益不大;真正需要留档的是
**参数取值**(见 `docs/params.md`)与**结果**(见 `results/`)。

## 运行环境

- gcc 13.3.0,Release(`-O3`)
- OpenCV 4.6.0(仅图像编解码)
- MATLAB R2025b + Image Processing Toolbox(仅评测)
- Ubuntu 24.04 (WSL2)

论文原文环境为 Intel Core i3-6300 3.8 GHz / 8 GB / gcc 7.4.0 / MATLAB R2015b,
因此表 4.1 的速度是跨平台对比,只能看量级与比例,不能看绝对值。
