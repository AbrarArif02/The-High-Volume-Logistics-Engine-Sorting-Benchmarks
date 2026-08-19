#include "sorting.hpp"
#include "utils.hpp"
#include <fstream>
#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;


void run_phase2() {
    int n = 100000;
    int k = 500;
    int trials = 15;

    double total_full_sort = 0;
    double total_partial_extract = 0;

    for (int t = 0; t < trials; t++) {
        unsigned int seed = 2000 + t;

        vector<int> base = generate_random_array(n, 0, 1000000, seed);

        vector<int> a = base;
        auto start1 = high_resolution_clock::now();
        heap_sort(a);
        vector<int> top_a(a.end()-k, a.end());
        auto end1 = high_resolution_clock::now();
        total_full_sort += duration<double, micro>(end1 - start1).count();


        vector<int> b = base;
        auto start2 = high_resolution_clock::now();
        int heap_size = n;
        build_max_heap(b, heap_size);
        vector<int> top_b;
        for (int i = 0; i < k; i++) {
            top_b.push_back(extract_max(b, heap_size));
        }
        auto end2 = high_resolution_clock::now();
        total_partial_extract += duration<double, micro>(end2 - start2).count();
    }

    ofstream out("results/phase2_summary.csv");
    out<<"Method,Avg time\n";
    out<<"Full Sort then slice,"<<(total_full_sort / trials)<<"\n";
    out<<"Build Heap Partial Extract,"<<(total_partial_extract / trials)<<"\n";
    out.close();

    cout<<"[Phase 2] Wrote results/phase2_summary.csv\n";
}
