#pragma once

#include <cstddef>
#include "ADS_metrics.hpp"

void smoothsort(int *, size_t);
void smoothsort(int *, size_t, heritage::SortMetrics &);

// course interface: an owning, zero-initialised int array; copies are deep, so no double free
class SortBuffer {
public:
    int *data;
    size_t size;

    explicit SortBuffer(size_t size);
    SortBuffer(const SortBuffer &other);
    SortBuffer &operator=(const SortBuffer &other);
    ~SortBuffer();

    int *begin() noexcept { return data; }
    int *end() noexcept { return data + size; }
};

// sorts buf with smoothsort, adding comparisons, swaps and time to m
void sort(SortBuffer &buf, heritage::SortMetrics &m);
