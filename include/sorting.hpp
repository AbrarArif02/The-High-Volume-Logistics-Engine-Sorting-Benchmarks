#ifndef SORTING_HPP
#define SORTING_HPP

#include <vector>
using namespace std;

void insertion_sort(vector<int>& arr);

void selection_sort(vector<int>& arr);

void heapify(vector<int>& arr, int heap_size, int i);

void build_max_heap(vector<int>& arr, int heap_size);

int extract_max(vector<int>& arr, int& heap_size);

void heap_sort(vector<int>& arr);

void counting_sort(vector<int>& arr);

void counting_sort_by_digit(vector<int>& arr, int exp);

void radix_sort(vector<int>& arr);

void counting_sort_by_digit_64(vector<long long>& arr, long long exp);
void radix_sort_64(vector<long long>& arr);

#endif
