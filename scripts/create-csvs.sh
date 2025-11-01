mkdir -p data
dists="uniform normal"
dims="16 64"
nums="1000 10000 100000"
for dist in $dists; do
  for d in $dims; do
    for n in $nums; do
      python3 tools/generate_csv.py --num-vectors $n --dims $d --dist $dist --seed 123 --output "data/${dist}_d${d}_n${n}.csv"
    done
  done
done