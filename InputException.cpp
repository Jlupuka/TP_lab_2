#include "InputException.h"
#include <iostream>

InputException::InputException() : AppException() {
    std::cout << "[Конструктор по умолчанию] InputException\n";
}

InputException::InputException(const char* message) : AppException(message) {
    std::cout << "[Конструктор с параметрами] InputException\n";
}

InputException::InputException(const InputException& other) : AppException(other) {
    std::cout << "[Конструктор копирования] InputException\n";
}

InputException::~InputException() {
    std::cout << "[Деструктор] InputException\n";
}
