#include "Symbol.h"
#include <cstdlib>

Symbol::Symbol(bool epilepsyMode) {
    setValue(((rand() % 26) + 'A'));

    if (epilepsyMode)
        setColor((rand() % 15) + 1);   // √≈Ќ≈–»–”≈ћ 1Е15 (исключаем 0 Ч black)
    else
        setColor(2); // зелЄный
}

char Symbol::getValue() const {
    return value;
}

int Symbol::getColor() const {
    return color;
}

void Symbol::setValue(char val) {
    value = val;
}

void Symbol::setColor(int col) {
    color = col;
}
