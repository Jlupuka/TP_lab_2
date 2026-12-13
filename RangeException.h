#pragma once
#include "AppException.h"

class RangeException : public AppException {
public:
    RangeException();
    explicit RangeException(const char* message);
    RangeException(const RangeException& other);
    ~RangeException() override;
};
