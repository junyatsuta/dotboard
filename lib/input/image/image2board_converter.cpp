#include "image2board_converter.h"
#include "color.h"
#include <vector>

void Image2BoardConverter::convert() {

    if(inputImage.empty()){
        throw std::runtime_error("Input image is empty");
    }

    if(boardWidth <= 0 || boardHeight <= 0){
        throw std::runtime_error("Invalid board size " + std::to_string(boardWidth) + "x" + std::to_string(boardHeight));
    }

    cv::Mat img = inputImage.clone();
    cv::resize(img, img, cv::Size(boardWidth, boardHeight));
    cv::cvtColor(img, img, cv::COLOR_BGR2RGB);

    dotBoard = std::make_unique<DotBoard>(boardWidth, boardHeight);
    std::vector<uint8_t> rgb(3);
    for (int y = 0; y < boardHeight; ++y) {
        for (int x = 0; x < boardWidth; ++x) {
            cv::Vec3b color = img.at<cv::Vec3b>(y, x);
            for(int i=0; i<3; ++i){
                rgb[i] = color[i];
            }
            DotColor dotColor = rgb2NearestDotColor(rgb);
            dotBoard->board[y][x] = dotColor;
        }
    }
}