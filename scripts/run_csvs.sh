for f in data/*.csv; do
  bash scripts/run_bench.sh --file "$f" --impls auto,scalar,quake --repeat 5 --out results.csv
done