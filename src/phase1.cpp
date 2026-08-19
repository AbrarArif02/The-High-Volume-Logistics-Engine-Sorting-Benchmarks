#include "sorting.hpp"
#include "utils.hpp"
#include <fstream>
#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;

void run_phase1() {
    int n = 50;
    int trials = 500;

    double total_insertion_random = 0;
    double total_selection_random = 0;
    double total_insertion_nearly = 0;
    double total_selection_nearly = 0;

    for (int t = 0; t < trials; t++) {
        unsigned int seed = 1000 + t;

        vector<int> base_random = generate_random_array(n, 0, 10000, seed);

        vector<int> a = base_random;
        auto start1 = high_resolution_clock::now();
        insertion_sort(a);
        auto end1 = high_resolution_clock::now();
        total_insertion_random += duration<double, micro>(end1 - start1).count();

        vector<int> b = base_random;
        auto start2 = high_resolution_clock::now();
        selection_sort(b);
        auto end2 = high_resolution_clock::now();
        total_selection_random += duration<double, micro>(end2 - start2).count();


        vector<int> base_nearly = generate_nearly_sorted_array(n, 0, 10000, seed);

        vector<int> c = base_nearly;
        auto start3 = high_resolution_clock::now();
        insertion_sort(c);
        auto end3 = high_resolution_clock::now();
        total_insertion_nearly += duration<double, micro>(end3 - start3).count();

        vector<int> d = base_nearly;
        auto start4 = high_resolution_clock::now();
        selection_sort(d);
        auto end4 = high_resolution_clock::now();
        total_selection_nearly += duration<double, micro>(end4 - start4).count();
    }


    ofstream out("results/phase1_summary.csv");
    out<<"Algorithm,Random Average,Nearly Sorted Average\n";
    out<<"Insertion,"<<(total_insertion_random / trials)<<","<<(total_insertion_nearly / trials)<<"\n";
    out<<"Selection,"<<(total_selection_random / trials)<<","<<(total_selection_nearly / trials)<<"\n";
    out.close();

    cout <<"[Phase 1] Wrote results/phase1_summary.csv\n";
}
