#include <gtest/gtest.h>
#include <algorithm>
#include <climits>
#include <random>
#include <vector>
#include "heapsort.hpp"

// internal helpers from heapsort.cpp, not exposed in the header
void heapify(int *array, int size, int i, heritage::SortMetrics &m);
void buildHeap(int *array, int size, heritage::SortMetrics &m);

// metrics sink for the helper tests
static heritage::SortMetrics m;

// sorts v with heapsort and checks it against std::sort
static void expectSorts(std::vector<int> v){
    std::vector<int> expected = v;
    std::sort(expected.begin(), expected.end());
    heapsort(v.data(), (int)v.size());
    EXPECT_EQ(v, expected) << "failed for n = " << v.size();
}

static std::vector<int> randomVector(size_t n, int lo, int hi, unsigned seed){
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(lo, hi);
    std::vector<int> v(n);
    for(int &x : v) x = dist(rng);
    return v;
}

// ---- helpers ----

TEST(Heapify, FixesRootOnly){
    // children of 0 are already heaps, only the root is out of place
    std::vector<int> v = {1, 9, 8, 7, 6, 5, 4};
    heapify(v.data(), (int)v.size(), 0, m);
    EXPECT_TRUE(std::is_heap(v.begin(), v.end()));
    EXPECT_EQ(v[0], 9);
}

TEST(Heapify, RespectsSize){
    // the element at index 2 is outside the heap and must not move
    std::vector<int> v = {1, 2, 100};
    heapify(v.data(), 2, 0, m);
    EXPECT_EQ(v, (std::vector<int>{2, 1, 100}));
}

TEST(Heapify, LeafDoesNothing){
    std::vector<int> v = {5, 3, 4};
    heapify(v.data(), 3, 2, m);
    EXPECT_EQ(v, (std::vector<int>{5, 3, 4}));
}

TEST(BuildHeap, ProducesMaxHeap){
    for(size_t n = 0; n <= 300; ++n){
        std::vector<int> v = randomVector(n, -1000, 1000, (unsigned)n);
        std::vector<int> before = v;
        buildHeap(v.data(), (int)n, m);
        EXPECT_TRUE(std::is_heap(v.begin(), v.end())) << "n = " << n;
        EXPECT_TRUE(std::is_permutation(v.begin(), v.end(), before.begin())) << "n = " << n;
    }
}

// ---- edge cases ----

TEST(Heapsort, NullWithZeroSize){
    int *a = nullptr;
    heapsort(a, 0);
    EXPECT_EQ(a, nullptr);
}

TEST(Heapsort, NullWithNonZeroSize){
    // the null check must stop it before touching memory
    heapsort(nullptr, 10);
}

TEST(Heapsort, SingleElement){ expectSorts({7}); }

TEST(Heapsort, TwoElements){
    expectSorts({1, 2});
    expectSorts({2, 1});
    expectSorts({5, 5});
}

TEST(Heapsort, AllPermutationsUpTo8){
    for(int n = 1; n <= 8; ++n){
        std::vector<int> v(n);
        for(int i = 0; i < n; ++i) v[i] = i;
        do expectSorts(v); while(std::next_permutation(v.begin(), v.end()));
    }
}

TEST(Heapsort, AllEqual){ expectSorts(std::vector<int>(1000, 3)); }

TEST(Heapsort, NegativeNumbers){ expectSorts({-1, -50, 3, 0, -7, 12, -50}); }

TEST(Heapsort, ExtremeValues){ expectSorts({INT_MAX, 0, INT_MIN, -1, INT_MAX, INT_MIN, 1}); }

// ---- input shapes ----

TEST(Heapsort, AlreadySorted){
    for(size_t n : {10u, 100u, 1000u}){
        std::vector<int> v(n);
        for(size_t i = 0; i < n; ++i) v[i] = (int)i;
        expectSorts(v);
    }
}

TEST(Heapsort, ReverseSorted){
    for(size_t n : {10u, 100u, 1000u}){
        std::vector<int> v(n);
        for(size_t i = 0; i < n; ++i) v[i] = (int)(n - i);
        expectSorts(v);
    }
}

TEST(Heapsort, OrganPipe){
    std::vector<int> v;
    for(int i = 0; i < 500; ++i) v.push_back(i);
    for(int i = 500; i > 0; --i) v.push_back(i);
    expectSorts(v);
}

TEST(Heapsort, SawTooth){
    std::vector<int> v;
    for(int i = 0; i < 1000; ++i) v.push_back(i % 17);
    expectSorts(v);
}

TEST(Heapsort, FewDistinctValues){ expectSorts(randomVector(2000, 0, 3, 1)); }

TEST(Heapsort, NearlySorted){
    std::vector<int> v(1000);
    for(int i = 0; i < 1000; ++i) v[i] = i;
    std::mt19937 rng(2);
    for(int s = 0; s < 10; ++s) std::swap(v[rng() % 1000], v[rng() % 1000]);
    expectSorts(v);
}

// sizes around powers of two, where a new level of the heap starts
TEST(Heapsort, SizesAroundPowersOfTwo){
    for(size_t p = 1; p <= 4096; p *= 2)
        for(size_t n : {p - 1, p, p + 1}) expectSorts(randomVector(n, -1000, 1000, (unsigned)n));
}

// ---- random ----

TEST(Heapsort, RandomAllSizesUpTo500){
    for(size_t n = 0; n <= 500; ++n) expectSorts(randomVector(n, -1000, 1000, (unsigned)n + 100));
}

TEST(Heapsort, LargeRandom){ expectSorts(randomVector(200000, INT_MIN, INT_MAX, 3)); }

TEST(Heapsort, Idempotent){
    std::vector<int> v = randomVector(1000, -100, 100, 4);
    heapsort(v.data(), (int)v.size());
    std::vector<int> once = v;
    heapsort(v.data(), (int)v.size());
    EXPECT_EQ(v, once);
}

// ---- metrics ----

TEST(HeapsortMetrics, NullCountsNothing){
    heritage::SortMetrics metrics;
    heapsort(nullptr, 10, metrics);
    EXPECT_EQ(metrics.comparisons, 0u);
    EXPECT_EQ(metrics.element_swaps, 0u);
}

TEST(HeapsortMetrics, CountsWork){
    std::vector<int> v = randomVector(1000, -1000, 1000, 5);
    heritage::SortMetrics metrics;
    heapsort(v.data(), (int)v.size(), metrics);
    EXPECT_TRUE(std::is_sorted(v.begin(), v.end()));
    // every extraction swaps the root to the end, so at least n - 1 swaps
    EXPECT_GE(metrics.element_swaps, 999u);
    // heapsort needs about 2 n log n comparisons, n log n is a safe lower bound
    EXPECT_GE(metrics.comparisons, 1000u * 9);
    EXPECT_EQ(metrics.alloc_count, 0u);
    EXPECT_EQ(metrics.buffer_moves, 0u);
    EXPECT_GE(metrics.elapsed_us, 0.0);
}

TEST(HeapsortMetrics, Accumulates){
    heritage::SortMetrics metrics;
    std::vector<int> v = {3, 1, 2};
    heapsort(v.data(), 3, metrics);
    uint64_t first = metrics.comparisons;
    v = {3, 1, 2};
    heapsort(v.data(), 3, metrics);
    EXPECT_EQ(metrics.comparisons, 2 * first);
}
