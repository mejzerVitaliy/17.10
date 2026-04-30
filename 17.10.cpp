#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include "condition_variable_custom.h"

MyConditionVariable custom_cv;
std::mutex sync_mtx;
bool task_ready = false;

void thread_procedure(int thread_num) {
    std::unique_lock<std::mutex> lock(sync_mtx);

    std::cout << "Thread [" << thread_num << "] is now in waiting state..." << std::endl;

    custom_cv.wait(lock, [] { return task_ready; });

    std::cout << "Thread [" << thread_num << "] has been resumed!" << std::endl;
}

int main() {
    std::thread background_worker(thread_procedure, 1);

    // Simulate process delay
    std::this_thread::sleep_for(std::chrono::seconds(2));

    {
        std::lock_guard<std::mutex> lock(sync_mtx);
        task_ready = true;
        std::cout << "Main: Setting flag and notifying..." << std::endl;
    }

    custom_cv.notify_one();

    if (background_worker.joinable()) {
        background_worker.join();
    }

    std::cout << "Main: Execution completed." << std::endl;

    return 0;
}