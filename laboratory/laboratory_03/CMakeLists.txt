cmake_minimum_required(VERSION 3.10)

project(Laboratory03 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build with optimization by default. The image loops are much slower without it.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_compile_options(-Wall -Wextra)

find_package(OpenCV REQUIRED)

# signatures: reads the images and writes the CSV file.
# charts: draws the charts of the CSV file.
foreach(TARGET_NAME signatures charts)
    add_executable(${TARGET_NAME} src/${TARGET_NAME}.cpp)
    target_link_libraries(${TARGET_NAME} PRIVATE ${OpenCV_LIBS})
endforeach()
