#pragma once
#include "Snake.h"

class Input {
private:
    bool keyState[256];
    
public:
    Input();
    void update();
    Direction getDirection();
    bool isExitPressed();
    bool isPausePressed();
    bool isSavePressed();
    bool isLoadPressed();
    bool isStartPressed();
};