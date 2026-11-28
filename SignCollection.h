#pragma once
#include "Sign.h"
#include <exception>

class CollectionException : public std::exception {
    std::string message;
public:
    CollectionException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class SignCollection {
private:
    Sign* items;      // Динамический массив объектов Sign
    int size;
    int capacity;
    void resize(int newCapacity);

public:
    SignCollection();
    SignCollection(const SignCollection& other);
    ~SignCollection();
    SignCollection& operator=(const SignCollection& other);

    void addSorted(const Sign& s);               // добавление с сохранением порядка по дате
    void addAtPosition(const Sign& s, int pos);  // добавление на ЛЮБУЮ позицию
    void removeAt(int index);                    // удаление любого объекта
    void editAt(int index);                      // редактирование любой записи
    void sortByDate();                           // сортировка по дате рождения
    void displayAll() const;
    void findBySurname(const std::string& surname) const;

    int getSize() const { return size; }
    Sign& operator[](int index);                 // перегруженный оператор доступа
};