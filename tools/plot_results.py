#!/usr/bin/env python3
import csv
import sys

def read_results(path):
    rows = []
    with open(path, newline='') as f:
        reader = csv.DictReader(f)
        for r in reader:
            rows.append(r)
    return rows

def main():
    if len(sys.argv) < 2:
        print("Uso: plot_results.py results.csv")
        sys.exit(1)
    rows = read_results(sys.argv[1])
    if not rows:
        print("Arquivo vazio")
        sys.exit(0)
    # Aggregate last run per impl for a quick view
    by_impl = {}
    for r in rows:
        by_impl[r['impl']] = r
    print("Resumo (impl -> elems/s):")
    for impl, r in by_impl.items():
        print(f"{impl:8s} -> {float(r['elems_per_sec']):.2f}")
    try:
        import matplotlib.pyplot as plt
        impls = list(by_impl.keys())
        vals = [float(by_impl[i]['elems_per_sec']) for i in impls]
        plt.figure(figsize=(8,4))
        plt.bar(impls, vals)
        plt.ylabel('Elements per second')
        plt.title('Throughput por implementação')
        plt.tight_layout()
        plt.show()
    except Exception as e:
        print("Matplotlib não disponível ou falhou para plotar (ignorado):", e)

if __name__ == '__main__':
    main()


