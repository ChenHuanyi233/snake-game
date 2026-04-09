#include "Input.h"
#include <conio.h>
#include <windows.h>
#include <cctype>

Input::Input() {
    memset(keyState, 0, sizeof(keyState));
}

void Input::update() {
    if (_kbhit()) {
        int key = _getch();
        
        // 处理方向键（双字节）
        if (key == 224) {
            key = _getch();
            switch(key) {
                case 72: key = 'w'; break;  // 上箭头
                case 80: key = 's'; break;  // 下箭头
                case 75: key = 'a'; break;  // 左箭头
                case 77: key = 'd'; break;  // 右箭头
            }
        }
        
        if (key >= 'a' && key <= 'z') {
            keyState[key] = true;
        } else if (key >= 'A' && key <= 'Z') {
            keyState[tolower(key)] = true;
        }
    }
}

Direction Input::getDirection() {
    if (keyState['a']) {
        keyState['a'] = false;
        return Direction::LEFT;
    }
    if (keyState['d']) {
        keyState['d'] = false;
        return Direction::RIGHT;
    }
    if (keyState['w']) {
        keyState['w'] = false;
        return Direction::UP;
    }
    if (keyState['s']) {
        keyState['s'] = false;
        return Direction::DOWN;
    }
    return Direction::STOP;
}

bool Input::isExitPressed() {
    if (keyState['x']) {
        keyState['x'] = false;
        return true;
    }
    return false;
}

bool Input::isPausePressed() {
    if (keyState['p']) {
        keyState['p'] = false;
        return true;
    }
    return false;
}

bool Input::isSavePressed() {
    if (keyState['o']) {
        keyState['o'] = false;
        return true;
    }
    return false;
}

bool Input::isLoadPressed() {
    if (keyState['l']) {
        keyState['l'] = false;
        return true;
    }
    return false;
}

bool Input::isStartPressed() {
    if (keyState['1']) {
        keyState['1'] = false;
        return true;
    }
    return false;
}