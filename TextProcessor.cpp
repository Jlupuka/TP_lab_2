#include "TextProcessor.h"
#include "Console.h"
#include "FileException.h"
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>

// Декодирует один символ UTF-8; возвращает его длину в байтах или 0 при ошибке
static int decode(const char* s, unsigned& code) {
    unsigned char c = static_cast<unsigned char>(s[0]);
    int length = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : (c >> 3) == 30 ? 4 : 0;
    if (length == 0) return 0;
    code = length == 1 ? c : c & (0x7F >> length);
    for (int i = 1; i < length; ++i) {
        unsigned char next = static_cast<unsigned char>(s[i]);
        if ((next & 0xC0) != 0x80) return 0;
        code = (code << 6) | (next & 0x3F);
    }
    return length;
}

// Латиница, кириллица, цифры
static bool isWordSymbol(unsigned code) {
    return (code >= '0' && code <= '9') || (code >= 'A' && code <= 'Z') || (code >= 'a' && code <= 'z')
        || (code >= 0x00C0 && code <= 0x024F && code != 0x00D7 && code != 0x00F7)
        || (code >= 0x0400 && code <= 0x04FF);
}

// Ищет следующее слово; дефис и апостроф внутри слова считаются его частью
static bool nextWord(const char* text, size_t& position, size_t& start, size_t& length) {
    unsigned code = 0;
    while (text[position] != '\0') {
        int size = decode(text + position, code);
        if (isWordSymbol(code)) break;
        position += size;
    }
    if (text[position] == '\0') return false;
    start = position;
    while (text[position] != '\0') {
        int size = decode(text + position, code);
        if (!isWordSymbol(code)) {
            unsigned after = 0;
            bool joiner = code == '-' || code == '\'' || code == 0x2019;
            if (!joiner || text[position + size] == '\0') break;
            decode(text + position + size, after);
            if (!isWordSymbol(after)) break;
        }
        position += size;
    }
    length = position - start;
    return true;
}

TextProcessor::TextProcessor() : text_(copyString("")) {
    std::cout << "[Конструктор по умолчанию] TextProcessor\n";
}

TextProcessor::TextProcessor(const char* text) : text_(copyString(text)) {
    std::cout << "[Конструктор с параметрами] TextProcessor\n";
}

TextProcessor::TextProcessor(const TextProcessor& other) : text_(copyString(other.text_)) {
    std::cout << "[Конструктор копирования] TextProcessor\n";
}

TextProcessor& TextProcessor::operator=(const TextProcessor& other) {
    if (this != &other) setText(other.text_);
    return *this;
}

TextProcessor::~TextProcessor() {
    std::cout << "[Деструктор] TextProcessor\n";
    delete[] text_;
}

const char* TextProcessor::getText() const { return text_; }

void TextProcessor::setText(const char* text) {
    char* copy = copyString(text);
    delete[] text_;
    text_ = copy;
}

// Файл читается файловым потоком в строковый поток
void TextProcessor::load(const char* fileName) {
    std::ifstream file(fileName, std::ios::binary);
    if (!file) throw FileException("Не удалось открыть файл");
    std::stringstream buffer;
    buffer << file.rdbuf();
    buffer.clear();
    buffer.seekg(0, std::ios::end);
    std::streamoff size = buffer.tellg();
    if (size <= 0) throw FileException("Файл пуст");
    buffer.seekg(0, std::ios::beg);
    char* data = new char[static_cast<size_t>(size) + 1];
    buffer.read(data, size);
    data[size] = '\0';

    unsigned code = 0;
    for (size_t i = 0; data[i] != '\0';) {
        int length = decode(data + i, code);
        if (length == 0) {
            delete[] data;
            throw FileException("Файл должен быть сохранён в кодировке UTF-8");
        }
        i += length;
    }
    bool bom = std::strncmp(data, "\xEF\xBB\xBF", 3) == 0;
    setText(bom ? data + 3 : data);
    delete[] data;
}

// Слова меняются попарно: 1<->2, 3<->4; знаки и пробелы остаются на местах
void TextProcessor::printSwapped(std::ostream& out) const {
    size_t position = 0, start = 0, length = 0;
    int count = 0;
    while (nextWord(text_, position, start, length)) ++count;
    if (count == 0) throw FileException("В тексте нет слов");

    size_t* starts = new size_t[count];
    size_t* lengths = new size_t[count];
    position = 0;
    for (int i = 0; i < count; ++i) nextWord(text_, position, starts[i], lengths[i]);

    std::stringstream result;
    size_t copied = 0;
    for (int i = 0; i < count; ++i) {
        int other = i % 2 == 0 ? i + 1 : i - 1;
        if (other >= count) other = i;                     // последнее слово без пары
        result.write(text_ + copied, starts[i] - copied);
        result.write(text_ + starts[other], lengths[other]);
        copied = starts[i] + lengths[i];
    }
    result << text_ + copied;
    out << result.rdbuf();
    delete[] starts;
    delete[] lengths;
}
