#include "morphology.hpp"

#include <opencv2/imgproc.hpp>

cv::Mat make_edges(const cv::Mat &heightmap_8uc1) {
    cv::Mat edges;
    cv::Canny(heightmap_8uc1, edges, 1, 80);
    return edges;
}

void binarize(cv::Mat &img_8uc1, uchar threshold) {
    for (int y = 0; y < img_8uc1.rows; ++y) {
        uchar *row = img_8uc1.ptr<uchar>(y);
        for (int x = 0; x < img_8uc1.cols; ++x) {
            row[x] = row[x] > threshold ? 255 : 0;
        }
    }
}

cv::Mat dilate(const cv::Mat &src_8uc1, int mask_size) {
    // Every white pixel stamps a white mask_size x mask_size square around itself
    // into the output, so edges grow by r pixels on each side and small gaps close.
    // Reading src and writing dst keeps the stamps from spreading further within
    // one pass. The border r pixels wide is skipped so the mask never leaves the image.
    const int r = mask_size / 2;
    cv::Mat dst = src_8uc1.clone();

    for (int y = r; y < src_8uc1.rows - r; ++y) {
        for (int x = r; x < src_8uc1.cols - r; ++x) {
            if (src_8uc1.at<uchar>(y, x) != 255) continue;
            dst(cv::Rect(x - r, y - r, mask_size, mask_size)).setTo(255);
        }
    }
    return dst;
}

cv::Mat erode(const cv::Mat &src_8uc1, int mask_size) {
    // A white pixel survives only if the whole mask around it is white too; one
    // black neighbour turns it black. This undoes the thickening from dilate, but a
    // gap that dilate filled completely has no black pixels left to erode from.
    const int r = mask_size / 2;
    cv::Mat dst = src_8uc1.clone();

    for (int y = r; y < src_8uc1.rows - r; ++y) {
        for (int x = r; x < src_8uc1.cols - r; ++x) {
            if (src_8uc1.at<uchar>(y, x) != 255) continue;
            double min_value;
            cv::minMaxLoc(src_8uc1(cv::Rect(x - r, y - r, mask_size, mask_size)), &min_value);
            if (min_value != 255) dst.at<uchar>(y, x) = 0;
        }
    }
    return dst;
}
