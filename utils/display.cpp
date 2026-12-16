#include "display.hpp"

#include <cstdio>
#include <filesystem>

#include <opencv2/imgcodecs.hpp>

void save_result(const std::string &program, const std::string &name, const cv::Mat &img) {
    const std::filesystem::path dir = std::filesystem::path(GIS_RESULTS_DIR) / program;
    std::filesystem::create_directories(dir);
    const std::string path = (dir / (name + ".png")).string();
    if (cv::imwrite(path, img)) std::printf("saved %s\n", path.c_str());
}

void wait_for_quit() {
    wait_for_quit([] {});
}
