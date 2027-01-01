#include <gtest/gtest.h>

#include <mutex>
#include <thread>
#include <vector>

TEST(Mutex, LockGuardProtectsCounter)
{
    constexpr int kThreadCount = 4;
    constexpr int kIncrementPerThread = 10000;

    std::mutex mutex;
    int counter = 0;
    std::vector<std::thread> workers;

    for (int i = 0; i < kThreadCount; ++i) {
        workers.emplace_back([&] {
            for (int j = 0; j < kIncrementPerThread; ++j) {
                std::lock_guard<std::mutex> lock(mutex);
                ++counter;
            }
        });
    }

    for (auto& worker : workers) {
        worker.join();
    }

    EXPECT_EQ(counter, kThreadCount * kIncrementPerThread);
}

TEST(Mutex, UniqueLockDeferAndTryLock)
{
    std::mutex mutex;
    std::unique_lock<std::mutex> lock(mutex, std::defer_lock);

    EXPECT_FALSE(lock.owns_lock());

    lock.lock();
    EXPECT_TRUE(lock.owns_lock());

    lock.unlock();
    EXPECT_FALSE(lock.owns_lock());

    // 释放后可以再 try_lock
    EXPECT_TRUE(lock.try_lock());
    EXPECT_TRUE(lock.owns_lock());
}

TEST(Mutex, LockMultipleMutexesWithoutDeadlock)
{
    std::mutex m1;
    std::mutex m2;

    {
        // std::lock 同时锁多个 mutex，内部按一致顺序加锁，避免死锁；
        // adopt_lock 表示接管已锁住的 mutex，由 lock_guard 负责解锁。
        std::lock(m1, m2);
        std::lock_guard<std::mutex> lock1(m1, std::adopt_lock);
        std::lock_guard<std::mutex> lock2(m2, std::adopt_lock);
    }

    // 离开作用域后都已释放
    EXPECT_TRUE(m1.try_lock());
    m1.unlock();
    EXPECT_TRUE(m2.try_lock());
    m2.unlock();
}

TEST(Mutex, RecursiveMutexReentrant)
{
    std::recursive_mutex mutex;

    mutex.lock();
    mutex.lock();  // 同一线程可重复加锁
    EXPECT_TRUE(mutex.try_lock());

    mutex.unlock();
    mutex.unlock();
    mutex.unlock();
}
