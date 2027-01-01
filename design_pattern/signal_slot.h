#pragma once

#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

// 极简信号槽（事件）：用 weak_ptr 持有接收者，接收者销毁后自动失效。
template <typename... Args>
class Event {
public:
    // 注册接收者：event.add(obj, &T::on_xxx)。
    template <typename T>
    void add(const std::shared_ptr<T>& obj, void (T::*func)(Args...))
    {
        if (!obj || !func) {
            return;
        }

        std::weak_ptr<T> weak_obj = obj;

        receivers_.push_back(Receiver{
            weak_obj,
            [weak_obj, func](Args... args) {
                if (auto ptr = weak_obj.lock()) {
                    (ptr.get()->*func)(std::forward<Args>(args)...);
                }
            }});
    }

    // 触发事件：先清理失效的接收者，再通知所有存活接收者。
    void operator()(Args... args)
    {
        receivers_.erase(
            std::remove_if(
                receivers_.begin(),
                receivers_.end(),
                [](const Receiver& r) {
                    return r.object.expired();
                }),
            receivers_.end());

        // 创建快照，避免回调中 add 导致迭代器失效。
        const auto receivers = receivers_;

        for (const auto& r : receivers) {
            r.callback(args...);
        }
    }

    std::size_t receiver_count() const
    {
        return receivers_.size();
    }

private:
    struct Receiver {
        std::weak_ptr<void> object;
        std::function<void(Args...)> callback;
    };

    std::vector<Receiver> receivers_;
};

// 标尺变化的接收者之一：资源树节点。
class ResourceTree {
public:
    void onRulerAdded(int id, double length)
    {
        added_rulers.emplace_back(id, length);
    }

    void onRulerRemoved(int id)
    {
        removed_rulers.push_back(id);
    }

    void onRulerCleared()
    {
        ++cleared_count;
    }

    std::vector<std::pair<int, double>> added_rulers;
    std::vector<int> removed_rulers;
    int cleared_count = 0;
};

// 标尺变化的接收者之二：布局视图。
class LayoutView {
public:
    void onRulerAdded(int id, double length)
    {
        added_rulers.emplace_back(id, length);
    }

    std::vector<std::pair<int, double>> added_rulers;
};

// 事件发布者：标尺管理器，标尺变化时触发对应事件。
class RulerManager {
public:
    Event<> ruler_cleared_event;

    Event<int> ruler_removed_event;

    Event<int, double> ruler_added_event;

    void addRuler(int id, double length)
    {
        std::cout << "Add ruler\n";

        ruler_added_event(id, length);
    }

    void removeRuler(int id)
    {
        ruler_removed_event(id);
    }

    void clear()
    {
        ruler_cleared_event();
    }
};