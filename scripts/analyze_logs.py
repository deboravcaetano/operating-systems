#!/usr/bin/env python3

import os, re, sys
from collections import defaultdict
import matplotlib.pyplot as plt
import numpy as np

LOG_DIR = "logs"
OUTPUT_DIR = "scripts/plots"
os.makedirs(OUTPUT_DIR, exist_ok=True)


LABELS = {
    "fcfs": "FCFS", "round-robin": "Round-Robin",
    "mlfq": "MLFQ", "stride": "Stride", "random": "Random",
}

COLORS = {
    "fcfs": "#4C72B0", "round-robin": "#DD8452",
    "mlfq": "#55A868", "stride": "#C44E52", "random": "#8172B2",
}


# Parsing
FILE_RE = re.compile(r"^([a-z\-]+)_(\d+)_[\d\-_]+\.log$")
LINE_RE = re.compile(
    r"Command finished: user-id: (\d+), cmd-id: \d+, "
    r"response: ([\d.]+)ms, turnaround: ([\d.]+)ms, execution: ([\d.]+)ms"
)

def parse_logs(log_dir):
    data = {}

    for filename in sorted(os.listdir(log_dir)):
        m = FILE_RE.match(filename)
        if not m:
            print(f"[AVISO] Ignorado: {filename}")
            continue

        policy, max_par = m.group(1), int(m.group(2))
        key = (policy, max_par)

        if key not in data:
            data[key] = {
                "response": [], "turnaround": [], "execution": [],
                "by_user": defaultdict(lambda: {"response": [], "turnaround": [], "execution": []})
            }

        with open(os.path.join(log_dir, filename)) as f:
            for line in f:
                m2 = LINE_RE.search(line)
                if m2:
                    uid = int(m2.group(1))
                    response, turnaround, execution = float(m2.group(2)), float(m2.group(3)), float(m2.group(4))
                    data[key]["response"].append(response)
                    data[key]["turnaround"].append(turnaround)
                    data[key]["execution"].append(execution)
                    data[key]["by_user"][uid]["response"].append(response)
                    data[key]["by_user"][uid]["turnaround"].append(turnaround)
                    data[key]["by_user"][uid]["execution"].append(execution)

    return data


# Helpers
def avg(lst):
    return sum(lst) / len(lst) / 1000 if lst else 0.0  # ms -> s

def save(fig, name):
    fig.savefig(os.path.join(OUTPUT_DIR, name), dpi=150, bbox_inches="tight")
    plt.close(fig)

# Gráfico de barras genérico agrupado por política
def bar_chart(title, ylabel, filename, policies, max_pars, get_value):
    x = np.arange(len(policies))
    width = 0.35
    offsets = np.linspace(-(len(max_pars)-1)/2, (len(max_pars)-1)/2, len(max_pars)) * width

    fig, ax = plt.subplots(figsize=(9, 5))
    for i, mp in enumerate(max_pars):
        values = [get_value(p, mp) for p in policies]
        bars = ax.bar(x + offsets[i], values, width, label=f"max={mp}",
                      color=[COLORS.get(p, "#888") for p in policies],
                      alpha=0.75 + 0.25 * (i / max(len(max_pars)-1, 1)),
                      edgecolor="white")
        ax.bar_label(bars, fmt="%.1fs", padding=3, fontsize=8)

    ax.set_title(title, fontsize=13, fontweight="bold")
    ax.set_ylabel(ylabel)
    ax.set_xticks(x)
    ax.set_xticklabels([LABELS.get(p, p) for p in policies])
    ax.legend(title="Paralelismo")
    ax.grid(axis="y", linestyle="--", alpha=0.4)
    fig.tight_layout()
    save(fig, filename)


# Gráfico de barras por utilizador
def user_chart(title, ylabel, filename, policies, users, get_value):
    x = np.arange(len(users))
    width = 0.8 / len(policies)
    offsets = np.linspace(-(len(policies)-1)/2, (len(policies)-1)/2, len(policies)) * width

    fig, ax = plt.subplots(figsize=(10, 5))
    for i, p in enumerate(policies):
        values = [get_value(p, u) for u in users]
        bars = ax.bar(x + offsets[i], values, width, label=LABELS.get(p, p),
                      color=COLORS.get(p, "#888"), edgecolor="white", alpha=0.85)
        ax.bar_label(bars, fmt="%.1fs", padding=2, fontsize=7)

    ax.set_title(title, fontsize=13, fontweight="bold")
    ax.set_ylabel(ylabel)
    ax.set_xticks(x)
    ax.set_xticklabels([f"User {u}" for u in users])
    ax.legend(title="Política")
    ax.grid(axis="y", linestyle="--", alpha=0.4)
    fig.tight_layout()
    save(fig, filename)


# Gráficos
def plot_avg_turnaround(data, policies, max_pars):
    bar_chart("Turnaround Médio por Política", "Turnaround Médio (s)", "1_turnaround_medio.png",
              policies, max_pars,
              lambda p, mp: avg(data[(p, mp)]["turnaround"]))

def plot_avg_response(data, policies, max_pars):
    bar_chart("Response Time Médio por Política", "Response Time Médio (s)", "2_response_time_medio.png",
              policies, max_pars,
              lambda p, mp: avg(data[(p, mp)]["response"]))

def plot_fairness_turnaround(data, max_par):
    pols = sorted(set(k[0] for k in data if k[1] == max_par))
    users = sorted(set(u for p in pols for u in data[(p, max_par)]["by_user"]))
    user_chart(f"Justiça: Turnaround por Utilizador (max={max_par})", "Turnaround Médio (s)",
               f"3_fairness_turnaround_max{max_par}.png", pols, users,
               lambda p, u: avg(data[(p, max_par)]["by_user"].get(u, {}).get("turnaround", [0])))

def plot_fairness_response(data, max_par):
    pols = sorted(set(k[0] for k in data if k[1] == max_par))
    users = sorted(set(u for p in pols for u in data[(p, max_par)]["by_user"]))
    user_chart(f"Justiça: Response Time por Utilizador (max={max_par})", "Response Time Médio (s)",
               f"4_fairness_response_max{max_par}.png", pols, users,
               lambda p, u: avg(data[(p, max_par)]["by_user"].get(u, {}).get("response", [0])))

def plot_parallelism_impact(data, policies, max_pars):
    x = np.arange(len(max_pars))
    width = 0.8 / len(policies)
    offsets = np.linspace(-(len(policies)-1)/2, (len(policies)-1)/2, len(policies)) * width

    fig, ax = plt.subplots(figsize=(8, 5))
    for i, p in enumerate(policies):
        values = [avg(data[(p, mp)]["turnaround"]) for mp in max_pars]
        bars = ax.bar(x + offsets[i], values, width, label=LABELS.get(p, p),
                      color=COLORS.get(p, "#888"), edgecolor="white", alpha=0.85)
        ax.bar_label(bars, fmt="%.1fs", padding=2, fontsize=7)

    ax.set_title("Impacto do Paralelismo no Turnaround", fontsize=13, fontweight="bold")
    ax.set_xlabel("Máximo de Comandos em Paralelo")
    ax.set_xticks(x)
    ax.set_xticklabels([f"max={mp}" for mp in max_pars])
    ax.legend(title="Política")
    ax.grid(axis="y", linestyle="--", alpha=0.4)
    fig.tight_layout()
    save(fig, "5_impacto_paralelismo.png")


if __name__ == "__main__":
    print("A processar logs...")
    data = parse_logs(LOG_DIR)
    if not data:
        print("Nenhum dado encontrado.")
        sys.exit(0)

    policies = sorted(set(k[0] for k in data))
    max_pars = sorted(set(k[1] for k in data))
    print(f"  {len(data)} cenários encontrados. A gerar gráficos...\n")

    plot_avg_turnaround(data, policies, max_pars)
    plot_avg_response(data, policies, max_pars)
    for mp in max_pars:
        plot_fairness_turnaround(data, mp)
        plot_fairness_response(data, mp)
    plot_parallelism_impact(data, policies, max_pars)

    print(f"Concluído! Gráficos em: {OUTPUT_DIR}/")