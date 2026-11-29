#pragma once

#include "color.h"
#include <vector>

class DotBoard{
    
public:

    DotBoard(int w, int h) : width(w), height(h), board(h, std::vector<DotColor>(w, DotColor::NONE)) {
        isAnimated = false;
        animationWidth = 0;
    }

    ~DotBoard(){
        width = 0;
        height = 0;
        isAnimated = false;
        animationWidth = 0;
        board.clear();
        animationBoard.clear();
    }

    int width;
    int height;
    bool isAnimated;
    int animationWidth;

    void setAnimationBoard(int animationWidth);
    void clearAnimationBoard();

    std::vector<std::vector<DotColor>> board;
    std::vector<std::vector<DotColor>> animationBoard;
};



