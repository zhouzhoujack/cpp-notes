#include <gtest/gtest.h>

#include "abstract_factory.h"

TEST(AbstractFactory, CreatesWindowsProductFamily)
{
    WindowsFactory factory;
    std::unique_ptr<Button> button = factory.create_button();
    std::unique_ptr<Checkbox> checkbox = factory.create_checkbox();

    ASSERT_NE(button, nullptr);
    ASSERT_NE(checkbox, nullptr);
    EXPECT_STREQ(button->platform(), "Windows");
    EXPECT_STREQ(checkbox->platform(), "Windows");
}

TEST(AbstractFactory, CreatesMacProductFamily)
{
    MacFactory factory;
    std::unique_ptr<Button> button = factory.create_button();
    std::unique_ptr<Checkbox> checkbox = factory.create_checkbox();

    ASSERT_NE(button, nullptr);
    ASSERT_NE(checkbox, nullptr);
    EXPECT_STREQ(button->platform(), "macOS");
    EXPECT_STREQ(checkbox->platform(), "macOS");
}
