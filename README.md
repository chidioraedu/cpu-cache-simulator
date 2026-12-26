# CPU Cache Simulator

A computer architecture project exploring how cache organization and memory access patterns affect hit and miss rates. The objective is to develop, validate, and explain a trace-driven cache simulator in C, then use it to investigate the performance implications of memory locality.

**Project status:** In development. A reference LRU baseline and regression checks are available; the independent implementation and comparative experiments are the next milestones.

## Design problem

A processor cannot access main memory as quickly as its cache. Identical amounts of cache storage can behave differently depending on associativity, replacement policy, and the order of memory accesses. This project isolates those factors using a consistent, synthetic cache model.

## Architecture

```text
Hexadecimal byte-address trace
           |
      Address decoder
           |
      Set + tag lookup
           |
      Hit or miss?
       /        \
  Update LRU    Allocate / evict
       \        /
      Hit / miss counters
```

| Parameter | Baseline |
|---|---|
| Cache capacity | 32 KiB |
| Cache line size | 64 bytes |
| Total cache lines | 512 |
| Associativity | Configurable; compare 1-, 2-, 4-, and 8-way |
| Replacement | LRU baseline; FIFO planned |
| Input | Hexadecimal byte addresses, one per line |
| Output | Hit and miss counts |

For associativity A, the number of sets is 512 / A. The byte offset occupies six low-order bits; the remaining block address determines the set and tag.

## Run the reference baseline

Requires a C11 compiler (GCC or Clang) and Python 3 for regression checks. No external hardware is needed.

```bash
gcc -std=c11 -Wall -Wextra -Werror cache.c -o cache
python3 check.py
printf '0\n8000\n0\n8000\n' | ./cache 1
printf '0\n8000\n0\n8000\n' | ./cache 2
```

The numeric argument to `cache` is the associativity. The same two addresses conflict in a direct-mapped cache but can coexist in a two-way cache under this model.

## Implementation roadmap

| Stage | Component | Validation |
|---|---|---|
| 1 | C foundations: structs, arrays, pointers, functions, bitwise operations, and file I/O | Explain each data structure and read trace input independently |
| 2 | Address decoding and cache geometry | Calculate offsets, sets, and tags by hand; match program output |
| 3 | Hit/miss detection and allocation | Verify cold, repeated, and conflicting address sequences |
| 4 | Replacement policies | Implement LRU and FIFO independently; predict eviction sequences |
| 5 | Trace generation | Generate row-major, column-major, and tiled matrix traces |
| 6 | Comparative experiments | Sweep associativity and replacement; plot misses and explain tradeoffs |
| 7 | Reproducibility | Document assumptions, run regression tests and publish reproducible results |

## Planned benchmark

Reproduce the synthetic 256 × 256 matrix example: 65,536 misses for column-major versus 4,096 for 16 × 16 tiles under the specified cold direct-mapped model. These are reference expectations, not measured CPU timings. Validate the trace assumptions and explain why locality produces different results.

## Repository structure

- `cache.c` — reference C trace simulator and LRU baseline.
- `check.py` — reproducible baseline regression cases.

## Scope and limitations

This models a simplified single-level cache. It does not model CPU cycle timings, prefetching, coherence, write costs, or a real memory hierarchy.

*Development note: the initial reference baseline was prepared with AI assistance. Independent implementation, experiments, and validation will be recorded in subsequent commits.*
