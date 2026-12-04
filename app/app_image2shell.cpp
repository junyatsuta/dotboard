#include "dotboard.h"
#include "output_shell.h"
#include "image2board_converter.h"
#include <opencv4/opencv2/opencv.hpp>
#include <iostream>
#include <memory>
#include <string>

int main(int argc, char *argv[]) {

    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input_image_path>" << std::endl;
        return 1;
    }

    setBackgroundColor(DotColor::WHITE);

    std::string input_image_path = argv[1];
    std::unique_ptr<Image2BoardConverter> converter =
        std::make_unique<Image2BoardConverter>();

    converter->setBoardSize(32, 32);
    cv::Mat inputImage = cv::imread(input_image_path);
    converter->setInputImage(inputImage);
    
    try {
        converter->convert();
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    DotBoard *board = converter->dotBoard.get();

    OutputShell outputShell(board);
    outputShell.display();
    board->setAnimationBoard(board->width + 20);
    outputShell.displayAnimation(100);

    return 0;
}