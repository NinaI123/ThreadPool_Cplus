# Thread Pool Implementation

A production-quality, header-only thread pool implementation in modern C++ (C++17) demonstrating proper concurrency control, RAII principles, and performance optimization.

## 🎯 Project Purpose

This project showcases:
- **Multithreading expertise**: Worker threads, task queues, and synchronization
- **Modern C++ practices**: RAII, move semantics, smart resource management
- **Concurrency primitives**: `std::mutex`, `std::condition_variable`, `std::atomic`
- **Performance analysis**: Benchmarking and speedup calculations
- **Production-ready code**: Clear comments, no memory leaks, graceful shutdown

Perfect for technical interviews and portfolio demonstrations.

## 🏗️ Architecture

### ThreadPool Class
- **Fixed worker threads**: Created at construction, reused for all tasks
- **Thread-safe task queue**: Protected by mutex
- **Efficient synchronization**: Condition variable prevents busy-waiting
- **Graceful shutdown**: RAII ensures all threads complete and join
- **Lock-free stop flag**: Atomic boolean for thread-safe termination

### Synchronization Strategy
1. **Mutex (`queueMutex`)**: Protects shared task queue from race conditions
2. **Condition Variable (`condition`)**: Efficiently wakes workers when tasks arrive
3. **Atomic Stop Flag**: Signals shutdown without requiring mutex

## 📋 Requirements

- C++17 or later
- CMake 3.10+ (optional, for build system)
- Threading support (pthreads on Linux/Mac, native on Windows)

## 🚀 Building and Running

### Option 1: Using CMake (Recommended)
```bash
mkdir build
cd build
cmake ..
cmake --build .
./threadpool  # or threadpool.exe on Windows
```

### Option 2: Direct Compilation

**Linux/Mac:**
```bash
g++ -std=c++17 -pthread -O2 main.cpp -o threadpool
./threadpool
```

**Windows (MSVC):**
```bash
cl /std:c++17 /O2 /EHsc main.cpp
threadpool.exe
```

**Windows (MinGW):**
```bash
g++ -std=c++17 -O2 main.cpp -o threadpool.exe
threadpool.exe
```

## 📊 Sample Output

```
=== Thread Pool Benchmark ===

Configuration:
  - Number of tasks: 12
  - Work per task: 50000000 iterations
  - Thread pool size: 4 threads
  - Hardware concurrency: 8 threads

Running single-threaded version...
[Task completions...]

Running thread pool version...
[Task completions...]

=== Results ===
Single-threaded time: 12.456 seconds
Thread pool time:     3.234 seconds

Speedup: 3.85x
Efficiency: 96.3%

=== Interpretation ===
✓ Excellent parallelization! Close to theoretical maximum.
```

## 💡 Usage Example

```cpp
#include "ThreadPool.h"

int main() {
    // Create pool with 4 worker threads
    ThreadPool pool(4);
    
    // Enqueue tasks
    for (int i = 0; i < 10; ++i) {
        pool.enqueue([i] {
            // Your work here
            std::cout << "Task " << i << " executing\n";
        });
    }
    
    // Destructor automatically waits for all tasks to complete
}
```

## 🔍 Key Implementation Details

### Race Condition Prevention
- All queue operations are protected by `queueMutex`
- Condition variable `wait()` atomically releases lock and sleeps
- This prevents data races between enqueue and dequeue operations

### Avoiding Deadlocks
- Consistent lock ordering (only one mutex)
- Tasks execute outside critical section
- Destructor properly signals and joins threads

### Performance Optimization
- Tasks execute outside mutex lock (maximizes parallelism)
- `notify_one()` instead of `notify_all()` for enqueue (efficient)
- `std::move()` semantics avoid unnecessary copies

## 📈 Real-World Applications

Thread pools are essential in:
- **Web servers**: Handle multiple HTTP requests concurrently
- **Database systems**: Parallel query processing
- **Game engines**: Physics, rendering, AI on separate threads
- **Video processing**: Transcode frames in parallel
- **Scientific computing**: Distribute computational tasks

## 🎓 Technical Interview Topics

This implementation demonstrates understanding of:
1. **Mutex vs Atomic**: When to use each synchronization primitive
2. **Condition Variables**: How `wait()` works and prevents spurious wakeups
3. **RAII**: Resource cleanup via destructor
4. **Deadlock Prevention**: Lock-free task execution
5. **Performance Trade-offs**: Thread pool size vs overhead

## 📝 License

Free to use for portfolio and educational purposes.

## 👤 Author

Created as a portfolio project demonstrating production-quality C++ multithreading skills.
