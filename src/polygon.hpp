#pragma once
#include "shape.hpp"
#include <cstddef>
#include <initializer_list>
#include <vector>
class Polygon : public Shape {
public:
    Polygon(std::vector<Point> vertices);
    Polygon(std::initializer_list<Point> vertices);
    std::size_t VerticesCount() const;
    const std::vector<Point>& GetVertices() const;
    bool IsConvex() const;
    double Area() const override;
    double Perimeter() const override;
    bool operator==(const Shape& another) const override;
    bool IsCongruentTo(const Shape& another) const override;
    bool IsSimilarTo(const Shape& another) const override;
    bool ContainsPoint(const Point& point) const override;
    void Rotate(const Point& center, double angle) override;
    void Reflect(const Point& center) override;
    void Reflect(const Line& axis) override;
    void Scale(const Point& center, double coefficient) override;
protected:
    std::vector<Point> vertices;
};
