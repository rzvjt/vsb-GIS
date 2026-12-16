#pragma once

#include <string>

#include <opencv2/core.hpp>

void save_result(const std::string &program, const std::string &name, const cv::Mat &img);

template <typename F>
void wait_for_quit(F redraw);

void wait_for_quit();

#include "display.inl"
