#!/usr/bin/env python3
"""与作者发布的预计算结果逐层比对。

用法:
    python compare_precomputed.py <作者目录> <本文目录> [-o 输出.csv]

<作者目录> 为解压后的 precomputedResults-PartN 目录（*.mat）；
<本文目录> 为本文输出的 .mat 目录（文件名一一对应）。
两个 .mat 均含变量 segs（cell 数组），cell 内为 uint8 标签图，
索引 0 为区域数最少的一层。

判定口径:
- 完全一致: 两层标签图逐像素相同（np.array_equal）
- 同划分:   像素划分相同，但标签编号不同
- 不一致:   其余情况（含形状不同、层数不同）

依赖: numpy, scipy
"""
import argparse
import csv
import os
import sys

import numpy as np
from scipy.io import loadmat


def load_layers(path):
    segs = loadmat(path)["segs"]
    return [np.asarray(segs.flat[i]) for i in range(segs.size)]


def same_partition(a, b):
    """a、b 是否只差标签编号（同一像素划分）。"""
    a = a.ravel()
    b = b.ravel()
    ua, ia = np.unique(a, return_inverse=True)
    ub, ib = np.unique(b, return_inverse=True)
    if len(ua) != len(ub):
        return False
    pairs = np.unique(np.stack([ia, ib], 1), axis=0)
    return len(pairs) == len(ua)


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("author_dir")
    ap.add_argument("our_dir")
    ap.add_argument("-o", "--output", default=None)
    args = ap.parse_args()

    names = sorted(f[:-4] for f in os.listdir(args.author_dir)
                   if f.endswith(".mat"))

    rows = []
    tot_files = tot_layers = tot_exact = tot_part = tot_diff = 0
    for n in names:
        p_our = os.path.join(args.our_dir, n + ".mat")
        if not os.path.exists(p_our):
            print("MISSING in ours: %s" % n)
            rows.append((n, "", "", "", "", "", "缺少"))
            continue
        ca = load_layers(os.path.join(args.author_dir, n + ".mat"))
        cb = load_layers(p_our)
        ne = npart = ndiff = 0
        for i in range(min(len(ca), len(cb))):
            x, y = ca[i], cb[i]
            if x.shape != y.shape:
                ndiff += 1
            elif np.array_equal(x, y):
                ne += 1
            elif same_partition(x, y):
                npart += 1
            else:
                ndiff += 1
        ndiff += abs(len(ca) - len(cb))
        if ndiff:
            status = "存在差异"
        elif npart:
            status = "同划分"
        else:
            status = "完全一致"
        rows.append((n, len(ca), len(cb), ne, npart, ndiff, status))
        tot_files += 1
        tot_layers += len(ca)
        tot_exact += ne
        tot_part += npart
        tot_diff += ndiff

    if args.output:
        with open(args.output, "w", newline="", encoding="utf-8") as f:
            w = csv.writer(f)
            w.writerow(["图像", "作者层数", "本文层数", "完全一致层",
                        "同划分层", "不一致层", "结论"])
            w.writerows(rows)

    print("files=%d layers=%d exact=%d partition_only=%d different=%d"
          % (tot_files, tot_layers, tot_exact, tot_part, tot_diff))
    return 0 if tot_diff == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
