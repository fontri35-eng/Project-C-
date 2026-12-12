#pragma once
#include "primitives.hpp"
class Shape {
public:
    virtual ~Shape() = default;
    virtual double Area() const = 0;
    virtual double Perimeter() const = 0;
    virtual bool operator==(const Shape& another) const = 0;
    bool operator!=(const Shape& another) const;
    virtual bool IsCongruentTo(const Shape& another) const = 0;
    virtual bool IsSimilarTo(const Shape& another) const = 0;
    virtual bool ContainsPoint(const Point& point) const = 0;
    virtual void Rotate(const Point& center, double angle) = 0;
    virtual void Reflect(const Point& center) = 0;
    virtual void Reflect(const Line& axis) = 0;
    virtual void Scale(const Point& center, double coefficient) = 0;
};
