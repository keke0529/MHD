"""
卒業論文用の図（PDF）を作るスクリプト

使い方:
    python3 make_thesis_figs.py 格子2000の結果フォルダの親 出力フォルダ

    格子2000の結果フォルダの親: F40_2000, D85_2000 など（Results_acc.dat, profile_acc.dat 入り）
    スイープ結果は results/step3_summary.csv（格子1000）を読む

卒論ガイドの図のルールに合わせている:
    - グラフの上に表題を入れない（キャプションが表題の役割）
    - 軸ラベルは「物理量 [単位]」
    - 系列が複数なら凡例を付け、白黒でも区別できるよう線種・マーカーを変える
    - 図の中に解釈（「〜で加速」など）を書き込まない（解釈は考察に書く）

出力:
    fig_sigma.pdf     スズの導電率と温度（Saha の式）
    fig_exit.pdf      出口速度の時間変化（ファラデー 40 V, ダイアゴナル 85°）
    fig_profile.pdf   速度の位置分布（t = 0.3 ms）
    fig_sweep_F.pdf   ファラデー型: 電圧と出口速度・効率
    fig_sweep_D.pdf   ダイアゴナル型: 接続角度と出口速度・効率
"""
import csv
import os
import sys

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
from matplotlib import font_manager

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import saha_tin  # noqa: E402

for name in ["IPAGothic", "IPAexGothic", "Yu Gothic", "Hiragino Sans", "MS Gothic", "Noto Sans CJK JP"]:
    if any(f.name == name for f in font_manager.fontManager.ttflist):
        plt.rcParams["font.family"] = name
        break
plt.rcParams.update({
    "font.size": 11, "pdf.fonttype": 42, "axes.grid": True,
    "grid.color": "#dddddd", "grid.linewidth": 0.6,
    "axes.spines.top": False, "axes.spines.right": False,
    "legend.frameon": False,
})
K = "black"
SIZE = (5.6, 3.5)   # [inch] 本文幅の 8 割程度で読める大きさ

H_CH = 0.02   # 電極間距離 [m]
B0 = 1.0      # 磁束密度 [T]


def save(fig, path):
    fig.tight_layout()
    fig.savefig(path)
    plt.close(fig)


def fig_sigma(out):
    T = np.linspace(4000, 15000, 221)
    fig, ax = plt.subplots(figsize=SIZE)
    for p, ls, lab in [(1, ":", "1 Pa"), (10, "-", "10 Pa"), (100, "--", "100 Pa")]:
        ax.plot(T, [saha_tin.conductivity(t, p)[0] for t in T], color=K, ls=ls, lw=1.5, label=f"圧力 {lab}")
    s0 = saha_tin.conductivity(7000, 10)[0]
    ax.plot([7000], [s0], "o", color=K, ms=6, mfc="white", label="基準条件（7000 K, 10 Pa）")
    ax.set_xlabel("温度 [K]")
    ax.set_ylabel("導電率 [S/m]")
    ax.set_xlim(4000, 15000)
    ax.set_ylim(0, None)
    ax.legend(loc="lower right")
    save(fig, out)


def fig_exit(root, out):
    fig, ax = plt.subplots(figsize=SIZE)
    for case, ls, lab in [("F40_2000", "-", "ファラデー型（V = 40 V）"),
                          ("D85_2000", "--", "ダイアゴナル型（θ = 85°）")]:
        a = np.loadtxt(os.path.join(root, case, "Results_acc.dat"), comments="#")
        ax.plot(a[:, 0] * 1e6, a[:, 2], color=K, ls=ls, lw=1.5, label=lab)
    ax.set_xlabel("時間 [μs]")
    ax.set_ylabel("出口速度 [m/s]")
    ax.set_xlim(0, 300)
    ax.set_ylim(800, 2700)
    ax.legend(loc="lower right")
    save(fig, out)


def fig_profile(root, out):
    fig, ax = plt.subplots(figsize=SIZE)
    ax.axvspan(40, 60, color="#e6e6e6", zorder=0, lw=0)
    for case, ls, lab in [("F40_2000", "-", "ファラデー型（V = 40 V）"),
                          ("D85_2000", "--", "ダイアゴナル型（θ = 85°）")]:
        a = np.loadtxt(os.path.join(root, case, "profile_acc.dat"), comments="#")
        ax.plot(a[:, 0] * 1e3, a[:, 1], color=K, ls=ls, lw=1.5, label=lab)
    ax.set_xlabel("位置 [mm]")
    ax.set_ylabel("速度 [m/s]")
    ax.set_xlim(0, 100)
    ax.set_ylim(800, 2700)
    ax.legend(loc="lower right")
    save(fig, out)


def load_sweep():
    rows = {}
    with open(os.path.join(HERE, "..", "results", "step3_summary.csv")) as f:
        for r in csv.DictReader(f):
            rows[r["case"]] = r
    return rows


def fig_sweep_F(out):
    rows = load_sweep()
    V = np.array([30, 40, 60, 80])
    u = np.array([float(rows[f"F{v}"]["u_out[m/s]"]) for v in V])
    eff = np.array([float(rows[f"F{v}"]["efficiency"]) for v in V]) * 100
    fig, (a1, a2) = plt.subplots(1, 2, figsize=(SIZE[0] * 1.25, SIZE[1]))
    vv = np.linspace(20, 90, 2)
    a1.plot(vv, vv / (H_CH * B0), color=K, ls="--", lw=1.0, label="u = V/(hB)")
    a1.plot(V, u, "o", color=K, ms=6, mfc="white", label="計算結果")
    a1.set_xlabel("電極間電圧 [V]")
    a1.set_ylabel("出口速度 [m/s]")
    a1.legend(loc="upper left")
    a2.plot(V, eff, "s-", color=K, ms=5, mfc="white", lw=1.0)
    a2.set_xlabel("電極間電圧 [V]")
    a2.set_ylabel("効率 [%]")
    a2.set_ylim(75, 100)
    for a, t in [(a1, "(a)"), (a2, "(b)")]:
        a.set_xlim(20, 90)
        a.text(0.5, -0.32, t, transform=a.transAxes, ha="center")
    fig.tight_layout()
    fig.subplots_adjust(bottom=0.25)
    fig.savefig(out)
    plt.close(fig)


def fig_sweep_D(out):
    rows = load_sweep()
    th = np.array([70, 75, 80, 85, 89])
    u = np.array([float(rows[f"D{t}"]["u_out[m/s]"]) for t in th])
    eff = np.array([float(rows[f"D{t}"]["efficiency"]) for t in th]) * 100
    fig, (a1, a2) = plt.subplots(1, 2, figsize=(SIZE[0] * 1.25, SIZE[1]))
    a1.plot(th, u, "o-", color=K, ms=6, mfc="white", lw=1.0)
    a1.set_xlabel("接続角度 [°]")
    a1.set_ylabel("出口速度 [m/s]")
    a1.set_ylim(2300, 2600)
    a2.plot(th, eff, "s-", color=K, ms=5, mfc="white", lw=1.0)
    a2.set_xlabel("接続角度 [°]")
    a2.set_ylabel("効率 [%]")
    a2.set_ylim(75, 100)
    for a, t in [(a1, "(a)"), (a2, "(b)")]:
        a.set_xlim(68, 90)
        a.text(0.5, -0.32, t, transform=a.transAxes, ha="center")
    fig.tight_layout()
    fig.subplots_adjust(bottom=0.25)
    fig.savefig(out)
    plt.close(fig)


def main():
    root, outdir = sys.argv[1], sys.argv[2]
    os.makedirs(outdir, exist_ok=True)
    fig_sigma(os.path.join(outdir, "fig_sigma.pdf"))
    fig_exit(root, os.path.join(outdir, "fig_exit.pdf"))
    fig_profile(root, os.path.join(outdir, "fig_profile.pdf"))
    fig_sweep_F(os.path.join(outdir, "fig_sweep_F.pdf"))
    fig_sweep_D(os.path.join(outdir, "fig_sweep_D.pdf"))


if __name__ == "__main__":
    main()
