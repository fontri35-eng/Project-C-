#include "triangle.hpp"
#include "detail.hpp"
#include <stdexcept>
Triangle::Triangle(Point a, Point b, Point c) : Polygon({a, b, c}) {}
Circle Triangle::CircumscribedCircle() const {
    const Point& a = vertices[0];
    const Point& b = vertices[1];
    const Point& c = vertices[2];
    const double bx = b.x - a.x, by = b.y - a.y;
    const double cx = c.x - a.x, cy = c.y - a.y;
    const double determinant = 2 * (bx * cy - by * cx);
    if (determinant == 0) {
        throw std::domain_error("Collinear vertices have no unique circumcircle");
    }
    const double bSquared = bx * bx + by * by, cSquared = cx * cx + cy * cy;
    const Point center(a.x + (bSquared * cy - cSquared * by) / determinant,
                       a.y + (bx * cSquared - cx * bSquared) / determinant);
    return {center, Distance(center, a)};
}
Circle Triangle::InscribedCircle() const {
    const double a = Distance(vertices[1], vertices[2]);
    const double b = Distance(vertices[2], vertices[0]);
    const double c = Distance(vertices[0], vertices[1]);
    const double perimeter = a + b + c;
    if (perimeter == 0) {
        throw std::domain_error("Coincident vertices have no incircle");
    }
    const Point center((a * vertices[0].x + b * vertices[1].x + c * vertices[2].x) / perimeter,
                       (a * vertices[0].y + b * vertices[1].y + c * vertices[2].y) / perimeter);
    return {center, 2 * Area() / perimeter};
}
Point Triangle::Centroid() const {
    return {(vertices[0].x + vertices[1].x + vertices[2].x) / 3,
            (vertices[0].y + vertices[1].y + vertices[2].y) / 3};
}
Point Triangle::Orthocenter() const {
    const Point g = Centroid(), o = CircumscribedCircle().Center();
    return {3 * g.x - 2 * o.x, 3 * g.y - 2 * o.y};
}
Line Triangle::EulerLine() const {
    const Point h = Orthocenter(), g = Centroid();
    if (h == g) {
        throw std::domain_error("The Euler line is not unique");
    }
    return {h, g};
}
Circle Triangle::NinePointsCircle() const {
    const Circle outer = CircumscribedCircle();
    const Point o = outer.Center(), g = Centroid();
    return {{o.x + 1.5 * (g.x - o.x), o.y + 1.5 * (g.y - o.y)}, outer.Radius() / 2};
}
