#include "sorting.hpp"

void insertion_sort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}


void selection_sort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int min_index = i;

        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }

        if (min_index != i) {
            int temp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = temp;
        }
    }
}


void heapify(vector<int>& arr, int heap_size, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heap_size && arr[left] > arr[largest]) {
        largest = left;
    }
    if (right < heap_size && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;

        heapify(arr, heap_size, largest);
    }
}


void build_max_heap(vector<int>& arr, int heap_size) {
    for (int i = heap_size / 2 - 1; i >= 0; i--) {
        heapify(arr, heap_size, i);
    }
}


int extract_max(vector<int>& arr, int& heap_size) {
    int max_value = arr[0];

    arr[0] = arr[heap_size - 1];
    heap_size = heap_size - 1;
    heapify(arr, heap_size, 0);

    return max_value;
}


void heap_sort(vector<int>& arr) {
    int n = arr.size();
    build_max_heap(arr, n);

    int heap_size = n;
    for (int i = n - 1; i > 0; i--) {
        int max_value = extract_max(arr, heap_size);
        arr[i] = max_value;
    }
}


void counting_sort(vector<int>& arr) {
    int n = arr.size();
    if (n == 0) return;

    int max_value = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_value) {
            max_value = arr[i];
        }
    }

    vector<int> count(max_value + 1, 0);
    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    for (int v = 1; v <= max_value; v++) {
        count[v] += count[v - 1];
    }

    vector<int> output(n);
    for (int i = n - 1; i >= 0; i--) {
        int value = arr[i];
        count[value]--;
        output[count[value]] = value;
    }

    arr = output;
}


void counting_sort_by_digit(vector<int>& arr, int exp) {
    int n = arr.size();
    vector<int> output(n);
    int count[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    for (int i = 0; i < n; i++) {
        int digit = (arr[i] / exp) % 10;
        count[digit]++;
    }

    for (int d = 1; d < 10; d++) {
        count[d] += count[d - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        count[digit]--;
        output[count[digit]] = arr[i];
    }

    arr = output;
}

void radix_sort(vector<int>& arr) {
    int n = arr.size();
    if (n == 0) return;

    int max_value = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_value) {
            max_value = arr[i];
        }
    }

    for (int exp = 1; max_value / exp > 0; exp = exp * 10) {
        counting_sort_by_digit(arr, exp);
    }
}


void counting_sort_by_digit_64(vector<long long>& arr, long long exp) {
    int n = arr.size();
    vector<long long> output(n);
    int count[10] = {0};

    for (int i = 0; i < n; i++) {
        int digit = (int)((arr[i] / exp) % 10);
        count[digit]++;
    }

    for (int d = 1; d < 10; d++) {
        count[d] += count[d - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        int digit = (int)((arr[i] / exp) % 10);
        count[digit]--;
        output[count[digit]] = arr[i];
    }

    arr = output;
}

void radix_sort_64(vector<long long>& arr) {
    int n = arr.size();
    if (n == 0) return;

    long long max_value = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_value) {
            max_value = arr[i];
        }
    }

    for (long long exp = 1; max_value / exp > 0; exp = exp * 10) {
        counting_sort_by_digit_64(arr, exp);
    }
}
