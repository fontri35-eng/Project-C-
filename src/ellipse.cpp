#include "ellipse.hpp"
#include "detail.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
using geometry_detail::Near;
Ellipse::Ellipse(Point first, Point second, double distanceSum)
    : first_(first), second_(second), distanceSum_(distanceSum) {
    if (!std::isfinite(distanceSum) || distanceSum <= Distance(first, second)) {
        throw std::invalid_argument("Invalid ellipse axes");
    }
}
std::pair<Point, Point> Ellipse::Focuses() const { return {first_, second_}; }
double Ellipse::SemimajorAxis() const { return distanceSum_ / 2; }
double Ellipse::SemiminorAxis() const {
    const double a = SemimajorAxis(), c = Distance(first_, second_) / 2;
    return std::sqrt(std::max(0.0, a - c) * (a + c));
}
Point Ellipse::Center() const {
    return geometry_detail::Scaled(first_, second_, 0.5);
}
double Ellipse::Eccentricity() const {
    return distanceSum_ == 0 ? 0 : std::min(1.0, Distance(first_, second_) / distanceSum_);
}
std::pair<Line, Line> Ellipse::Directrices() const {
    const double focalDistance = Distance(first_, second_);
    if (focalDistance == 0) {
        throw std::domain_error("A circle has no finite directrices");
    }
    const Point center = Center();
    const double ux = (second_.x - first_.x) / focalDistance;
    const double uy = (second_.y - first_.y) / focalDistance;
    const double offset = SemimajorAxis() / Eccentricity();
    const Point a(center.x - offset * ux, center.y - offset * uy);
    const Point b(center.x + offset * ux, center.y + offset * uy);
    return {Line(a, Point(a.x - uy, a.y + ux)), Line(b, Point(b.x - uy, b.y + ux))};
}
double Ellipse::Area() const {
    return geometry_detail::pi * SemimajorAxis() * SemiminorAxis();
}
double Ellipse::Perimeter() const {
    const double a = SemimajorAxis(), b = SemiminorAxis();
    if (b == 0) {
        return 4 * a;
    }
    const auto speed = [a, b](double angle) {
        return std::hypot(a * std::sin(angle), b * std::cos(angle));
    };
    constexpr int intervals = 1024;
    const double step = geometry_detail::pi / (2 * intervals);
    double sum = speed(0) + speed(intervals * step);
    for (int i = 1; i < intervals; ++i) {
        sum += (i % 2 == 0 ? 2 : 4) * speed(i * step);
    }
    return 4 * sum * step / 3;
}
bool Ellipse::operator==(const Shape& another) const {
    const auto* other = dynamic_cast<const Ellipse*>(&another);
    return other && Near(distanceSum_, other->distanceSum_) &&
        ((first_ == other->first_ && second_ == other->second_) ||
         (first_ == other->second_ && second_ == other->first_));
}
bool Ellipse::IsCongruentTo(const Shape& another) const {
    const auto* other = dynamic_cast<const Ellipse*>(&another);
    return other && Near(SemimajorAxis(), other->SemimajorAxis()) &&
           Near(SemiminorAxis(), other->SemiminorAxis());
}
bool Ellipse::IsSimilarTo(const Shape& another) const {
    const auto* other = dynamic_cast<const Ellipse*>(&another);
    return other && ((distanceSum_ == 0) == (other->distanceSum_ == 0)) &&
           Near(Eccentricity(), other->Eccentricity());
}
bool Ellipse::ContainsPoint(const Point& point) const {
    const double sum = Distance(point, first_) + Distance(point, second_);
    return sum <= distanceSum_ || Near(sum, distanceSum_);
}
void Ellipse::Rotate(const Point& center, double angle) {
    first_ = geometry_detail::Rotated(first_, center, angle);
    second_ = geometry_detail::Rotated(second_, center, angle);
}
void Ellipse::Reflect(const Point& center) { Scale(center, -1); }
void Ellipse::Reflect(const Line& axis) {
    first_ = geometry_detail::Reflected(first_, axis);
    second_ = geometry_detail::Reflected(second_, axis);
}
void Ellipse::Scale(const Point& center, double coefficient) {
    if (!std::isfinite(coefficient) || coefficient == 0) {
        throw std::invalid_argument("Invalid scale coefficient");
    }
    first_ = geometry_detail::Scaled(first_, center, coefficient);
    second_ = geometry_detail::Scaled(second_, center, coefficient);
    distanceSum_ *= std::abs(coefficient);
}
Circle::Circle(Point center, double radius) : Ellipse(center, center, 2 * radius) {}
double Circle::Radius() const { return SemimajorAxis(); }
