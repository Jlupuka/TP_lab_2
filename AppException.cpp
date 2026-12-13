#include "AppException.h"
#include "Console.h"
#include <iostream>

AppException::AppException() : message_(copyString("Неизвестная ошибка")) {
    std::cout << "[Конструктор по умолчанию] AppException\n";
}

AppException::AppException(const char* message) : message_(copyString(message)) {
    std::cout << "[Конструктор с параметрами] AppException\n";
}

AppException::AppException(const AppException& other)
    : std::exception(other), message_(copyString(other.message_)) {
    std::cout << "[Конструктор копирования] AppException\n";
}

AppException& AppException::operator=(const AppException& other) {
    if (this != &other) {
        setMessage(other.message_);
    }
    return *this;
}

AppException::~AppException() {
    std::cout << "[Деструктор] AppException\n";
    delete[] message_;
}

const char* AppException::getMessage() const { return message_; }

void AppException::setMessage(const char* message) {
    char* copy = copyString(message);
    delete[] message_;
    message_ = copy;
}

const char* AppException::what() const noexcept { return message_; }
