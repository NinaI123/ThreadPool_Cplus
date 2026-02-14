#ifndef THREADPOOL_H
#define THREADPOOL_H

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>
#include <memory>

/**
 * @brief A simple, production-quality thread pool implementation
 * 
 * This class manages a fixed number of worker threads that process tasks
 * from a thread-safe queue. It demonstrates proper use of:
 * - RAII principles (automatic cleanup in destructor)
 * - Mutex for protecting shared state
 * - Condition variable for efficient thread synchronization
 * - Atomic flag for thread-safe shutdown
 */
class ThreadPool {
public:
    /**
     * @brief Construct a thread pool with specified number of workers
     * @param numThreads Number of worker threads to create
     */
    explicit ThreadPool(size_t numThreads) : stop(false) {
        // Create worker threads
        for (size_t i = 0; i < numThreads; ++i) {
            workers.emplace_back([this] {
                // Worker thread main loop
                while (true) {
                    std::function<void()> task;
                    
                    {
                        // CRITICAL SECTION: Acquire lock to access shared queue
                        std::unique_lock<std::mutex> lock(queueMutex);
                        
                        // Wait until there's a task OR we're stopping
                        // This prevents busy-waiting and releases the lock while waiting
                        condition.wait(lock, [this] {
                            return stop || !tasks.empty();
                        });
                        
                        // Exit if stopping AND no tasks remain
                        if (stop && tasks.empty()) {
                            return;
                        }
                        
                        // Dequeue task (safe because we hold the lock)
                        task = std::move(tasks.front());
                        tasks.pop();
                    }
                    // Lock is automatically released here (RAII)
                    
                    // Execute task outside the critical section
                    // This allows other threads to dequeue tasks concurrently
                    task();
                }
            });
        }
    }
    
    /**
     * @brief Destructor - ensures graceful shutdown
     * 
     * Sets stop flag, notifies all workers, and joins all threads.
     * This ensures no tasks are executing when ThreadPool is destroyed.
     * Follows RAII principles: resource cleanup is automatic.
     */
    ~ThreadPool() {
        {
            // Set stop flag under lock to ensure visibility
            std::unique_lock<std::mutex> lock(queueMutex);
            stop = true;
        }
        
        // Wake up all waiting threads so they can exit
        condition.notify_all();
        
        // Join all threads (wait for them to finish)
        for (std::thread& worker : workers) {
            if (worker.joinable()) {
                worker.join();
            }
        }
    }
    
    // Delete copy and move operations (thread pool shouldn't be copied/moved)
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
    ThreadPool(ThreadPool&&) = delete;
    ThreadPool& operator=(ThreadPool&&) = delete;
    
    /**
     * @brief Enqueue a task for execution by worker threads
     * @param task A callable object (function, lambda, etc.) with signature void()
     * 
     * This method is thread-safe and can be called from multiple threads.
     */
    void enqueue(std::function<void()> task) {
        {
            // CRITICAL SECTION: Add task to queue under lock
            std::unique_lock<std::mutex> lock(queueMutex);
            tasks.push(std::move(task));
        }
        
        // Notify one waiting worker that a task is available
        // Only one thread needs to wake up to handle this task
        condition.notify_one();
    }
    
private:
    // Worker threads
    std::vector<std::thread> workers;
    
    // Task queue - shared state protected by mutex
    std::queue<std::function<void()>> tasks;
    
    // Synchronization primitives
    std::mutex queueMutex;              // Protects 'tasks' queue
    std::condition_variable condition;   // For efficient waiting
    
    // Atomic stop flag - signals workers to exit
    // Using atomic ensures visibility across threads without needing mutex
    std::atomic<bool> stop;
};

#endif // THREADPOOL_H
