#pragma once

class LazySingleton {
public:
    static LazySingleton& instance()
    {
        static LazySingleton singleton;
        return singleton;
    }

    LazySingleton(const LazySingleton&) = delete;
    LazySingleton& operator=(const LazySingleton&) = delete;
    LazySingleton(LazySingleton&&) = delete;
    LazySingleton& operator=(LazySingleton&&) = delete;

    int value() const
    {
        return value_;
    }

    void set_value(int value)
    {
        value_ = value;
    }

private:
    LazySingleton() = default;
    ~LazySingleton() = default;

    int value_ = 0;
};


