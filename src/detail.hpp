#pragma once
#include "primitives.hpp"
namespace geometry_detail {
constexpr double pi = 3.14159265358979323846;
constexpr double epsilon = 1e-9;
bool Near(double a, double b);
double Cross(Point a, Point b, Point c);
Point Rotated(Point point, Point center, double angle);
Point Reflected(Point point, const Line& axis);
Point Scaled(Point point, Point center, double coefficient);
}
