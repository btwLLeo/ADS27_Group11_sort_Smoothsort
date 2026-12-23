#include "smoothsort.hpp"
#include "heapsort.hpp"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

void print(int *a, int n){
    for(int i = 0; i < n; ++i) std::cout << a[i] << ", ";
    std::cout << "\n";
}

// runs both sorts on a copy of input and prints their metrics
void compare(const std::string &name, const std::vector<int> &input){
    std::vector<int> a = input, b = input;
    heritage::SortMetrics smooth, heap;
    smoothsort(a.data(), a.size(), smooth);
    heapsort(b.data(), (int)b.size(), heap);

    std::cout << "===== " << name << " (n = " << input.size() << ") =====\n";
    std::cout << "smoothsort\n";
    smooth.print();
    std::cout << "heapsort\n";
    heap.print();
    std::cout << "\n";
}

int main(){
    srand(42); // fixed seed, as in the benchmark, so every run checks the same arrays
    for(int i = 0; i < 10000; ++i){
        int *a = new int[i], *b = new int[i], *c = new int[i];
        for(int j = 0; j < i; ++j) a[j] = b[j] = c[j] = rand() % 2000 - 1000;
        smoothsort(a, i);
        heapsort(b, i);
        std::sort(c, c + i);
        if(!std::equal(a, a + i, b)){ std::cout << "smoothsort is not equal to heapsort at n = " << i << "\n";}
        if(!std::equal(a, a + i, c)){ std::cout << "smoothsort is not equal to std::sort at n = " << i << "\n";}
        delete[] a; delete[] b; delete[] c;
    }

    const int n = 100000;
    std::vector<int> random(n), sorted(n), reversed(n);
    for(int i = 0; i < n; ++i){
        random[i] = rand() % 2000 - 1000;
        sorted[i] = i;
        reversed[i] = n - i;
    }
    compare("random", random);
    compare("sorted", sorted);
    compare("reversed", reversed);
    return 0;
}
