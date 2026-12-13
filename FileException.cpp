#include "FileException.h"
#include <iostream>

FileException::FileException() : AppException() {
    std::cout << "[Конструктор по умолчанию] FileException\n";
}

FileException::FileException(const char* message) : AppException(message) {
    std::cout << "[Конструктор с параметрами] FileException\n";
}

FileException::FileException(const FileException& other) : AppException(other) {
    std::cout << "[Конструктор копирования] FileException\n";
}

FileException::~FileException() {
    std::cout << "[Деструктор] FileException\n";
}
