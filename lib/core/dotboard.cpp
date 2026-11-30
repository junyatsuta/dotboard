#include "dotboard.h"
#include <iostream>

void DotBoard::setAnimationBoard(int animationBoardWidth){

    if(animationBoardWidth < width){
        throw std::runtime_error("Logical width must be at least the board width: " +
                                    std::to_string(width) + ":" +
                                    std::to_string(animationBoardWidth));
    }

    isAnimated = true;
    animationBoard = std::vector<std::vector<DotColor>>(height, std::vector<DotColor>(animationBoardWidth, DotColor::NONE));
    for(int y=0; y<height; y++){
        for(int x=0; x<width; x++){
            animationBoard[y][x] = board[y][x];
        }
        for(int x=width; x<animationBoardWidth; x++){
            animationBoard[y][x] = backgroundColor;
        }
    }

    this->animationWidth = animationBoardWidth;
}

void DotBoard::clearAnimationBoard(){
    isAnimated = false;
    animationWidth = 0;
    animationBoard.clear();
}