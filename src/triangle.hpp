#pragma once
#include "ellipse.hpp"
#include "polygon.hpp"
class Triangle final : public Polygon {
public:
    Triangle(Point first, Point second, Point third);
    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
    Point Centroid() const;
    Point Orthocenter() const;
    Line EulerLine() const;
    Circle NinePointsCircle() const;
};
