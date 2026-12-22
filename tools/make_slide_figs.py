"""
中間発表スライド用の図を作るスクリプト

使い方:
    python3 make_slide_figs.py 計算結果フォルダの親 出力フォルダ [1msの結果フォルダの親]

計算結果フォルダの親には F40_2000, D85_2000 など
(Results_acc.dat / profile_acc.dat が入ったフォルダ) がある前提。

出力:
    fig_sigma.png   スズの導電率と温度（Saha の式から）
    fig_exit.png    出口速度の時間推移（ファラデー 40 V と ダイアゴナル 85°）
    fig_inside.png  加速区間の中の速度分布（最終状態）
    fig_steady.png  0.3 ms と 1 ms の速度分布の比較（3つ目の引数があるとき）
"""
import os
import sys

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
from matplotlib import font_manager

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import saha_tin  # noqa: E402

for name in ["IPAGothic", "IPAexGothic", "Yu Gothic", "Hiragino Sans", "MS Gothic", "Noto Sans CJK JP"]:
    if any(f.name == name for f in font_manager.fontManager.ttflist):
        plt.rcParams["font.family"] = name
        break

plt.rcParams.update({
    "font.size": 15, "axes.spines.top": False, "axes.spines.right": False,
    "axes.edgecolor": "#666666", "axes.labelcolor": "#191919",
    "xtick.color": "#666666", "ytick.color": "#666666",
    "axes.grid": True, "grid.color": "#e6e6e6", "grid.linewidth": 0.8,
})
BLUE, ORANGE, AQUA = "#257de0", "#f47230", "#00b894"   # 1: ファラデー, 2: ダイアゴナル
TEXT2 = "#666666"


def fig_sigma(out):
    T = np.linspace(4000, 15000, 221)
    fig, ax = plt.subplots(figsize=(7.2, 4.6), dpi=200)
    for p, c, lab in [(1, AQUA, "1 Pa"), (10, BLUE, "10 Pa（基準）"), (100, ORANGE, "100 Pa")]:
        s = [saha_tin.conductivity(t, p)[0] for t in T]
        ax.plot(T, s, color=c, lw=2.5)
        ax.text(T[-1] + 150, s[-1], lab, color="#191919", va="center", fontsize=13)
    s0 = saha_tin.conductivity(7000, 10)[0]
    ax.plot([7000], [s0], "o", ms=10, color=BLUE, mec="white", mew=2, zorder=5)
    ax.annotate(f"基準ケース\n7000 K, 10 Pa\nσ ≈ {s0:,.0f} S/m", (7000, s0), (8300, 400),
                fontsize=13, arrowprops=dict(arrowstyle="-", color=TEXT2))
    ax.set_xlabel("温度 T [K]")
    ax.set_ylabel("導電率 σ [S/m]")
    ax.set_xlim(4000, 17000)
    ax.set_ylim(0, None)
    fig.tight_layout()
    fig.savefig(out)
    plt.close(fig)


def fig_exit(root, out):
    fig, ax = plt.subplots(figsize=(7.6, 4.6), dpi=200)
    for case, c, lab in [("F40_2000", BLUE, "ファラデー型 (40 V)"), ("D85_2000", ORANGE, "ダイアゴナル型 (85°)")]:
        a = np.loadtxt(os.path.join(root, case, "Results_acc.dat"), comments="#")
        t = a[:, 0] * 1e6
        ax.plot(t, a[:, 2], color=c, lw=2.5)
        ax.text(t[-1] + 4, a[-1, 2], f"{lab}\n{a[-1, 2]:,.0f} m/s", va="center", fontsize=13, color="#191919")
    ax.axhline(1000, color=TEXT2, lw=1.2, ls="--")
    ax.text(150, 930, "入口の速度 1000 m/s", color=TEXT2, fontsize=12)
    ax.set_xlabel("時間 [μs]")
    ax.set_ylabel("出口速度 [m/s]")
    ax.set_xlim(0, 400)
    ax.set_ylim(800, 2700)
    fig.tight_layout()
    fig.savefig(out)
    plt.close(fig)


def fig_inside(root, out):
    fig, ax = plt.subplots(figsize=(7.6, 4.6), dpi=200)
    ax.axvspan(40, 60, color="#f1f1f1", zorder=0)
    ax.text(50, 2650, "加速区間（磁場あり）", ha="center", color=TEXT2, fontsize=13)
    for case, c, lab in [("F40_2000", BLUE, "ファラデー型"), ("D85_2000", ORANGE, "ダイアゴナル型")]:
        a = np.loadtxt(os.path.join(root, case, "profile_acc.dat"), comments="#")
        z = a[:, 0] * 1e3
        ax.plot(z, a[:, 1], color=c, lw=2.5, label=lab)
    ax.annotate("入口ですぐに\n最大まで加速", (40.3, 2000), (22, 2250), fontsize=13,
                arrowprops=dict(arrowstyle="->", color=BLUE))
    ax.annotate("区間全体で\n少しずつ加速", (52, 1850), (62, 1350), fontsize=13,
                arrowprops=dict(arrowstyle="->", color=ORANGE))
    ax.set_xlabel("流れ方向の位置 z [mm]")
    ax.set_ylabel("速度 [m/s]")
    ax.set_xlim(0, 100)
    ax.set_ylim(800, 2800)
    ax.legend(loc="lower right", frameon=False, fontsize=13)
    fig.tight_layout()
    fig.savefig(out)
    plt.close(fig)


def fig_steady(root, longroot, out):
    """0.3 ms と 1 ms の速度分布を重ねて、定常かどうかを確かめる図"""
    fig, ax = plt.subplots(figsize=(7.6, 4.6), dpi=200)
    ax.axvspan(40, 60, color="#f1f1f1", zorder=0)
    ax.text(50, 2650, "加速区間", ha="center", color=TEXT2, fontsize=13)
    for case, c, lab in [("F40", BLUE, "ファラデー型"), ("D85", ORANGE, "ダイアゴナル型")]:
        for folder, ls, tlab in [(os.path.join(root, case + "_2000"), "--", "0.3 ms"),
                                 (os.path.join(longroot, case), "-", "1 ms")]:
            a = np.loadtxt(os.path.join(folder, "profile_acc.dat"), comments="#")
            ax.plot(a[:, 0] * 1e3, a[:, 1], color=c, lw=2.2, ls=ls, label=f"{lab}（{tlab}）")
    ax.annotate("上流だけ少し変化\n（圧力の波がさかのぼる）", (25, 1130), (5, 1600), fontsize=12,
                arrowprops=dict(arrowstyle="->", color=TEXT2))
    ax.annotate("加速区間・出口は\nほぼ同じ", (75, 2430), (66, 1750), fontsize=12,
                arrowprops=dict(arrowstyle="->", color=TEXT2))
    ax.set_xlabel("流れ方向の位置 z [mm]")
    ax.set_ylabel("速度 [m/s]")
    ax.set_xlim(0, 100)
    ax.set_ylim(800, 2800)
    ax.legend(loc="lower right", frameon=False, fontsize=11)
    fig.tight_layout()
    fig.savefig(out)
    plt.close(fig)


def main():
    root, outdir = sys.argv[1], sys.argv[2]
    os.makedirs(outdir, exist_ok=True)
    fig_sigma(os.path.join(outdir, "fig_sigma.png"))
    fig_exit(root, os.path.join(outdir, "fig_exit.png"))
    fig_inside(root, os.path.join(outdir, "fig_inside.png"))
    if len(sys.argv) > 3:   # 1 ms まで計算した結果のフォルダの親（F40, D85）
        fig_steady(root, sys.argv[3], os.path.join(outdir, "fig_steady.png"))


if __name__ == "__main__":
    main()
