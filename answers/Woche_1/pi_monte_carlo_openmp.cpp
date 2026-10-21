#include <iostream>
#include <omp.h>
#include <random>

using namespace std;

int main() {
  // unsigned int seed = 0;
  // default_random_engine re{seed};
  // uniform_real_distribution<double> zero_to_one{0.0, 1.0};

  int n = 100000000; // number of points to generate
  int global_counter = 0; // counter for points lying in the first quadrant of a unit circle
  auto start_time = omp_get_wtime(); // omp_get_wtime() is an OpenMP library routine

  

  #pragma omp parallel 
  { 
    std::random_device rd;
    const unsigned int base_seed = rd();
    
    std::seed_seq seed{base_seed};
    std::mt19937 re{seed};
    uniform_real_distribution<double> zero_to_one{0.0, 1.0};

    int local_counter = 0; // counter for points lying in the first quadrant of a unit circle
    int num_threads = omp_get_num_threads(); // used as increment in for loop
    int thread_id = omp_get_thread_num();

    // compute n points and test if they lie within the first quadrant of a unit circle
    for (int i = thread_id; i < n; i += num_threads) {
      auto x = zero_to_one(re); // generate random number between 0.0 and 1.0
      auto y = zero_to_one(re); // generate random number between 0.0 and 1.0
      if (x * x + y * y <= 1.0) { // if the point lies in the first quadrant of a unit circle
        ++local_counter;
      }
    }

    #pragma omp atomic // only one thread performs the update of the global counter 
      global_counter += local_counter;

  }
  auto run_time = omp_get_wtime() - start_time;
  auto pi = 4 * (double(global_counter) / n);

  cout << "pi: " << pi << endl;
  cout << "run_time: " << run_time << " s" << endl;
  cout << "n: " << n << endl; 
}
