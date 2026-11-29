#include "output_shell.h"
#include <iostream>
#include <thread>
#include <chrono>

OutputShell::OutputShell(DotBoard *db) {
    dotBoard = db;
    shellHeight = dotBoard->height / 2;
}

OutputShell::~OutputShell() {
    dotBoard = nullptr;
}

void OutputShell::display() {
    if (dotBoard == nullptr) {
        return;
    }

    for(int y = 0; y < shellHeight; y++) {
        int y2 = y * 2; // 1行で上下2ピクセルを表現
        for(int x = 0; x < dotBoard->width; x++) {
            std::string topColor = getForegroundEscapeCode(dotBoard->board[y2][x]);
            std::string bottomColor = getBackgroundEscapeCode(dotBoard->board[y2 + 1][x]);
            std::string outColor = topColor + bottomColor + "▀" + getResetEscapeCode();
            std::cout << outColor;
        }
        std::cout << std::endl;
    }
}

void OutputShell::displayAnimation(int frameTimeMs) {
    if (dotBoard == nullptr || !dotBoard->isAnimated) {
        throw std::runtime_error("DotBoard is not animated or is null");
    }

    int xOffset = 0;
    while(true) {
        for (int y = 0; y < shellHeight; y++) {
            int y2 = y * 2; // 1行で上下2ピクセルを表現
            for (int x = 0; x < dotBoard->animationWidth; x++) {
                int x2 = (x + xOffset) % dotBoard->animationWidth;
                std::string topColor =
                    getForegroundEscapeCode(dotBoard->animationBoard[y2][x2]);
                std::string bottomColor = getBackgroundEscapeCode(
                    dotBoard->animationBoard[y2 + 1][x2]);
                std::string outColor =
                    topColor + bottomColor + "▀" + getResetEscapeCode();
                std::cout << outColor;
            }
            std::cout << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(frameTimeMs));
        xOffset = (xOffset + 1) % dotBoard->animationWidth;
        std::cout << "\033[" << shellHeight << "A"; // Move cursor up to overwrite previous frame
    }
}

