cmake_minimum_required(VERSION 3.16)
project(GIS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs highgui)

add_library(gis_utils STATIC
  utils/lidar.cpp
  utils/morphology.cpp
  utils/flood_fill.cpp
  utils/display.cpp
)
target_include_directories(gis_utils PUBLIC utils ${OpenCV_INCLUDE_DIRS})
target_link_libraries(gis_utils PUBLIC ${OpenCV_LIBS})
target_compile_definitions(gis_utils PUBLIC
  GIS_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
  GIS_RESULTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/results"
)

function(add_task name)
  add_executable(${name} tasks/${name}.cpp)
  target_link_libraries(${name} PRIVATE gis_utils ${ARGN})
  target_compile_definitions(${name} PRIVATE GIS_PROGRAM="${name}")
endfunction()

add_task(min_max)
add_task(heightmap)
add_task(morphology)
add_task(flood_fill)
add_task(return_layers)

find_package(PROJ CONFIG QUIET)
if(PROJ_FOUND)
  add_task(map_overlay PROJ::proj)
else()
  message(STATUS "PROJ not found: skipping map_overlay (install proj-devel)")
endif()
