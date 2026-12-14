"""
シミュレーション結果をグラフ (PNG) にするスクリプト

使い方:
    # 出口速度の時間推移（いくつかのケースを重ねて描く）
    python3 plot_results.py exit  ケース1のフォルダ ケース2のフォルダ ... -o exit_velocity.png

    # 速度分布 u(z) の時間変化（1つのケースの snap_acc.dat を、時刻ごとに色を変えて描く）
    python3 plot_results.py snap  ケースのフォルダ -o snapshots.png

    # 格子の細かさによる違い（出口速度と効率）
    python3 plot_results.py exit  F40_1000 F40_2000 F40_4000 -o grid_F40.png

各フォルダには、シミュレーションが出力した Results_acc.dat / snap_acc.dat が入っている前提。
凡例の名前は、フォルダ名か --labels で指定する。

必要なもの: numpy, matplotlib  (pip install numpy matplotlib)
"""
import argparse
import os

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

# 日本語が表示できるフォントを探す（なければ英語のまま）
for name in ["IPAGothic", "IPAexGothic", "Yu Gothic", "Hiragino Sans", "MS Gothic", "Noto Sans CJK JP"]:
    from matplotlib import font_manager
    if any(f.name == name for f in font_manager.fontManager.ttflist):
        plt.rcParams["font.family"] = name
        break

COLORS = ["#0f6f86", "#ff2e7e", "#7a5cc7", "#e39b1b", "#2a9d5b", "#555555"]


def load_acc(folder):
    """Results_acc.dat を読む。列: 時間, 入口速度, 出口速度, 出口温度, 質量流量, 投入電力, 推力, 仕事率, ジュール熱, 効率, 電流, 電圧"""
    a = np.loadtxt(os.path.join(folder, "Results_acc.dat"), comments="#")
    return a


def plot_exit(folders, labels, out):
    fig, ax = plt.subplots(1, 2, figsize=(11, 4.2))
    for k, (f, lab) in enumerate(zip(folders, labels)):
        a = load_acc(f)
        t = a[:, 0] * 1e6
        c = COLORS[k % len(COLORS)]
        ax[0].plot(t, a[:, 2], color=c, lw=2, label=lab)
        eff = np.where(a[:, 5] > 0, a[:, 9], np.nan) * 100
        ax[1].plot(t, eff, color=c, lw=2, label=lab)
    ax[0].axhline(load_acc(folders[0])[0, 1], color="0.5", ls=":", lw=1)
    ax[0].set_xlabel("時間 [μs]")
    ax[0].set_ylabel("出口速度 [m/s]")
    ax[0].set_title("出口速度の時間推移")
    ax[1].set_xlabel("時間 [μs]")
    ax[1].set_ylabel("効率 [%]")
    ax[1].set_title("効率（ガスを押す仕事率 ÷ 投入電力）")
    ax[1].set_ylim(0, 105)
    for x in ax:
        x.grid(alpha=0.3)
        x.legend(frameon=False)
    fig.tight_layout()
    fig.savefig(out, dpi=150)
    print("wrote", out)


def plot_snap(folder, label, out, every):
    blocks = open(os.path.join(folder, "snap_acc.dat")).read().strip().split("\n\n")
    data = []
    for b in blocks:
        rows = [l for l in b.split("\n") if l.strip() and not l.startswith("#")]
        if rows:
            data.append(np.loadtxt(rows))
    data = data[::every]
    cmap = plt.get_cmap("viridis")
    fig, ax = plt.subplots(figsize=(8, 4.5))
    for k, d in enumerate(data):
        c = cmap(k / max(len(data) - 1, 1))
        ax.plot(d[:, 1] * 1e3, d[:, 2], color=c, lw=1.6, label=f"{d[0, 0]*1e6:.0f} μs")
    ax.set_xlabel("位置 z [mm]")
    ax.set_ylabel("速度 u [m/s]")
    ax.set_title(f"速度分布の時間変化（{label}）")
    ax.grid(alpha=0.3)
    ax.legend(frameon=False, ncol=2, fontsize=8, loc="upper left")
    fig.tight_layout()
    fig.savefig(out, dpi=150)
    print("wrote", out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("kind", choices=["exit", "snap"])
    ap.add_argument("folders", nargs="+")
    ap.add_argument("--labels", nargs="*")
    ap.add_argument("-o", "--out", default="plot.png")
    ap.add_argument("--every", type=int, default=2, help="snap: 何枚に1枚描くか")
    a = ap.parse_args()
    labels = a.labels if a.labels else [os.path.basename(os.path.normpath(f)) for f in a.folders]
    if a.kind == "exit":
        plot_exit(a.folders, labels, a.out)
    else:
        plot_snap(a.folders[0], labels[0], a.out, a.every)


if __name__ == "__main__":
    main()
