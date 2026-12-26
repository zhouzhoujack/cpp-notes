#include <gtest/gtest.h>

#include <map>
#include <memory>

// ------------------------------------------------------------------------
// helper func implementation

namespace {
 
// 统计存活对象数量，用来观察 map::clear() 是否真的析构了指针所指的对象。
struct Tracked {
    static int alive;

    Tracked()
    {
        ++alive;
    }

    ~Tracked()
    {
        --alive;
    }
};

int Tracked::alive = 0;

} // namespace



// ------------------------------------------------------------------------
// ut implementation

// 结论：map::clear() 只销毁「元素」本身。
// 元素是裸指针时，指针的析构是平凡的（空操作），它不会 delete 指向的对象，
// 对象依然存活 —— 这就是裸指针容器常见的泄漏来源。
TEST(MapClear, RawPointerPointeeIsNotDeleted)
{
    Tracked::alive = 0;

    std::map<int, Tracked*> m;
    Tracked* raw = new Tracked;
    m.emplace(1, raw);
    EXPECT_EQ(Tracked::alive, 1);

    m.clear();

    EXPECT_TRUE(m.empty());
    EXPECT_EQ(Tracked::alive, 1); // 对象没被析构：clear() 不负责 delete

    delete raw; // 只能手动释放，否则泄漏
    EXPECT_EQ(Tracked::alive, 0);
}

// 同理：map 自身析构时也不会 delete 裸指针所指对象。
TEST(MapClear, RawPointerPointeeIsNotDeletedOnMapDestruction)
{
    Tracked::alive = 0;

    Tracked* raw = new Tracked;
    {
        std::map<int, Tracked*> m;
        m.emplace(1, raw);
        EXPECT_EQ(Tracked::alive, 1);
    } // map 析构

    EXPECT_EQ(Tracked::alive, 1); // 依然存活

    delete raw;
    EXPECT_EQ(Tracked::alive, 0);
}

// 换成 unique_ptr，clear() 销毁元素时会 delete 所指对象。
TEST(MapClear, UniquePtrPointeeIsDeleted)
{
    Tracked::alive = 0;

    std::map<int, std::unique_ptr<Tracked>> m;
    m.emplace(1, std::make_unique<Tracked>());
    m.emplace(2, std::make_unique<Tracked>());
    EXPECT_EQ(Tracked::alive, 2);

    m.clear();

    EXPECT_TRUE(m.empty());
    EXPECT_EQ(Tracked::alive, 0); // 两个对象都被析构
}

// shared_ptr 同理：clear() 释放 map 持有的那一份引用，
// 引用计数归零时对象才析构。
TEST(MapClear, SharedPtrPointeeIsDeletedWhenLastOwner)
{
    Tracked::alive = 0;

    auto shared = std::make_shared<Tracked>();
    std::map<int, std::shared_ptr<Tracked>> m;
    m.emplace(1, shared);
    EXPECT_EQ(Tracked::alive, 1);

    m.clear();
    EXPECT_EQ(Tracked::alive, 1); // map 放手了，但外部还持有

    shared.reset();
    EXPECT_EQ(Tracked::alive, 0); // 最后一个所有者释放才析构
}

// erase 单个元素与 clear 语义一致：对裸指针同样不 delete。
TEST(MapClear, EraseRawPointerPointeeIsNotDeleted)
{
    Tracked::alive = 0;

    std::map<int, Tracked*> m;
    Tracked* raw = new Tracked;
    m.emplace(1, raw);

    EXPECT_EQ(m.erase(1), 1u);
    EXPECT_EQ(Tracked::alive, 1);

    delete raw;
    EXPECT_EQ(Tracked::alive, 0);
}
