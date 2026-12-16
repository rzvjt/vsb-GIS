#include <opencv2/highgui.hpp>

#include "display.hpp"
#include "lidar.hpp"
#include "morphology.hpp"

int main(int argc, char **argv) {
    const std::string file = data_file(argc, argv);
    const LidarBounds b = get_min_max(file);
    if (!require_bounds(b)) return 1;

    const cv::Mat heightmap = fill_image(file, b);
    cv::Mat edges = make_edges(heightmap);
    binarize(edges);
    const cv::Mat closed = erode(dilate(edges));

    save_result(GIS_PROGRAM, "edges", edges);
    save_result(GIS_PROGRAM, "edges_dilate_erode", closed);

    cv::namedWindow("Edges", cv::WINDOW_NORMAL);
    cv::namedWindow("Dilate + erode", cv::WINDOW_NORMAL);
    cv::imshow("Edges", edges);
    cv::imshow("Dilate + erode", closed);
    wait_for_quit();
    return 0;
}
