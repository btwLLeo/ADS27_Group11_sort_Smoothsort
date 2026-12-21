#include <iostream>
#include "heapsort.hpp"

using heritage::SortMetrics;

// swaps the elements at positions i and j, counting the swap
static void swap(int *array, int i, int j, SortMetrics &m) {
    m.element_swaps++;
    int t = array[i];
    array[i] = array[j];
    array[j] = t;
}

// returns a > b, counting the comparison
static bool greaterThan(int a, int b, SortMetrics &m) {
    m.comparisons++;
    return a > b;
}

// make sure element i follows the max-heap rule
void heapify(int *array, int size, int i, SortMetrics &m) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && greaterThan(array[left], array[largest], m))
        largest = left;

    if (right < size && greaterThan(array[right], array[largest], m))
        largest = right;

    if (largest != i) {
        swap(array, i, largest, m);
        heapify(array, size, largest, m);
    }
}

// build the maxheap
void buildHeap(int *array, int size, SortMetrics &m) {
    for (int i = size / 2 - 1; i >= 0; --i) {
        heapify(array, size, i, m);
    }
}

// build a max-heap, then repeatedly move the root (max) to the end and heapify the remaining part
// adds the comparisons, swaps and time of this run to m
void heapsort(int *array, int size, SortMetrics &m) {
    heritage::ScopedTimer timer(m.elapsed_us);
    if (!array) return ;
    buildHeap(array, size, m);

    for (int i = size - 1; i > 0; --i) {
        swap(array, 0, i, m);
        heapify(array, i, 0, m);
    }
}

// same as above, for when the metrics are not needed
void heapsort(int *array, int size) {
    SortMetrics unused;
    heapsort(array, size, unused);
}
