#!/usr/bin/env bash
set -euo pipefail

FILE=""
IMPLS="auto,scalar,quake"
REPEAT=5
OUT="results.csv"

usage() {
  echo "Uso: $0 --file data.csv [--impls list] [--repeat N] [--out results.csv]"
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --file) FILE="$2"; shift 2;;
    --impls) IMPLS="$2"; shift 2;;
    --repeat) REPEAT="$2"; shift 2;;
    --out) OUT="$2"; shift 2;;
    -h|--help) usage; exit 0;;
    *) echo "Arg invalido: $1"; usage; exit 1;;
  esac
done

if [[ -z "$FILE" ]]; then
  usage; exit 1
fi

mkdir -p "$(dirname "$OUT")" || true

IFS=',' read -r -a arr <<< "$IMPLS"

if [[ ! -f "$OUT" ]]; then
  echo "arquivo,impl,repeticoes,vectors,dims,elapsed_avg,elapsed_best,vectors_per_sec,elems_per_sec" > "$OUT"
fi

for impl in "${arr[@]}"; do
  line=$(./build/bench_normalize --file "$FILE" --impl "$impl" --repeat "$REPEAT" 2>/dev/null || true)
  if [[ -z "$line" ]]; then
    echo "Falha ao executar impl=$impl" >&2
    continue
  fi
  # Parse campos chave=valor da saida sem usar arrays associativos (compatível com bash 3.x)
  ARQUIVO=""; IMPL_OUT=""; REPETICOES=""; VECTORS=""; DIMS=""; ELAPSED_AVG=""; ELAPSED_BEST=""; VECTORS_PER_SEC=""; ELEMS_PER_SEC=""
  for kv in $line; do
    key=${kv%%=*}
    val=${kv#*=}
    case "$key" in
      Arquivo) ARQUIVO="$val" ;;
      Impl) IMPL_OUT="$val" ;;
      Repeticoes) REPETICOES="$val" ;;
      Vectors) VECTORS="$val" ;;
      Dims) DIMS="$val" ;;
      ElapsedAvg) ELAPSED_AVG="$val" ;;
      ElapsedBest) ELAPSED_BEST="$val" ;;
      VectorsPerSec) VECTORS_PER_SEC="$val" ;;
      ElemsPerSec) ELEMS_PER_SEC="$val" ;;
    esac
  done
  echo "$ARQUIVO,$IMPL_OUT,$REPETICOES,$VECTORS,$DIMS,$ELAPSED_AVG,$ELAPSED_BEST,$VECTORS_PER_SEC,$ELEMS_PER_SEC" >> "$OUT"
done

echo "Resultados adicionados em $OUT"


