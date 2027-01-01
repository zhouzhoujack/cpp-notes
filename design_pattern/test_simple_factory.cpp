#include <gtest/gtest.h>

#include "simple_factory.h"

TEST(SimpleFactory, CreatesRequestedShape)
{
    std::unique_ptr<Shape> circle = ShapeFactory::create(ShapeType::Circle);
    std::unique_ptr<Shape> square = ShapeFactory::create(ShapeType::Square);

    ASSERT_NE(circle, nullptr);
    ASSERT_NE(square, nullptr);
    EXPECT_STREQ(circle->name(), "Circle");
    EXPECT_STREQ(square->name(), "Square");
}

TEST(SimpleFactory, RejectsUnsupportedShapeType)
{
    EXPECT_THROW(
        ShapeFactory::create(static_cast<ShapeType>(-1)),
        std::invalid_argument);
}
