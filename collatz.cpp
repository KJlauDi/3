#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <atomic>
#include <iomanip>
#include <mutex>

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

void process_batch(long long start, long long end, vector<int>& results, int thread_id) {
    for (long long i = start; i < end; i++) {
        results[i - 1] = collatz_steps(i);
    }
}

void run_parallel_collatz(int num_threads) {
    const long long N = 10000000;
    
    cout << "\n========================================" << endl;
    cout << "Threads: " << num_threads << endl;
    cout << "Numbers: 1 to " << N << endl;
    cout << "========================================" << endl;
    
    vector<int> steps(N);
    vector<thread> threads;
    
    long long batch_size = N / num_threads;
    long long remainder = N % num_threads;
    
    auto start_time = high_resolution_clock::now();
    
    long long current_start = 1;
    for (int i = 0; i < num_threads; i++) {
        long long current_batch = batch_size + (i < remainder ? 1 : 0);
        long long current_end = current_start + current_batch;
        
        threads.emplace_back(process_batch, current_start, current_end, ref(steps), i);
        
        current_start = current_end;
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    auto end_time = high_resolution_clock::now();
    duration<double> elapsed = end_time - start_time;
    
    long long total_steps = 0;
    int max_steps = 0;
    long long max_number = 0;
    
    for (long long i = 0; i < N; i++) {
        total_steps += steps[i];
        if (steps[i] > max_steps) {
            max_steps = steps[i];
            max_number = i + 1;
        }
    }
    
    double average_steps = static_cast<double>(total_steps) / N;
    
    cout << "\nResults:" << endl;
    cout << "  Total execution time: " << fixed << setprecision(4) << elapsed.count() << " seconds" << endl;
    cout << "  Average steps: " << setprecision(2) << average_steps << endl;
    cout << "  Max steps: " << max_steps << " (number: " << max_number << ")" << endl;
    cout << "  Performance: " << setprecision(0) << (N / elapsed.count()) << " numbers/second" << endl;
}

int main(int argc, char* argv[]) {
    int num_threads = 4;
    
    if (argc > 1) {
        num_threads = atoi(argv[1]);
        if (num_threads < 1) {
            cout << "Invalid thread count. Using default: 4" << endl;
            num_threads = 4;
        }
    } else {
        cout << "Usage: " << argv[0] << " <num_threads>" << endl;
        cout << "Using default: 4 threads" << endl;
    }
    
    run_parallel_collatz(num_threads);
    
    return 0;
}
