#include "thread_data.h"
#include <iostream>
#include <mutex>

std::mutex output_mutex;

void* findMaxTriangleArea(void* arg) {
    ThreadData* data = static_cast<ThreadData*>(arg);
    data->max_area = -1.0;
    
    int n = data->points->size();
    
    for (int i = data->start_idx; i < data->end_idx; ++i) {
        for (int j = i + 1; j < n; ++j) {
            for (int k = j + 1; k < n; ++k) {
                double area = calculateTriangleArea(
                    (*data->points)[i], 
                    (*data->points)[j], 
                    (*data->points)[k]
                );
                
                if (area > data->max_area) {
                    data->max_area = area;
                    data->best_i = i;
                    data->best_j = j;
                    data->best_k = k;
                }
            }
        }
    }
    
    // std::cout << "Thread " << data->id << " completed. Maximum area found: " << data->max_area << std::endl;
     {
        std::lock_guard<std::mutex> lock(output_mutex);
        std::cout << "Thread " << data->id << " completed. Maximum area found: " << data->max_area << std::endl;
    }
    
    return nullptr;
}