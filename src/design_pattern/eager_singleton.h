#pragma once

class EagerSingleton {
public:
    static EagerSingleton& instance()
    {
        return singleton_;
    }

    EagerSingleton(const EagerSingleton&) = delete;
    EagerSingleton& operator=(const EagerSingleton&) = delete;
    EagerSingleton(EagerSingleton&&) = delete;
    EagerSingleton& operator=(EagerSingleton&&) = delete;

    int value() const
    {
        return value_;
    }

    void set_value(int value)
    {
        value_ = value;
    }

private:
    EagerSingleton() = default;

    int value_ = 0;
    static EagerSingleton singleton_;
};

