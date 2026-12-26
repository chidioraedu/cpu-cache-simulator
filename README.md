# CPU Cache Simulator

A trace-driven C simulator investigating how cache associativity, replacement policy and memory access order influence misses.

**Status: starter simulator — in progress.** The original LRU simulator and initial checks were generated with AI assistance. Independent implementations and experiments will be documented in subsequent commits.

## Run

Requires a C11 compiler (GCC or Clang) and Python 3 for checks. No specialized hardware is needed.

```sh
gcc -std=c11 -Wall -Wextra -Werror cache.c -o cache
python3 check.py
printf '0\n8000\n0\n8000\n' | ./cache 1
printf '0\n8000\n0\n8000\n' | ./cache 2
```

Each input line is a hexadecimal byte address. The command-line argument is associativity; output is hits followed by misses.

## Model

The simulator has 32 KiB of capacity, 64-byte cache lines and 512 total lines. Associativity changes the number of sets while keeping capacity constant. The baseline uses least-recently-used (LRU) replacement.

The simulator does not model real CPU timings, prefetching, multiple cache levels, coherence or write costs.

## Build milestones

- [x] AI-assisted LRU starter and five baseline regression cases
- [ ] Explain addresses, offsets, sets, tags and conflict misses by hand
- [ ] Learn C structs, pointers, arrays and bitwise operations from the existing implementation
- [ ] Implement FIFO replacement and compare eviction order with LRU
- [ ] Generate column-major, row-major and tiled matrix traces
- [ ] Compare 1-, 2-, 4-, and 8-way caches at fixed capacity
- [ ] Reproduce and explain the synthetic 256 × 256 matrix benchmark (65,536 misses column-major versus 4,096 for 16 × 16 tiles under the specified cold direct-mapped cache model)
- [ ] Plot benchmark results and document assumptions and independent contributions

## Structure

- `cache.c`: original LRU cache simulator
- `check.py`: baseline regression cases with known expected hit/miss counts
