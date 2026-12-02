#!/usr/bin/env bash
# Usage: ./bench.sh <binary> <input> [runs=1000] [warmup=50]
# Expects the binary to print its elapsed time in µs on stderr.
set -euo pipefail

bin=${1:?usage: $0 <binary> <input> [runs] [warmup]}
input=${2:?usage: $0 <binary> <input> [runs] [warmup]}
runs=${3:-1000}
warmup=${4:-50}

for ((i = 0; i < warmup; i++)); do "$bin" "$input" >/dev/null 2>&1; done

for ((i = 0; i < runs; i++)); do
  "$bin" "$input" 2>&1 >/dev/null
done | sort -n | awk '
  { t[NR] = $1; sum += $1 }
  END {
    n = NR
    mean = sum / n
    for (i = 1; i <= n; i++) var += (t[i] - mean) ^ 2
    median = (n % 2) ? t[(n + 1) / 2] : (t[n / 2] + t[n / 2 + 1]) / 2
    printf "runs:   %d\n",       n
    printf "mean:   %.3f µs\n",  mean
    printf "stddev: %.3f µs\n",  sqrt(var / n)
    printf "median: %.3f µs\n",  median
    printf "min:    %.3f µs\n",  t[1]
    printf "max:    %.3f µs\n",  t[n]
  }'
