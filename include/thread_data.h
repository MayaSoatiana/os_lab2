#pragma once

#include <vector>
#include "points.h"

struct ThreadData {
    int id;
    const std::vector<Point>* points;
    int start_idx;
    int end_idx;
    double max_area;
    int best_i, best_j, best_k;
};

