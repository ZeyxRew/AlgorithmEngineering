
import pandas as pd
import matplotlib.pyplot as plt

array_data = pd.read_csv("arraygröße.csv", sep=";", index_col=0)
thread_data = pd.read_csv("thread_number.csv", sep=";", index_col=0)

array_data = array_data.apply(pd.to_numeric, errors="coerce")
thread_data = thread_data.apply(
    lambda col: pd.to_numeric(col.astype(str).str.strip(), errors="coerce")
)

# 1. Diagramm: Arraygröße

plt.figure(figsize=(9, 5))

for algorithm in array_data.index:
    plt.plot(
        array_data.columns,
        array_data.loc[algorithm],
        marker="o",
        label=algorithm
    )

plt.xlabel("Arraygröße")
plt.ylabel("Laufzeit (s)")
plt.title("Laufzeit in Abhängigkeit von der Arraygröße")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("arraygroesse.png", dpi=300)
plt.show()


# 2. Diagramm: Thread-Anzahl

std_sort = thread_data.loc["Std::sort"]

plt.figure(figsize=(9, 5))

for algorithm in ["min_max_quicksort", "gnu_parallel"]:
    speedup = std_sort / thread_data.loc[algorithm]

    plt.plot(
        thread_data.columns,
        speedup,
        marker="o",
        label=algorithm
    )

plt.axhline(y=1, color="black", linestyle="--", label="std::sort (Referenz)")

plt.xlabel("Anzahl Threads")
plt.ylabel("Speedup gegenüber std::sort")
plt.title("Speedup in Abhängigkeit von der Thread-Anzahl")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("thread_number.png", dpi=300)
plt.show()
