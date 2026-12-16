#include <cstdio>

#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

#include "display.hpp"
#include "flood_fill.hpp"
#include "lidar.hpp"
#include "morphology.hpp"

namespace {

const char *HEIGHTMAP_WIN = "Heightmap";
const char *EDGES_WIN = "Edges";

struct MouseProbe {
    cv::Mat edgemap_8uc1;
    cv::Mat show_8uc3;
    cv::RNG rng{12345};
};

void on_mouse(int event, int x, int y, int, void *param) {
    auto *probe = static_cast<MouseProbe *>(param);
    if (event != cv::EVENT_LBUTTONDOWN) return;
    std::printf("Clicked LEFT at: [ %d, %d ]\n", x, y);
    const cv::Vec3b color(probe->rng.uniform(0, 256), probe->rng.uniform(0, 256), probe->rng.uniform(0, 256));
    flood_fill(probe->edgemap_8uc1, probe->show_8uc3, x, y, color);
}

}  // namespace

int main(int argc, char **argv) {
    const std::string file = data_file(argc, argv);
    const LidarBounds b = get_min_max(file);
    if (!require_bounds(b)) return 1;

    const cv::Mat heightmap = fill_image(file, b);
    cv::Mat edges = make_edges(heightmap);
    binarize(edges);

    MouseProbe probe;
    probe.edgemap_8uc1 = erode(dilate(edges));
    cv::cvtColor(heightmap, probe.show_8uc3, cv::COLOR_GRAY2BGR);

    cv::namedWindow(HEIGHTMAP_WIN, cv::WINDOW_NORMAL);
    cv::namedWindow(EDGES_WIN, cv::WINDOW_NORMAL);
    cv::setMouseCallback(HEIGHTMAP_WIN, on_mouse, &probe);
    cv::setMouseCallback(EDGES_WIN, on_mouse, &probe);

    for (;;) {
        cv::imshow(HEIGHTMAP_WIN, probe.show_8uc3);
        cv::imshow(EDGES_WIN, probe.edgemap_8uc1);
        const int key = cv::waitKey(10);
        if (key == 's') save_result(GIS_PROGRAM, "filled", probe.show_8uc3);
        if (key == 'q' || key == 27) break;
    }
    return 0;
}
