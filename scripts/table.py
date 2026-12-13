#!/usr/bin/env python3
import csv, argparse

def load(p):
    with open(p, newline='', encoding='utf-8') as f:
        return list(csv.reader(f))

def to_md(rows):
    n = len(rows[0]); out = ['| ' + ' | '.join(rows[0]) + ' |',
                             '|' + '|'.join(['l'] * n) + '|']
    out += ['| ' + ' | '.join(r) + ' |' for r in rows[1:]]
    return '\n'.join(out)

def to_tsv(rows):
    return '\n'.join('\t'.join(r) for r in rows)

def to_tex(rows, cap, lab):
    n = len(rows[0])
    L = [r'\begin{table}[t]', r'\centering', r'\caption{%s}' % cap,
         r'\label{%s}' % lab, r'\begin{tabular}{' + '|' + 'c|' * n + '}', r'\hline',
         ' & '.join(rows[0]) + r' \\', r'\hline']
    L += [' & '.join(r) + r' \\' for r in rows[1:]]
    L += [r'\hline', r'\end{tabular}', r'\end{table}']
    return '\n'.join(L)

ap = argparse.ArgumentParser()
ap.add_argument('csv')
ap.add_argument('--fmt', choices=['md', 'tsv', 'tex'], default='tsv')
ap.add_argument('--caption', default='')
ap.add_argument('--label', default='tab:x')
a = ap.parse_args()
rows = load(a.csv)
for i, r in enumerate(rows):
    if len(r) != len(rows[0]):
        raise SystemExit(f'{a.csv}:{i+1} 列数 {len(r)} != 表头 {len(rows[0])}')
print(to_md(rows) if a.fmt == 'md' else to_tsv(rows) if a.fmt == 'tsv' else to_tex(rows, a.caption, a.label))
