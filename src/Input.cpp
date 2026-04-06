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
        if (key >= 'a' && key <= 'z') {
            keyState[key] = true;
        } else if (key >= 'A' && key <= 'Z') {
            keyState[tolower(key)] = true;
        }
    }
}

Direction Input::getDirection() {
    if (keyState['a'] || keyState['A']) {
        keyState['a'] = false;
        return Direction::LEFT;
    }
    if (keyState['d'] || keyState['D']) {
        keyState['d'] = false;
        return Direction::RIGHT;
    }
    if (keyState['w'] || keyState['W']) {
        keyState['w'] = false;
        return Direction::UP;
    }
    if (keyState['s'] || keyState['S']) {
        keyState['s'] = false;
        return Direction::DOWN;
    }
    return Direction::STOP;
}

bool Input::isExitPressed() {
    if (keyState['x'] || keyState['X']) {
        keyState['x'] = false;
        return true;
    }
    return false;
}

bool Input::isPausePressed() {
    if (keyState['p'] || keyState['P']) {
        keyState['p'] = false;
        return true;
    }
    return false;
}

bool Input::isSavePressed() {
    if (keyState['o'] || keyState['O']) {
        keyState['o'] = false;
        return true;
    }
    return false;
}

bool Input::isLoadPressed() {
    if (keyState['l'] || keyState['L']) {
        keyState['l'] = false;
        return true;
    }
    return false;
}