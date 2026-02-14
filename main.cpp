#include "ThreadPool.h"
#include <iostream>
#include <chrono>
#include <vector>
#include <iomanip>
#include <cmath>

/**
 * @brief CPU-intensive task: Calculate sum of squares up to n
 * This is intentionally slow to demonstrate thread pool benefits
 */
unsigned long long computeTask(int taskId, unsigned long long n) {
    unsigned long long sum = 0;
    for (unsigned long long i = 1; i <= n; ++i) {
        sum += i * i;
    }
    
    std::cout << "Task " << taskId << " completed (sum: " << sum << ")\n";
    return sum;
}

/**
 * @brief Run tasks using the thread pool
 */
double runWithThreadPool(int numTasks, unsigned long long workSize, int numThreads) {
    auto start = std::chrono::high_resolution_clock::now();
    
    {
        ThreadPool pool(numThreads);
        
        // Enqueue all tasks
        for (int i = 0; i < numTasks; ++i) {
            pool.enqueue([i, workSize] {
                computeTask(i, workSize);
            });
        }
        
        // ThreadPool destructor automatically waits for all tasks to complete
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    
    return elapsed.count();
}

/**
 * @brief Run tasks sequentially (single-threaded baseline)
 */
double runSequential(int numTasks, unsigned long long workSize) {
    auto start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < numTasks; ++i) {
        computeTask(i, workSize);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    
    return elapsed.count();
}

int main() {
    std::cout << "=== Thread Pool Benchmark ===" << std::endl;
    std::cout << std::endl;
    
    // Configuration
    const int NUM_TASKS = 12;
    const unsigned long long WORK_SIZE = 50'000'000; // 50 million iterations per task
    const int NUM_THREADS = 4;
    
    std::cout << "Configuration:" << std::endl;
    std::cout << "  - Number of tasks: " << NUM_TASKS << std::endl;
    std::cout << "  - Work per task: " << WORK_SIZE << " iterations" << std::endl;
    std::cout << "  - Thread pool size: " << NUM_THREADS << " threads" << std::endl;
    std::cout << "  - Hardware concurrency: " << std::thread::hardware_concurrency() << " threads" << std::endl;
    std::cout << std::endl;
    
    // Run sequential version
    std::cout << "Running single-threaded version..." << std::endl;
    double sequentialTime = runSequential(NUM_TASKS, WORK_SIZE);
    std::cout << std::endl;
    
    // Run thread pool version
    std::cout << "Running thread pool version..." << std::endl;
    double threadPoolTime = runWithThreadPool(NUM_TASKS, WORK_SIZE, NUM_THREADS);
    std::cout << std::endl;
    
    // Display results
    std::cout << "=== Results ===" << std::endl;
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Single-threaded time: " << sequentialTime << " seconds" << std::endl;
    std::cout << "Thread pool time:     " << threadPoolTime << " seconds" << std::endl;
    std::cout << std::endl;
    
    double speedup = sequentialTime / threadPoolTime;
    double efficiency = (speedup / NUM_THREADS) * 100.0;
    
    std::cout << "Speedup: " << std::setprecision(2) << speedup << "x" << std::endl;
    std::cout << "Efficiency: " << std::setprecision(1) << efficiency << "%" << std::endl;
    std::cout << std::endl;
    
    // Interpretation
    std::cout << "=== Interpretation ===" << std::endl;
    if (speedup > NUM_THREADS * 0.8) {
        std::cout << "✓ Excellent parallelization! Close to theoretical maximum." << std::endl;
    } else if (speedup > NUM_THREADS * 0.5) {
        std::cout << "✓ Good parallelization with some overhead." << std::endl;
    } else {
        std::cout << "⚠ Moderate speedup - task granularity or overhead may be limiting performance." << std::endl;
    }
    
    std::cout << std::endl;
    std::cout << "Note: Ideal speedup is " << NUM_THREADS << "x for " << NUM_THREADS << " threads." << std::endl;
    std::cout << "Overhead comes from thread creation, synchronization, and task scheduling." << std::endl;
    
    return 0;
}
