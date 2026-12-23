# Smoothsort

A C++20 reconstruction of Edsger W. Dijkstra's **Smoothsort** (1981), compared against
heapsort with correctness tests and benchmarks.

Submission for the *Algorithmic Heritage* project, Algorithms and Data Structures,
University of Trento, 2026-2027.

- Group: 11. Repository: `ADS27_Group11_sort_Smoothsort`; GitHub contributors: `btwLLeo`, `tomm-06`.
- History, reconstruction (pseudocode, ambiguities), theoretical analysis, measured
  results and legacy are in **[REPORT.md](REPORT.md)**.

## The algorithm and its source

Smoothsort is an in-place comparison sort. Like heapsort it runs in O(N log N) in the worst case.
Unlike heapsort, it is adaptive: it runs in O(N) on input that is already sorted. It keeps
the unsorted prefix of the array as a forest of max-heaps whose sizes are Leonardo
numbers (1, 1, 3, 5, 9, 15, ...), with the roots in ascending order.

Original source: E. W. Dijkstra, "Smoothsort, an alternative for sorting in situ",
*Science of Computer Programming* 1 (1982), pp. 223–233 (manuscript EWD796a).

Our implementation (`src/smoothsort.cpp`) does not use the paper's `(p, b, c)` bit-vector
encoding. It keeps the tree orders on a fixed stack `int orders[64]` and reads the
Leonardo numbers from a compile-time table. REPORT.md explains why.

The course interface is a thin layer over it, declared in `include/smoothsort.hpp`:

```cpp
SortBuffer buf(n);                    // owns a zero-initialised int[n] (raw int* data, size_t size)
std::copy(src, src + n, buf.begin()); // begin() / end() give int*
heritage::SortMetrics m;
sort(buf, m);                         // smoothsort over buf, metrics added to m
```

Copying a `SortBuffer` copies the array (copy constructor and copy assignment), so two buffers
never free the same memory.

## Repository structure

```
include/
  smoothsort.hpp      smoothsort(int*, size_t), an overload that fills SortMetrics,
                      and the course interface SortBuffer + sort(SortBuffer&, SortMetrics&)
  heapsort.hpp        heapsort(int*, int) and its SortMetrics overload (baseline)
  ADS_metrics.hpp     course-provided metrics structs (SortMetrics) and ScopedTimer
src/
  smoothsort.cpp      smoothsort implementation and SortBuffer / sort
  heapsort.cpp        heapsort implementation
  main.cpp            demo: cross-checks smoothsort against heapsort and std::sort,
                      then prints metrics for random/sorted/reversed n = 100000
tests/
  test_smoothsort.cpp GoogleTest suite for smoothsort and SortBuffer (35 tests)
  test_heapsort.cpp   GoogleTest suite for heapsort (25 tests)
benchmark/
  benchmark.cpp       writes results/smoothsort.csv and results/heapsort.csv
  plot.py             turns those CSVs into results/plots.png
results/              committed benchmark output (CSV + plot)
CMakeLists.txt        build definition
REPORT.md             report
```

## Requirements

- g++ (GCC >= 12) with C++20 support
- CMake >= 3.14
- Internet access on first configure: CMake downloads GoogleTest (pinned commit) with `FetchContent`
- For the plot only: Python 3 with `matplotlib`

Tested on Ubuntu 24.04 (WSL2), GCC 13.3.0, CMake 3.28.3, Python 3.12.3 / matplotlib 3.6.3.

## Build

From the repository root:

```sh
cmake -S . -B build
cmake --build build
```

This builds four executables in `build/`: `smoothsort`, `benchmark`, `test_smoothsort`,
`test_heapsort`.

Our own targets compile with `-std=c++20 -O2 -Wall -Wextra -Werror`, with no warnings.
GoogleTest is built with its own flags. To see the exact compiler command lines:

```sh
cmake --build build --clean-first --verbose
```

## Run

```sh
./build/smoothsort
```

The program sorts random arrays (fixed seed `srand(42)`) of every size from 0 to 9999 with
smoothsort, heapsort and `std::sort`, and prints a line only if the results differ. It then prints comparisons,
swaps, auxiliary memory and time for both algorithms on random, sorted and reversed
inputs with n = 100000.

## Correctness tests

```sh
ctest --test-dir build --output-on-failure
```

This runs the 60 GoogleTest cases. Each executable can also be run on its own:
`./build/test_smoothsort`, `./build/test_heapsort`.

The tests compare the output with `std::sort` and cover:

- **Boundary cases:** `nullptr` with size 0 and with size 10 (a no-op that counts no work),
  1 and 2 elements, all permutations up to n = 8, all-equal keys, negative values,
  `INT_MIN`/`INT_MAX`, and sizes L−1, L, L+1 around Leonardo numbers (smoothsort) or
  around powers of two (heapsort).
- **Input shapes:** sorted, reversed, organ-pipe, saw-tooth, few distinct values,
  nearly sorted.
- **Random inputs:** every size from 0 to 500, and n = 200000 over the full `int` range. Seeds are fixed (`std::mt19937`).
- **SortBuffer:** size and zero-initialisation, the empty buffer, `sort` matching `std::sort`,
  deep copy construction and assignment, and self-assignment. Running the tests under ASan
  (below) also checks that there is no double free.
- **Internal helpers:** `leonardo`, `leftChild`/`rightChild`, `isHeap`, `heapify`, `buildHeap`.
- **Metrics:** for example, no swaps and at most 4n comparisons for smoothsort on sorted input,
  and fewer comparisons and swaps than heapsort on that input.

## AddressSanitizer check

Use a separate build directory with ASan enabled:

```sh
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address -fno-omit-frame-pointer -g"
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
./build-asan/smoothsort > /dev/null
```

GCC's ASan on Linux includes LeakSanitizer. A memory error or leak makes the program exit
with a non-zero status and an ASan report, so the test run fails. On our machine every
test passed and `smoothsort` exited with status 0 and no report.

## Benchmarks

Benchmarks use the normal build (`build/`, no AddressSanitizer):

```sh
./build/benchmark
python3 benchmark/plot.py
```

- **Inputs:** n = 1000, 2000, 4000, ..., 1024000 (doubling). Three generators:
  `random` (`rand()`), `sorted` (`a[i] = i`), `reversed` (`a[i] = n - i`).
- **Seed:** `srand(42)` is called once at the start, so every execution produces the same data.
  Each repetition of `random` draws new numbers from that sequence.
- **Repetitions:** 5 per (input, n). Smoothsort and heapsort sort copies of the same array.
  The CSV stores the mean comparisons, swaps and time (µs, `steady_clock`) and the
  peak auxiliary bytes.
- **Output:** `results/smoothsort.csv` and `results/heapsort.csv` with columns
  `input,n,comparisons,swaps,peak_aux_bytes,time_us`. The path is fixed at build time to
  `<repo>/results`, so **running the benchmark overwrites the committed CSVs.**
  `plot.py` writes `results/plots.png` (3×3 grid: comparisons/swaps/time × input type).
- **Runtime:** about 6 s on the test machine above.
- **Reproducibility:** comparison and swap counts are deterministic. A fresh run gave the
  same counts as the committed CSVs; only the timings change.
- **Machine used for the committed `results/`:** TODO (CPU, RAM, OS, compiler). The
  reproduction above ran on an Intel Core i7-13620H, 8 GB RAM visible to WSL2, Ubuntu 24.04, GCC 13.3.0.

The results are discussed in [REPORT.md › Practical analysis](REPORT.md#practical-analysis).

## Known limitations

- With the current `CMakeLists.txt` and the commands above, nothing is optimized (no `-O` flag),
  benchmarks included, so timings from such a build are not representative (see Build).
- Only arrays of `int` can be sorted; there is no generic or iterator interface. `heapsort` takes an `int`
  size, so it is limited to n ≤ `INT_MAX`.
- Smoothsort is not stable.
- The benchmark only uses random, sorted and reversed inputs: there is no nearly-sorted series,
  even though that is where smoothsort's adaptivity matters. Times are the mean of 5 runs, with
  no warm-up and no variance reported.
- The benchmark always writes into the source tree's `results/` folder, so running it overwrites the committed results.

## Effort division

- **Tommaso Zucca:** research and writing of [REPORT.md](REPORT.md).
- **Rares Leonardo Postelnicu:** code, correctness tests, benchmarks and this README.

## License

MIT, see [LICENSE](LICENSE).
