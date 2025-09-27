#ifndef CS3113_H
#define CS3113_H
#define LOG(argument) std::cout << argument << '\n'

#include "raylib.h"
#include <stdio.h>

Color ColorFromHex(const char *hex);

enum AppStatus { TERMINATED, RUNNING };

#endif // CS3113_H