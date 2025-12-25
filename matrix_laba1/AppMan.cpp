#include "AppMan.h"       
#include "Line.h"          
#include "ClassMethods.h"  
#include <iostream>        
#include <Windows.h>      
#include <thread>        
#include <string>          

using namespace std;


AppMan::AppMan() :
    speed(10),
    length(10),
    epilepsyMode() { }


bool AppMan::checkParams(int lenospd, string param) {
    try { 
        if (param == "--help" || param == "/?") {
            displayHelp();
        }
        // Пробегаем по символам строки param
        for (char ch : param) {
            if (!isdigit(ch)) {
                throw "invalid";
            }
        }
        if (lenospd == 0) {
            speed = stoi(param);
            if (speed < 1 || speed > 30) {
                throw "invalid";
            }
        }
        else { 
            length = stoi(param);
            if (length < 1 || length > 30) {
                throw "invalid";
            }
        }
        return true;
    }
    catch (...) {
        return false;
    }
}


void AppMan::inputParams() {
    cout << "Введите значение скорости (1-30): ";
    string inp;
    cin >> inp;           //читаем ввод
    while (!checkParams(0, inp)) {   
        cout << "Введите верное значение скорости: ";
        cin >> inp;
    }

    cout << "Введите значение длины (1-30): ";
    cin >> inp;
    while (!checkParams(1, inp)) {
        cout << "Введите верное значение длины: ";
        cin >> inp;
    }

    string epilepsyInput;
    cout << "ВЫберите режим эпилепсии (Y/N): ";
    cin >> epilepsyInput;
    // пока пользователь не ввёл корректное значение — повторяем запрос
    while (epilepsyInput != "Y" && epilepsyInput != "y" &&
        epilepsyInput != "N" && epilepsyInput != "n") {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Введите верный режим эпилепсии (Y/N): ";
        cin >> epilepsyInput;
    }

    epilepsyMode = (epilepsyInput == "Y" || epilepsyInput == "y");
}


void AppMan::run(int argc, char* argv[]) {
    // если передан один аргумент и он равен --help или /? — выводим справку и выходим
    if (argc == 2 && (string(argv[1]) == "--help" || string(argv[1]) == "/?")) {
        displayHelp();
        exit(0);
    }
    // если аргументов нет, переходим в диалоговый режим ввода
    if (argc == 1) {
        inputParams();
        start();
        exit(1);
    }

    if (argc != 4) {
        cout << "Введенно количество параметров не равное 3, повторите попытку (--help для справки)\n";
    }


    try {
        speed = stoi(argv[1]);
        if (speed < 1 || speed > 30) {
            throw "wrong speed";
        }
    }
    catch (const exception&) {
        cout << "Неверно введено значение скорости. Необходимо число от 1 до 30\n";
        inputParams();
        start();
        exit(1);
    }

    try {
        length = stoi(argv[2]);
        if (length < 1 || length > 30) {
            throw "wrong speed";
        }
    }
    catch (const exception&) {
        cout << "Неверно введено значение длины. Необходимо число от 1 до 30\n";
        inputParams();
        start();
        exit(1);
    }

    // третий аргумент: режим эпилепсии — проверяем строки "Y"/"y" или "N"/"n"
    if (strcmp(argv[3], "Y") == 0 || strcmp(argv[3], "y") == 0) {
        epilepsyMode = true;
        start();
    }
    else if (strcmp(argv[3], "N") == 0 || strcmp(argv[3], "n") == 0) {
        epilepsyMode = false;
        start();
    }
    else {

        cout << "Неверно введено значение режима эпилепсии. Необходимо Y/y или N\n";
        inputParams();
        start();
        exit(1);
    }
}


void AppMan::displayHelp() const {
    cout << "Использование: lab1.exe [скорость] [длина] [режим эпилепсии (Y/N)]\n";
    cout << "Пример: lab1.exe 10 15 Y\n";
    cout << "--help или /? для вывода этой справки.\n";
}

//  Запуск основного процесса: очистка экрана, скрытие курсора, создание линий бесконечно
void AppMan::start() {
    ClassMethods::clear();
    ClassMethods::hideCursor();
    srand((time(nullptr)));     // инициализируем генератор случайных чисел текущим временем

    while (true) {
        Line line(speed, length, epilepsyMode);  // создаём одну линию со значениями

        while (line.draw()) {
            this_thread::sleep_for(chrono::milliseconds(1000 / speed));
        }

    }// когда линия закончилась, создаём новую
}
