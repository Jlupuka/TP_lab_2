#pragma once
#include <iosfwd>

// Задание 2: перестановка соседних слов текста (UTF-8)
class TextProcessor {
private:
    char* text_;
public:
    TextProcessor();
    explicit TextProcessor(const char* text);
    TextProcessor(const TextProcessor& other);
    TextProcessor& operator=(const TextProcessor& other);
    ~TextProcessor();

    const char* getText() const;
    void setText(const char* text);
    void load(const char* fileName);
    void printSwapped(std::ostream& out) const;
};
