import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

d = pd.read_csv("results/bench.csv")
d["total"] = d["init"] + d["compute"]
keys = ["exp", "prog", "N", "S", "threads", "schedule"]
g = d.groupby(keys, sort=False)["total"]
s = g.agg(median="median", min="min", max="max")
s["iqr"] = g.quantile(0.75) - g.quantile(0.25)
s = s.reset_index()

sc = s[(s.exp == "scale") & (s.prog == "omp")].copy()
t1 = sc[sc.threads == 1].set_index("N")["median"]
sc["speedup"] = sc.N.map(t1) / sc["median"]
sc["efficiency"] = sc.speedup / sc.threads
s.to_csv("results/summary.csv", index=False)
sc.to_csv("results/speedup.csv", index=False)

def save(name, xlabel, ylabel):
    plt.xlabel(xlabel); plt.ylabel(ylabel); plt.grid(True)
    plt.tight_layout(); plt.savefig("results/" + name); plt.close()

for col in ["speedup", "efficiency"]:
    for n, x in sc.groupby("N"):
        plt.plot(x.threads, x[col], marker="o", label=f"N={n:.0e}")
    plt.legend()
    save(col + ".png", "threads", col)

x = s[s.exp == "segment"]
plt.plot(x.S, x["median"], marker="o")
plt.xscale("log", base=2); plt.yscale("log")
save("segment.png", "S (bytes)", "time (s)")

x = s[s.exp == "schedule"]
plt.bar(x.schedule, x["median"])
save("schedule.png", "schedule", "time (s)")
print(sc[["N", "threads", "median", "speedup", "efficiency"]].to_string(index=False))
