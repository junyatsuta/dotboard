#include "dotboard.h"
#include <iostream>

void DotBoard::setAnimationBoard(int animmationBoardWidth){

    if(animmationBoardWidth < width){
        throw std::runtime_error("Logical width must be at least the board width: " +
                                    std::to_string(width) + ":" +
                                    std::to_string(animmationBoardWidth));
    }

    isAnimated = true;
    animationBoard = std::vector<std::vector<DotColor>>(height, std::vector<DotColor>(animmationBoardWidth, DotColor::NONE));
    for(int y=0; y<height; y++){
        for(int x=0; x<width; x++){
            animationBoard[y][x] = board[y][x];
        }
        for(int x=width; x<animmationBoardWidth; x++){
            animationBoard[y][x] = backgroundColor;
        }
    }

    this->animationWidth = animmationBoardWidth;
}

void DotBoard::clearAnimationBoard(){
    isAnimated = false;
    animationWidth = 0;
    animationBoard.clear();
}