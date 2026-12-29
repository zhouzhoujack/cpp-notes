#include <gtest/gtest.h>

#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace {

class Database {
public:
    explicit Database(const std::string& conn_str);
    ~Database();

    // 对外接口
    bool connect();
    void execute(const std::string& sql);
    int  get_row_count(const std::string& table) const;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

class Database::Impl {
public:
    Impl(const std::string& conn)
        : conn_str_(conn), connected_(false), query_count_(0)
    {
        std::cout << "[Impl] 构造, conn=" << conn_str_ << std::endl;
    }

    ~Impl()
    {
        if (connected_)
            std::cout << "[Impl] 断开连接: " << conn_str_ << std::endl;
        std::cout << "[Impl] 析构, 共执行 " << query_count_ << " 次查询"
                  << std::endl;
    }

    bool connect()
    {
        // 模拟耗时连接
        connected_ = true;
        std::cout << "[Impl] 已连接到: " << conn_str_ << std::endl;
        return true;
    }

    void execute(const std::string& sql)
    {
        ++query_count_;
        std::cout << "[Impl] 执行 SQL (#" << query_count_ << "): "
                  << sql << std::endl;
    }

    int get_row_count(const std::string& table) const
    {
        // 模拟查表
        return table.length() * 7;  // 假数据
    }

private:
    // 所有私有成员都藏在这里，外部完全不可见
    std::string  conn_str_;
    bool         connected_;
    int          query_count_;
};

Database::Database(const std::string& conn_str)
    : impl_(std::make_unique<Impl>(conn_str))  
{
    std::cout << "[Database] 构造完成 (Pimpl)" << std::endl;
}

Database::~Database(){
    
}

bool Database::connect()
{
    return impl_->connect();
}

void Database::execute(const std::string& sql)
{
    impl_->execute(sql);
}

int Database::get_row_count(const std::string& table) const
{
    return impl_->get_row_count(table);
}


} // namespace

TEST(Pimpl, SizeOnlyContainsPointer)
{
    // 无论 Impl 里有多少成员，Database 的大小只有一个指针。
    EXPECT_LE(sizeof(Database), sizeof(void*));
}

TEST(Pimpl, ConnectReturnsTrue)
{
    Database db("tcp://127.0.0.1:3306");
    EXPECT_TRUE(db.connect());
}

TEST(Pimpl, ExecuteAndGetRowCount)
{
    Database db("sqlite://test.db");
    EXPECT_TRUE(db.connect());

    db.execute("SELECT 1");
    db.execute("SELECT 2");

    EXPECT_EQ(db.get_row_count("users"), 5 * 7);
    EXPECT_EQ(db.get_row_count(""), 0);
}


