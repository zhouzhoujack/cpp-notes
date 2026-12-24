#include <gtest/gtest.h>

#include <stdexcept>
#include <utility>
#include <vector>

namespace {

// RAII 守卫：构造时占用资源，析构时自动释放；支持移动转移所有权。
class ResourceGuard {
public:
    explicit ResourceGuard(int& active_count)
        : active_count_(&active_count)
        , released_(false)
    {
        ++(*active_count_);
    }

    ~ResourceGuard()
    {
        release();
    }

    ResourceGuard(const ResourceGuard&) = delete;
    ResourceGuard& operator=(const ResourceGuard&) = delete;

    ResourceGuard(ResourceGuard&& other) noexcept
        : active_count_(other.active_count_)
        , released_(other.released_)
    {
        // 转移所有权后，被移动对象不再释放资源。
        other.released_ = true;
    }

    void release()
    {
        if (!released_) {
            --(*active_count_);
            released_ = true;
        }
    }

private:
    int* active_count_;
    bool released_;
};

// 用于观察析构顺序的成员对象。
struct OrderRecorder {
    std::vector<int>* order;
    int id;

    ~OrderRecorder()
    {
        order->push_back(id);
    }
};

} // namespace

TEST(RAII, GuardReleasesResourceOnScopeExit)
{
    int active = 0;

    {
        ResourceGuard guard(active);
        EXPECT_EQ(active, 1);
    }

    EXPECT_EQ(active, 0);
}

TEST(RAII, GuardReleasesResourceOnException)
{
    int active = 0;

    // 异常导致栈展开时，析构函数仍会被调用。
    EXPECT_THROW(
        {
            ResourceGuard guard(active);
            EXPECT_EQ(active, 1);
            throw std::runtime_error("boom");
        },
        std::runtime_error);

    EXPECT_EQ(active, 0);
}

TEST(RAII, MoveTransfersOwnership)
{
    int active = 0;

    {
        ResourceGuard first(active);
        EXPECT_EQ(active, 1);

        ResourceGuard second(std::move(first));
        EXPECT_EQ(active, 1);

        second.release();
        EXPECT_EQ(active, 0);
        // 离开作用域时两者析构都不应重复释放。
    }

    EXPECT_EQ(active, 0);
}

TEST(RAII, MembersDestroyedInReverseOrder)
{
    std::vector<int> order;

    {
        OrderRecorder a{&order, 1};
        OrderRecorder b{&order, 2};
        (void)a;
        (void)b;
    }

    ASSERT_EQ(order.size(), 2u);
    EXPECT_EQ(order[0], 2);
    EXPECT_EQ(order[1], 1);
}
