#include "Student.h"
#include "Console.h"
#include "InputException.h"
#include "RangeException.h"
#include <cstring>
#include <iomanip>
#include <iostream>

static void checkMark(int value) {
    if (value < 2 || value > 5) throw RangeException("Оценка должна быть от 2 до 5");
}

static int* copyMarks(const int* source, int count) {
    int* result = new int[count > 0 ? count : 1];
    for (int i = 0; i < count; ++i) result[i] = source[i];
    return result;
}

Student::Student() : Person(), marks_(new int[1]), count_(0) {
    std::cout << "[Конструктор по умолчанию] Student: " << getName() << '\n';
}

Student::Student(const char* name, const int* marks, int count)
    : Person(name), marks_(copyMarks(marks, count)), count_(count) {
    std::cout << "[Конструктор с параметрами] Student: " << getName() << '\n';
}

Student::Student(const Student& other)
    : Person(other), marks_(copyMarks(other.marks_, other.count_)), count_(other.count_) {
    std::cout << "[Конструктор копирования] Student: " << getName() << '\n';
}

Student& Student::operator=(const Student& other) {
    if (this != &other) {
        Person::operator=(other);
        int* copy = copyMarks(other.marks_, other.count_);
        delete[] marks_;
        marks_ = copy;
        count_ = other.count_;
    }
    return *this;
}

Student::~Student() {
    std::cout << "[Деструктор] Student: " << getName() << '\n';
    delete[] marks_;
}

int Student::getMarksCount() const { return count_; }

// Новые элементы массива заполняются оценкой 2
void Student::setMarksCount(int count) {
    if (count < 0) throw RangeException("Количество оценок не может быть отрицательным");
    int* bigger = new int[count > 0 ? count : 1];
    for (int i = 0; i < count; ++i) bigger[i] = i < count_ ? marks_[i] : 2;
    delete[] marks_;
    marks_ = bigger;
    count_ = count;
}

int Student::getMark(int index) const {
    if (index < 0 || index >= count_) throw RangeException("Нет оценки с таким номером");
    return marks_[index];
}

void Student::setMark(int index, int value) {
    if (index < 0 || index >= count_) throw RangeException("Нет оценки с таким номером");
    checkMark(value);
    marks_[index] = value;
}

void Student::insertMark(int index, int value) {
    if (index < 0 || index > count_) throw RangeException("Недопустимая позиция оценки");
    checkMark(value);
    setMarksCount(count_ + 1);
    for (int i = count_ - 1; i > index; --i) marks_[i] = marks_[i - 1];
    marks_[index] = value;
}

void Student::removeMark(int index) {
    if (index < 0 || index >= count_) throw RangeException("Нет оценки с таким номером");
    for (int i = index; i < count_ - 1; ++i) marks_[i] = marks_[i + 1];
    --count_;
}

double Student::average() const {
    if (count_ == 0) return 0.0;
    int sum = 0;
    for (int i = 0; i < count_; ++i) sum += marks_[i];
    return static_cast<double>(sum) / count_;
}

void Student::print(std::ostream& out) const {
    Person::print(out);
    out << " | оценки:";
    for (int i = 0; i < count_; ++i) out << ' ' << marks_[i];
    out << " | средний балл: " << std::fixed << std::setprecision(2) << average();
}

std::ostream& operator<<(std::ostream& out, const Student& student) {
    student.print(out);
    return out;
}

// Читает фамилию и столько оценок, сколько задано в объекте.
// Объект изменяется только после успешного ввода всех данных.
std::istream& operator>>(std::istream& in, Student& student) {
    std::cout << "Фамилия и инициалы: ";
    char* name = readLine(in);
    int count = student.getMarksCount();
    int* marks = new int[count > 0 ? count : 1];
    try {
        if (std::strspn(name, " \t") == std::strlen(name))
            throw InputException("Фамилия не может быть пустой");
        for (int i = 0; i < count; ++i) {
            std::cout << "Оценка по предмету " << i + 1 << " (2..5): ";
            marks[i] = readInt(in, 2, 5);
        }
        student = Student(name, marks, count);
    } catch (...) {
        delete[] name;
        delete[] marks;
        throw;
    }
    delete[] name;
    delete[] marks;
    return in;
}
