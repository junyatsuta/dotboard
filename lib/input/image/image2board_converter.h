// テキストは1行、改行を含まないことを前提とし、UTF-8でエンコードされていることを前提とする

#pragma once

#include "input2board_converter.h"
#include <opencv4/opencv2/opencv.hpp>
#include <string>
#include <vector>

class Image2BoardConverter : public Input2BoardConverter {
private:
    cv::Mat inputImage;
    DotColor defaultForegroundColor = DotColor::WHITE;

public:
    int boardWidth = -1;
    int boardHeight = -1;

    void setInputImage(const cv::Mat& inputImage) {
        this->inputImage = inputImage;
    }

    void setBoardSize(int width, int height) {
        this->boardWidth = width;
        this->boardHeight = height;
    }

    void convert() override;
};