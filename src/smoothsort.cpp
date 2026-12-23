#include <iostream>
#include <algorithm>
#include <array>
#include "smoothsort.hpp"

using heritage::SortMetrics;

// swaps the elements at positions i and j, counting the swap
static void swap(int *array, size_t i, size_t j, SortMetrics &m) {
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

// leonardo numbers L(0)..L(63), computed at compile time with L(k) = L(k-1) + L(k-2) + 1
// L(63) is about 2 * 10^13, so 64 entries cover any array that fits in memory
static constexpr std::array<size_t, 64> LEONARDO = [] {
    std::array<size_t, 64> table{};
    table[0] = table[1] = 1;
    for(size_t k = 2; k < table.size(); ++k) table[k] = table[k - 1] + table[k - 2] + 1;
    return table;
}();

// returns the k-th leonardo number in O(1) from the table
size_t leonardo(int k){ return LEONARDO[k]; }

// valid only for k >= 2 since orders 0 and 1 are leaves
// it returns root - 1 as per the construction of the leonardo heap the right child is the element before the root
size_t rightChild(size_t root) { return root - 1; }

// we must also pass along the k to find the left child, as it's before the whole right tree, and without the k we would not be able to know the shape of the tree
size_t leftChild(size_t root, int k) { return root - 1 - leonardo(k - 2); }

// if the order of the tree is less than 2 then it's just leaves and it's true
// if not we check the max property of the root on each child and we recursively check the whole tree
// left subtree is always one order less than the root, and the right subtree is always two less than the root
bool isHeap(int *array, size_t root, int k){
    if(k < 2) return true;
    size_t left = leftChild(root, k), right = rightChild(root);
    if(array[root] < array[right] || array[root] < array[left]) return false;
    else return isHeap(array, right, k - 2) && isHeap(array, left, k - 1);
}

// first we find the maximum child, then we swap the root and the max-child, finally we sift down that side
void sift(int *array, size_t root, int k, SortMetrics &m){
    if(k < 2) return ;
    size_t left = leftChild(root, k), right = rightChild(root);
    bool isLeft = greaterThan(array[left], array[right], m);
    size_t maxChild = isLeft ? left : right;
    if(greaterThan(array[maxChild], array[root], m)){
        swap(array, maxChild, root, m);
        sift(array, maxChild, isLeft ? k - 1 : k - 2, m);
    }
}

// adds a new element to the forest, considering three cases:
// if the last two trees have consecutive orders (k+1 and k) we merge them into one tree of order k+2
// else if the last tree has order 1 we add a new tree of order 0
// otherwise we add a new tree of order 1
void addTree(int* orders, int& count){
    if(count >= 2 && orders[count - 2] == orders[count - 1] + 1){
        orders[count - 2]++;
        count--;
    }else if(count >= 1 && orders[count - 1] == 1){
        orders[count] = 0;
        count++;
    }else{
        orders[count] = 1;
        count++;
    }
}

// for each node we check that it's bigger than the previous ones
void trinkle(int* array, size_t root, int* orders, int i, SortMetrics &m){
    while(i > 0){
        size_t prev = root - leonardo(orders[i]);

        if(!greaterThan(array[prev], array[root], m)) break;

        int k = orders[i];
        if(k >= 2){
            size_t left = leftChild(root, orders[i]);
            size_t right = rightChild(root);
            if(!greaterThan(array[prev], array[left], m) || !greaterThan(array[prev], array[right], m)) break;
        }

        swap(array, root, prev, m);
        root = prev;
        i--;
    }
    sift(array, root, orders[i], m);
}

// first phase: add one element at a time to the forest of leonardo heaps, keeping the roots sorted
// second phase: remove the max (last root) each step, splitting its tree into its two children and fixing their roots
// adds the comparisons, swaps, time and the size of orders (extra memory) of this run to m
void smoothsort(int* array, size_t n, SortMetrics &m){
    heritage::ScopedTimer timer(m.elapsed_us);
    if(!array) return;
    int orders[64];
    int count = 0;
    m.peak_aux_bytes = std::max(m.peak_aux_bytes, sizeof(orders));

    for(size_t i = 0; i < n; ++i){
        addTree(orders, count);
        trinkle(array, i, orders, count - 1, m);
    }

    for(size_t end = n; end-- > 0; ){
        int k = orders[count - 1];
        count--;
        if(k >= 2){
            size_t left = leftChild(end, k), right = rightChild(end);

            orders[count] = k - 1;
            count++;
            trinkle(array, left, orders, count - 1, m);

            orders[count] = k - 2;
            count++;
            trinkle(array, right, orders, count - 1, m);
        }
    }
}

// same as above, for when the metrics are not needed
void smoothsort(int* array, size_t n){
    SortMetrics unused;
    smoothsort(array, n, unused);
}

SortBuffer::SortBuffer(size_t n) : data(new int[n]()), size(n) {}

SortBuffer::SortBuffer(const SortBuffer &other) : data(new int[other.size]), size(other.size) {
    std::copy(other.data, other.data + size, data);
}

// allocate and copy first, so a failed new leaves *this unchanged; self-assignment copies onto a fresh array
SortBuffer &SortBuffer::operator=(const SortBuffer &other) {
    int *fresh = new int[other.size];
    std::copy(other.data, other.data + other.size, fresh);
    delete[] data;
    data = fresh;
    size = other.size;
    return *this;
}

SortBuffer::~SortBuffer() { delete[] data; }

void sort(SortBuffer &buf, SortMetrics &m) { smoothsort(buf.data, buf.size, m); }
