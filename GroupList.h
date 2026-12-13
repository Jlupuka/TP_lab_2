#pragma once
#include "Group.h"

// Список групп, всегда упорядоченный по возрастанию номера
class GroupList {
private:
    char* title_;
    Group** groups_;
    int count_;

    void copyFrom(const GroupList& other);
    void clear();
    void sort();
public:
    GroupList();
    explicit GroupList(const char* title);
    GroupList(const GroupList& other);
    GroupList& operator=(const GroupList& other);
    ~GroupList();

    const char* getTitle() const;
    void setTitle(const char* title);
    int getCount() const;
    Group& operator[](int index);
    int find(int number) const;                 // индекс группы или -1
    void add(const Group& group);
    void remove(int index);
    void changeNumber(int index, int number);
    void printGoodStudents(std::ostream& out) const;
};

std::ostream& operator<<(std::ostream& out, GroupList& list);
