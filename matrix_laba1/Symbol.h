#pragma once
#ifndef SYMBOL_H
#define SYMBOL_H

class Symbol {
private:
    char value;
    int color;

public:
    Symbol(bool epilepsyMode);
    char getValue() const;
    int getColor() const;
    void setValue(char val);
    void setColor(int col);
};

#endif 