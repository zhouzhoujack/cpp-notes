#pragma once

#include <memory>
#include <stdexcept>

class Shape {
public:
    virtual ~Shape() = default;
    virtual const char* name() const = 0;
};

class Circle : public Shape {
public:
    const char* name() const override
    {
        return "Circle";
    }
};

class Square : public Shape {
public:
    const char* name() const override
    {
        return "Square";
    }
};

enum class ShapeType {
    Circle,
    Square,
};

class ShapeFactory {
public:
    static std::unique_ptr<Shape> create(ShapeType type)
    {
        switch (type) {
        case ShapeType::Circle:
            return std::make_unique<Circle>();
        case ShapeType::Square:
            return std::make_unique<Square>();
        }

        throw std::invalid_argument("Unsupported shape type");
    }
};
