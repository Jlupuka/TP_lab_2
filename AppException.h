#pragma once
#include <exception>

// Базовый класс всех исключений программы
class AppException : public std::exception {
private:
    char* message_;
public:
    AppException();
    explicit AppException(const char* message);
    AppException(const AppException& other);
    AppException& operator=(const AppException& other);
    ~AppException() override;

    const char* getMessage() const;
    void setMessage(const char* message);
    const char* what() const noexcept override;
};
