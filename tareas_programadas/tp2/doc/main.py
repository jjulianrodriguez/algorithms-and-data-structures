from pathlib import Path
import argparse

import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter, MaxNLocator, NullFormatter

parser = argparse.ArgumentParser(description="Genera los gráficos del reporte.")
parser.add_argument("--solo-cinco-paneles", action="store_true",
                    help="Regenera únicamente los seis gráficos con desviación estándar.")
options = parser.parse_args()

folder = Path(__file__).resolve().parent
output = folder / "figures"
output.mkdir(exist_ok=True)

data = pd.read_csv(folder / "data" / "tiempos.csv")
insertion = pd.read_csv(folder / "data" / "colisiones_insercion.csv")
queries = pd.read_csv(folder / "data" / "colisiones_consultas.csv")

plt.rcParams.update({
    "font.family": "DejaVu Sans",
    "font.size": 14,
    "axes.labelsize": 14,
    "xtick.labelsize": 13,
    "ytick.labelsize": 13,
    "pdf.fonttype": 42,
})

short_names = {
    "BSTree": "ABB",
    "ChainedHashTable": "TDE",
    "DLList": "LDE",
    "OpenAddressHashTable": "TDDA",
    "RBTree": "ARN",
    "SLList": "LSE",
}
order_names = {"aleatorio": "Aleatoria", "ordenado": "Ordenada"}
statistics = [
    ("total", "Total"),
    ("minimo", "Mínimo por operación"),
    ("maximo", "Máximo por operación"),
    ("promedio", "Promedio por operación"),
    ("desviacion_muestral", "Desviación estándar\nmuestral"),
]
load_values = [0.25, 0.5, 0.75, 0.953674]
load_labels = ["0,25", "0,50", "0,75", "0,953674"]


def decimal_comma(value, decimals=None):
    """Coma decimal y espacio fino para separar los millares."""
    if abs(value) < 1e-10:
        value = 0
    if decimals is None:
        label = f"{value:,.8f}".rstrip("0").rstrip(".")
    else:
        label = f"{value:,.{decimals}f}"
    return label.replace(",", "\u2009").replace(".", ",")


def save_graph(fig, name):
    if not options.solo_cinco_paneles or len(fig.axes) == 6:
        fig.savefig(output / (name + ".pdf"), bbox_inches="tight", pad_inches=0.12)
    plt.close(fig)


def format_time_axis(ax, logarithmic=False):
    if logarithmic:
        ax.set_yscale("log")
        ax.yaxis.set_minor_formatter(NullFormatter())
        ax.set_ylabel("Tiempo promedio (ms)\nEscala logarítmica")
        ax.margins(y=0.18)
    else:
        ax.yaxis.set_major_formatter(FuncFormatter(lambda x, _: decimal_comma(x)))
        ax.set_ylabel("Tiempo promedio (ms)")
    ax.grid(axis="y", alpha=0.3)
    ax.set_axisbelow(True)


def collision_figure(panel_count):
    if panel_count == 2:
        fig, axes = plt.subplots(1, 2, figsize=(10, 4.8),
                                 layout="constrained", squeeze=False)
        return fig, axes.flatten()

    fig, axes = plt.subplots(
        2, 3, figsize=(14.6, 7.2),
        layout="constrained", squeeze=False,
    )
    flat = axes.flatten()
    return fig, flat[[0, 1, 3, 4, 2, 5]]


def format_collision_axis(ax, statistic, label, values, insertion_plot=False,
                          metric="colisiones"):
    ax.set_title(label, fontsize=18, pad=12)
    ax.set_ylabel("Colisiones" if metric == "colisiones" else "Nodos revisados",
                  fontsize=17)
    ax.tick_params(axis="both", labelsize=16)
    ax.yaxis.set_major_formatter(FuncFormatter(lambda x, _: decimal_comma(x)))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=4, integer=statistic in {
        "total", "minimo", "maximo",
    }))
    ax.set_ylim(0, max(1, values.max() * 1.15))
    if insertion_plot:
        ax.set_xticks(load_values, load_labels, rotation=30, ha="right")
        ax.set_xlabel("Factor de carga al final del tramo", fontsize=16)
        ax.margins(x=0.12)
    else:
        ax.set_xlabel("Ronda", fontsize=17)
    ax.grid(axis="y", alpha=0.3)
    ax.set_axisbelow(True)


def collision_legend(fig, axes, panel_count):
    handles, labels = axes[0].get_legend_handles_labels()
    if panel_count == 2:
        fig.legend(handles, labels, loc="outside upper center", ncol=3, fontsize=17)
    else:
        axes[-1].set_axis_off()
        axes[-1].legend(handles, labels, loc="center", fontsize=18, frameon=False)


averages = data.groupby(
    ["estructura", "operacion", "orden_insercion"], sort=False
)["tiempo_ms"].mean().reset_index()
averages = averages[averages["operacion"].isin(["busqueda", "eliminacion"])]

for (structure, operation), group in averages.groupby(
    ["estructura", "operacion"], sort=False
):
    group = group.sort_values("orden_insercion")
    fig, ax = plt.subplots(figsize=(6.5, 4.4), layout="constrained")
    bars = ax.bar(group["orden_insercion"].map(order_names), group["tiempo_ms"],
                  color=["tab:blue", "tab:orange"])
    ax.bar_label(bars, labels=[decimal_comma(x, 2) for x in group["tiempo_ms"]],
                 padding=5, fontsize=14)
    ax.set_xlabel("Orden de inserción de las llaves")
    logarithmic = group["tiempo_ms"].max() > 10 * group["tiempo_ms"].min()
    format_time_axis(ax, logarithmic)
    if not logarithmic:
        ax.set_ylim(0, group["tiempo_ms"].max() * 1.18)
    save_graph(fig, "tiempo_" + structure + "_" + operation)

for (operation, order), group in averages.groupby(
    ["operacion", "orden_insercion"], sort=False
):
    fig, ax = plt.subplots(figsize=(9, 5.5), layout="constrained")
    bars = ax.bar(group["estructura"].map(short_names), group["tiempo_ms"],
                  color="tab:blue" if order == "aleatorio" else "tab:orange")
    ax.bar_label(bars, labels=[decimal_comma(x, 2) for x in group["tiempo_ms"]],
                 padding=5, fontsize=14)
    ax.set_xlabel("Estructura de datos")
    format_time_axis(ax, logarithmic=True)
    save_graph(fig, "tiempos_globales_" + operation + "_" + order)

insertion = insertion[insertion["alcance"] == "tramo"]
for (table, order), group in insertion.groupby(["tabla", "orden_insercion"], sort=False):
    insertion_statistics = statistics
    if table == "ChainedHashTable":
        insertion_statistics = [("total", "Total"), ("promedio", "Promedio por operación")]
    panel_count = len(insertion_statistics)
    fig, axes = collision_figure(panel_count)
    for ax, (statistic, label) in zip(axes, insertion_statistics):
        for (round_number, round_data), marker in zip(
            group.groupby("ronda", sort=False), ["o", "s", "^"]
        ):
            round_data = round_data.sort_values("alfa")
            ax.plot(round_data["alfa"], round_data[statistic],
                    marker=marker, markersize=7, linewidth=2,
                    label="Ronda " + str(round_number))
        format_collision_axis(ax, statistic, label, group[statistic], insertion_plot=True)
    collision_legend(fig, axes, panel_count)
    save_graph(fig, "colisiones_insercion_" + table + "_" + order)

for (table, operation), group in queries.groupby(["tabla", "operacion"], sort=False):
    fig, axes = collision_figure(len(statistics))
    for ax, (statistic, label) in zip(axes, statistics):
        metric = "colisiones"
        if table == "ChainedHashTable" and statistic != "total":
            metric = "nodos_revisados_con_colisiones"
        metric_data = group[group["metrica"] == metric]
        for (order, order_data), marker in zip(
            metric_data.groupby("orden_insercion", sort=False), ["o", "s"]
        ):
            order_data = order_data.sort_values("ronda")
            ax.plot(order_data["ronda"], order_data[statistic],
                    marker=marker, markersize=7, linewidth=2,
                    label="Inserción " + order_names[order].lower())
        format_collision_axis(ax, statistic, label, metric_data[statistic], metric=metric)
        ax.set_xticks(sorted(group["ronda"].unique()))
    collision_legend(fig, axes, len(statistics))
    save_graph(fig, "colisiones_" + table + "_" + operation)
