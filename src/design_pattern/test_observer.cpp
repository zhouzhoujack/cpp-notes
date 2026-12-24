#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "observer.h"

namespace {

// 收到一次通知后就把自己从主题上摘除，验证通知过程的安全性。
class OneShotObserver : public Observer {
public:
    explicit OneShotObserver(Subject& subject)
        : subject_(subject)
    {
    }

    void bind_self(const std::shared_ptr<Observer>& self)
    {
        weak_self_ = self;
    }

    void update(const std::string&) override
    {
        ++update_count_;
        if (auto self = weak_self_.lock()) {
            subject_.detach(self);
        }
    }

    int update_count() const
    {
        return update_count_;
    }

private:
    Subject& subject_;
    std::weak_ptr<Observer> weak_self_;
    int update_count_ = 0;
};

} // namespace

TEST(Observer, NotifiesAllAttachedPhoneUsers)
{
    Subject weather;
    auto alice = std::make_shared<PhoneUser>("Alice");
    auto bob = std::make_shared<PhoneUser>("Bob");

    weather.attach(alice);
    weather.attach(bob);

    testing::internal::CaptureStdout();
    weather.notify("今天有雨");
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("Alice 收到天气通知: 今天有雨"), std::string::npos);
    EXPECT_NE(output.find("Bob 收到天气通知: 今天有雨"), std::string::npos);
}

TEST(Observer, DetachedPhoneUserStopsReceiving)
{
    Subject weather;
    auto alice = std::make_shared<PhoneUser>("Alice");
    auto bob = std::make_shared<PhoneUser>("Bob");

    weather.attach(alice);
    weather.attach(bob);
    weather.detach(bob);

    testing::internal::CaptureStdout();
    weather.notify("明天转晴");
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("Alice 收到天气通知: 明天转晴"), std::string::npos);
    EXPECT_EQ(output.find("Bob"), std::string::npos);
}

TEST(Observer, ExpiredObserversAreIgnored)
{
    Subject weather;
    auto alice = std::make_shared<PhoneUser>("Alice");
    weather.attach(alice);

    {
        auto temp = std::make_shared<PhoneUser>("Temp");
        weather.attach(temp);
    } // temp 销毁，weak_ptr 过期

    testing::internal::CaptureStdout();
    weather.notify("多云");
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("Alice 收到天气通知: 多云"), std::string::npos);
    EXPECT_EQ(output.find("Temp"), std::string::npos);
}

TEST(Observer, DetachDuringNotificationIsSafe)
{
    Subject weather;
    auto one_shot = std::make_shared<OneShotObserver>(weather);
    one_shot->bind_self(one_shot);
    auto alice = std::make_shared<PhoneUser>("Alice");

    weather.attach(one_shot);
    weather.attach(alice);

    testing::internal::CaptureStdout();
    weather.notify("第一次");
    weather.notify("第二次");
    const std::string output = testing::internal::GetCapturedStdout();

    // one_shot 在第一次回调中摘除自己，只被通知一次。
    EXPECT_EQ(one_shot->update_count(), 1);
    // alice 未被摘除，两次通知都能收到。
    EXPECT_NE(output.find("Alice 收到天气通知: 第一次"), std::string::npos);
    EXPECT_NE(output.find("Alice 收到天气通知: 第二次"), std::string::npos);
}
