#ifndef UTILS_HPP
#define UTILS_HPP

#include <vector>
using namespace std;

vector<int> generate_random_array(int n, int min_val, int max_val, unsigned int seed);

vector<int> generate_nearly_sorted_array(int n, int min_val, int max_val, unsigned int seed);

vector<long long> to_long_long_array(const vector<int>& arr);

#endif
