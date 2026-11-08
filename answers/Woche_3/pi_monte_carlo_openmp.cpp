#include <iostream>
#include <omp.h>

using namespace std;

// Linearer Kongruenzgenerator wie im Beispiel des Buches
double rnd(unsigned int* seed) {
    *seed = (1140671485 * (*seed) + 12820163) % (1 << 24);
    return static_cast<double>(*seed) / (1 << 24);
}

int main() {
    int n = 100000000;
    int global_counter = 0;

    auto start_time = omp_get_wtime();

    #pragma omp parallel reduction(+:global_counter)
    {
        // Jeder Thread erhält einen eigenen Seed
        unsigned int seed = omp_get_thread_num();

        int local_counter = 0;
        int num_threads = omp_get_num_threads();
        int thread_id = omp_get_thread_num();

        for (int i = thread_id; i < n; i += num_threads) {
            double x = rnd(&seed);
            double y = rnd(&seed);

            if (x * x + y * y <= 1.0) {
                ++local_counter;
            }
        }

        global_counter += local_counter;
    }

    auto run_time = omp_get_wtime() - start_time;
    double pi = 4.0 * static_cast<double>(global_counter) / n;

    cout << "pi: " << pi << endl;
    cout << "run_time: " << run_time << " s" << endl;
    cout << "n: " << n << endl;
}