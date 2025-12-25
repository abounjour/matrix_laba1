#include "Line.h"
#include "Symbol.h"
#include "ClassMethods.h"
#include <Windows.h>
#include <iostream>
#include <thread>

Line::Line(int Linespd, int Linelen, bool epilepsyMode)
    : length(Linelen), speed(Linespd), epilepsyMode(epilepsyMode),
    currentX(rand() % (ClassMethods::getSize().width) + 1),
    currentY(ClassMethods::getSize().height)
{
    startX = currentX;
    startY = currentY;
}

bool Line::draw() {
    if (currentY > -2) {

        static bool toLeft = false; // cтатическа€ переменна€, кот запоминает направление между вызовами

        int drawX = startX + (toLeft ? -1 : 1);
        int drawY = currentY + 1;

        drawSymbol(drawX, drawY);

        if ((startY - currentY) > length)
            clearLine(currentY + length + 2);

        toLeft = !toLeft;
        currentY--;
    }
    else {
        if (length < 0)
            return false;

        clearLine(currentY + length + 2);
        length--;
    }

    return true;
}
// –исуем один символ в позиции (x, y)
void Line::drawSymbol(int x, int y) {
    const Symbol symbol(epilepsyMode);
    ClassMethods::setColor(symbol.getColor(), 0);
    ClassMethods::gotoXY(x, y);
    std::cout << symbol.getValue();
}

void Line::clearLine(int Y) {
    // ќчищаем только одну €чейку Ч там, где мог быть символ
    ClassMethods::gotoXY(startX - 1, Y);
    std::cout << " ";

    ClassMethods::gotoXY(startX + 1, Y);
    std::cout << " ";
}
