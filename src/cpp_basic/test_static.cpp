#include <gtest/gtest.h>

#include <toolkit/lkGLog.h>

namespace {

struct Tracker {
    const char* name;

    explicit Tracker(const char* n) : name(n)
    {
        LOGI << "[ctor] " << name;
    }

    ~Tracker()
    {
        LOGI << "[dtor] " << name;
    }
};

// 全局静态对象：main 之前构造，进程退出时析构
Tracker g_obj("static-obj");

}  // namespace

TEST(StaticDtor, ObserveDestructionOrder)
{
     LOGI << "StaticDtor TEST" ;
}

TEST(StaticLocal, InitOnceAndPersist)
{
    // 静态局部变量：首次调用时初始化，之后复用同一个对象。
    auto static_counter = []() -> int& {
        static int count = 0;
        return count;
    };

    EXPECT_EQ(&static_counter(), &static_counter());
    ++static_counter();
    EXPECT_EQ(static_counter(), 1);
}

TEST(StaticLocal, NotDestroyedOnScopeExit)
{
    static int dtor_count = 0;

    struct Probe {
        ~Probe()
        {
            ++dtor_count;
        }
    };

    {
        // 静态局部变量：离开作用域不析构，进程退出时才析构。
        static Probe probe;
        (void)probe;
    }

    EXPECT_EQ(dtor_count, 0);
}
