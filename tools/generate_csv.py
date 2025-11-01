#!/usr/bin/env python3
import argparse
import random
import sys

def main():
    p = argparse.ArgumentParser(description="Generate CSV of float vectors")
    p.add_argument("--num-vectors", type=int, required=True)
    p.add_argument("--dims", type=int, required=True)
    p.add_argument("--dist", choices=["uniform","normal","ones","zeros"], default="uniform")
    p.add_argument("--seed", type=int, default=123)
    p.add_argument("--output", type=str, default="-")
    p.add_argument("--uniform-range", type=float, nargs=2, default=[-1.0, 1.0])
    p.add_argument("--normal-mean", type=float, default=0.0)
    p.add_argument("--normal-std", type=float, default=1.0)
    args = p.parse_args()

    random.seed(args.seed)
    out = sys.stdout if args.output == "-" else open(args.output, "w")
    try:
        if args.dist == "uniform":
            a, b = args.uniform_range
            gen = lambda: random.uniform(a, b)
        elif args.dist == "normal":
            mu, sigma = args.normal_mean, args.normal_std
            gen = lambda: random.gauss(mu, sigma)
        elif args.dist == "ones":
            gen = lambda: 1.0
        else:
            gen = lambda: 0.0

        for _ in range(args.num_vectors):
            row = [f"{gen():.8f}" for _ in range(args.dims)]
            out.write(",".join(row) + "\n")
    finally:
        if out is not sys.stdout:
            out.close()

if __name__ == "__main__":
    main()


