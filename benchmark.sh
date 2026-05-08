#!/bin/bash

echo "===== BENCHMARK ====="

time ./editor < bigfile.txt

echo "===== STRACE ====="

strace -c ./editor < bigfile.txt

echo "===== PERF ====="

perf stat ./editor < bigfile.txt