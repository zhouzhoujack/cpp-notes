#include <gtest/gtest.h>

#include <memory>
#include <utility>
#include <vector>

#include "signal_slot.h"

TEST(SignalSlot, AddRulerNotifiesAllReceivers)
{
    RulerManager manager;
    auto tree = std::make_shared<ResourceTree>();
    auto view = std::make_shared<LayoutView>();

    manager.ruler_added_event.add(tree, &ResourceTree::onRulerAdded);
    manager.ruler_added_event.add(view, &LayoutView::onRulerAdded);
    ASSERT_EQ(manager.ruler_added_event.receiver_count(), 2u);

    manager.addRuler(1, 100.0);

    ASSERT_EQ(tree->added_rulers.size(), 1u);
    EXPECT_EQ(tree->added_rulers[0], std::make_pair(1, 100.0));
    ASSERT_EQ(view->added_rulers.size(), 1u);
    EXPECT_EQ(view->added_rulers[0], std::make_pair(1, 100.0));
}

TEST(SignalSlot, RemoveAndClearEventsNotifyReceivers)
{
    RulerManager manager;
    auto tree = std::make_shared<ResourceTree>();

    manager.ruler_removed_event.add(tree, &ResourceTree::onRulerRemoved);
    manager.ruler_cleared_event.add(tree, &ResourceTree::onRulerCleared);

    manager.removeRuler(7);
    manager.clear();

    ASSERT_EQ(tree->removed_rulers.size(), 1u);
    EXPECT_EQ(tree->removed_rulers[0], 7);
    EXPECT_EQ(tree->cleared_count, 1);
}

TEST(SignalSlot, ExpiredReceiverIsSkippedAfterDestroyed)
{
    RulerManager manager;
    auto tree = std::make_shared<ResourceTree>();
    auto view = std::make_shared<LayoutView>();

    manager.ruler_added_event.add(tree, &ResourceTree::onRulerAdded);
    manager.ruler_added_event.add(view, &LayoutView::onRulerAdded);

    manager.addRuler(1, 100.0);

    // 销毁 ResourceTree，之后触发事件不应访问已销毁对象。
    tree.reset();
    manager.addRuler(2, 200.0);

    ASSERT_EQ(view->added_rulers.size(), 2u);
    EXPECT_EQ(view->added_rulers[0], std::make_pair(1, 100.0));
    EXPECT_EQ(view->added_rulers[1], std::make_pair(2, 200.0));
    // 失效接收者在通知前已被清理，只剩 view。
    EXPECT_EQ(manager.ruler_added_event.receiver_count(), 1u);
}

TEST(SignalSlot, AddIgnoresNullReceiver)
{
    RulerManager manager;
    std::shared_ptr<ResourceTree> null_tree;
    auto view = std::make_shared<LayoutView>();

    manager.ruler_added_event.add(null_tree, &ResourceTree::onRulerAdded);
    manager.ruler_added_event.add(view, &LayoutView::onRulerAdded);
    EXPECT_EQ(manager.ruler_added_event.receiver_count(), 1u);

    manager.addRuler(3, 300.0);

    ASSERT_EQ(view->added_rulers.size(), 1u);
    EXPECT_EQ(view->added_rulers[0], std::make_pair(3, 300.0));
}

TEST(SignalSlot, AddReceiverDuringEventIsSafe)
{
    RulerManager manager;
    auto tree = std::make_shared<ResourceTree>();
    auto view = std::make_shared<LayoutView>();

    // 在回调中补充注册 tree：由于通知使用快照，本次事件不会通知 tree，
    // 从下一次事件开始生效，且不会导致遍历失效。
    struct LateReceiver {
        RulerManager* manager = nullptr;
        std::shared_ptr<ResourceTree> tree;

        void onRulerAdded(int, double)
        {
            manager->ruler_added_event.add(tree, &ResourceTree::onRulerAdded);
        }
    };
    auto late = std::make_shared<LateReceiver>();
    late->manager = &manager;
    late->tree = tree;

    manager.ruler_added_event.add(late, &LateReceiver::onRulerAdded);
    manager.ruler_added_event.add(view, &LayoutView::onRulerAdded);

    manager.addRuler(4, 400.0);
    manager.addRuler(5, 500.0);

    // 第一次事件时 tree 尚未注册，只收到第二次事件。
    ASSERT_EQ(tree->added_rulers.size(), 1u);
    EXPECT_EQ(tree->added_rulers[0], std::make_pair(5, 500.0));
    // view 两次都收到。
    ASSERT_EQ(view->added_rulers.size(), 2u);
    EXPECT_EQ(view->added_rulers[0], std::make_pair(4, 400.0));
    EXPECT_EQ(view->added_rulers[1], std::make_pair(5, 500.0));
}
