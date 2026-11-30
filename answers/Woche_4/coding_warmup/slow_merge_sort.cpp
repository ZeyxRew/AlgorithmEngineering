#include <algorithm>
#include <cstring>
#include <iostream>
#include <omp.h>
#include <random>
#include <vector>
using namespace std;

vector<int> get_random_int_vector(int n) {
  default_random_engine re{random_device{}()};
  uniform_int_distribution<int> next_rand{INT32_MIN, INT32_MAX};
  vector<int> v(n);
  for (auto &num : v) {
    num = next_rand(re);
  }
  return v;
}

inline void merge(const int *__restrict__ a, const int *__restrict__ b,
                  int *__restrict__ c, const int a_size, const int b_size,
                  const int c_size) {
  int idx_a = 0;
  int idx_b = 0;
  for (int i = 0; i < c_size; ++i) {
    if (idx_a == a_size) {
      c[i] = b[idx_b++];
    } else if (idx_b == b_size) {
      c[i] = a[idx_a++];
    } else {
      c[i] = (a[idx_a] < b[idx_b]) ? a[idx_a++] : b[idx_b++];
    }
  }
}

inline void insertion_sort(int *arr, int n) {
  for (int i = 1; i < n; ++i) {
    const int key = arr[i];
    int j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      --j;
    }
    arr[j + 1] = key;
  }
}

const int INSERTION_THRESHOLD = 32;
const int TASK_THRESHOLD = 1000;
const int STACK_BUF_SIZE = 4096;

void merge_sort_naive(int *arr, int n) {
  if (n <= INSERTION_THRESHOLD) {
    insertion_sort(arr, n);
    return;
  }
  const int size_a = n / 2;
  const int size_b = n - size_a;
  #pragma omp task if (n >= TASK_THRESHOLD)
  merge_sort_naive(arr, size_a);
  #pragma omp task if (n >= TASK_THRESHOLD)
  merge_sort_naive(arr + size_a, size_b);
  #pragma omp taskwait

  // small buffers live on the stack, large ones on the heap
  int stack_buf[STACK_BUF_SIZE];
  int *c = (n <= STACK_BUF_SIZE) ? stack_buf : new int[n];
  merge(arr, arr + size_a, c, size_a, size_b, n);
  memcpy(arr, c, sizeof(int) * n);
  if (c != stack_buf) delete[] c;
}

int main(int argc, char *argv[]) {
  const int n = 100000000;
  vector<int> v = get_random_int_vector(n);
  vector<int> v_copy = v;

  double start = omp_get_wtime();
  #pragma omp parallel
  #pragma omp single
  merge_sort_naive(v.data(), n);
  cout << "naive: " << omp_get_wtime() - start << " seconds" << endl;

  start = omp_get_wtime();
  sort(begin(v_copy), end(v_copy));
  cout << "std::sort: " << omp_get_wtime() - start << " seconds" << endl;

  if (v != v_copy) {
    cout << "sort implementation is buggy\n";
  }
}
