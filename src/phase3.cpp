#include "sorting.hpp"
#include "utils.hpp"
#include <fstream>
#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;


void run_phase3() {
    int n = 1000000;
    int trials = 3;

    double total_heap = 0;
    double total_radix = 0;

    for (int t = 0; t < trials; t++) {
        unsigned int seed = 3000 + t;
        vector<int> base = generate_random_array(n, 0, 99999, seed);

        vector<int> a = base;
        auto start1 = high_resolution_clock::now();
        heap_sort(a);
        auto end1 = high_resolution_clock::now();
        total_heap += duration<double, micro>(end1 - start1).count();

        vector<int> b = base;
        auto start2 = high_resolution_clock::now();
        radix_sort(b);
        auto end2 = high_resolution_clock::now();
        total_radix += duration<double, micro>(end2 - start2).count();
    }

    ofstream out("results/phase3_summary.csv");
    out<<"Algorithm,Avg time\n";
    out<<"Heap Sort,"<<(total_heap / trials)<<"\n";
    out<<"Radix Sort,"<<(total_radix / trials)<<"\n";
    out.close();
    cout<<"[Phase 3] Wrote results/phase3_summary.csv\n";



    int sizes[] = {1000, 5000, 10000, 25000, 50000, 100000, 250000, 500000, 750000, 1000000};
    int test = 10;

    ofstream sweep("results/phase3_sweep.csv");
    sweep<<"n,Heap Sort,Radix Sort\n";

    for (int s = 0; s < test; s++) {
        int size = sizes[s];
        
        vector<int> base = generate_random_array(size, 0, 99999, 4000 + size);

        vector<int> a = base;
        auto start1 = high_resolution_clock::now();
        heap_sort(a);
        auto end1 = high_resolution_clock::now();
        double heap_time = duration<double, micro>(end1 - start1).count();

        vector<int> b = base;
        auto start2 = high_resolution_clock::now();
        radix_sort(b);
        auto end2 = high_resolution_clock::now();
        double radix_time = duration<double, micro>(end2 - start2).count();

        sweep<<size<<","<<heap_time<<","<<radix_time<<"\n";
    }
    sweep.close();
    cout<<"[Phase 3] Wrote results/phase3_sweep.csv\n";
}
