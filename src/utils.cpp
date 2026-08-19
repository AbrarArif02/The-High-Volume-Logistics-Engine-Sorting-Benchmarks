#include "utils.hpp"
#include <cstdlib>

vector<int> generate_random_array(int n, int min_val, int max_val, unsigned int seed) {
    srand(seed);
    
    vector<int> arr(n);
    int range = max_val - min_val + 1;

    for (int i = 0; i < n; i++) {
        arr[i] = min_val + (rand() % range);
    }
    return arr;
}

vector<int> generate_nearly_sorted_array(int n, int min_val, int max_val, unsigned int seed) {
    vector<int> arr = generate_random_array(n, min_val, max_val, seed);

    for (int i = 0; i < n - 2; i++) {
        int min_index = i;
        for (int j = i + 1; j < n - 2; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[min_index];
        arr[min_index] = temp;
    }
    return arr;
}

vector<long long> to_long_long_array(const vector<int>& arr) {
    vector<long long> result(arr.size());

    for (int i = 0; i < (int)arr.size(); i++) {
        result[i] = arr[i];
    }
    return result;
}
