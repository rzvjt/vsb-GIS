#pragma once

#include <string>

#include <opencv2/core.hpp>

struct LidarPoint {
    float x, y, z;
    int l_type;
};
static_assert(sizeof(LidarPoint) == 16, "LidarPoint must match the file layout");

struct LidarBounds {
    float min_x, max_x;
    float min_y, max_y;
    float min_z, max_z;
};

std::string data_file(int argc, char **argv);

LidarBounds get_min_max(const std::string &filename, int l_type = -1);

cv::Mat fill_image(const std::string &filename, const LidarBounds &b, int l_type = -1);

void print_bounds(const LidarBounds &b);

bool require_bounds(const LidarBounds &b);
