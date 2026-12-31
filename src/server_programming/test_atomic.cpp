#include <gtest/gtest.h>

#include <atomic>
#include <thread>
#include <vector>

TEST(Atomic, LoadStore)
{
    std::atomic<int> value{0};

    EXPECT_EQ(value.load(), 0);
    value.store(42);
    EXPECT_EQ(value.load(), 42);
}

TEST(Atomic, FetchAddAcrossThreads)
{
    constexpr int kThreadCount = 4;
    constexpr int kIncrementPerThread = 10000;

    std::atomic<int> counter{0};
    std::vector<std::thread> workers;

    for (int i = 0; i < kThreadCount; ++i) {
        workers.emplace_back([&counter] {
            for (int j = 0; j < kIncrementPerThread; ++j) {
                counter.fetch_add(1, std::memory_order_relaxed);
            }
        });
    }

    for (auto& worker : workers) {
        worker.join();
    }

    EXPECT_EQ(counter.load(), kThreadCount * kIncrementPerThread);
}

TEST(Atomic, CompareExchangeLoop)
{
    std::atomic<int> value{10};
    int expected = value.load();

    // 用 CAS 循环把值从 expected 改成 expected + 1
    while (!value.compare_exchange_weak(expected, expected + 1)) {
    }

    EXPECT_EQ(value.load(), 11);
}

TEST(Atomic, ReleaseAcquireSynchronizes)
{
    std::atomic<bool> ready{false};
    int payload = 0;

    std::thread producer([&] {
        payload = 42;
        // release：保证 payload 的写入在 store 之前对其他线程可见
        ready.store(true, std::memory_order_release);
    });

    // acquire：看到 ready == true 后，一定能看到 producer 写入的 payload
    while (!ready.load(std::memory_order_acquire)) {
        std::this_thread::yield();
    }

    EXPECT_EQ(payload, 42);
    producer.join();
}

TEST(Atomic, ExchangeReturnsOldValue)
{
    std::atomic<int> value{1};

    EXPECT_EQ(value.exchange(2), 1);
    EXPECT_EQ(value.load(), 2);
}
