## TP1 – normalize_feature_vector

### Passo a passo (scripts em ordem)
1) Build base do projeto:
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

2) Gerar os CSVs de teste:
```bash
bash scripts/create-csvs.sh
```

3) Rodar os benchmarks em todos os CSVs gerados e agregar no results.csv:
```bash
bash scripts/run_csvs.sh
```

4) Plotar os resultados (abre gráfico e imprime resumo no terminal):
```bash
python3 tools/plot_results.py results.csv
```

Observação (opcional por plataforma):
- Em Apple Silicon/ARM, você pode compilar com NEON: `cmake -B build -DCMAKE_BUILD_TYPE=Release -DUSE_NEON=ON && cmake --build build -j`.
- Em x86 Linux, você pode habilitar SSE/AVX conforme descrito mais abaixo.

Implementações e benchmark de normalização de vetores:
- Baseline escalar
- Quake III (fast inverse sqrt + Newton-Raphson)
- SIMD x86: SSE e AVX2
- ARM: NEON (Apple Silicon/ARM Linux)

### Pré-requisitos
- CMake ≥ 3.15, GCC/Clang com suporte a C11
- Python 3 (para gerar CSV e scripts auxiliares)

### Build
Crie o build padrão (Release):
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Habilitar otimizações específicas (apenas se suportadas pela sua CPU/compilador):
- x86 SSE2:
```bash
cmake -B build-sse -DCMAKE_BUILD_TYPE=Release -DUSE_SSE2=ON && cmake --build build-sse -j
```
- x86 AVX2:
```bash
cmake -B build-avx -DCMAKE_BUILD_TYPE=Release -DUSE_AVX2=ON && cmake --build build-avx -j
```
- ARM NEON (Linux aarch64/macOS Apple Silicon):
```bash
cmake -B build-neon -DCMAKE_BUILD_TYPE=Release -DUSE_NEON=ON && cmake --build build-neon -j
```

Obs.: Em `auto`, o binário usa a melhor implementação disponível conforme as flags de build.

### Gerar dados (CSV)
```bash
python3 tools/generate_csv.py --num-vectors 100000 --dims 64 --dist normal --seed 123 --output data/d64_n100k.csv
```
Opções de `--dist`: `uniform`, `normal`, `ones`, `zeros`.

### Executar benchmark
```bash
./build/bench_normalize --file data/d64_n100k.csv --impl auto --repeat 5 --validate
```
`--impl`: `auto|scalar|quake|sse|avx|neon`

Saída exemplo (uma linha):
```
Arquivo=... Impl=auto Repeticoes=5 Vectors=100000 Dims=64 ElapsedAvg=... ElapsedBest=... VectorsPerSec=... ElemsPerSec=...
```

### Script de rodadas
Após compilar (`build`), rode múltiplas implementações e agregue em CSV:
```bash
bash scripts/run_bench.sh --file data/d64_n100k.csv --impls auto,scalar,quake --repeat 5 --out results.csv
python3 tools/plot_results.py results.csv  # opcional (matplotlib)
```

### Notas
- Em Apple Silicon (ARM), use `-DUSE_NEON=ON`. Em x86 Linux, use `-DUSE_SSE2` e/ou `-DUSE_AVX2`.
- `--validate` verifica se a norma dos vetores normalizados está ~1 (tolerância 1e-4).

### Quickstart (exemplos por plataforma)
- macOS Apple Silicon (ARM):
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DUSE_NEON=ON
cmake --build build -j
python3 tools/generate_csv.py --num-vectors 100000 --dims 64 --dist normal --seed 123 --output data/d64_n100k.csv
./build/bench_normalize --file data/d64_n100k.csv --impl auto --repeat 5 --validate
# opcional, se compilou com NEON:
./build/bench_normalize --file data/d64_n100k.csv --impl neon --repeat 5
```

- Linux x86_64 (SSE2):
```bash
cmake -B build-sse -DCMAKE_BUILD_TYPE=Release -DUSE_SSE2=ON && cmake --build build-sse -j
./build-sse/bench_normalize --file data/d64_n100k.csv --impl sse --repeat 5
```

- Linux x86_64 (AVX2):
```bash
cmake -B build-avx -DCMAKE_BUILD_TYPE=Release -DUSE_AVX2=ON && cmake --build build-avx -j
./build-avx/bench_normalize --file data/d64_n100k.csv --impl avx --repeat 5
```

### Seleção de implementação
- As opções de `--impl` disponíveis dependem das flags de build usadas:
  - `sse` só aparece se compilado com `-DUSE_SSE2=ON`.
  - `avx` só aparece se compilado com `-DUSE_AVX2=ON`.
  - `neon` só aparece se compilado com `-DUSE_NEON=ON`.
- `auto` escolhe a melhor implementação que foi compilada no binário.

### Erros comuns
- Headers SSE/AVX em ARM (Apple Silicon):
  - Sintoma: erros de compilação apontando `xmmintrin.h`/`immintrin.h`.
  - Solução: compile sem `-DUSE_SSE2`/`-DUSE_AVX2`. Em ARM, use `-DUSE_NEON=ON`.
- AVX2 não suportado na CPU:
  - Sintoma: falha ao executar binário AVX2 em CPU antiga.
  - Solução: use o build SSE2 ou apenas `auto/scalar/quake`.

