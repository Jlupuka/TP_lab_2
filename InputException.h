#pragma once
#include "AppException.h"

class InputException : public AppException {
public:
    InputException();
    explicit InputException(const char* message);
    InputException(const InputException& other);
    ~InputException() override;
};
