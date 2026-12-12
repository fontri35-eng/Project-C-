#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>
namespace {
std::vector<Point> RectangleVertices(Point first, Point opposite, double ratio) {
    if (ratio <= 0 || !std::isfinite(ratio)) {
        throw std::invalid_argument("Invalid rectangle side ratio");
    }
    const double shortOverLong = ratio > 1 ? 1 / ratio : ratio;
    const double denominator = 1 + shortOverLong * shortOverLong;
    const double along = shortOverLong * shortOverLong / denominator;
    const double across = shortOverLong / denominator;
    const double dx = opposite.x - first.x, dy = opposite.y - first.y;
    const double x = along * dx - across * dy, y = along * dy + across * dx;
    return {first, Point(first.x + x, first.y + y), opposite,
            Point(opposite.x - x, opposite.y - y)};
}
}
Rectangle::Rectangle(Point first, Point opposite, double ratio)
    : Polygon(RectangleVertices(first, opposite, ratio)) {}
Point Rectangle::Center() const {
    return {(vertices[0].x + vertices[2].x) / 2, (vertices[0].y + vertices[2].y) / 2};
}
std::pair<Line, Line> Rectangle::Diagonals() const {
    return {Line(vertices[0], vertices[2]), Line(vertices[1], vertices[3])};
}
Square::Square(Point first, Point opposite) : Rectangle(first, opposite, 1) {}
Circle Square::CircumscribedCircle() const { return {Center(), Distance(vertices[0], vertices[2]) / 2}; }
Circle Square::InscribedCircle() const { return {Center(), Distance(vertices[0], vertices[1]) / 2}; }
