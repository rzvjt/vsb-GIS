#include <opencv2/highgui.hpp>

#include "display.hpp"
#include "lidar.hpp"

int main(int argc, char **argv) {
    const std::string file = data_file(argc, argv);
    const LidarBounds b = get_min_max(file);
    print_bounds(b);
    if (!require_bounds(b)) return 1;

    const cv::Mat heightmap = fill_image(file, b);
    std::printf("Image w=%d, h=%d\n", heightmap.cols, heightmap.rows);
    save_result(GIS_PROGRAM, "heightmap", heightmap);

    cv::namedWindow("Heightmap", cv::WINDOW_NORMAL);
    cv::imshow("Heightmap", heightmap);
    wait_for_quit();
    return 0;
}
