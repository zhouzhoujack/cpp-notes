#include <gtest/gtest.h>

#include <string>
#include <vector>

namespace {

// 演示 const 成员函数 / mutable 成员 / const 重载。
class Counter {
public:
    explicit Counter(int value = 0)
        : value_(value)
    {
    }

    // const 成员函数：承诺不修改对象的逻辑状态。
    int value() const
    {
        ++read_count_;  // mutable 成员可在 const 成员函数中修改
        return value_;
    }

    // 非 const 版本：返回可写引用，允许外部修改。
    int& value()
    {
        return value_;
    }

    int readCount() const
    {
        return read_count_;
    }

    // 同名函数按对象 const 属性重载。
    const std::string& tag() const
    {
        static const std::string const_tag = "const";
        return const_tag;
    }

    std::string& tag()
    {
        static std::string mutable_tag = "mutable";
        return mutable_tag;
    }

private:
    int value_;
    mutable int read_count_ = 0;
};

// 返回 const 引用的访问器：避免拷贝，同时防止调用方改写内部数据。
class Repository {
public:
    void add(const std::string& item)
    {
        items_.push_back(item);
    }

    const std::vector<std::string>& items() const
    {
        return items_;
    }

private:
    std::vector<std::string> items_;
};

}  // namespace

TEST(Const, ConstVariableCannotBeModified)
{
    const int kValue = 42;

    // 编译期即可判断等价：const 变量初始化后不可赋值。
    static_assert(sizeof(kValue) == sizeof(int), "const int 与 int 大小一致");
    EXPECT_EQ(kValue, 42);
}

TEST(Const, PointerConstness)
{
    int a = 1;
    int b = 2;

    // 指向 const 的指针：不能通过它改对象，但指针本身可改指向。
    const int* p_to_const = &a;
    EXPECT_EQ(*p_to_const, 1);
    p_to_const = &b;
    EXPECT_EQ(*p_to_const, 2);

    // const 指针：指针本身不可改，但可以改所指对象。
    int* const const_p = &a;
    *const_p = 10;
    EXPECT_EQ(a, 10);

    // 指向 const 的 const 指针：两者都不可改。
    const int* const both = &b;
    EXPECT_EQ(*both, 2);
}

TEST(Const, ReferenceBinding)
{
    int value = 5;

    // const 引用可绑定到非 const 对象，但不能通过引用修改。
    const int& cref = value;
    value = 6;
    EXPECT_EQ(cref, 6);

    // const 引用可绑定到临时对象，延长其生命周期。
    const std::string& temp = std::string("hello");
    EXPECT_EQ(temp, "hello");
}

TEST(Const, ConstMemberFunction)
{
    Counter counter(7);

    const Counter& cref = counter;

    // 通过 const 引用只能调用 const 成员函数。
    EXPECT_EQ(cref.value(), 7);
    EXPECT_EQ(cref.readCount(), 1);
    EXPECT_EQ(cref.tag(), "const");

    // mutable 计数被修改，说明 const 只约束"逻辑只读"。
    EXPECT_EQ(cref.value(), 7);
    EXPECT_EQ(cref.readCount(), 2);
}

TEST(Const, ConstOverloadSelection)
{
    Counter counter;

    // 非 const 对象优先匹配非 const 重载。
    counter.tag() = "mutable";
    EXPECT_EQ(counter.tag(), "mutable");

    const Counter& cref = counter;
    EXPECT_EQ(cref.tag(), "const");

    // 非 const 版本返回可写引用，可直接修改内部状态。
    counter.value() = 99;
    EXPECT_EQ(cref.value(), 99);
}

TEST(Const, ConstReferencePreventsCopy)
{
    Repository repo;
    repo.add("a");
    repo.add("b");

    const auto& items = repo.items();

    EXPECT_EQ(items.size(), 2u);
    EXPECT_EQ(&items, &repo.items());  // 返回的是内部引用，不是临时拷贝
}

TEST(Const, ConstCastOnNonConstObjectIsSafe)
{
    int value = 1;

    const int* p = &value;

    // p 指向的对象本身不是 const，const_cast 去掉 const 后修改是合法的。
    int* q = const_cast<int*>(p);
    *q = 2;

    EXPECT_EQ(value, 2);
}
