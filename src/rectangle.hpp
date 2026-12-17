#pragma once
#include "ellipse.hpp"
#include "polygon.hpp"
class Rectangle : public Polygon {
public:
    Rectangle(Point first, Point opposite, double ratio);
    Point Center() const;
    std::pair<Line, Line> Diagonals() const;
};
class Square final : public Rectangle {
public:
    Square(Point first, Point opposite);
    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
};
