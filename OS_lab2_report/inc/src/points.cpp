#include "points.h"
#include <cmath>
#include <random>

double calculateTriangleArea(const Point& p1, const Point& p2, const Point& p3) {
    double ax = p2.x - p1.x;
    double ay = p2.y - p1.y;
    double az = p2.z - p1.z;
    
    double bx = p3.x - p1.x;
    double by = p3.y - p1.y;
    double bz = p3.z - p1.z;
    
    double cross_x = ay * bz - az * by;
    double cross_y = az * bx - ax * bz;
    double cross_z = ax * by - ay * bx;
    
    double cross_magnitude = std::sqrt(cross_x * cross_x + cross_y * cross_y + cross_z * cross_z);
    
    return cross_magnitude / 2.0;
}

void generateRandomPoints(std::vector<Point>& points, int count) {
    points.clear();
    points.reserve(count);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(-100.0, 100.0);
    
    for (int i = 0; i < count; ++i) {
        points.emplace_back(dis(gen), dis(gen), dis(gen));
    }
}