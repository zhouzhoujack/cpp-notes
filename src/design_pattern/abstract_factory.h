#pragma once

#include <memory>

class Button {
public:
    virtual ~Button() = default;
    virtual const char* platform() const = 0;
};

class Checkbox {
public:
    virtual ~Checkbox() = default;
    virtual const char* platform() const = 0;
};

class GUIFactory {
public:
    virtual ~GUIFactory() = default;
    virtual std::unique_ptr<Button> create_button() const = 0;
    virtual std::unique_ptr<Checkbox> create_checkbox() const = 0;
};

class WindowsButton : public Button {
public:
    const char* platform() const override
    {
        return "Windows";
    }
};

class WindowsCheckbox : public Checkbox {
public:
    const char* platform() const override
    {
        return "Windows";
    }
};

class WindowsFactory : public GUIFactory {
public:
    std::unique_ptr<Button> create_button() const override
    {
        return std::make_unique<WindowsButton>();
    }

    std::unique_ptr<Checkbox> create_checkbox() const override
    {
        return std::make_unique<WindowsCheckbox>();
    }
};

class MacButton : public Button {
public:
    const char* platform() const override
    {
        return "macOS";
    }
};

class MacCheckbox : public Checkbox {
public:
    const char* platform() const override
    {
        return "macOS";
    }
};

class MacFactory : public GUIFactory {
public:
    std::unique_ptr<Button> create_button() const override
    {
        return std::make_unique<MacButton>();
    }

    std::unique_ptr<Checkbox> create_checkbox() const override
    {
        return std::make_unique<MacCheckbox>();
    }
};
