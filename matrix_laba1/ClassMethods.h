#pragma once
#ifndef CLASSMETHODS_H
#define CLASSMETHODS_H
class ClassMethods {
	struct cs {
		int width;
		int height;
	};
public:
	static cs getSize();
	static void gotoXY(int x, int y);
	static void setColor(int textCol, int backCol);
	static void hideCursor();
	static void clear();

};

#endif


