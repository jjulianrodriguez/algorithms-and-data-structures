import pandas as pd
import matplotlib.pyplot as plt

data = pd.read_csv("output.csv")

for (algorithm, variant), group in data.groupby(
    ["algoritmo", "variante"], sort=False):
    group = group.sort_values("n")

    name = algorithm
    if variant != "Estándar":
        name = name + " (" + variant + ")"

    plt.figure(figsize=(8, 5))

    plt.plot(
        group["n_miles"],
        group["promedio_ms"],
        marker="o",
        label=name
    )

    plt.xlabel("Tamaño del arreglo (miles)")
    plt.ylabel("Tiempo promedio (ms)")
    plt.ylim(bottom=0)
    plt.legend(fontsize=9)
    plt.grid(axis="y")
    plt.tight_layout()


plt.figure(figsize=(12, 8))

for (algorithm, variant), group in data.groupby(
    ["algoritmo", "variante"], sort=False):
    group = group.sort_values("n")

    name = algorithm
    if variant != "Estándar":
        name = name + " (" + variant + ")"

    plt.plot(
        group["n_miles"],
        group["promedio_ms"],
        marker="o",
        label=name
    )

plt.yscale("log")
plt.xlabel("Tamaño del arreglo (miles)")
plt.ylabel("Tiempo promedio (ms; escala logarítmica)")
plt.grid(axis="y")

plt.legend(
    loc="upper center",
    bbox_to_anchor=(0.5, -0.15),
    ncol=2,
    fontsize=8
)

plt.tight_layout()
plt.show() 