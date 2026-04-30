#pragma once
#include <mutex>
#include <atomic>
#include <thread>
#include <chrono>

class MyConditionVariable {
private:
    std::atomic<bool> signal_received{ false };

public:
    template<typename Pred>
    void wait(std::unique_lock<std::mutex>& sync_lock, Pred condition) {
        while (!condition()) {
            sync_lock.unlock();

            while (!signal_received.load()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }

            sync_lock.lock();
        }
        signal_received.store(false);
    }

    void notify_one() {
        signal_received.store(true);
    }

    void notify_all() {
        signal_received.store(true);
    }
};