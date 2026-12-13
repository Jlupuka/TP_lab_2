#include "Console.h"
#include "InputException.h"
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>

// Увеличивающийся динамический буфер
static void append(char*& buffer, size_t& length, size_t& capacity, char c) {
    if (length + 1 >= capacity) {
        char* bigger = new char[capacity * 2];
        std::memcpy(bigger, buffer, length);
        delete[] buffer;
        buffer = bigger;
        capacity *= 2;
    }
    buffer[length++] = c;
}

char* copyString(const char* source) {
    if (source == nullptr) source = "";
    char* result = new char[std::strlen(source) + 1];
    std::strcpy(result, source);
    return result;
}

char* readLine(std::istream& in) {
    size_t length = 0, capacity = 64;
    char* buffer = new char[capacity];
    int c = in.get();
    if (c == EOF) {
        delete[] buffer;
        throw InputException("Ввод завершён");
    }
    while (c != EOF && c != '\n') {
        if (c != '\r') append(buffer, length, capacity, static_cast<char>(c));
        c = in.get();
    }
    buffer[length] = '\0';
    return buffer;
}

int readInt(std::istream& in, int minValue, int maxValue) {
    char* line = readLine(in);
    char* end = nullptr;
    errno = 0;
    long value = std::strtol(line, &end, 10);
    bool ok = end != line && *end == '\0' && errno == 0 && value >= minValue && value <= maxValue;
    delete[] line;
    if (!ok) throw InputException("Ожидалось целое число из допустимого диапазона");
    return static_cast<int>(value);
}

int askInt(const char* prompt, int minValue, int maxValue) {
    std::cout << prompt << " (" << minValue << ".." << maxValue << "): ";
    return readInt(std::cin, minValue, maxValue);
}

char* askText(const char* prompt) {
    std::cout << prompt << ": ";
    char* line = readLine(std::cin);
    if (std::strspn(line, " \t") == std::strlen(line)) {
        delete[] line;
        throw InputException("Строка не должна быть пустой");
    }
    return line;
}
