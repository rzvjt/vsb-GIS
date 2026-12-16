#pragma once

#include <opencv2/core.hpp>

cv::Mat make_edges(const cv::Mat &heightmap_8uc1);

void binarize(cv::Mat &img_8uc1, uchar threshold = 128);

cv::Mat dilate(const cv::Mat &src_8uc1, int mask_size = 3);

cv::Mat erode(const cv::Mat &src_8uc1, int mask_size = 3);
