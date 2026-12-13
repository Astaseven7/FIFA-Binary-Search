import pandas as pd
import matplotlib.pyplot as plt

data = pd.read_csv("hasil_pengujian.csv")

data = data[data["TargetID"] == -1]

data = data.groupby("InputSize", as_index=False)[
    ["Iteratif", "Rekursif"]
].mean()

data = data.sort_values("InputSize")

plt.figure(figsize=(13, 6))

plt.plot(
    data["InputSize"],
    data["Iteratif"],
    marker="o",
    label="Iteratif"
)

plt.plot(
    data["InputSize"],
    data["Rekursif"],
    marker="s",
    label="Rekursif"
)

# Pengaturan sumbu X
plt.xscale("log")

plt.xticks(
    data["InputSize"],
    data["InputSize"],
    rotation=45,
    fontsize=8
)

# Pengaturan tampilan
plt.title("Perbandingan Running Time Binary Search")
plt.xlabel("Input Size (n) - Log Scale")
plt.ylabel("Running Time (ns)")

plt.legend()
plt.grid(True, linestyle="--", alpha=0.5)
plt.tight_layout()

plt.savefig("grafik_running_time.png", dpi=300)
plt.show()