#pragma once

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 观察者接口：接收主题推送的消息。
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& message) = 0;
};

// 手机用户：收到天气通知后打印出来。
class PhoneUser : public Observer {
public:
    explicit PhoneUser(const std::string& name)
        : m_name(name)
    {
    }

    void update(const std::string& message) override
    {
        std::cout << m_name << " 收到天气通知: " << message << std::endl;
    }

private:
    std::string m_name;
};

// 天气主题（被观察者）：用 weak_ptr 持有观察者，观察者销毁后自动失效。
class Subject {
public:
    void attach(const std::shared_ptr<Observer>& o)
    {
        if (!o) {
            return;
        }
        m_observers.push_back(o);
    }

    void detach(const std::shared_ptr<Observer>& o)
    {
        m_observers.erase(
            std::remove_if(m_observers.begin(), m_observers.end(),
                [&o](const std::weak_ptr<Observer>& weak) {
                    auto ptr = weak.lock();
                    return ptr == o;
                }),
            m_observers.end());
    }

    void notify(const std::string& message)
    {
        // 先清理已销毁的观察者，并锁存存活者，避免回调中 detach 导致迭代器失效。
        std::vector<std::shared_ptr<Observer>> alive;
        alive.reserve(m_observers.size());
        for (auto it = m_observers.begin(); it != m_observers.end();) {
            if (auto observer = it->lock()) {
                alive.push_back(observer);
                ++it;
            } else {
                it = m_observers.erase(it);
            }
        }

        for (auto& observer : alive) {
            observer->update(message);
        }
    }

private:
    std::vector<std::weak_ptr<Observer>> m_observers;
};