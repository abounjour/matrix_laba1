#pragma once
#ifndef LINE_H
#define LINE_H


class Line {
private:
    int length;
    int speed;
    bool epilepsyMode;
    int currentX;
    int currentY;
    bool doub;
    bool doubs;
    int startX;
    int startY;

    void drawSymbol(int x, int y);
    void clearLine(int Y);

public:
    Line(int Linespd, int Linelen, bool epilepsyMode);
    bool draw();
};


#endif
