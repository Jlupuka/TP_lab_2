#pragma once
#include "AppException.h"

class FileException : public AppException {
public:
    FileException();
    explicit FileException(const char* message);
    FileException(const FileException& other);
    ~FileException() override;
};
