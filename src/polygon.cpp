#include "polygon.hpp"
#include "detail.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
namespace {
using geometry_detail::Cross;
using geometry_detail::epsilon;
bool OnSegment(Point a, Point b, Point p) {
    return std::abs(Cross(a, b, p)) <= epsilon * Distance(a, b) &&
           p.x >= std::min(a.x, b.x) - epsilon && p.x <= std::max(a.x, b.x) + epsilon &&
           p.y >= std::min(a.y, b.y) - epsilon && p.y <= std::max(a.y, b.y) + epsilon;
}

bool Intersect(Point a, Point b, Point c, Point d) {
    if (OnSegment(a, b, c) || OnSegment(a, b, d) ||
        OnSegment(c, d, a) || OnSegment(c, d, b)) {
        return true;
    }
    return Cross(a, b, c) * Cross(a, b, d) < 0 &&
           Cross(c, d, a) * Cross(c, d, b) < 0;
}

void Validate(const std::vector<Point>& points) {
    const auto n = points.size();
    if (n < 3) {
        throw std::invalid_argument("At least three vertices required");
    }
    for (std::size_t i = 0; i < n; ++i) {
        const Point a = points[i];
        const Point b = points[(i + 1) % n];
        const Point c = points[(i + 2) % n];
        if (a == b || OnSegment(a, b, c) || OnSegment(b, c, a)) {
            throw std::invalid_argument("Repeated vertex or overlapping edges");
        }
        for (std::size_t j = i + 2; j < n; ++j) {
            if (i == 0 && j == n - 1) {
                continue;
            }
            if (Intersect(a, b, points[j], points[(j + 1) % n])) {
                throw std::invalid_argument("Self-intersecting polygon");
            }
        }
    }
}

template <class Match>
bool MatchVertexOrders(std::size_t count, Match match) {
    for (std::size_t start = 0; start < count; ++start) {
        for (bool reverse : {false, true}) {
            if (match([=](std::size_t i) {
                return (start + (reverse ? count - i : i)) % count;
            })) {
                return true;
            }
        }
    }
    return count == 0;
}
bool MatchSimilarity(const Polygon& first, const Shape& shape, bool unitScale) {
    const auto* second = dynamic_cast<const Polygon*>(&shape);
    if (!second || first.VerticesCount() != second->VerticesCount()) {
        return false;
    }
    const auto& a = first.GetVertices();
    const auto& b = second->GetVertices();
    if (a.size() < 2) {
        return true;
    }
    const double length = Distance(a[0], a[1]);
    return MatchVertexOrders(a.size(), [&](auto index) {
        const double otherLength = Distance(b[index(0)], b[index(1)]);
        if (length == 0 || otherLength == 0 ||
            (unitScale && !geometry_detail::Near(length, otherLength))) {
            return false;
        }
        const double ux = (a[1].x - a[0].x) / length;
        const double uy = (a[1].y - a[0].y) / length;
        const Point& origin = b[index(0)];
        const double vx = (b[index(1)].x - origin.x) / otherLength;
        const double vy = (b[index(1)].y - origin.y) / otherLength;
        bool sameOrientation = true;
        bool mirrored = true;
        for (std::size_t i = 2; i < a.size(); ++i) {
            const double ax = (a[i].x - a[0].x) / length;
            const double ay = (a[i].y - a[0].y) / length;
            const double bx = (b[index(i)].x - origin.x) / otherLength;
            const double by = (b[index(i)].y - origin.y) / otherLength;
            if (!geometry_detail::Near(ax * ux + ay * uy, bx * vx + by * vy)) {
                return false;
            }
            const double perpendicularA = ux * ay - uy * ax;
            const double perpendicularB = vx * by - vy * bx;
            sameOrientation = sameOrientation && geometry_detail::Near(perpendicularA, perpendicularB);
            mirrored = mirrored && geometry_detail::Near(perpendicularA, -perpendicularB);
            if (!sameOrientation && !mirrored) {
                return false;
            }
        }
        return true;
    });
}
}
Polygon::Polygon(std::vector<Point> points) : vertices(std::move(points)) {
    Validate(vertices);
}
Polygon::Polygon(std::initializer_list<Point> points) : Polygon(std::vector<Point>(points)) {}
std::size_t Polygon::VerticesCount() const { return vertices.size(); }
const std::vector<Point>& Polygon::GetVertices() const { return vertices; }
bool Polygon::IsConvex() const {
    bool positive = false, negative = false;
    const auto n = vertices.size();
    for (std::size_t i = 0; i < n; ++i) {
        const double turn = Cross(vertices[i], vertices[(i + 1) % n], vertices[(i + 2) % n]);
        positive = positive || turn > 0;
        negative = negative || turn < 0;
        if (positive && negative) {
            return false;
        }
    }
    return true;
}
double Polygon::Area() const {
    double twiceSignedArea = 0;
    for (std::size_t i = 1; i + 1 < vertices.size(); ++i) {
        twiceSignedArea += Cross(vertices.front(), vertices[i], vertices[i + 1]);
    }
    return std::abs(twiceSignedArea) / 2;
}
double Polygon::Perimeter() const {
    double result = 0;
    for (std::size_t i = 0; i < vertices.size(); ++i) {
        result += Distance(vertices[i], vertices[(i + 1) % vertices.size()]);
    }
    return result;
}
bool Polygon::operator==(const Shape& another) const {
    const auto* other = dynamic_cast<const Polygon*>(&another);
    if (!other || vertices.size() != other->vertices.size()) {
        return false;
    }
    return MatchVertexOrders(vertices.size(), [&](auto index) {
        for (std::size_t i = 0; i < vertices.size(); ++i) {
            if (vertices[i] != other->vertices[index(i)]) {
                return false;
            }
        }
        return true;
    });
}
bool Polygon::IsCongruentTo(const Shape& another) const {
    return MatchSimilarity(*this, another, true);
}
bool Polygon::IsSimilarTo(const Shape& another) const {
    return MatchSimilarity(*this, another, false);
}
bool Polygon::ContainsPoint(const Point& point) const {
    bool inside = false;
    for (std::size_t i = 0; i < vertices.size(); ++i) {
        const Point& a = vertices[i];
        const Point& b = vertices[(i + 1) % vertices.size()];
        if (OnSegment(a, b, point)) {
            return true;
        }
        if ((a.y > point.y) != (b.y > point.y)) {
            const double intersection = a.x + (b.x - a.x) * (point.y - a.y) / (b.y - a.y);
            if (point.x < intersection) {
                inside = !inside;
            }
        }
    }
    return inside;
}
void Polygon::Rotate(const Point& center, double angle) {
    const Point pivot = center;
    for (Point& vertex : vertices) {
        vertex = geometry_detail::Rotated(vertex, pivot, angle);
    }
}
void Polygon::Reflect(const Point& center) { Scale(center, -1); }
void Polygon::Reflect(const Line& axis) {
    for (Point& vertex : vertices) {
        vertex = geometry_detail::Reflected(vertex, axis);
    }
}
void Polygon::Scale(const Point& center, double coefficient) {
    if (!std::isfinite(coefficient) || coefficient == 0) {
        throw std::invalid_argument("Invalid scale coefficient");
    }
    const Point pivot = center;
    for (Point& vertex : vertices) {
        vertex = geometry_detail::Scaled(vertex, pivot, coefficient);
    }
}
