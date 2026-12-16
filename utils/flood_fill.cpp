#include "flood_fill.hpp"

#include <vector>

void flood_fill(const cv::Mat &edgemap_8uc1, cv::Mat &show_8uc3, int x, int y,
                const cv::Vec3b &color) {
    if (x < 0 || y < 0 || x >= edgemap_8uc1.cols || y >= edgemap_8uc1.rows) return;

    // Seed fill: start at the clicked pixel and spread to the 4-neighbours (up, down,
    // left, right) that have the same value, stopping at any other value, i.e. at the
    // building's edge. The textbook version recurses once per pixel, which overflows the
    // stack on a region of tens of thousands of pixels, so the pixels still to visit are
    // kept on an explicit stack instead. Visited pixels are marked in a copy of the edge
    // map (set to a value that is neither 0 nor 255), so the original stays untouched and
    // no pixel is pushed twice.
    cv::Mat tmp = edgemap_8uc1.clone();
    const uchar value = tmp.at<uchar>(y, x);
    const uchar visited = value == 128 ? 127 : 128;

    std::vector<cv::Point> stack{{x, y}};
    tmp.at<uchar>(y, x) = visited;

    while (!stack.empty()) {
        const cv::Point p = stack.back();
        stack.pop_back();
        show_8uc3.at<cv::Vec3b>(p) = color;

        const cv::Point neighbours[] = {{p.x + 1, p.y}, {p.x - 1, p.y}, {p.x, p.y + 1}, {p.x, p.y - 1}};
        for (const cv::Point &n : neighbours) {
            if (n.x < 0 || n.y < 0 || n.x >= tmp.cols || n.y >= tmp.rows) continue;
            if (tmp.at<uchar>(n) != value) continue;
            tmp.at<uchar>(n) = visited;
            stack.push_back(n);
        }
    }
}
