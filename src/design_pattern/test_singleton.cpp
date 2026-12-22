#include <gtest/gtest.h>

#include "eager_singleton.h"
#include "lazy_singleton.h"

TEST(LazySingleton, SharesOneInstanceAndState)
{
    auto& first = LazySingleton::instance();
    auto& second = LazySingleton::instance();
    const int original_value = first.value();

    first.set_value(42);

    EXPECT_EQ(&first, &second);
    EXPECT_EQ(second.value(), 42);

    first.set_value(original_value);
}

TEST(EagerSingleton, SharesOneInstanceAndState)
{
    auto& first = EagerSingleton::instance();
    auto& second = EagerSingleton::instance();
    const int original_value = first.value();

    first.set_value(42);

    EXPECT_EQ(&first, &second);
    EXPECT_EQ(second.value(), 42);

    first.set_value(original_value);
}
