#pragma once
struct Point {
    double x, y;
    Point(double x, double y);
    bool operator==(const Point& other) const;
    bool operator!=(const Point& other) const;
};
class Line {
public:
    Point p1, p2;
    Line(Point first, Point second);
    Line(double slope, double intercept);
    Line(Point point, double slope);
    bool operator==(const Line& other) const;
    bool operator!=(const Line& other) const;
};
double Distance(const Point& first, const Point& second);
double Distance(const Point& point, const Line& line);
double Distance(const Line& line, const Point& point);
