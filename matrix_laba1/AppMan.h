#pragma once
#ifndef APPMANAGER_H
#define APPMANAGER_H

#include <iostream>

class AppMan {
private:
    int speed;
    int length;
    bool epilepsyMode;
    void start();
    void inputParams();
    bool checkParams(int lenospd, std::string param);

public:
    AppMan();
    void run(int argc, char* argv[]);
    void displayHelp() const;


};


#endif
