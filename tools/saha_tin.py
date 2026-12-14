"""
スズ (Sn) プラズマの電離平衡 (Saha の式) と電気伝導率を計算するスクリプト

使い方:
    python3 saha_tin.py              # 代表的な条件の表を画面に出す
    python3 saha_tin.py --csv out.csv  # T × p の導電率表を CSV に書き出す
    python3 saha_tin.py --eos sn_eos.txt  # C コード (EOS.c) が読む 密度×温度 の表を書き出す

計算の中身:
  1. Saha の式 (Sn0 〜 Sn4+) を、全粒子の圧力 p と温度 T を与えて解き、
     各電離段の数密度と電子密度 n_e を求める（局所熱平衡 LTE を仮定）。
  2. 導電率 σ を、電子-イオン衝突 (Spitzer) と電子-中性原子衝突の
     2つの抵抗を足し合わせて求める:  1/σ = 1/σ_ei + 1/σ_en

データの出典:
  - 電離エネルギー: NIST Handbook of Basic Atomic Spectroscopic Data (Sn)
      Sn I 7.3439 eV, Sn II 14.6331 eV (Haris+ 2014), Sn III 30.506 eV, Sn IV 40.74 eV
  - 分配関数: 低いエネルギー準位だけを足し合わせた近似 (NIST ASD の準位)
  - 電子-イオン衝突: Spitzer の抵抗率 (NRL Plasma Formulary)
  - 電子-中性原子の運動量移行断面積 Q_en: 値が不確かなので引数で与える
      (既定 5e-19 m^2。Umer et al., Atoms 10, 78 (2022) の計算値で置き換えるのが望ましい)
"""
import argparse
import math

kB = 1.380649e-23      # [J/K]
e = 1.602176634e-19    # [C]
me = 9.1093837e-31     # [kg]
h = 6.62607015e-34     # [J s]
eps0 = 8.8541878128e-12
amu = 1.66053907e-27
M_SN = 118.71 * amu    # スズ原子の質量 [kg]

# 電離エネルギー [eV]: Sn0->Sn+, Sn+->Sn2+, Sn2+->Sn3+, Sn3+->Sn4+
CHI = [7.3439, 14.6331, 30.506, 40.74]

# 低い準位 (エネルギー [cm^-1], 統計重率 g)
LEVELS = [
    [(0.0, 1), (1691.8, 3), (3427.7, 5), (8613.0, 5), (17162.6, 1)],  # Sn I  5p2
    [(0.0, 2), (4251.5, 4)],                                          # Sn II 5p
    [(0.0, 1)],                                                       # Sn III 5s2
    [(0.0, 2)],                                                       # Sn IV 5s
    [(0.0, 1)],                                                       # Sn V  4d10
]
CM1_TO_EV = 1.239841984e-4


def partition(z, T):
    kT = kB * T / e
    return sum(g * math.exp(-E * CM1_TO_EV / kT) for E, g in LEVELS[z])


def saha_fractions(T, ne):
    """電子密度 ne を与えたときの各電離段の存在比 (合計 1)"""
    lam = (2.0 * math.pi * me * kB * T / h**2) ** 1.5
    kT = kB * T / e
    r = [1.0]
    for z in range(4):
        ratio = 2.0 * partition(z + 1, T) / partition(z, T) * lam * math.exp(-CHI[z] / kT) / ne
        r.append(r[-1] * ratio)
    s = sum(r)
    return [x / s for x in r]


def solve(T, p):
    """温度 T [K] と全圧 p [Pa] から、重粒子密度 nh・電子密度 ne・存在比を求める"""
    ntot = p / (kB * T)            # 電子も含めた全粒子数密度
    lo, hi = 1e-30 * ntot, ntot     # ne の範囲で二分法（対数で）
    for _ in range(200):
        ne = math.sqrt(lo * hi)
        f = saha_fractions(T, ne)
        zbar = sum(z * fz for z, fz in enumerate(f))
        nh = ntot - ne
        if ne > zbar * nh:
            hi = ne
        else:
            lo = ne
        if hi / lo < 1 + 1e-10:
            break
    nh = ntot / (1.0 + zbar)
    return nh, zbar * nh, f


def coulomb_log(T, ne, zeff):
    Te = kB * T / e  # [eV]
    ne_cc = ne * 1e-6
    if Te < 10.0 * zeff**2:
        L = 23.0 - math.log(math.sqrt(ne_cc) * zeff * Te**-1.5)
    else:
        L = 24.0 - math.log(math.sqrt(ne_cc) / Te)
    return max(L, 2.0)


def conductivity(T, p, Qen=5e-19):
    """導電率 σ [S/m] と途中の量を返す"""
    nh, ne, f = solve(T, p)
    if ne <= 0:
        return 0.0, nh, ne, f, 0.0
    zeff = sum(z * z * fz for z, fz in enumerate(f)) * nh / ne if ne > 0 else 1.0
    zeff = max(zeff, 1.0)
    Te = kB * T / e
    lnL = coulomb_log(T, ne, zeff)
    # Spitzer (NRL Formulary): eta = 5.2e-5 Z lnΛ / Te^1.5 [Ω m]
    sig_ei = Te**1.5 / (5.2e-5 * zeff * lnL)
    # 電子-中性原子: σ = ne e^2 / (me ν_en),  ν_en = n_n Q_en v_th
    nn = nh * f[0]
    vth = math.sqrt(8.0 * kB * T / (math.pi * me))
    nu_en = nn * Qen * vth
    sig_en = ne * e**2 / (me * nu_en) if nu_en > 0 else float("inf")
    sig = 1.0 / (1.0 / sig_ei + 1.0 / sig_en)
    return sig, nh, ne, f, lnL


def solve_rho(T, rho):
    """温度 T [K] と密度 rho [kg/m^3] から、電子密度 ne と存在比を求める"""
    nh = rho / M_SN
    lo, hi = 1e-40 * nh, 4.0 * nh
    for _ in range(300):
        ne = math.sqrt(lo * hi)
        f = saha_fractions(T, ne)
        zbar = sum(z * fz for z, fz in enumerate(f))
        if ne > zbar * nh:
            hi = ne
        else:
            lo = ne
        if hi / lo < 1 + 1e-12:
            break
    return nh, zbar * nh, f


def eos_point(T, rho, Qen=5e-19):
    """(T, rho) での 比内部エネルギー e [J/kg]、圧力 p [Pa]、導電率 σ [S/m]、電子密度 ne [m^-3]

    e = { 3/2 (1+Z) kT  +  Σ (電離段 z になるまでの電離エネルギーの合計) } / m_Sn
    （励起準位のエネルギーは小さいので省略）
    """
    nh, ne, f = solve_rho(T, rho)
    zbar = ne / nh
    p = (1.0 + zbar) * nh * kB * T
    eion = sum(fz * sum(CHI[:z]) for z, fz in enumerate(f)) * e  # [J/原子]
    eint = (1.5 * (1.0 + zbar) * kB * T + eion) / M_SN
    sig = conductivity(T, p, Qen)[0]
    return eint, p, sig, ne


def write_eos_table(path, Qen):
    """C の EOS.c が読む表を書き出す

    1行目: NR NT log10rho_min dlog10rho T_min dT
    以降  : 密度の番号 ir ごとに、温度の番号 it の順で  e[J/kg] p[Pa] sigma[S/m] ne[m^-3]
    """
    lr0, dlr, NR = -9.0, 0.1, 81     # 密度 1e-9 〜 1e-1 kg/m^3
    T0, dT, NT = 1000.0, 100.0, 491  # 温度 1000 〜 50000 K
    with open(path, "w") as fp:
        fp.write(f"{NR} {NT} {lr0} {dlr} {T0} {dT}\n")
        for ir in range(NR):
            rho = 10 ** (lr0 + dlr * ir)
            for it in range(NT):
                eint, p, sig, ne = eos_point(T0 + dT * it, rho, Qen)
                fp.write(f"{eint:.6e} {p:.6e} {sig:.6e} {ne:.6e}\n")
    print("wrote", path)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--csv", help="導電率表の出力先")
    ap.add_argument("--eos", help="C コード用の状態方程式表 (密度×温度) の出力先")
    ap.add_argument("--qen", type=float, default=5e-19, help="電子-中性原子の断面積 [m^2]")
    a = ap.parse_args()

    if a.eos:
        write_eos_table(a.eos, a.qen)
        return

    if a.csv:
        Ts = list(range(1500, 20001, 500)) + [25000, 30000, 35000, 40000]
        ps = [10 ** (k / 4) for k in range(-4, 21)]  # 0.1 Pa 〜 100 kPa（対数で等間隔）
        with open(a.csv, "w") as fp:
            fp.write("# Sn conductivity [S/m] by Saha+Spitzer, rows T[K], cols p[Pa]\n")
            fp.write("T\\p," + ",".join(f"{p:.4g}" for p in ps) + "\n")
            for T in Ts:
                fp.write(f"{T}," + ",".join(f"{conductivity(T, p, a.qen)[0]:.4e}" for p in ps) + "\n")
        print("wrote", a.csv)
        return

    print(f"{'T[K]':>7} {'T[eV]':>6} {'p[Pa]':>8} {'nh[m^-3]':>10} {'ne[m^-3]':>10} "
          f"{'Sn0':>6} {'Sn+':>6} {'Sn2+':>6} {'σ[S/m]':>9}")
    for p in [1.0, 10.0, 100.0, 1000.0]:
        for T in [2000, 3000, 4000, 5000, 6000, 8000, 10000, 15000, 20000]:
            s, nh, ne, f, _ = conductivity(T, p, a.qen)
            print(f"{T:7d} {kB*T/e:6.2f} {p:8.0f} {nh:10.2e} {ne:10.2e} "
                  f"{f[0]:6.3f} {f[1]:6.3f} {f[2]:6.3f} {s:9.3g}")
        print()


if __name__ == "__main__":
    main()
