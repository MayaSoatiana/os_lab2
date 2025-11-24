#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include "points.h"
#include "thread_data.h"
#include "os.h"
#include "triangle_search.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <number of threads> <number of points>" << std::endl;
        std::cerr << "Example: " << argv[0] << " 4 50" << std::endl;
        return -1;
    }
    
    int num_threads = std::atoi(argv[1]);
    int num_points = std::atoi(argv[2]);
    
    if (num_threads <= 0 || num_points <= 0) {
        std::cerr << "Error: number of threads and points must be positive" << std::endl;
        return -1;
    }
    
    if (num_points < 3) {
        std::cerr << "Error: at least 3 points are required to form a triangle" << std::endl;
        return -1;
    }
    
    std::vector<Point> points;
    generateRandomPoints(points, num_points);
    
    std::cout << "Generated " << points.size() << " points" << std::endl;
    std::cout << "Using " << num_threads << " threads" << std::endl;
    
    auto start_time = std::chrono::high_resolution_clock::now();
    
    OsThread threads[num_threads];
    ThreadData* thread_data[num_threads];

    int total_combinations = num_points;
    int combinations_per_thread = total_combinations / num_threads;
    int remainder = total_combinations % num_threads;
    
    int current_start = 0;
    for (int i = 0; i < num_threads; ++i) {
        int chunk_size = combinations_per_thread + (i < remainder ? 1 : 0);
        
        thread_data[i] = new ThreadData;
        thread_data[i]->id = i + 1;
        thread_data[i]->points = &points;
        thread_data[i]->start_idx = current_start;
        thread_data[i]->end_idx = std::min(current_start + chunk_size, num_points);
        
        CreateThread(&threads[i], findMaxTriangleArea, thread_data[i]);
        
        current_start += chunk_size;
    }
    
    for (int i = 0; i < num_threads; ++i) {
        JoinThread(threads[i]);
    }
    
    double global_max_area = -1.0;
    int best_i = -1, best_j = -1, best_k = -1;
    
    for (int i = 0; i < num_threads; ++i) {
        if (thread_data[i]->max_area > global_max_area) {
            global_max_area = thread_data[i]->max_area;
            best_i = thread_data[i]->best_i;
            best_j = thread_data[i]->best_j;
            best_k = thread_data[i]->best_k;
        }
        delete thread_data[i];
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    std::cout << "\nRESULTS :" << std::endl;
    std::cout << "Maximum triangle area: " << std::fixed << std::setprecision(6) 
              << global_max_area << std::endl;
    std::cout << "Points forming the triangle:" << std::endl;
    std::cout << "Point " << best_i << ": (" << points[best_i].x << ", " 
              << points[best_i].y << ", " << points[best_i].z << ")" << std::endl;
    std::cout << "Point " << best_j << ": (" << points[best_j].x << ", " 
              << points[best_j].y << ", " << points[best_j].z << ")" << std::endl;
    std::cout << "Point " << best_k << ": (" << points[best_k].x << ", " 
              << points[best_k].y << ", " << points[best_k].z << ")" << std::endl;
    std::cout << "Execution time: " << duration.count() << " ms" << std::endl;
    
    return 0;
}