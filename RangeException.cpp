#include "RangeException.h"
#include <iostream>

RangeException::RangeException() : AppException() {
    std::cout << "[Конструктор по умолчанию] RangeException\n";
}

RangeException::RangeException(const char* message) : AppException(message) {
    std::cout << "[Конструктор с параметрами] RangeException\n";
}

RangeException::RangeException(const RangeException& other) : AppException(other) {
    std::cout << "[Конструктор копирования] RangeException\n";
}

RangeException::~RangeException() {
    std::cout << "[Деструктор] RangeException\n";
}
