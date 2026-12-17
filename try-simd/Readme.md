# Auto-vectorization: when does SIMD actually help?

A small experiment to see what GCC's auto-vectorizer does to a simple
array add, and why the speedup depends on where the data lives.

## The code

```c
__attribute__((noinline)) // stop GCC from inlining and skipping repeated calls
void array(float* restrict a, float* restrict b, float* restrict out, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        out[i] = a[i] + b[i];
    }
}
```

`main` fills `a[i] = i * 2` and `b[i] = i * 3`, times many repeated calls
with `clock()`, and prints one element of `out` as a correctness check
(`out[i]` should always equal `i * 5`).

## Setup

- CPU:  Intel(R) Core(TM) i7-8565U CPU @1.80GHz
- Compiler: GCC 16, `-O3 -march=native`
- Baseline: same code built with `-fno-tree-vectorize` (no SIMD)
- `restrict` tells the compiler the arrays don't overlap
- `noinline` forces a real call each repetition
- Each result is the average of 3 runs

## Results

| Array size | Data size (3 arrays) | Where it fits | Vectorized | Scalar | Speedup |
|---|---|---|---|---|---|
| 1,000,000 | 12 MB | RAM | 0.494 s | 0.610 s | 1.25x |
| 1,000 | 12 KB | L1 cache | 0.073 s | 0.408 s | ~5.6x |

The code and compiler are the same in both rows. Only the array size changed.

## What I learned

- GCC vectorized the loop with no hand-written SIMD.
  `-fopt-info-vec-optimized` reported:  14:24 optimized: loop vectorized using 32 byte vectors (8 floats) and unroll factor 8
- SIMD speeds up computation, but it can't speed up waiting for memory.
- The loop does 1 add per 12 bytes of memory traffic (2 loads + 1 store).
  At 12 MB the data streams from RAM, so memory bandwidth limits both
  versions and SIMD gives only 1.25x.
- At 12 KB everything fits in L1 cache, arithmetic becomes the bottleneck,
  and processing 8 floats per instruction (AVX2) gives ~5.6x.
- The theoretical 8x isn't reached because of per-call overhead,
  load/store limits, and timing noise on short runs.

## Pitfalls I hit

- **Timing too little work.** One pass took about a millisecond, which is
  too close to `clock()` resolution. Fix: repeat the call many times and
  time the whole loop.
- **The compiler removing work.** Early results were impossibly fast. The
  function was inlined, and GCC could tell the repeated calls were
  redundant. Fix: `__attribute__((noinline))`.
- **Uninitialized memory.** I first filled only half the arrays but added
  all of them, so I was reading memory that was never written. Fix: fill
  exactly the range that gets processed.
- **Out-of-bounds read.** `out[n]` is one past the end. Valid indices are
  `0` to `n-1`.
- **Unused results.** If nothing reads `out`, the optimizer can delete the
  loop. Fix: print one element after timing.

## Run it

```bash
gcc -O3 -march=native -fopt-info-vec-optimized simd.c -o vec
gcc -O3 -march=native -fno-tree-vectorize simd.c -o novec
./vec
./novec
```

Change `n` and the repeat count in `main` to test other sizes.

## Next steps

- Try `n = 100000` (1.2 MB, L2/L3 cache) to see where the speedup falls
  between the two results.
- Rewrite the loop with AVX2 intrinsics (`_mm256_add_ps`) and compare it
  with the compiler's version.
- Compare the assembly on Godbolt: `vaddps ymm` (8-wide) vs `addss` (scalar).
