from pathlib import Path
import argparse
import csv

import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter, LogLocator, NullFormatter

folder = Path(__file__).resolve().parent

parser = argparse.ArgumentParser(description="Genera los gráficos del reporte de la TP3.")
parser.add_argument("--datos", type=Path, default=folder.parent / "resultados",
                    help="Carpeta con los CSV de cada ciclo.")
parser.add_argument("--salida", type=Path, default=folder / "figures",
                    help="Carpeta donde se guardan los gráficos.")
parser.add_argument("--ciudad", default="Sj", help="Prefijo de los CSV que se leen.")
options = parser.parse_args()

output = options.salida
output.mkdir(parents=True, exist_ok=True)

plt.rcParams.update({
    "font.family": "DejaVu Sans",
    "font.size": 14,
    "axes.labelsize": 14,
    "xtick.labelsize": 13,
    "ytick.labelsize": 13,
    "legend.fontsize": 12,
    "pdf.fonttype": 42,
})

algorithms = ["Dijkstra", "A*", "Floyd-Warshall"]
colors = {"Dijkstra": "tab:blue", "A*": "tab:orange", "Floyd-Warshall": "tab:green"}
priorities = [1, 2, 3]


def decimal_comma(value, decimals=None):
    if abs(value) < 1e-10:
        value = 0
    if decimals is None:
        label = f"{value:,.8f}".rstrip("0").rstrip(".")
    else:
        label = f"{value:,.{decimals}f}"
    return label.replace(",", " ").replace(".", ",")


def read_cycle(path):
    with open(path, newline="", encoding="utf-8") as file:
        rows = list(csv.reader(file))

    blank = next(i for i, row in enumerate(rows) if not row)
    header = dict((row[0], row[1]) for row in rows[:blank] if len(row) >= 2)
    names = rows[blank + 1][1:]

    records = []
    for row in rows[blank + 2:]:
        if not row:
            continue
        for name, value in zip(names, row[1:]):
            records.append({
                "ciclo": int(header["ciclo"]),
                "algoritmo": name,
                "estadistica": row[0],
                "valor": pd.to_numeric(value, errors="coerce"),
            })
    return records


def load_cycles():
    files = sorted(options.datos.glob(options.ciudad + "_ciclo*.csv"))
    if not files:
        raise SystemExit("No se encontraron archivos " + options.ciudad
                         + "_ciclo*.csv en " + str(options.datos))
    records = []
    for path in files:
        records.extend(read_cycle(path))
    return pd.DataFrame(records).dropna(subset=["valor"])


def statistic(data, name):
    table = data[data["estadistica"] == name].pivot(
        index="ciclo", columns="algoritmo", values="valor")
    return table[algorithms]


def save_graph(fig, name):
    fig.savefig(output / (name + ".pdf"), bbox_inches="tight", pad_inches=0.12)
    plt.close(fig)


def format_axis(ax, label, logarithmic=False):
    if logarithmic:
        ax.set_yscale("log")
        ax.yaxis.set_major_locator(LogLocator(subs=(1.0, 2.0, 5.0)))
        ax.yaxis.set_minor_formatter(NullFormatter())
        ax.yaxis.set_major_formatter(FuncFormatter(lambda x, _: decimal_comma(x)))
        ax.set_ylabel(label + "\nEscala logarítmica")
        ax.margins(y=0.18)
    else:
        ax.yaxis.set_major_formatter(FuncFormatter(lambda x, _: decimal_comma(x)))
        ax.set_ylabel(label)
    ax.grid(axis="y", alpha=0.3)
    ax.set_axisbelow(True)


def total_time_graph(data):
    totals = statistic(data, "Tiempo total (s)")
    cycles = list(totals.index)
    width = 0.27

    fig, ax = plt.subplots(figsize=(10, 5.5), layout="constrained")
    for offset, name in enumerate(algorithms):
        positions = [c + (offset - 1) * width for c in cycles]
        bars = ax.bar(positions, totals[name], width, label=name, color=colors[name])
        ax.bar_label(bars, labels=[decimal_comma(x, 1) for x in totals[name]],
                     padding=3, fontsize=10)
    ax.set_xticks(cycles, ["Ciclo " + str(c) for c in cycles])
    ax.set_xlabel("Ciclo de simulación")
    format_axis(ax, "Tiempo total (s)", logarithmic=True)
    fig.legend(loc="outside upper center", ncol=3)
    save_graph(fig, "tiempo_total_por_ciclo")


def breakdown_graph(data):
    totals = statistic(data, "Tiempo total (s)").mean()
    prepare = statistic(data, "Tiempo de precalculo (s)").mean()
    queries = totals - prepare

    fig, ax = plt.subplots(figsize=(8, 5.5), layout="constrained")
    ax.bar(algorithms, prepare[algorithms], label="Precálculo", color="tab:gray")
    bars = ax.bar(algorithms, queries[algorithms], bottom=prepare[algorithms],
                  label="Consultas de rutas", color="tab:blue")
    labels = [decimal_comma(totals[name], 1) + " s\nconsultas: " + decimal_comma(queries[name], 1) + " s"
              for name in algorithms]
    ax.bar_label(bars, labels=labels, padding=4, fontsize=12)
    ax.set_xlabel("Algoritmo")
    format_axis(ax, "Tiempo promedio por ciclo (s)")
    ax.set_ylim(0, totals.max() * 1.22)
    ax.legend(loc="upper left")
    save_graph(fig, "desglose_tiempo")


def priority_graph(data):
    width = 0.27
    priority_colors = ["tab:red", "tab:purple", "tab:cyan"]

    fig, ax = plt.subplots(figsize=(9, 5.5), layout="constrained")
    for offset, priority in enumerate(priorities):
        values = statistic(data, "Tiempo prioridad " + str(priority) + " (s)")
        positions = [i + (offset - 1) * width for i in range(len(algorithms))]
        bars = ax.bar(positions, values.mean(), width, yerr=values.std(), capsize=4,
                      label="Prioridad " + str(priority), color=priority_colors[offset])
        ax.bar_label(bars, labels=[decimal_comma(x, 2) for x in values.mean()],
                     padding=3, fontsize=10)
    ax.set_xticks(range(len(algorithms)), algorithms)
    ax.set_xlabel("Algoritmo")
    format_axis(ax, "Tiempo promedio por ciclo (s)", logarithmic=True)
    fig.legend(loc="outside upper center", ncol=3)
    save_graph(fig, "tiempo_por_prioridad")


def route_time_graph(data):
    values = statistic(data, "Tiempo promedio por ruta (us)")

    fig, ax = plt.subplots(figsize=(8, 5.5), layout="constrained")
    bars = ax.bar(algorithms, values.mean(), yerr=values.std(), capsize=5,
                  color=[colors[name] for name in algorithms])
    ax.bar_label(bars, labels=[decimal_comma(x, 2) + " µs" for x in values.mean()],
                 padding=4, fontsize=13)
    ax.set_xlabel("Algoritmo")
    format_axis(ax, "Tiempo promedio por ruta (µs)", logarithmic=True)
    save_graph(fig, "tiempo_promedio_por_ruta")


def tev_ttv_graph(data):
    tev = statistic(data, "TEV promedio (s)")["Dijkstra"]
    ttv = statistic(data, "TTV promedio (s)")["Dijkstra"]
    cycles = list(tev.index)
    width = 0.38

    fig, ax = plt.subplots(figsize=(9, 5.5), layout="constrained")
    tev_bars = ax.bar([c - width / 2 for c in cycles], tev, width,
                      label="TEV promedio", color="tab:red")
    ttv_bars = ax.bar([c + width / 2 for c in cycles], ttv, width,
                      label="TTV promedio", color="tab:blue")
    ax.bar_label(tev_bars, labels=[decimal_comma(x, 1) for x in tev], padding=3, fontsize=10)
    ax.bar_label(ttv_bars, labels=[decimal_comma(x, 1) for x in ttv], padding=3, fontsize=10)
    ax.set_xticks(cycles, ["Ciclo " + str(c) for c in cycles])
    ax.set_xlabel("Ciclo de simulación")
    format_axis(ax, "Tiempo de viaje promedio (s)")
    ax.set_ylim(0, max(tev.max(), ttv.max()) * 1.15)
    fig.legend(loc="outside upper center", ncol=2)
    save_graph(fig, "tev_vs_ttv")


data = load_cycles()
total_time_graph(data)
breakdown_graph(data)
priority_graph(data)
route_time_graph(data)
tev_ttv_graph(data)

print("Gráficos guardados en " + str(output))
