#include "Console.h"
#include "GroupList.h"
#include "InputException.h"
#include "RangeException.h"
#include "TextProcessor.h"
#include <climits>
#include <new>
#include <cstring>
#include <fstream>
#include <iostream>

static void showMenu() {
    std::cout << "\n========== МЕНЮ ==========\n"
              << " 1. Показать все группы\n"
              << " 2. Добавить группу\n"
              << " 3. Редактировать группу\n"
              << " 4. Удалить группу\n"
              << " 5. Копировать группу\n"
              << " 6. Добавить студента на позицию\n"
              << " 7. Редактировать студента\n"
              << " 8. Удалить студента\n"
              << " 9. Копировать студента\n"
              << "10. Студенты со средним баллом > 4.0\n"
              << "11. Задание 2: поменять местами соседние слова\n"
              << " 0. Выход\n";
}

static int selectGroup(GroupList& list) {
    if (list.getCount() == 0) throw RangeException("Сначала добавьте группу");
    std::cout << "Группы:";
    for (int i = 0; i < list.getCount(); ++i) std::cout << ' ' << list[i].getNumber();
    std::cout << '\n';
    int index = list.find(askInt("Номер группы", 1, INT_MAX));
    if (index < 0) throw RangeException("Группы с таким номером нет");
    return index;
}

static int selectStudent(const Group& group) {
    if (group.getStudentCount() == 0) throw RangeException("В группе нет студентов");
    std::cout << group;
    return askInt("Порядковый номер студента", 1, group.getStudentCount()) - 1;
}

static int selectSubject(const Group& group) {
    if (group.getSubjectCount() == 0) throw RangeException("В группе нет предметов");
    std::cout << group;
    return askInt("Номер предмета", 1, group.getSubjectCount()) - 1;
}

static void addGroup(GroupList& list) {
    Group group(askInt("Номер новой группы", 1, INT_MAX));
    if (list.find(group.getNumber()) >= 0) throw InputException("Группа с таким номером уже существует");
    int count = askInt("Количество предметов", 1, 20);
    for (int i = 0; i < count; ++i) {
        std::cout << "Предмет " << i + 1 << ". ";
        char* name = askText("Название");
        group.insertSubject(i, name, nullptr);   // студентов ещё нет
        delete[] name;
    }
    list.add(group);
    std::cout << "Группа добавлена.\n";
}

static void addSubject(Group& group) {
    int index = askInt("Позиция предмета", 1, group.getSubjectCount() + 1) - 1;
    char* name = askText("Название предмета");
    int count = group.getStudentCount();
    int* marks = new int[count > 0 ? count : 1];
    try {
        for (int i = 0; i < count; ++i) {
            std::cout << group[i].getName() << ". ";
            marks[i] = askInt("Оценка", 2, 5);
        }
        group.insertSubject(index, name, marks);
    } catch (...) {
        delete[] name;
        delete[] marks;
        throw;
    }
    delete[] name;
    delete[] marks;
}

static void editGroup(GroupList& list) {
    int index = selectGroup(list);
    std::cout << "1 - номер группы, 2 - название предмета, 3 - добавить предмет, 4 - удалить предмет\n";
    int action = askInt("Действие", 1, 4);
    Group& group = list[index];
    if (action == 1) {
        list.changeNumber(index, askInt("Новый номер", 1, INT_MAX));
    } else if (action == 2) {
        int subject = selectSubject(group);
        char* name = askText("Новое название");
        group.setSubject(subject, name);
        delete[] name;
    } else if (action == 3) {
        addSubject(group);
    } else {
        group.removeSubject(selectSubject(group));
    }
    std::cout << "Изменения сохранены.\n";
}

static void addStudent(GroupList& list) {
    Group& group = list[selectGroup(list)];
    int position = askInt("Позиция в группе", 1, group.getStudentCount() + 1) - 1;
    Student student;
    student.setMarksCount(group.getSubjectCount());
    std::cout << group;
    std::cin >> student;
    group.insertStudent(position, student);
    std::cout << "Студент добавлен.\n";
}

static void editStudent(GroupList& list) {
    Group& group = list[selectGroup(list)];
    Student& student = group[selectStudent(group)];
    std::cout << "1 - фамилия, 2 - одна оценка, 3 - все данные\n";
    int action = askInt("Действие", 1, 3);
    if (action == 1) {
        char* name = askText("Фамилия и инициалы");
        student.setName(name);
        delete[] name;
    } else if (action == 2) {
        int subject = selectSubject(group);
        student.setMark(subject, askInt("Новая оценка", 2, 5));
    } else {
        std::cin >> student;
    }
    std::cout << "Изменения сохранены.\n";
}

static void processText() {
    char* inputName = askText("Имя входного файла");
    TextProcessor processor;
    try {
        processor.load(inputName);
    } catch (...) {
        delete[] inputName;
        throw;
    }
    delete[] inputName;
    std::cout << "\n--- Исходный текст ---\n" << processor.getText()
              << "\n--- Результат ---\n";
    processor.printSwapped(std::cout);
    std::cout << "\n--------------------\nИмя файла для сохранения (Enter - не сохранять): ";
    char* outputName = readLine(std::cin);
    if (std::strlen(outputName) > 0) {
        std::ofstream file(outputName, std::ios::binary);
        delete[] outputName;
        if (!file) throw InputException("Не удалось создать файл");
        processor.printSwapped(file);
        std::cout << "Результат сохранён.\n";
    } else {
        delete[] outputName;
    }
}

int main() {
    GroupList list("Студенческие группы");
    while (true) {
        try {
            showMenu();
            int choice = askInt("Выберите пункт", 0, 11);
            if (choice == 0) break;
            switch (choice) {
            case 1: std::cout << list; break;
            case 2: addGroup(list); break;
            case 3: editGroup(list); break;
            case 4: list.remove(selectGroup(list)); std::cout << "Группа удалена.\n"; break;
            case 5: {
                Group copy(list[selectGroup(list)]);
                copy.setNumber(askInt("Номер копии", 1, INT_MAX));
                list.add(copy);
                break;
            }
            case 6: addStudent(list); break;
            case 7: editStudent(list); break;
            case 8: {
                Group& group = list[selectGroup(list)];
                group.removeStudent(selectStudent(group));
                std::cout << "Студент удалён.\n";
                break;
            }
            case 9: {
                Group& group = list[selectGroup(list)];
                Student copy(group[selectStudent(group)]);
                group.insertStudent(askInt("Позиция копии", 1, group.getStudentCount() + 1) - 1, copy);
                break;
            }
            case 10: list.printGoodStudents(std::cout); break;
            case 11: processText(); break;
            }
        } catch (const AppException& error) {
            std::cout << "ОШИБКА: " << error.what() << '\n';
            if (std::cin.eof()) break;
        } catch (const std::bad_alloc&) {
            std::cout << "ОШИБКА: не хватает памяти\n";
        }
    }
    return 0;
}
