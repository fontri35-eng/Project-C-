#include "detail.hpp"
#include "shape.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace geometry_detail {
bool Near(double a, double b) {
    return std::abs(a - b) <= epsilon * std::max({1.0, std::abs(a), std::abs(b)});
}
double Cross(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
Point Rotated(Point point, Point center, double angle) {
    const double radians = angle * pi / 180;
    const double cosine = std::cos(radians), sine = std::sin(radians);
    const double x = point.x - center.x, y = point.y - center.y;
    return {center.x + x * cosine - y * sine, center.y + x * sine + y * cosine};
}
Point Reflected(Point point, const Line& axis) {
    const double dx = axis.p2.x - axis.p1.x, dy = axis.p2.y - axis.p1.y;
    if (dx == 0 && dy == 0) {
        throw std::invalid_argument("Invalid line");
    }
    const double t = ((point.x - axis.p1.x) * dx + (point.y - axis.p1.y) * dy)
                     / (dx * dx + dy * dy);
    return {2 * (axis.p1.x + t * dx) - point.x, 2 * (axis.p1.y + t * dy) - point.y};
}
Point Scaled(Point point, Point center, double coefficient) {
    return {center.x + coefficient * (point.x - center.x),
            center.y + coefficient * (point.y - center.y)};
}
}
Point::Point(double x, double y) : x(x), y(y) {
    if (!std::isfinite(x) || !std::isfinite(y)) {
        throw std::invalid_argument("Coordinates must be finite");
    }
}
bool Point::operator==(const Point& other) const {
    using geometry_detail::epsilon;
    return std::abs(x - other.x) <= epsilon && std::abs(y - other.y) <= epsilon;
}
bool Point::operator!=(const Point& other) const { return !(*this == other); }
Line::Line(Point first, Point second) : p1(first), p2(second) {
    if (p1.x == p2.x && p1.y == p2.y) {
        throw std::invalid_argument("Two distinct points are required");
    }
}
Line::Line(double slope, double intercept) : Line(Point(0, intercept), slope) {}
Line::Line(Point point, double slope) : Line(point, Point(point.x + 1, point.y + slope)) {}
bool Line::operator==(const Line& other) const {
    using geometry_detail::epsilon;
    const double length = Distance(p1, p2), otherLength = Distance(other.p1, other.p2);
    const double dx = (p2.x - p1.x) / length, dy = (p2.y - p1.y) / length;
    const double ox = (other.p2.x - other.p1.x) / otherLength;
    const double oy = (other.p2.y - other.p1.y) / otherLength;
    return std::abs(dx * oy - dy * ox) <= epsilon && Distance(p1, other) <= epsilon;
}
bool Line::operator!=(const Line& other) const { return !(*this == other); }
double Distance(const Point& first, const Point& second) {
    return std::hypot(second.x - first.x, second.y - first.y);
}
double Distance(const Point& point, const Line& line) {
    if (line.p1.x == line.p2.x && line.p1.y == line.p2.y) {
        throw std::invalid_argument("Invalid line");
    }
    return std::abs(geometry_detail::Cross(line.p1, line.p2, point)) / Distance(line.p1, line.p2);
}
double Distance(const Line& line, const Point& point) { return Distance(point, line); }
bool Shape::operator!=(const Shape& another) const { return !(*this == another); }
