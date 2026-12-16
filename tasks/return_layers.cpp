#include <string>

#include <opencv2/highgui.hpp>

#include "display.hpp"
#include "lidar.hpp"

int main(int argc, char **argv) {
    const std::string file = data_file(argc, argv);
    const LidarBounds all = get_min_max(file);
    if (!require_bounds(all)) return 1;

    const char *names[] = {"first_return", "vegetation", "ground_under_vegetation"};
    for (int l_type = 0; l_type < 3; ++l_type) {
        LidarBounds b = all;
        const LidarBounds layer = get_min_max(file, l_type);
        b.min_z = layer.min_z;
        b.max_z = layer.max_z;

        const cv::Mat img = fill_image(file, b, l_type);
        const std::string name = std::to_string(l_type) + "_" + names[l_type];
        save_result(GIS_PROGRAM, name, img);
        cv::namedWindow(name, cv::WINDOW_NORMAL);
        cv::imshow(name, img);
    }
    wait_for_quit();
    return 0;
}
