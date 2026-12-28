import platform, subprocess
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd

d = pd.read_csv("results/dot.csv")
d["total"] = d.init + d["compute"]
rows, speed = [], []
for (n, p, t), x in d.groupby(["n", "prog", "threads"], sort=False):
    c = x["compute"] * 1000
    rows.append(f"{n:,} & {p} & {t} & {x.init.median()*1000:.3f} & {c.median():.3f} & "
                f"{c.min():.3f} & {c.max():.3f} & {c.quantile(.75)-c.quantile(.25):.3f} & "
                f"{x.total.median()*1000:.3f} \\\\")
for n, x in d[d.prog == "omp"].groupby("n"):
    m = x.groupby("threads")["compute"].median()
    sp = m.loc[1] / m
    plt.plot(sp.index, sp.values, marker="o", label=f"n = {n:,}")
    for t in m.index:
        speed.append(f"{n:,} & {t} & {sp[t]:.2f} & {sp[t]/t*100:.0f}\\% \\\\")
plt.plot([1, 2, 4], [1, 2, 4], "--", color="gray", label="lý tưởng")
plt.xlabel("Số luồng"); plt.ylabel("Tăng tốc"); plt.legend(); plt.grid(True)
plt.tight_layout(); plt.savefig("results/dot_speedup.pdf")

cpu = "không rõ"
for line in subprocess.run(["lscpu"], capture_output=True, text=True).stdout.splitlines():
    if line.startswith("Model name"):
        cpu = line.split(":", 1)[1].strip()
esc = lambda s: s.replace("_", "\\_").replace("&", "\\&").replace("#", "\\#")
with open("results/dot_results.tex", "w", encoding="utf-8") as f:
    f.write(f"CPU đo: {esc(cpu)}. pandas {pd.__version__}, matplotlib {matplotlib.__version__}, "
            f"Python {platform.python_version()}.\n\n")
    f.write("\\begin{table}[H]\\centering\\footnotesize\\setlength{\\tabcolsep}{4pt}\n"
            "\\begin{tabular}{rlrrrrrrr}\\toprule\n"
            "$n$ & Bản & Luồng & Khởi tạo & Tính (median) & Min & Max & IQR & Tổng\\\\\\midrule\n"
            + "\n".join(rows) +
            "\n\\bottomrule\\end{tabular}\\caption{Tích vô hướng, đơn vị mili giây, 5 lần đo}\\end{table}\n")
    f.write("\\begin{table}[H]\\centering\\begin{tabular}{rrrr}\\toprule\n"
            "$n$ & Luồng & Tăng tốc & Hiệu suất\\\\\\midrule\n" + "\n".join(speed) +
            "\n\\bottomrule\\end{tabular}\\caption{Tăng tốc phần tính toán so với 1 luồng}\\end{table}\n")
    f.write("\\begin{figure}[H]\\centering\\includegraphics[width=.75\\linewidth]{dot_speedup.pdf}"
            "\\caption{Tăng tốc của tích vô hướng}\\end{figure}\n")
print("Da tao results/dot_results.tex va results/dot_speedup.pdf")
