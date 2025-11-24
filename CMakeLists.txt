cmake_minimum_required(VERSION 3.10)
project(triangle)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Add all source files to the main executable
add_executable(${CMAKE_PROJECT_NAME}
    main.cpp 
    src/points.cpp 
    src/os.cpp 
    src/triangle_search.cpp
)

# Platform-specific linking
if(WIN32)
    target_link_libraries(${CMAKE_PROJECT_NAME} kernel32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(${CMAKE_PROJECT_NAME} Threads::Threads)
endif()