#pragma once

#include <vector>

struct Point {
    double x, y, z;
    Point(double x = 0, double y = 0, double z = 0) : x(x), y(y), z(z) {}
};

double calculateTriangleArea(const Point& p1, const Point& p2, const Point& p3);
void generateRandomPoints(std::vector<Point>& points, int count);

