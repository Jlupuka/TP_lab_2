#include "GroupList.h"
#include "Console.h"
#include "InputException.h"
#include "RangeException.h"
#include <iostream>

GroupList::GroupList() : title_(copyString("Список групп")), groups_(nullptr), count_(0) {
    std::cout << "[Конструктор по умолчанию] GroupList: " << title_ << '\n';
}

GroupList::GroupList(const char* title) : title_(copyString(title)), groups_(nullptr), count_(0) {
    std::cout << "[Конструктор с параметрами] GroupList: " << title_ << '\n';
}

GroupList::GroupList(const GroupList& other) : title_(nullptr), groups_(nullptr), count_(0) {
    copyFrom(other);
    std::cout << "[Конструктор копирования] GroupList: " << title_ << '\n';
}

GroupList& GroupList::operator=(const GroupList& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

GroupList::~GroupList() {
    std::cout << "[Деструктор] GroupList: " << title_ << '\n';
    clear();
}

void GroupList::copyFrom(const GroupList& other) {
    title_ = copyString(other.title_);
    count_ = other.count_;
    groups_ = new Group*[count_];
    for (int i = 0; i < count_; ++i) groups_[i] = new Group(*other.groups_[i]);
}

void GroupList::clear() {
    for (int i = 0; i < count_; ++i) delete groups_[i];
    delete[] groups_;
    delete[] title_;
    groups_ = nullptr;
    title_ = nullptr;
    count_ = 0;
}

// Сортировка вставками: переставляются только указатели
void GroupList::sort() {
    for (int i = 1; i < count_; ++i) {
        Group* current = groups_[i];
        int j = i - 1;
        while (j >= 0 && *current < *groups_[j]) {
            groups_[j + 1] = groups_[j];
            --j;
        }
        groups_[j + 1] = current;
    }
}

const char* GroupList::getTitle() const { return title_; }

void GroupList::setTitle(const char* title) {
    char* copy = copyString(title);
    delete[] title_;
    title_ = copy;
}

int GroupList::getCount() const { return count_; }

Group& GroupList::operator[](int index) {
    if (index < 0 || index >= count_) throw RangeException("Нет группы с таким индексом");
    return *groups_[index];
}

int GroupList::find(int number) const {
    for (int i = 0; i < count_; ++i)
        if (groups_[i]->getNumber() == number) return i;
    return -1;
}

void GroupList::add(const Group& group) {
    if (find(group.getNumber()) >= 0) throw InputException("Группа с таким номером уже существует");
    Group** bigger = new Group*[count_ + 1];
    for (int i = 0; i < count_; ++i) bigger[i] = groups_[i];
    bigger[count_] = new Group(group);
    delete[] groups_;
    groups_ = bigger;
    ++count_;
    sort();
}

void GroupList::remove(int index) {
    if (index < 0 || index >= count_) throw RangeException("Нет группы с таким индексом");
    delete groups_[index];
    for (int i = index; i < count_ - 1; ++i) groups_[i] = groups_[i + 1];
    --count_;
}

void GroupList::changeNumber(int index, int number) {
    int existing = find(number);
    if (existing >= 0 && existing != index) throw InputException("Группа с таким номером уже существует");
    (*this)[index].setNumber(number);
    sort();
}

void GroupList::printGoodStudents(std::ostream& out) const {
    bool found = false;
    for (int i = 0; i < count_; ++i) {
        const Group& group = *groups_[i];
        for (int j = 0; j < group.getStudentCount(); ++j) {
            if (group[j].average() > 4.0) {
                out << group[j].getName() << " — группа " << group.getNumber() << '\n';
                found = true;
            }
        }
    }
    if (!found) out << "Студентов со средним баллом больше 4.0 нет.\n";
}

std::ostream& operator<<(std::ostream& out, GroupList& list) {
    out << "=== " << list.getTitle() << " ===\n";
    if (list.getCount() == 0) out << "Групп нет.\n";
    for (int i = 0; i < list.getCount(); ++i) out << list[i];
    return out;
}
