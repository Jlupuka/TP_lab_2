#pragma once
#include <iosfwd>

// Базовый класс: человек (фамилия и инициалы)
class Person {
private:
    char* name_;
public:
    Person();
    explicit Person(const char* name);
    Person(const Person& other);
    Person& operator=(const Person& other);
    virtual ~Person();

    const char* getName() const;
    void setName(const char* name);
    virtual void print(std::ostream& out) const;
};
