#include "Person.h"
#include "Console.h"
#include <iostream>

Person::Person() : name_(copyString("Без имени")) {
    std::cout << "[Конструктор по умолчанию] Person: " << name_ << '\n';
}

Person::Person(const char* name) : name_(copyString(name)) {
    std::cout << "[Конструктор с параметрами] Person: " << name_ << '\n';
}

Person::Person(const Person& other) : name_(copyString(other.name_)) {
    std::cout << "[Конструктор копирования] Person: " << name_ << '\n';
}

Person& Person::operator=(const Person& other) {
    if (this != &other) setName(other.name_);
    return *this;
}

Person::~Person() {
    std::cout << "[Деструктор] Person: " << name_ << '\n';
    delete[] name_;
}

const char* Person::getName() const { return name_; }

void Person::setName(const char* name) {
    char* copy = copyString(name);
    delete[] name_;
    name_ = copy;
}

void Person::print(std::ostream& out) const { out << name_; }
