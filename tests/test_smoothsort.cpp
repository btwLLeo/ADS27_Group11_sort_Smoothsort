#include <gtest/gtest.h>
#include <algorithm>
#include <climits>
#include <random>
#include <vector>
#include "smoothsort.hpp"
#include "heapsort.hpp"

// internal helpers from smoothsort.cpp, not exposed in the header
size_t leonardo(int k);
size_t leftChild(size_t root, int k);
size_t rightChild(size_t root);
bool isHeap(int *array, size_t root, int k);

// sorts v with smoothsort and checks it against std::sort
static void expectSorts(std::vector<int> v){
    std::vector<int> expected = v;
    std::sort(expected.begin(), expected.end());
    smoothsort(v.data(), v.size());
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

TEST(Leonardo, FirstNumbers){
    const size_t expected[] = {1, 1, 3, 5, 9, 15, 25, 41, 67, 109, 177};
    for(int k = 0; k < 11; ++k) EXPECT_EQ(leonardo(k), expected[k]) << "k = " << k;
}

TEST(Leonardo, Recurrence){
    for(int k = 2; k < 40; ++k) EXPECT_EQ(leonardo(k), leonardo(k - 1) + leonardo(k - 2) + 1);
}

TEST(Children, PositionsInOrder4Tree){
    // order 4 tree has 9 nodes, root at 8: right subtree (order 2) ends at 7, left (order 3) ends at 4
    EXPECT_EQ(rightChild(8), 7u);
    EXPECT_EQ(leftChild(8, 4), 4u);
}

TEST(IsHeap, LeavesAreHeaps){
    int a[1] = {42};
    EXPECT_TRUE(isHeap(a, 0, 0));
    EXPECT_TRUE(isHeap(a, 0, 1));
}

TEST(IsHeap, DetectsValidAndInvalid){
    int valid[3] = {1, 2, 3};  // order 2: left 0, right 1, root 2
    EXPECT_TRUE(isHeap(valid, 2, 2));
    int badRoot[3] = {3, 2, 1};
    EXPECT_FALSE(isHeap(badRoot, 2, 2));
    // order 3 (5 nodes): left subtree order 2 at [0..2], right order 1 at [3], root at 4
    int deep[5] = {5, 1, 2, 0, 4};  // left subtree root 2 < child 5
    EXPECT_FALSE(isHeap(deep, 4, 3));
}

// ---- edge cases ----

TEST(Smoothsort, NullWithZeroSize){
    int *a = nullptr;
    smoothsort(a, 0);
    EXPECT_EQ(a, nullptr);
}

TEST(Smoothsort, SingleElement){ expectSorts({7}); }

TEST(Smoothsort, TwoElements){
    expectSorts({1, 2});
    expectSorts({2, 1});
    expectSorts({5, 5});
}

TEST(Smoothsort, ThreeElementsAllPermutations){
    std::vector<int> v = {1, 2, 3};
    do expectSorts(v); while(std::next_permutation(v.begin(), v.end()));
}

TEST(Smoothsort, AllPermutationsUpTo8){
    for(int n = 1; n <= 8; ++n){
        std::vector<int> v(n);
        for(int i = 0; i < n; ++i) v[i] = i;
        do expectSorts(v); while(std::next_permutation(v.begin(), v.end()));
    }
}

TEST(Smoothsort, AllEqual){ expectSorts(std::vector<int>(1000, 3)); }

TEST(Smoothsort, NegativeNumbers){ expectSorts({-1, -50, 3, 0, -7, 12, -50}); }

TEST(Smoothsort, ExtremeValues){ expectSorts({INT_MAX, 0, INT_MIN, -1, INT_MAX, INT_MIN, 1}); }

// ---- input shapes ----

TEST(Smoothsort, AlreadySorted){
    for(size_t n : {10u, 100u, 1000u}){
        std::vector<int> v(n);
        for(size_t i = 0; i < n; ++i) v[i] = (int)i;
        expectSorts(v);
    }
}

TEST(Smoothsort, ReverseSorted){
    for(size_t n : {10u, 100u, 1000u}){
        std::vector<int> v(n);
        for(size_t i = 0; i < n; ++i) v[i] = (int)(n - i);
        expectSorts(v);
    }
}

TEST(Smoothsort, OrganPipe){
    std::vector<int> v;
    for(int i = 0; i < 500; ++i) v.push_back(i);
    for(int i = 500; i > 0; --i) v.push_back(i);
    expectSorts(v);
}

TEST(Smoothsort, SawTooth){
    std::vector<int> v;
    for(int i = 0; i < 1000; ++i) v.push_back(i % 17);
    expectSorts(v);
}

TEST(Smoothsort, FewDistinctValues){ expectSorts(randomVector(2000, 0, 3, 1)); }

TEST(Smoothsort, NearlySorted){
    std::vector<int> v(1000);
    for(int i = 0; i < 1000; ++i) v[i] = i;
    std::mt19937 rng(2);
    for(int s = 0; s < 10; ++s) std::swap(v[rng() % 1000], v[rng() % 1000]);
    expectSorts(v);
}

// sizes around leonardo numbers, where the forest shape changes
TEST(Smoothsort, SizesAroundLeonardoNumbers){
    for(int k = 0; k < 15; ++k){
        size_t L = leonardo(k);
        for(size_t n : {L - 1, L, L + 1}) expectSorts(randomVector(n, -1000, 1000, (unsigned)n));
    }
}

// ---- random ----

TEST(Smoothsort, RandomAllSizesUpTo500){
    for(size_t n = 0; n <= 500; ++n) expectSorts(randomVector(n, -1000, 1000, (unsigned)n + 100));
}

TEST(Smoothsort, LargeRandom){ expectSorts(randomVector(200000, INT_MIN, INT_MAX, 3)); }

TEST(Smoothsort, Idempotent){
    std::vector<int> v = randomVector(1000, -100, 100, 4);
    smoothsort(v.data(), v.size());
    std::vector<int> once = v;
    smoothsort(v.data(), v.size());
    EXPECT_EQ(v, once);
}

// ---- metrics ----

TEST(SmoothsortMetrics, EmptyCountsNothing){
    heritage::SortMetrics metrics;
    smoothsort(nullptr, 0, metrics);
    EXPECT_EQ(metrics.comparisons, 0u);
    EXPECT_EQ(metrics.element_swaps, 0u);
}

TEST(SmoothsortMetrics, CountsWorkOnRandom){
    std::vector<int> v = randomVector(1000, -1000, 1000, 5);
    heritage::SortMetrics metrics;
    smoothsort(v.data(), v.size(), metrics);
    EXPECT_TRUE(std::is_sorted(v.begin(), v.end()));
    EXPECT_GT(metrics.comparisons, 0u);
    EXPECT_GT(metrics.element_swaps, 0u);
    EXPECT_EQ(metrics.alloc_count, 0u);
    EXPECT_EQ(metrics.buffer_moves, 0u);
    EXPECT_EQ(metrics.peak_aux_bytes, 64 * sizeof(int));
    EXPECT_GE(metrics.elapsed_us, 0.0);
}

// the main point of smoothsort: on sorted input it does no swaps and O(n) comparisons
TEST(SmoothsortMetrics, SortedInputIsLinear){
    const size_t n = 10000;
    std::vector<int> v(n);
    for(size_t i = 0; i < n; ++i) v[i] = (int)i;
    heritage::SortMetrics metrics;
    smoothsort(v.data(), n, metrics);
    EXPECT_EQ(metrics.element_swaps, 0u);
    EXPECT_LE(metrics.comparisons, 4 * n);
}

TEST(SmoothsortMetrics, BeatsHeapsortOnSortedInput){
    const int n = 10000;
    std::vector<int> a(n), b(n);
    for(int i = 0; i < n; ++i) a[i] = b[i] = i;
    heritage::SortMetrics smooth, heap;
    smoothsort(a.data(), n, smooth);
    heapsort(b.data(), n, heap);
    EXPECT_LT(smooth.comparisons, heap.comparisons);
    EXPECT_LT(smooth.element_swaps, heap.element_swaps);
}
