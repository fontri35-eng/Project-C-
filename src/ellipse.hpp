#pragma once
#include "shape.hpp"
#include <utility>
class Ellipse : public Shape {
public:
    Ellipse(Point first, Point second, double distanceSum);
    std::pair<Point, Point> Focuses() const;
    std::pair<Line, Line> Directrices() const;
    Point Center() const;
    double Eccentricity() const;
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
    double SemimajorAxis() const;
private:
    double SemiminorAxis() const;
    Point first_, second_;
    double distanceSum_;
};
class Circle final : public Ellipse {
public:
    Circle(Point center, double radius);
    double Radius() const;
};
