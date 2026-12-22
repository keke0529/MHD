import copy
import re
import sys

from pptx import Presentation
from pptx.dml.color import RGBColor
from pptx.enum.shapes import MSO_SHAPE
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR
from pptx.util import Inches, Pt, Emu

SRC, OUT, FIG = sys.argv[1], sys.argv[2], sys.argv[3]
p = Presentation(SRC)
LAY = {l.name: l for l in p.slide_layouts}
RED = RGBColor(0xE0, 0x00, 0x00)
BLACK = RGBColor(0x19, 0x19, 0x19)
GRAY = RGBColor(0x66, 0x66, 0x66)
BLUE = RGBColor(0x25, 0x7D, 0xE0)
ORANGE = RGBColor(0xF4, 0x72, 0x30)
LIGHT = RGBColor(0xF2, 0xF2, 0xF2)
HEAD = RGBColor(0x33, 0x5B, 0x74)   # テーマの dk2


def runs(par, text, size, color=BLACK, bold=False):
    """**強調** を赤太字にする"""
    for i, part in enumerate(re.split(r"\*\*", text)):
        if not part:
            continue
        r = par.add_run()
        r.text = part
        r.font.size = Pt(size)
        r.font.bold = bold or (i % 2 == 1)
        r.font.color.rgb = RED if i % 2 == 1 else color


def textbox(slide, x, y, w, h, lines, size=20, color=BLACK, space=6, align=None, anchor=None):
    tb = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = tb.text_frame
    tf.word_wrap = True
    if anchor:
        tf.vertical_anchor = anchor
    for i, line in enumerate(lines):
        par = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        sz = size
        if isinstance(line, tuple):
            line, sz = line
        runs(par, line, sz, color)
        par.space_after = Pt(space)
        if align:
            par.alignment = align
    return tb


def formula(slide, x, y, w, h, spec, size=24, color=BLACK, bold=False):
    """_{..} を下付き、^{..} を上付きにして数式を書く"""
    tb = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = tb.text_frame
    tf.word_wrap = True
    tf.vertical_anchor = MSO_ANCHOR.MIDDLE
    par = tf.paragraphs[0]
    par.alignment = PP_ALIGN.LEFT
    for m in re.finditer(r"([_^])\{([^}]*)\}|([^_^]+)", spec):
        r = par.add_run()
        r.font.size = Pt(size)
        r.font.bold = bold
        r.font.color.rgb = color
        r.font.name = "Cambria Math"
        if m.group(3) is not None:
            r.text = m.group(3)
        else:
            r.text = m.group(2)
            r.font._element.set("baseline", "-25000" if m.group(1) == "_" else "30000")
    return tb


def new_slide(title, notes, layout="タイトルのみ"):
    s = p.slides.add_slide(LAY[layout])
    s.shapes.title.text = title
    s.notes_slide.notes_text_frame.text = notes
    return s


def box(slide, shape, x, y, w, h, fill=None, line=None, lw=1.25):
    sh = slide.shapes.add_shape(shape, Inches(x), Inches(y), Inches(w), Inches(h))
    if fill is None:
        sh.fill.background()
    else:
        sh.fill.solid()
        sh.fill.fore_color.rgb = fill
    if line is None:
        sh.line.fill.background()
    else:
        sh.line.color.rgb = line
        sh.line.width = Pt(lw)
    sh.shadow.inherit = False
    return sh


def table(slide, x, y, w, rows, colw, size=16, rowh=0.5, first_col_bold=True):
    nr, nc = len(rows), len(rows[0])
    t = slide.shapes.add_table(nr, nc, Inches(x), Inches(y), Inches(w), Inches(rowh * nr)).table
    for j, cw in enumerate(colw):
        t.columns[j].width = Inches(cw)
    for i, row in enumerate(rows):
        t.rows[i].height = Inches(rowh)
        for j, val in enumerate(row):
            c = t.cell(i, j)
            c.text = ""
            c.vertical_anchor = MSO_ANCHOR.MIDDLE
            par = c.text_frame.paragraphs[0]
            head = i == 0
            runs(par, val, size, RGBColor(0xFF, 0xFF, 0xFF) if head else BLACK,
                 bold=head or (j == 0 and first_col_bold))
            par.alignment = PP_ALIGN.CENTER if (j > 0 or head) else PP_ALIGN.LEFT
            c.fill.solid()
            c.fill.fore_color.rgb = HEAD if head else (LIGHT if i % 2 == 0 else RGBColor(0xFF, 0xFF, 0xFF))
            c.margin_left = c.margin_right = Inches(0.08)
    return t


# ---------------------------------------------------------------- 表紙
s = new_slide("BEUV光源のデブリ対策に向けた\nMHD加速機による排出装置の検討", "", layout="タイトル スライド")
for ph in s.placeholders:
    if ph.placeholder_format.idx == 1:
        ph.text = "中間発表　　（研究室名）　（氏名）"
s.notes_slide.notes_text_frame.text = (
    "（約15秒）これから、BEUV光源のデブリ対策として、MHD加速機を使ってスズのプラズマを排出する装置の検討について、"
    "現在までの進捗を発表します。")
title_slide = s
for par in s.shapes.title.text_frame.paragraphs:
    for r in par.runs:
        r.font.size = Pt(40)

# ---------------------------------------------------------------- 計算モデル
s = new_slide("計算モデル", (
    "（約50秒）計算は、流れの方向だけを考える1次元のMHD計算で行いました。前の研究のCプログラムをもとに、スズ用に作り直しています。"
    "長さ100 mmの流路のうち、40〜60 mmの20 mmだけに1 Tの磁場と電極があり、ここが加速区間です。"
    "左から1000 m/sのスズプラズマが入ってきて、右の出口でどれだけ速くなったかを見ます。"
    "電気の言葉で言うと、この加速機は直流モーターとほぼ同じです。プラズマが速く動くほど逆起電力 uBh が大きくなり、"
    "電源電圧と釣り合うところで電流が流れなくなります。そのため流れは E/B という速度に近づきます。"
    "また、プラズマが電流をどれだけ流せるか、つまり導電率は、次のスライドのサハの式から求めています。"))
X0, X1, Y0, Y1 = 0.9, 7.5, 2.75, 3.85
L = X1 - X0
box(s, MSO_SHAPE.RECTANGLE, X0, Y0, L, Y1 - Y0, fill=RGBColor(0xFA, 0xFA, 0xFA), line=GRAY)
ax0, ax1 = X0 + 0.4 * L, X0 + 0.6 * L
box(s, MSO_SHAPE.RECTANGLE, ax0, Y0, ax1 - ax0, Y1 - Y0, fill=RGBColor(0xDC, 0xEB, 0xFB))
for k in range(5):
    ex = ax0 + 0.06 + k * (ax1 - ax0 - 0.12) / 5
    box(s, MSO_SHAPE.RECTANGLE, ex, Y0 - 0.16, 0.18, 0.16, fill=RGBColor(0xC0, 0x30, 0x30))
    box(s, MSO_SHAPE.RECTANGLE, ex, Y1, 0.18, 0.16, fill=RGBColor(0x30, 0x30, 0x90))
a = box(s, MSO_SHAPE.RIGHT_ARROW, X0 + 0.2, Y0 + 0.3, 1.9, 0.5, fill=RGBColor(0xFF, 0xD9, 0x3D))
a = box(s, MSO_SHAPE.RIGHT_ARROW, X1 - 2.0, Y0 + 0.25, 2.3, 0.6, fill=RGBColor(0xFF, 0xB0, 0x00))
textbox(s, ax0 - 0.1, Y0 + 0.28, ax1 - ax0 + 0.2, 0.5, ["⊗ B"], size=20, align=PP_ALIGN.CENTER)
textbox(s, ax1 + 0.02, Y0 - 0.45, 0.4, 0.4, ["＋"], size=20, space=0, color=RGBColor(0xC0, 0x30, 0x30))
textbox(s, ax1 + 0.02, Y1 + 0.0, 0.4, 0.35, ["−"], size=20, space=0, color=RGBColor(0x30, 0x30, 0x90))
textbox(s, X0 - 0.2, Y1 + 0.2, 1.0, 0.4, ["0"], size=14, color=GRAY, align=PP_ALIGN.CENTER)
textbox(s, ax0 - 0.5, Y1 + 0.2, 1.0, 0.4, ["40"], size=14, color=GRAY, align=PP_ALIGN.CENTER)
textbox(s, ax1 - 0.5, Y1 + 0.2, 1.0, 0.4, ["60"], size=14, color=GRAY, align=PP_ALIGN.CENTER)
textbox(s, X1 - 0.6, Y1 + 0.2, 1.3, 0.4, ["100 mm"], size=14, color=GRAY, align=PP_ALIGN.CENTER)
textbox(s, X0, Y0 - 0.95, 3.0, 0.7, ["入口：スズプラズマ", "1000 m/s, 7000 K"], size=15, space=0)
textbox(s, X1 - 2.4, Y0 - 0.95, 2.6, 0.7, ["出口：速度・効率を評価"], size=15, space=0)
textbox(s, ax0 - 0.9, Y1 + 0.55, ax1 - ax0 + 1.8, 0.7,
        ["加速区間 20 mm", "磁場 B = 1 T（紙面に垂直）"], size=14, space=0, align=PP_ALIGN.CENTER)
note = box(s, MSO_SHAPE.ROUNDED_RECTANGLE, X0, 5.35, L, 1.4, fill=RGBColor(0xFF, 0xF4, 0xE5))
textbox(s, X0 + 0.15, 5.4, L - 0.3, 1.3, [
    "直流モーターと同じ：速くなるほど逆起電力 uBh が増え、",
    "電源電圧と釣り合うと電流が止まる",
    "→ **流れの速さは u ≈ E / B に近づく**"], size=15, space=2,
    anchor=MSO_ANCHOR.MIDDLE)
textbox(s, 8.0, 2.0, 4.9, 4.8, [
    "・流れ方向の**1次元MHD計算**",
    ("　前研究のCプログラムをスズ用に改良", 15),
    "・導電率 σ は**Sahaの式**から",
    ("　電離のしやすさ → 電流の流れやすさ", 15),
    "・電流は一般化オームの法則",
    ("　ホール効果も含む", 15),
    "・電極間の距離 h = 20 mm",
    "・3つの電極配置を同じ条件で比較",
], size=19, space=4)

# ---------------------------------------------------------------- スズの条件
s = new_slide("流入条件：スズプラズマ", (
    "（約60秒）次に、流れ込んでくるスズの条件です。先生からヒントをいただいたサハの式を使いました。"
    "サハの式は、ある温度と圧力で原子がどれだけ電離するかを表す式です。電離して電子が増えるほど電流が流れやすくなります。"
    "グラフは、圧力ごとに温度と導電率の関係を計算したものです。"
    "装置はプラズマから10〜20 cm離れた、光の通り道の外に置くことを想定し、基準の条件を温度7000 K、圧力約10 Paとしました。"
    "このとき導電率は約1400 S/mで、金属よりはずっと小さいですが、MHD加速には十分な値です。"
    "温度や圧力を変えた計算は、今後の課題です。"))
s.shapes.add_picture(f"{FIG}/fig_sigma.png", Inches(0.5), Inches(2.0), width=Inches(7.0))
table(s, 7.8, 2.1, 5.1, [
    ["項目", "基準ケースの値"],
    ["物質", "スズ（Sn）"],
    ["温度", "7000 K"],
    ["圧力", "約 10 Pa"],
    ["密度", "1×10⁻⁵ kg/m³"],
    ["流入速度", "1000 m/s"],
    ["導電率 σ", "約 1400 S/m"],
    ["磁束密度 B", "1 T"],
], colw=[1.9, 3.2], size=16, rowh=0.46)
textbox(s, 7.8, 5.95, 5.2, 0.9, [
    "想定位置：プラズマから10〜20 cm、",
    "光の通り道の外（レーザー側）"], size=15, color=GRAY, space=0)

# ---------------------------------------------------------------- 評価方法と計算ケース（元のスライド7を作り替え）
s = new_slide("評価方法と計算したケース", (
    "（約40秒）評価は2つの量で行います。1つ目は出口の速度で、どれだけ速く排出できるかです。"
    "2つ目は効率で、電源から入れた電力のうち、どれだけがプラズマを押す仕事になったかの割合です。残りはジュール熱になります。"
    "ファラデー型は電極1対ごとの電圧を、ダイアゴナル型は接続の角度を変えて計算しました。"
    "ホール型は電流制御・電圧制御の両方を試しましたが、電子が減るとさらに加速が進むといった暴走が起き、"
    "安定した計算になりませんでした。今回は安定した2方式を比較します。"))
textbox(s, 0.9, 1.95, 11.8, 1.4, [
    "① **出口速度**：プラズマをどれだけ速く運び出せるか",
    "② **効率** ＝ プラズマを押す仕事 ÷ 電源から入れた電力　（残りはジュール熱）",
], size=20, space=6)
table(s, 0.9, 3.35, 11.6, [
    ["方式", "変えた量", "計算した範囲", "結果"],
    ["ファラデー型", "電極1対の電圧 V", "30〜80 V", "安定"],
    ["ダイアゴナル型", "接続角度 θ（両端の電圧 2 V）", "1〜89°", "70〜89° で安定"],
    ["ホール型", "電流・電圧", "数ケース", "**計算が不安定**（暴走）"],
], colw=[2.3, 3.9, 2.3, 3.1], size=17, rowh=0.55)
textbox(s, 0.9, 5.75, 11.8, 0.9, [
    "共通：B = 1 T、加速区間 20 mm、計算時間 0.3 ms、格子数 2000（流路100 mmを分割）"],
    size=15, color=GRAY)

# ---------------------------------------------------------------- 効率の求め方
s = new_slide("効率の求め方", (
    "（約40秒）効率の求め方です。どの量も、体積あたりの量を加速区間全体で足し合わせて求めています。"
    "プラズマを押す力は、電流と磁場によるローレンツ力 j_y B です。これに速さ u をかけたものが、プラズマを押す仕事率 W です。"
    "電源から入れた電力 P は j・E で、回路でいう電圧×電流を体積あたりにしたものです。"
    "残りはジュール熱 Q、回路でいう I²R になり、P = W + Q がつり合います。効率は W ÷ P です。"
    "右のグラフのように、ダイアゴナル型はジュール熱がとても小さいため、効率が高くなっています。"))
rows = [
    ("プラズマを押す力", "F = ∫ j_{y} B · A dz", "フレミングの左手の法則（ローレンツ力）"),
    ("押す仕事率", "W = ∫ j_{y} B u · A dz", "力 × 速さ"),
    ("電源からの電力", "P = ∫ ( j_{y} E_{y} + j_{z} E_{z} ) · A dz", "電圧 × 電流 の体積あたり版"),
    ("ジュール熱（損失）", "Q = ∫ ( j_{y}^{2} + j_{z}^{2} ) / σ · A dz", "回路でいう I^{2}R"),
]
for k, (name, eq, cap) in enumerate(rows):
    yy = 1.95 + k * 0.95
    lab = box(s, MSO_SHAPE.ROUNDED_RECTANGLE, 0.6, yy + 0.12, 2.3, 0.6, fill=HEAD)
    textbox(s, 0.6, yy + 0.12, 2.3, 0.6, [name], size=15, color=RGBColor(0xFF, 0xFF, 0xFF),
            space=0, align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE)
    formula(s, 3.05, yy, 4.6, 0.55, eq, size=22)
    formula(s, 3.1, yy + 0.5, 4.6, 0.38, cap, size=13, color=GRAY)
eff = box(s, MSO_SHAPE.ROUNDED_RECTANGLE, 0.6, 5.85, 6.9, 0.8, fill=RGBColor(0xFF, 0xF4, 0xE5))
tb = textbox(s, 0.6, 5.85, 6.9, 0.8, ["効率 η ＝ W ÷ P　　（ P ＝ W ＋ Q ）"], size=22,
             space=0, align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE)
tb.text_frame.paragraphs[0].runs[0].font.bold = True

# 右側：電力の行き先（帯グラフ）
textbox(s, 8.0, 1.95, 5.0, 0.5, ["電源から入れた電力の行き先"], size=18, space=0)
BW, BX = 4.8, 8.0
WCOL, QCOL = RGBColor(0x25, 0x7D, 0xE0), RGBColor(0xC8, 0xC8, 0xC8)
for k, (name, P, W, Q) in enumerate([("ファラデー 40 V", 3.565, 3.115, 0.450),
                                     ("ダイアゴナル 85°", 6.094, 6.018, 0.076)]):
    yy = 2.75 + k * 1.45
    textbox(s, BX, yy, BW, 0.4, [f"{name}　（P = {P:.1f} W）"], size=15, space=0)
    ww = BW * W / P
    box(s, MSO_SHAPE.RECTANGLE, BX, yy + 0.45, ww, 0.5, fill=WCOL)
    box(s, MSO_SHAPE.RECTANGLE, BX + ww + 0.03, yy + 0.45, max(BW - ww - 0.03, 0.04), 0.5, fill=QCOL)
    textbox(s, BX + 0.05, yy + 0.45, ww, 0.5, [f"仕事率 W {100 * W / P:.0f} %"], size=15,
            color=RGBColor(0xFF, 0xFF, 0xFF), space=0, anchor=MSO_ANCHOR.MIDDLE)
    textbox(s, BX, yy + 0.95, BW, 0.4, [f"ジュール熱 Q {100 * Q / P:.0f} %"], size=13, color=GRAY,
            space=0, align=PP_ALIGN.RIGHT)
textbox(s, 8.0, 5.6, 5.0, 0.8, [
    "A：流路の断面積（20 mm × 20 mm）",
    "∫ … dz：加速区間（40〜60 mm）で足し合わせ",
], size=13, color=GRAY, space=1)
formula(s, 8.0, 6.12, 5.0, 0.35, "j_{z}（流れ方向の電流）はダイアゴナル型のみ", size=13, color=GRAY)

# ---------------------------------------------------------------- 結果1
s = new_slide("結果①　出口速度の時間変化", (
    "（約60秒）結果です。グラフは、出口で測った速度が時間とともにどう変わるかを示しています。"
    "最初の17マイクロ秒くらいは、加速区間で起きた変化がまだ出口まで届いていないので、入口と同じ1000 m/sです。"
    "その後、少し速度が上がりますが、これは加速区間から出た圧力の波が先に届いて、もともと出口側にあったガスを押し出しているためです。"
    "そして加速されたプラズマ自体が出口に着くと、速度がもう一段上がり、その後は一定になります。この一定の値が装置の性能です。"
    "ファラデー型40 Vでは約2000 m/s、ダイアゴナル型85°では約2420 m/sまで加速できました。"))
s.shapes.add_picture(f"{FIG}/fig_exit.png", Inches(0.4), Inches(1.95), width=Inches(7.9))
textbox(s, 8.5, 2.1, 4.5, 4.8, [
    "① 0〜17 μs",
    ("　変化がまだ出口に届かない", 16),
    "② 〜100 μs",
    ("　圧力の波が先に届き、", 16),
    ("　出口側のガスを押し出す", 16),
    "③ 一定になる",
    ("　加速されたプラズマが到着", 16),
    ("　→ **この値が性能**", 18),
], size=19, space=3)

# ---------------------------------------------------------------- 結果2
s = new_slide("結果②　加速区間の中での速度変化", (
    "（約50秒）次に、時間が十分たって一定になったときの、位置ごとの速度です。灰色の部分が加速区間です。"
    "ファラデー型は、加速区間に入った瞬間にほぼ最大の2000 m/sまで加速され、そのあとの区間ではほとんど力が働いていません。"
    "各電極に高い電圧がかかるので、入口で一気に E/B まで加速されるためです。"
    "一方ダイアゴナル型は、区間全体で少しずつ加速されていき、途中で減速することはありませんでした。"
    "電極を斜めにつなぐことで、電圧が区間全体に分配されるため、区間全体を使って加速しています。"))
s.shapes.add_picture(f"{FIG}/fig_inside.png", Inches(0.4), Inches(1.95), width=Inches(7.9))
textbox(s, 8.5, 2.1, 4.5, 4.8, [
    "**ファラデー型**",
    ("入口に入った瞬間に最大まで加速", 17),
    ("残りの区間はほぼ力が働かない", 17),
    "",
    "**ダイアゴナル型**",
    ("区間全体で少しずつ加速", 17),
    ("途中で減速しない", 17),
    ("→ 区間全体を有効に使える", 17),
], size=20, space=3)

# ---------------------------------------------------------------- 結果3
s = new_slide("結果③　2つの方式の比較", (
    "（約50秒）数値をまとめるとこの表のようになります。"
    "ダイアゴナル型は、両端にかける2 Vの電源1つだけで2400 m/s以上まで加速でき、効率は96〜99%でした。"
    "ファラデー型は電圧を上げればそのぶん速くなりますが、効率は87%から81%に下がります。"
    "また、ファラデー型は電極1対ごとに電源が必要です。"
    "ただし、ファラデー型は入口での急な変化のため、計算上の質量の誤差が5〜10%あり、効率の値には少し幅があります。"))
table(s, 0.9, 2.05, 11.6, [
    ["", "ファラデー 40 V", "ファラデー 60 V", "ダイアゴナル 80°", "ダイアゴナル 85°"],
    ["出口速度", "2000 m/s", "3000 m/s", "2410 m/s", "2420 m/s"],
    ["投入電力", "3.6 W", "16.3 W", "6.1 W", "6.1 W"],
    ["効率", "87 %", "81 %", "96 %", "**99 %**"],
    ["電源", "電極1対ごと", "電極1対ごと", "1つ（2 V）", "1つ（2 V）"],
], colw=[2.0, 2.4, 2.4, 2.4, 2.4], size=18, rowh=0.6)
textbox(s, 0.9, 5.25, 11.8, 1.6, [
    "・ダイアゴナル型は**電源1つ**で 1000 → 2420 m/s、効率 **約99 %**",
    "・ファラデー型は電圧を上げると速くなるが、効率は下がる",
    ("※ファラデー型は計算上の質量誤差が5〜10 %あり、効率の値に幅がある", 14),
], size=19, space=4)

# ---------------------------------------------------------------- まとめ
s = new_slide("まとめと今後の課題", (
    "（約40秒）まとめです。サハの式からスズの流入条件を決め、3つの電極配置を同じ条件で比較しました。"
    "ファラデー型とダイアゴナル型は加速でき、特にダイアゴナル型85°は電源1つで約2400 m/s、効率約99%と良い結果でした。"
    "ホール型は計算が不安定でした。"
    "今後は、ファラデー型の計算誤差の改善、ダイアゴナル型の角度や区間長の最適化、"
    "温度や圧力を変えた計算、ホール型が不安定になる原因の調査を行う予定です。以上です。"))
textbox(s, 0.9, 1.9, 11.8, 2.6, [
    "**まとめ**",
    ("・Sahaの式からスズの流入条件を設定（7000 K, 10 Pa → σ ≈ 1400 S/m）", 19),
    ("・ファラデー型・ダイアゴナル型は加速できた／ホール型は計算が不安定", 19),
    ("・ダイアゴナル型（85°）：電源1つで 1000 → 2420 m/s、効率 約99 %", 19),
    ("・ファラデー型は入口で一気に、ダイアゴナル型は区間全体で徐々に加速", 19),
], size=21, space=5)
textbox(s, 0.9, 4.45, 11.8, 2.5, [
    "**今後の課題**",
    ("・ファラデー型の質量保存の誤差（5〜10 %）を計算方法の改良で減らす", 19),
    ("・ダイアゴナル型の角度（80〜89°）・加速区間の長さの最適化", 19),
    ("・流入条件を変えた計算（温度 5000〜15000 K、圧力 1〜100 Pa）", 19),
    ("・ホール型が不安定になる原因の調査", 19),
], size=21, space=5)

# ---------------------------------------------------------------- 補足（質疑用）
s = new_slide("補足：計算結果の確認", (
    "質疑用のスライドです。格子を細かくしても結果が変わらないか、電圧をいきなりかけた影響がないかを確認しました。"
    "ダイアゴナル型は格子数によらず効率がほぼ同じでした。ファラデー型は入口での変化が急なため、格子によって数ポイント変わります。"
    "電圧を20マイクロ秒かけて上げても、最終的な結果はほぼ同じでした。"))
table(s, 0.9, 2.0, 11.6, [
    ["ケース", "格子 1000", "格子 2000（採用）", "格子 4000", "電圧を20 μsで上げた場合"],
    ["ダイアゴナル 85°", "98.8 %", "98.8 %", "98.8 %", "98.8 %"],
    ["ダイアゴナル 80°", "96.3 %", "96.3 %", "96.3 %", "96.3 %"],
    ["ファラデー 40 V", "88.3 %", "87.4 %", "87.2 %", "88.4 %"],
    ["ファラデー 60 V", "84.0 %", "80.8 %", "80.1 %", "84.2 %"],
], colw=[2.4, 2.0, 2.4, 2.0, 2.8], size=17, rowh=0.55)
textbox(s, 0.9, 5.0, 11.8, 1.8, [
    "・表の値は効率。出口速度は格子によらずほぼ同じ（差 1 %以内）",
    "・ダイアゴナル型は格子によらず一定 → 結果は信頼できる",
    "・ファラデー型は入口の急な変化のため、格子で数ポイント変わる",
], size=18, space=4)
backup = s

# ---------------------------------------------------------------- 補足：定常状態の確認
s = new_slide("補足：定常状態の確認", (
    "質疑用です。300マイクロ秒で定常になっているかを確かめるため、1ミリ秒まで計算を延ばしました。"
    "点線が300マイクロ秒、実線が1ミリ秒の速度分布です。加速区間と出口ではほぼ重なっていて、"
    "出口速度と効率の差は0.2%以内でした。評価に使う量は300マイクロ秒で定常と考えています。"
    "一方、加速区間より上流は、入口で下がった圧力の影響が波としてさかのぼるため、まだゆっくり変化しています。"
    "そのぶん流れ込む量が約3%減り、投入電力も2〜3%下がりますが、効率はほとんど変わりません。"))
s.shapes.add_picture(f"{FIG}/fig_steady.png", Inches(0.4), Inches(1.95), width=Inches(7.6))
table(s, 8.2, 2.05, 4.75, [
    ["", "0.3 ms", "1 ms"],
    ["ファラデー 出口速度", "1999 m/s", "2000 m/s"],
    ["ファラデー 効率", "87.4 %", "87.4 %"],
    ["ダイアゴナル 出口速度", "2424 m/s", "2427 m/s"],
    ["ダイアゴナル 効率", "98.8 %", "98.8 %"],
    ["投入電力（F / D）", "3.57 / 6.09 W", "3.45 / 5.95 W"],
], colw=[2.15, 1.3, 1.3], size=13, rowh=0.46)
textbox(s, 8.2, 5.0, 4.8, 1.9, [
    "・出口速度・効率の差は **0.2 %以内**",
    "　→ 評価に使う量は 0.3 ms で定常",
    "・上流は圧力の波がさかのぼり、",
    "　まだゆっくり変化（投入電力 −2〜3 %）",
], size=14, space=2)


# ---------------------------------------------------------------- 補足：効率が高い理由
s = new_slide("補足：効率が高い理由", (
    "質疑用です。効率が高い理由は2つあります。1つ目は、この効率が電力のうちジュール熱にならなかった割合だということです。"
    "流れが E/B に近い速さで動くと、直流モーターで逆起電力が電源電圧に近いときと同じように電流が小さくなり、損失が減ります。"
    "ファラデー型は入口で u が E/B の約半分なので損失が出ますが、ダイアゴナル型は区間全体で E/B の近くを保つため約99%になります。"
    "2つ目は、電極の電圧降下、スズの放射、壁での損失、2次元の効果、磁石の電力が計算に入っていないことです。"
    "特にダイアゴナル型は両端に2 Vしかかけていないので、電極の電圧降下の影響を強く受けるはずです。"
    "実際の装置では効率はもっと下がると考えていて、これらをモデルに入れるのが今後の課題です。"))
box(s, MSO_SHAPE.RECTANGLE, 0.6, 2.0, 0.08, 3.75, fill=BLUE)
textbox(s, 0.8, 1.9, 5.6, 0.5, ["① この効率の意味（定義と条件）"], size=18, space=0)
textbox(s, 0.8, 2.45, 5.6, 1.0, [
    "効率 ＝ 電力のうち **ジュール熱にならなかった割合**",
    ("（W ÷ P。下の表の損失は含まれていない）", 13),
], size=16, space=2)
formula(s, 0.8, 3.35, 5.6, 0.5, "η（その場所）＝ uB / E ＝ u ÷ (E/B)", size=19)
textbox(s, 0.8, 3.9, 5.6, 1.9, [
    "・u が E/B に近いほど電流が小さく、損失も小さい",
    ("　（直流モーターの逆起電力と同じ）", 13),
    "・ファラデー型：入口で u ≈ 1060、E/B = 2000",
    ("　→ その場所の効率 約53 % → 全体で87 %", 13),
    "・ダイアゴナル型：全体で E/B 近くを保つ → 99 %",
], size=15, space=2)
box(s, MSO_SHAPE.RECTANGLE, 6.75, 2.0, 0.08, 3.75, fill=ORANGE)
textbox(s, 6.95, 1.9, 6.0, 0.5, ["② 計算に入っていない損失（理想化）"], size=18, space=0)
table(s, 6.95, 2.45, 5.95, [
    ["入っていないもの", "効率が下がる理由"],
    ["電極の電圧降下", "電極表面で数V〜数十Vが失われる（両端2 Vのダイアゴナル型に特に効く）"],
    ["スズの放射", "高温のスズは光でエネルギーを逃がす"],
    ["壁への熱・摩擦", "1次元計算では考えていない"],
    ["2次元・3次元の効果", "電極端への電流集中、ホール電流の漏れ、磁場の端"],
    ["磁石の電力", "1 Tを作る電力は P に入っていない"],
], colw=[1.9, 4.05], size=12, rowh=0.55)
note = box(s, MSO_SHAPE.ROUNDED_RECTANGLE, 0.6, 6.0, 12.3, 0.75, fill=RGBColor(0xFF, 0xF4, 0xE5))
textbox(s, 0.6, 6.0, 12.3, 0.75, [
    "→ 実際の装置では効率は**もっと下がる見込み**。電極の電圧降下・放射損失をモデルに入れるのが今後の課題"],
    size=16, space=0, align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE)


def eq_rows(slide, rows, x=0.6, y=1.95, step=0.95, lw=2.3, fw=4.8, fsize=21):
    """左にラベル、右に式と灰色の一言説明を並べる"""
    for k, (name, eqs, cap) in enumerate(rows):
        yy = y + k * step
        box(slide, MSO_SHAPE.ROUNDED_RECTANGLE, x, yy + 0.12, lw, 0.6, fill=HEAD)
        textbox(slide, x, yy + 0.12, lw, 0.6, [name], size=14, color=RGBColor(0xFF, 0xFF, 0xFF),
                space=0, align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE)
        if isinstance(eqs, str):
            eqs = [eqs]
        for m, e in enumerate(eqs):
            formula(slide, x + lw + 0.15, yy + m * 0.48, fw, 0.55, e, size=fsize)
        if cap:
            formula(slide, x + lw + 0.2, yy + 0.5 + (len(eqs) - 1) * 0.48, fw, 0.38, cap, size=13, color=GRAY)


# ---------------------------------------------------------------- 補足：流れ系の基礎式
s = new_slide("補足：流れ系の基礎式", (
    "質疑用です。流れは、質量・運動量・エネルギーの3つの保存の式で計算しています。"
    "運動の式の右辺にローレンツ力、エネルギーの式の右辺にローレンツ力の仕事とジュール熱が入っていて、ここで電気系とつながります。"
    "圧力・温度・導電率は、サハの式で作った表から求めています。この表は電離に使われるエネルギーも含んでいます。"))
eq_rows(s, [
    ("連続の式（質量）", "∂ρ/∂t + ∂(ρu)/∂z = 0", "流れ込んだ量 − 流れ出た量 ＝ たまる量"),
    ("運動の式（運動量）", "ρ ( ∂u/∂t + u ∂u/∂z ) = − ∂p/∂z + j_{y} B", "圧力の差 ＋ ローレンツ力 で加速される"),
    ("エネルギーの式", "∂E/∂t + ∂{ (E + p) u }/∂z = j_{y} B u + ( j_{y}^{2} + j_{z}^{2} ) / σ",
     "E = ρ ( e + u^{2}/2 )　右辺：ローレンツ力の仕事 ＋ ジュール熱"),
    ("状態方程式", "p, T, σ, n_{e} ＝ 表 ( ρ, e )", "Sahaの式で作った表から（電離に使われるエネルギーも含む）"),
], fw=7.3, fsize=21)
textbox(s, 0.6, 5.85, 12.0, 1.0, [
    "ρ：密度　u：流れの速さ　p：圧力　e：内部エネルギー（1 kgあたり）　z：流れ方向の位置（流れ方向を正）",
    "解き方：スタッガード格子、3次精度風上差分 ＋ MmB法（前研究のコード）。粘性・熱伝導は無視",
], size=13, color=GRAY, space=2)

# ---------------------------------------------------------------- 補足：電気系の基礎式
s = new_slide("補足：電気系（電子）の基礎式", (
    "質疑用です。電流は、ホール効果を含む一般化オームの法則で計算しています。"
    "ホールパラメータ β は、電子が衝突するまでに磁場でどれだけ曲げられるかを表し、今回の条件では30〜260と非常に大きいです。"
    "そのため、流れの方向にも電流が流れようとします。電極のつなぎ方の違いは、右側の条件の違いとして入れています。"
    "ホール型はダイアゴナル型の角度を0にした場合にあたります。磁場は外からかける1 Tだけで、電流が作る磁場は小さいので無視しています。"))
eq_rows(s, [
    ("一般化オームの法則", "j + (β/B) j × B = σ ( E + u × B )", "ホール効果（電子が磁場で曲げられる）を含む"),
    ("ホールパラメータ", "β = σB / ( n_{e} e )", "今回の条件で β ≈ 30〜260（ホール効果がとても強い）"),
    ("成分で書くと", ["j_{y} = σ/(1+β^{2}) [ (E_{y} + uB) − β E_{z} ]",
                     "j_{z} = σ/(1+β^{2}) [ E_{z} + β (E_{y} + uB) ]"], None),
], fw=4.9, fsize=20)
textbox(s, 7.95, 1.95, 5.0, 0.5, ["電極のつなぎ方（条件）"], size=18, space=0)
for k, (name, eqs, col) in enumerate([
        ("ファラデー型", ["j_{z} = 0", "E_{y} = − V / h"], BLUE),
        ("ダイアゴナル型", ["E_{y} = − tanθ · E_{z}", "∫ E_{z} dz = V_{H}"], ORANGE),
        ("ホール型", ["ダイアゴナル型で θ = 0", "（E_{y} = 0）"], GRAY)]):
    yy = 2.5 + k * 1.15
    box(s, MSO_SHAPE.RECTANGLE, 7.95, yy + 0.05, 0.08, 0.9, fill=col)
    textbox(s, 8.15, yy, 1.9, 0.5, [name], size=15, space=0)
    for m, e in enumerate(eqs):
        formula(s, 10.0, yy + m * 0.45, 3.2, 0.45, e, size=17)
formula(s, 0.6, 5.85, 12.3, 0.4,
        "h：電極間の距離（20 mm）　V_{H}：流路の両端の電圧　n_{e}：電子密度　e：電気素量", size=13, color=GRAY)
formula(s, 0.6, 6.2, 12.3, 0.4,
        "磁場は外部磁場 B = 1 T のみ（電流が作る磁場は無視：磁気レイノルズ数 ≈ 0.07 ≪ 1）", size=13, color=GRAY)

# ---------------------------------------------------------------- 並べ替え・不要スライド削除
sld = p.slides._sldIdLst
ids = list(sld)
# 元: 0..7 (元スライド1〜8), 8:表紙, 9..: 新規
orig, new = ids[:8], ids[8:]
old7 = orig[6]
rid = old7.get("{http://schemas.openxmlformats.org/officeDocument/2006/relationships}id")
p.part.drop_rel(rid)
for e in ids:
    sld.remove(e)
order = [new[0]] + orig[:6] + new[1:] + [orig[7]]
for e in order:
    sld.append(e)
p.save(OUT)
print("slides:", len(p.slides))
