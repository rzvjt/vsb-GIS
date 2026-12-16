#include "lidar.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <vector>

namespace {

// The file is a flat array of LidarPoint records (x, y, z as float, l_type as int),
// read in blocks of 64k records instead of one fread per value.
template <typename F>
bool for_each_point(const std::string &filename, int l_type, F fn) {
    FILE *f = std::fopen(filename.c_str(), "rb");
    if (!f) {
        std::perror(filename.c_str());
        return false;
    }

    std::vector<LidarPoint> block(1 << 16);
    std::size_t n;
    while ((n = std::fread(block.data(), sizeof(LidarPoint), block.size(), f)) > 0) {
        for (std::size_t i = 0; i < n; ++i) {
            if (l_type >= 0 && block[i].l_type != l_type) continue;
            fn(block[i]);
        }
    }
    std::fclose(f);
    return true;
}

}  // namespace

std::string data_file(int argc, char **argv) {
    return argc > 1 ? argv[1] : GIS_DATA_DIR "/pt000023.bin";
}

LidarBounds get_min_max(const std::string &filename, int l_type) {
    // One pass, widening the running min/max of each axis. The bounds start at
    // +/-infinity, not 0, because S-JTSK x and y are negative.
    constexpr float inf = std::numeric_limits<float>::infinity();
    LidarBounds b{inf, -inf, inf, -inf, inf, -inf};
    std::size_t count = 0;

    const bool ok = for_each_point(filename, l_type, [&](const LidarPoint &p) {
        b.min_x = std::min(b.min_x, p.x);
        b.max_x = std::max(b.max_x, p.x);
        b.min_y = std::min(b.min_y, p.y);
        b.max_y = std::max(b.max_y, p.y);
        b.min_z = std::min(b.min_z, p.z);
        b.max_z = std::max(b.max_z, p.z);
        ++count;
    });

    return ok && count > 0 ? b : LidarBounds{};
}

cv::Mat fill_image(const std::string &filename, const LidarBounds &b, int l_type) {
    const int width = cvRound(b.max_x - b.min_x + 0.5f);
    const int height = cvRound(b.max_y - b.min_y + 0.5f);
    cv::Mat img = cv::Mat::zeros(height, width, CV_8UC1);

    // About 4M points fall into about 300k one-metre pixels, so each pixel gets the
    // average z of its points: accumulate sum and count per pixel, then divide.
    // Column = x - min_x, row = y - min_y: with the negated S-JTSK values this puts the
    // data in the reference orientation (river top-left). Points exactly on max_x / max_y
    // would land one past the last pixel, hence the clamp.
    std::vector<float> sum_height(static_cast<std::size_t>(width) * height, 0.0f);
    std::vector<int> sum_height_count(sum_height.size(), 0);

    for_each_point(filename, l_type, [&](const LidarPoint &p) {
        const int col = std::min(static_cast<int>(p.x - b.min_x), width - 1);
        const int row = std::min(static_cast<int>(p.y - b.min_y), height - 1);
        const std::size_t i = static_cast<std::size_t>(row) * width + col;
        sum_height[i] += p.z;
        ++sum_height_count[i];
    });

    // Average heights are mapped linearly from [min_z, max_z] to [0, 255].
    // Pixels with no points stay 0 (black).
    const float range = b.max_z - b.min_z;
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            const std::size_t i = static_cast<std::size_t>(row) * width + col;
            if (sum_height_count[i] == 0) continue;
            const float avg = sum_height[i] / sum_height_count[i];
            const float t = range > 0.0f ? (avg - b.min_z) / range : 0.0f;
            img.at<uchar>(row, col) = cv::saturate_cast<uchar>(t * 255.0f);
        }
    }

    return img;
}

void print_bounds(const LidarBounds &b) {
    std::printf("min x: %f, max x: %f\n", b.min_x, b.max_x);
    std::printf("min y: %f, max y: %f\n", b.min_y, b.max_y);
    std::printf("min z: %f, max z: %f\n", b.min_z, b.max_z);
    std::printf("delta x: %f\n", b.max_x - b.min_x);
    std::printf("delta y: %f\n", b.max_y - b.min_y);
    std::printf("delta z: %f\n", b.max_z - b.min_z);
}

bool require_bounds(const LidarBounds &b) {
    if (b.max_x - b.min_x >= 1.0f && b.max_y - b.min_y >= 1.0f) return true;
    std::fprintf(stderr, "Empty bounds: implement get_min_max (utils/lidar.cpp) first.\n");
    return false;
}
