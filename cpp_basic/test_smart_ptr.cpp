#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace {

// 用于观察对象生命周期的探针：析构时把 id 记录到外部计数器。
struct Tracker {
    int id;
    int* alive_count;

    Tracker(int i, int* counter)
        : id(i)
        , alive_count(counter)
    {
        ++(*alive_count);
    }

    ~Tracker()
    {
        --(*alive_count);
    }
};

// 自定义 deleter：演示 unique_ptr 如何托管"非 new 出来"的资源。
struct FileHandle {
    bool* closed;

    explicit FileHandle(bool* c)
        : closed(c)
    {
        *closed = false;
    }
};

struct FileCloser {
    void operator()(FileHandle* handle) const
    {
        if (handle != nullptr) {
            *(handle->closed) = true;
        }
        delete handle;
    }
};

// shared_ptr 循环引用：a 持有 b，b 用 weak_ptr 回指 a（打破环）。
struct TreeNode {
    std::string name;
    std::shared_ptr<TreeNode> child;
    std::weak_ptr<TreeNode> parent;  // weak_ptr 不增加引用计数

    explicit TreeNode(std::string n)
        : name(std::move(n))
    {
    }
};

}  // namespace

TEST(SmartPtr, UniquePtrReleasesOnScopeExit)
{
    int alive = 0;

    {
        std::unique_ptr<Tracker> ptr(new Tracker(1, &alive));
        EXPECT_EQ(alive, 1);
        EXPECT_NE(ptr.get(), nullptr);
        EXPECT_EQ(ptr->id, 1);
    }

    // 离开作用域自动析构，无需手动 delete。
    EXPECT_EQ(alive, 0);
}

TEST(SmartPtr, UniquePtrTransfersOwnership)
{
    int alive = 0;

    std::unique_ptr<Tracker> first(new Tracker(2, &alive));
    Tracker* raw = first.get();

    // 移动构造转移所有权，源对象变为空。
    std::unique_ptr<Tracker> second(std::move(first));

    EXPECT_EQ(first.get(), nullptr);
    EXPECT_EQ(second.get(), raw);
    EXPECT_EQ(alive, 1);

    // release 放弃管理权，需自行 delete。
    Tracker* released = second.release();
    EXPECT_EQ(second.get(), nullptr);
    EXPECT_EQ(alive, 1);
    delete released;
    EXPECT_EQ(alive, 0);
}

TEST(SmartPtr, UniquePtrCustomDeleter)
{
    bool closed = false;

    {
        std::unique_ptr<FileHandle, FileCloser> handle(new FileHandle(&closed));
        EXPECT_FALSE(closed);
    }

    EXPECT_TRUE(closed);
}

TEST(SmartPtr, SharedPtrRefCount)
{
    int alive = 0;

    {
        std::shared_ptr<Tracker> a = std::make_shared<Tracker>(3, &alive);
        EXPECT_EQ(a.use_count(), 1);

        {
            std::shared_ptr<Tracker> b = a;  // 拷贝：引用计数 +1
            EXPECT_EQ(a.use_count(), 2);
            EXPECT_EQ(b.use_count(), 2);
            EXPECT_EQ(alive, 1);
        }

        // b 析构后计数回落，对象仍然存活。
        EXPECT_EQ(a.use_count(), 1);
        EXPECT_EQ(alive, 1);

        a.reset();
        EXPECT_EQ(a.use_count(), 0);
        EXPECT_EQ(alive, 0);
    }
}

TEST(SmartPtr, WeakPtrObservesWithoutOwning)
{
    int alive = 0;
    std::weak_ptr<Tracker> observer;

    {
        std::shared_ptr<Tracker> owner = std::make_shared<Tracker>(4, &alive);

        observer = owner;
        EXPECT_FALSE(observer.expired());
        EXPECT_EQ(owner.use_count(), 1);  // weak_ptr 不影响强引用计数

        std::shared_ptr<Tracker> locked = observer.lock();
        ASSERT_NE(locked, nullptr);
        EXPECT_EQ(locked->id, 4);
        EXPECT_EQ(owner.use_count(), 2);
    }

    // 强引用归零后，weak_ptr 自动可探测到对象已销毁。
    EXPECT_EQ(alive, 0);
    EXPECT_TRUE(observer.expired());
    EXPECT_EQ(observer.lock(), nullptr);
}

TEST(SmartPtr, WeakPtrBreaksReferenceCycle)
{
    std::weak_ptr<TreeNode> weak_parent;

    {
        auto parent = std::make_shared<TreeNode>("parent");
        auto child = std::make_shared<TreeNode>("child");

        parent->child = child;
        child->parent = parent;  // weak：不形成环
        weak_parent = parent;

        EXPECT_EQ(parent.use_count(), 1);
        EXPECT_EQ(child.use_count(), 2);
        EXPECT_EQ(child->parent.lock()->name, "parent");
    }

    // 若 b 也用 shared_ptr 回指，两者计数互不归零就会内存泄漏。
    EXPECT_TRUE(weak_parent.expired());
}

TEST(SmartPtr, SharedPtrAliasingConstructor)
{
    auto owner = std::make_shared<std::vector<int>>(std::vector<int>{1, 2, 3});

    // aliasing ctor：共享所有权，但指向内部元素。
    std::shared_ptr<int> elem(owner, &(*owner)[1]);

    EXPECT_EQ(*elem, 2);
    EXPECT_EQ(elem.use_count(), 2);
    EXPECT_EQ(owner.use_count(), 2);

    elem.reset();
    EXPECT_EQ(owner.use_count(), 1);
    EXPECT_EQ(owner->size(), 3u);
}

TEST(SmartPtr, SharedPtrOfArray)
{
    // C++17 才有 shared_ptr<T[]>，这里用 unique_ptr<T[]> 演示数组版本。
    std::unique_ptr<int[]> buffer(new int[3]{10, 20, 30});

    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[2], 30);
}

TEST(SmartPtr, MakeSharedSingleAllocation)
{
    int alive = 0;

    // make_shared 一次性分配对象 + 控制块，异常安全且少一次 new。
    auto ptr = std::make_shared<Tracker>(5, &alive);

    EXPECT_EQ(alive, 1);
    EXPECT_EQ(ptr->id, 5);

    ptr.reset();
    EXPECT_EQ(alive, 0);
}
