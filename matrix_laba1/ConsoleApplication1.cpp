#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include "AppMan.h"

int main(int argc, char* argv[]) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    AppMan app;
    app.run(argc, argv);


    return 0;
}