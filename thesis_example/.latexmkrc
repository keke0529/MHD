# upLaTeX + dvipdfmx でコンパイルする設定（VS Code の LaTeX Workshop からも使われる）
$latex = 'uplatex -synctex=1 -halt-on-error -interaction=nonstopmode -file-line-error %O %S';
$bibtex = 'upbibtex %O %B';
$dvipdf = 'dvipdfmx %O -o %D %S';
$makeindex = 'upmendex %O -o %D %S';
$pdf_mode = 3;   # latex -> dvi -> dvipdfmx
