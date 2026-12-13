#pragma once
#include <iosfwd>

// Вспомогательные функции ввода-вывода и работы с C-строками
char* copyString(const char* source);
char* readLine(std::istream& in);                       // результат освобождает вызывающий
int readInt(std::istream& in, int minValue, int maxValue);
int askInt(const char* prompt, int minValue, int maxValue);
char* askText(const char* prompt);                      // непустая строка
