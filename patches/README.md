---
Created: 2026-12-14
---
# 补丁说明

`patches/` 中的 4 个补丁把作者发布版(NAMLab,2021-01)改造成**不依赖 MATLAB、
直接输出逐层标签 PNG** 的版本。生成方式:

    diff -u --strip-trailing-cr 原版/Linux/文件 本仓库使用版/Linux/文件

## 为什么必须改

1. **去掉 MATLAB 依赖**(`CMakeLists.txt`, `scanning.cpp`)
   原版 CMakeLists 用 `find_package(Matlab REQUIRED)`,并链接
   `libmat.so`;`convertToMat.h` 与 `scanning.cpp` 直接 `#include <mat.h>`,
   结果文件是 `.mat` cell。论文的评测确实是在 MATLAB R2015b 下做的,
   但这意味着**没有 MATLAB 就无法编译**,更无法批量跑数据集。

2. **改为输出 16-bit PNG**(`convertToMat.h`)
   保持原版 cell 顺序(cell 0 = `map.back()`),每层写一张
   `<stem>_Hier_<k>_Label.png`。之后用 MATLAB 官方 BSR bench 读 PNG
   还原成 cell,再做评测——评测环节仍然用 MATLAB,只是 C++ 侧解耦。

3. **加统计输出与初始分区可视化**(`NAM.cpp`)
   打印 `representation` 后的块数、`mergence` 后的区域数,以及初始块的
   面积直方图;输出 `initial_edges.png`、`initial_blocks.png`。这是为了
   对照论文 Fig.4(b)(c),**不改变算法行为**。

## 如何应用

在 `Source Codes/Linux/` 目录下:

    patch -p1 < patches/CMakeLists.txt.diff
    patch -p1 < patches/NAM.cpp.diff
    patch -p1 < patches/convertToMat.h.diff
    patch -p1 < patches/scanning.cpp.diff

然后:

    mkdir build && cd build
    cmake -DCMAKE_BUILD_TYPE=Release .. && make -j

`run_demo.cpp` 未改动(用户传入参数的方法、默认参数值都与原版一致)。

## 注意

- 补丁用 `--strip-trailing-cr` 生成:原版源码是 CRLF 行尾,
  直接 `patch` 可能因行尾差异失败。若失败,先 `dos2unix` 源文件。
- 除上述 4 个文件外,`patches/` **不含**任何算法层面的修改。
  本仓库报告的所有数字都是在"仅做上述改造"的代码上跑出来的。
