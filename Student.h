#pragma once
#include "Person.h"

// Студент: Person + успеваемость (динамический массив оценок)
class Student : public Person {
private:
    int* marks_;
    int count_;
public:
    Student();
    Student(const char* name, const int* marks, int count);
    Student(const Student& other);
    Student& operator=(const Student& other);
    ~Student() override;

    int getMarksCount() const;
    void setMarksCount(int count);
    int getMark(int index) const;
    void setMark(int index, int value);
    void insertMark(int index, int value);
    void removeMark(int index);
    double average() const;
    void print(std::ostream& out) const override;
};

std::ostream& operator<<(std::ostream& out, const Student& student);
std::istream& operator>>(std::istream& in, Student& student);
