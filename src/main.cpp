#include "sorting.hpp"
#include "benchmarks.hpp"
#include "utils.hpp"
#include <iostream>
using namespace std;

bool is_sorted(const vector<int>& arr) {
    for (int i = 1; i < (int)arr.size(); i++) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}

bool is_sorted_64(const vector<long long>& arr) {
    for (int i = 1; i < (int)arr.size(); i++) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}

void self_test() {
    vector<int> base = generate_random_array(2000, 0, 50000, 7);

    vector<int> a = base; insertion_sort(a);
    vector<int> b = base; selection_sort(b);
    vector<int> c = base; heap_sort(c);
    vector<int> d = base; counting_sort(d);
    vector<int> e = base; radix_sort(e);
    vector<long long> f = to_long_long_array(base); radix_sort_64(f);

    cout << "Self-test results:\n";
    cout << "  insertion_sort : " << (is_sorted(a) ? "PASS" : "FAIL") << "\n";
    cout << "  selection_sort : " << (is_sorted(b) ? "PASS" : "FAIL") << "\n";
    cout << "  heap_sort      : " << (is_sorted(c) ? "PASS" : "FAIL") << "\n";
    cout << "  counting_sort  : " << (is_sorted(d) ? "PASS" : "FAIL") << "\n";
    cout << "  radix_sort     : " << (is_sorted(e) ? "PASS" : "FAIL") << "\n";
    cout << "  radix_sort_64  : " << (is_sorted_64(f) ? "PASS" : "FAIL") << "\n";
}

int main() {
    self_test();

    cout<<"\nRunning High-Volume Logistics Engine Benchmarks\n\n";

    run_phase1();
    run_phase2();
    run_phase3();
    run_bonus();

    cout<<"\nAll benchmarks complete. CSV files are in the results/ folder.\n";

    return 0;
}
