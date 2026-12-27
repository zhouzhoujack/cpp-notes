#include <gtest/gtest.h>

#include <atomic>
#include <thread>
#include <utility>
#include <vector>

#include "lkGLogThreadId.h"


TEST(Thread, JoinWaitsForCompletion)
{
    int result = 0;
    LOGI << "Main thread id: " << std::this_thread::get_id();
    std::thread worker([&result] { 
        LOGI << "Worker thread started, id: " << std::this_thread::get_id();
        result = 42; 
        LOGI << "Worker thread set result to 42, id: " << std::this_thread::get_id(); 
    });

    EXPECT_TRUE(worker.joinable());
    worker.join();

    EXPECT_FALSE(worker.joinable());
    EXPECT_EQ(result, 42);
}

TEST(Thread, MultipleThreadsWithAtomicCounter)
{
    constexpr int kThreadCount = 4;
    constexpr int kIncrementPerThread = 10000;

    std::atomic<int> counter{0};
    std::vector<std::thread> workers;

    LOGI << "Main thread id: " << std::this_thread::get_id();

    for (int i = 0; i < kThreadCount; ++i) {
        workers.emplace_back([&counter, i] {
            LOGI << "Worker thread " << i << " started, id: " << std::this_thread::get_id();
            for (int j = 0; j < kIncrementPerThread; ++j) {
                counter.fetch_add(1, std::memory_order_relaxed);
            }
            LOGI << "Worker thread " << i << " finished, id: " << std::this_thread::get_id();
        });
    }

    for (auto& worker : workers) {
        worker.join();
    }

    EXPECT_EQ(counter.load(), kThreadCount * kIncrementPerThread);
}

