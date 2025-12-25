#include "ClassMethods.h"
#include <Windows.h>
ClassMethods::cs ClassMethods::getSize() {
    cs tmp{};
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleScreenBufferInfo(hStdOut, &csbi);
    tmp.width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    tmp.height = csbi.srWindow.Bottom - csbi.srWindow.Top - 1;
    return tmp;
}

void ClassMethods::setColor(int textCol, int backCol) {
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hStdOut,
        (WORD)((backCol << 4) | textCol));
}

void ClassMethods::gotoXY(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(hStdOut, coord);
}

void ClassMethods::hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void ClassMethods::clear() {
    system("cls");
}
