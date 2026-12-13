#pragma once
#include "Student.h"

// Группа: композиция объектов Student и список предметов
class Group {
private:
    int number_;
    char** subjects_;
    int subjectCount_;
    Student** students_;
    int studentCount_;

    void copyFrom(const Group& other);
    void clear();
public:
    Group();
    explicit Group(int number);
    Group(const Group& other);
    Group& operator=(const Group& other);
    ~Group();

    int getNumber() const;
    void setNumber(int number);
    int getSubjectCount() const;
    const char* getSubject(int index) const;
    void setSubject(int index, const char* name);
    void insertSubject(int index, const char* name, const int* marks);
    void removeSubject(int index);

    int getStudentCount() const;
    Student& operator[](int index);
    const Student& operator[](int index) const;
    void insertStudent(int index, const Student& student);
    void removeStudent(int index);
    double average() const;
    bool operator<(const Group& other) const;
};

std::ostream& operator<<(std::ostream& out, const Group& group);
