#include "dotboard.h"
#include "text2board_converter.h"
#include <cassert>
#include <iostream>

int main() {
    std::string inputText = "test";
    std::unique_ptr<Text2BoardConverter> converter =
        std::make_unique<Text2BoardConverter>();
    setBackgroundColor(DotColor::MAGENTA);
    converter->setInputText(inputText);
    converter->setHeight(16);
    converter->setDefaultForegroundColor(DotColor::CYAN);
    converter->convert();

    DotBoard *board = converter->dotBoard.get();

    bool caught = false;
    try{
        board->setAnimationBoard(board->width - 1);
    } catch (...) {
        caught = true;
    }
    assert(caught);
    caught = false;
    assert(board->isAnimated == false);
    assert(board->animationBoard.empty() == true);
    assert(board->animationWidth == 0);
    board->clearAnimationBoard();

    assert(board->isAnimated == false);
    assert(board->animationBoard.empty() == true);
    assert(board->animationWidth == 0);

    board->setAnimationBoard(board->width);
    assert(board->isAnimated == true);
    assert(board->animationBoard.empty() == false);
    assert(board->animationWidth == board->width);
    for(int y=0; y<board->height; y++){
        for(int x=0; x<board->width; x++){
            if (board->animationBoard[y][x] == DotColor::CYAN){
                caught = true;
            }
        }
    }
    assert(caught);
    caught = false;

    board->setAnimationBoard(board->width+1);
    assert(board->isAnimated == true);
    assert(board->animationBoard.empty() == false);
    assert(board->animationWidth == board->width + 1);
    assert(
        board->animationBoard[0][board->width] == DotColor::MAGENTA);
    assert(board->animationBoard[board->height-1][board->width] == DotColor::MAGENTA);

    std::cout << "test_dotboardSetAnimationBoard passed!" << std::endl;
    return 0;
}