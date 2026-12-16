#pragma once

#include <opencv2/highgui.hpp>

template <typename F>
void wait_for_quit(F redraw) {
    for (;;) {
        redraw();
        const int key = cv::waitKey(10);
        if (key == 'q' || key == 27) break;
    }
}
