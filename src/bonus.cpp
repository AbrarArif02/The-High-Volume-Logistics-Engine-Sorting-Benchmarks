#include "sorting.hpp"
#include "utils.hpp"
#include <fstream>
#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;


void run_bonus() {
    int n = 5000000;
    int trials = 3;

    double total_32bit = 0;
    double total_64bit = 0;

    for (int t = 0; t < trials; t++) {
        unsigned int seed = 5000 + t;

        vector<int> base_32 = generate_random_array(n, 0, 99999, seed);
        vector<long long> base_64 = to_long_long_array(base_32);

        
        vector<int> a = base_32;
        auto start1 = high_resolution_clock::now();
        radix_sort(a);
        auto end1 = high_resolution_clock::now();
        total_32bit += duration<double, micro>(end1 - start1).count();


        vector<long long> b = base_64;
        auto start2 = high_resolution_clock::now();
        radix_sort_64(b);
        auto end2 = high_resolution_clock::now();
        total_64bit += duration<double, micro>(end2 - start2).count();
    }

    ofstream out("results/bonus_summary.csv");
    out<<"Bit Width,Avg Time\n";
    out<<"32-bit (int),"<<(total_32bit / trials)<<"\n";
    out<<"64-bit (long long),"<<(total_64bit / trials)<<"\n";
    out.close();

    cout<<"[Bonus] Wrote results/bonus_summary.csv\n";
}
