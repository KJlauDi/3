#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <iomanip>
#include <fstream>

using namespace std;
using namespace chrono;

int collatz_steps(long long n) {
    int steps = 0;
    while (n != 1) {
        if (n % 2 == 0) {
            n = n / 2;
        } else {
            n = 3 * n + 1;
        }
        steps++;
    }
    return steps;
}

void process_batch(long long start, long long end, vector<int>& results) {
    for (long long i = start; i < end; i++) {
        results[i - 1] = collatz_steps(i);
    }
}

double run_parallel_collatz(int num_threads, const long long N, double& avg_steps) {
    vector<int> steps(N);
    vector<thread> threads;
    
    long long batch_size = N / num_threads;
    long long remainder = N % num_threads;
    
    auto start_time = high_resolution_clock::now();
    
    long long current_start = 1;
    for (int i = 0; i < num_threads; i++) {
        long long current_batch = batch_size + (i < remainder ? 1 : 0);
        long long current_end = current_start + current_batch;
        
        threads.emplace_back(process_batch, current_start, current_end, ref(steps));
        
        current_start = current_end;
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    auto end_time = high_resolution_clock::now();
    duration<double> elapsed = end_time - start_time;
    
    long long total_steps = 0;
    for (long long i = 0; i < N; i++) {
        total_steps += steps[i];
    }
    
    avg_steps = static_cast<double>(total_steps) / N;
    
    return elapsed.count();
}

int main() {
    const long long N = 10000000;
    vector<int> thread_counts = {1, 2, 4, 8, 16, 32, 64, 128};
    
    cout << "Collatz Conjecture Parallel Benchmark" << endl;
    cout << "Numbers: 1 to " << N << endl;
    cout << string(60, '=') << endl;
    
    ofstream csv_file("results.csv");
    csv_file << "Threads,Time_seconds,Average_steps,Numbers_per_second\n";
    
    for (int threads : thread_counts) {
        cout << "\nThreads: " << threads << endl;
        
        double avg_steps = 0;
        double exec_time = run_parallel_collatz(threads, N, avg_steps);
        double numbers_per_sec = N / exec_time;
        
        cout << "  Time: " << fixed << setprecision(4) << exec_time << " seconds" << endl;
        cout << "  Average steps: " << setprecision(2) << avg_steps << endl;
        cout << "  Performance: " << setprecision(0) << numbers_per_sec << " numbers/sec" << endl;
        
        csv_file << threads << "," 
                 << setprecision(4) << exec_time << "," 
                 << setprecision(2) << avg_steps << ","
                 << setprecision(0) << numbers_per_sec << "\n";
    }
    
    csv_file.close();
    
    cout << "\n" << string(60, '=') << endl;
    cout << "Results saved to: results.csv" << endl;
    
    return 0;
}
