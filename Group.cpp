#include "Group.h"
#include "Console.h"
#include "RangeException.h"
#include <iomanip>
#include <iostream>

Group::Group() : number_(0), subjects_(nullptr), subjectCount_(0), students_(nullptr), studentCount_(0) {
    std::cout << "[Конструктор по умолчанию] Group " << number_ << '\n';
}

Group::Group(int number)
    : number_(number), subjects_(nullptr), subjectCount_(0), students_(nullptr), studentCount_(0) {
    std::cout << "[Конструктор с параметрами] Group " << number_ << '\n';
}

Group::Group(const Group& other)
    : number_(0), subjects_(nullptr), subjectCount_(0), students_(nullptr), studentCount_(0) {
    copyFrom(other);
    std::cout << "[Конструктор копирования] Group " << number_ << '\n';
}

Group& Group::operator=(const Group& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

Group::~Group() {
    std::cout << "[Деструктор] Group " << number_ << '\n';
    clear();
}

void Group::copyFrom(const Group& other) {
    number_ = other.number_;
    subjectCount_ = other.subjectCount_;
    subjects_ = new char*[subjectCount_];
    for (int i = 0; i < subjectCount_; ++i) subjects_[i] = copyString(other.subjects_[i]);
    studentCount_ = other.studentCount_;
    students_ = new Student*[studentCount_];
    for (int i = 0; i < studentCount_; ++i) students_[i] = new Student(*other.students_[i]);
}

void Group::clear() {
    for (int i = 0; i < subjectCount_; ++i) delete[] subjects_[i];
    for (int i = 0; i < studentCount_; ++i) delete students_[i];
    delete[] subjects_;
    delete[] students_;
    subjects_ = nullptr;
    students_ = nullptr;
    subjectCount_ = studentCount_ = 0;
}

int Group::getNumber() const { return number_; }
void Group::setNumber(int number) { number_ = number; }
int Group::getSubjectCount() const { return subjectCount_; }
int Group::getStudentCount() const { return studentCount_; }

const char* Group::getSubject(int index) const {
    if (index < 0 || index >= subjectCount_) throw RangeException("Нет предмета с таким номером");
    return subjects_[index];
}

void Group::setSubject(int index, const char* name) {
    if (index < 0 || index >= subjectCount_) throw RangeException("Нет предмета с таким номером");
    char* copy = copyString(name);
    delete[] subjects_[index];
    subjects_[index] = copy;
}

// marks[i] - оценка i-го студента по новому предмету
void Group::insertSubject(int index, const char* name, const int* marks) {
    if (index < 0 || index > subjectCount_) throw RangeException("Недопустимая позиция предмета");
    for (int i = 0; i < studentCount_; ++i)
        if (marks[i] < 2 || marks[i] > 5) throw RangeException("Оценка должна быть от 2 до 5");
    char** bigger = new char*[subjectCount_ + 1];
    for (int i = 0; i < index; ++i) bigger[i] = subjects_[i];
    bigger[index] = copyString(name);
    for (int i = index; i < subjectCount_; ++i) bigger[i + 1] = subjects_[i];
    delete[] subjects_;
    subjects_ = bigger;
    ++subjectCount_;
    for (int i = 0; i < studentCount_; ++i) students_[i]->insertMark(index, marks[i]);
}

void Group::removeSubject(int index) {
    if (index < 0 || index >= subjectCount_) throw RangeException("Нет предмета с таким номером");
    delete[] subjects_[index];
    for (int i = index; i < subjectCount_ - 1; ++i) subjects_[i] = subjects_[i + 1];
    --subjectCount_;
    for (int i = 0; i < studentCount_; ++i) students_[i]->removeMark(index);
}

Student& Group::operator[](int index) {
    if (index < 0 || index >= studentCount_) throw RangeException("Нет студента с таким номером");
    return *students_[index];
}

const Student& Group::operator[](int index) const {
    if (index < 0 || index >= studentCount_) throw RangeException("Нет студента с таким номером");
    return *students_[index];
}

void Group::insertStudent(int index, const Student& student) {
    if (index < 0 || index > studentCount_) throw RangeException("Недопустимая позиция студента");
    if (student.getMarksCount() != subjectCount_)
        throw RangeException("Число оценок не совпадает с числом предметов группы");
    Student* added = new Student(student);
    Student** bigger = new Student*[studentCount_ + 1];
    for (int i = 0; i < index; ++i) bigger[i] = students_[i];
    bigger[index] = added;
    for (int i = index; i < studentCount_; ++i) bigger[i + 1] = students_[i];
    delete[] students_;
    students_ = bigger;
    ++studentCount_;
}

void Group::removeStudent(int index) {
    if (index < 0 || index >= studentCount_) throw RangeException("Нет студента с таким номером");
    delete students_[index];
    for (int i = index; i < studentCount_ - 1; ++i) students_[i] = students_[i + 1];
    --studentCount_;
}

double Group::average() const {
    if (studentCount_ == 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < studentCount_; ++i) sum += students_[i]->average();
    return sum / studentCount_;
}

bool Group::operator<(const Group& other) const { return number_ < other.number_; }

std::ostream& operator<<(std::ostream& out, const Group& group) {
    out << "Группа " << group.getNumber() << " (средний балл " << std::fixed
        << std::setprecision(2) << group.average() << ")\n  Предметы:";
    for (int i = 0; i < group.getSubjectCount(); ++i)
        out << ' ' << i + 1 << ") " << group.getSubject(i) << ';';
    out << '\n';
    if (group.getStudentCount() == 0) out << "  студентов нет\n";
    for (int i = 0; i < group.getStudentCount(); ++i)
        out << "  " << i + 1 << ". " << group[i] << '\n';
    return out;
}
