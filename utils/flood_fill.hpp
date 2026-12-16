#pragma once

#include <opencv2/core.hpp>

void flood_fill(const cv::Mat &edgemap_8uc1, cv::Mat &show_8uc3, int x, int y,
                const cv::Vec3b &color);
