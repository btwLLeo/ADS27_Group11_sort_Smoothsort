#include "smoothsort.hpp"
#include "heapsort.hpp"
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

const int RUNS = 5; // runs per (input, size); the CSV holds their average

// one CSV row: which input, the size, then the metrics averaged over RUNS
// m holds the sum of all runs (the counters and the timer add up), so we divide by RUNS
// peak_aux_bytes is a maximum, not a sum, so it is written as is
void writeRow(std::ofstream &out, const std::string &input, size_t n, const heritage::SortMetrics &m){
    out << input << ',' << n << ','
        << (double)m.comparisons / RUNS << ',' << (double)m.element_swaps / RUNS << ','
        << m.peak_aux_bytes << ',' << m.elapsed_us / RUNS << '\n';
}

// fills a with n elements of the given input type
void fill(int *a, size_t n, const std::string &input){
    for(size_t i = 0; i < n; ++i){
        if(input == "random") a[i] = rand();
        else if(input == "sorted") a[i] = (int)i;
        else a[i] = (int)(n - i); // reversed
    }
}

int main(){
    // one CSV file per algorithm
    std::ofstream smoothCsv(RESULTS_DIR "/smoothsort.csv");
    std::ofstream heapCsv(RESULTS_DIR "/heapsort.csv");
    if(!smoothCsv || !heapCsv){ std::cerr << "cannot write into " RESULTS_DIR "\n"; return 1; }

    const char *header = "input,n,comparisons,swaps,peak_aux_bytes,time_us\n";
    smoothCsv << header;
    heapCsv << header;

    const std::string inputs[] = {"random", "sorted", "reversed"};
    srand(42); // fixed seed so every run gives the same random data

    for(size_t n = 1000; n <= 1024000; n *= 2){
        int *data = new int[n]; // the original input, kept unsorted
        int *work = new int[n]; // the copy each algorithm sorts

        for(const std::string &input : inputs){
            heritage::SortMetrics smooth, heap; // fresh per (input, size): they collect the sum of all RUNS

            for(int run = 0; run < RUNS; ++run){
                fill(data, n, input); // random input gets new numbers every run

                std::copy(data, data + n, work);
                smoothsort(work, n, smooth);

                std::copy(data, data + n, work); // same input for heapsort
                heapsort(work, (int)n, heap);
            }

            writeRow(smoothCsv, input, n, smooth);
            writeRow(heapCsv, input, n, heap);
        }

        delete[] data;
        delete[] work;
    }

    std::cout << "wrote smoothsort.csv and heapsort.csv into " RESULTS_DIR "\n";
    return 0;
}
