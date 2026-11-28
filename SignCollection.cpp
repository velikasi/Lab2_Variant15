#include "SignCollection.h"

SignCollection::SignCollection() : size(0), capacity(2) {
    items = new Sign[capacity];
    std::cout << "[SignCollection] Конструктор по умолчанию вызван\n";
}

SignCollection::SignCollection(const SignCollection& other) : size(other.size), capacity(other.capacity) {
    items = new Sign[capacity];
    for (int i = 0; i < size; ++i) items[i] = other.items[i];
    std::cout << "[SignCollection] Конструктор копирования вызван\n";
}

SignCollection::~SignCollection() {
    delete[] items;
    std::cout << "[SignCollection] Деструктор вызван\n";
}

SignCollection& SignCollection::operator=(const SignCollection& other) {
    std::cout << "[SignCollection] Оператор присваивания вызван\n";
    if (this != &other) {
        delete[] items;
        size = other.size;
        capacity = other.capacity;
        items = new Sign[capacity];
        for (int i = 0; i < size; ++i) items[i] = other.items[i];
    }
    return *this;
}

void SignCollection::resize(int newCapacity) {
    Sign* newItems = new Sign[newCapacity];
    for (int i = 0; i < size; ++i) newItems[i] = items[i];
    delete[] items;
    items = newItems;
    capacity = newCapacity;
}

void SignCollection::addSorted(const Sign& s) {
    if (size == capacity) resize(capacity * 2);
    int pos = size;
    while (pos > 0 && s < items[pos - 1]) {
        items[pos] = items[pos - 1];
        pos--;
    }
    items[pos] = s;
    size++;
}

void SignCollection::addAtPosition(const Sign& s, int pos) {
    if (pos < 0 || pos > size)
        throw CollectionException("Ошибка: неверная позиция для вставки");
    if (size == capacity) resize(capacity * 2);
    for (int i = size; i > pos; --i) items[i] = items[i - 1];
    items[pos] = s;
    size++;
}

void SignCollection::removeAt(int index) {
    if (index < 0 || index >= size)
        throw CollectionException("Ошибка: индекс вне диапазона при удалении");
    for (int i = index; i < size - 1; ++i) items[i] = items[i + 1];
    size--;
}

void SignCollection::editAt(int index) {
    if (index < 0 || index >= size)
        throw CollectionException("Ошибка: индекс вне диапазона при редактировании");
    items[index].edit();
}

void SignCollection::sortByDate() {
    for (int i = 0; i < size - 1; ++i)
        for (int j = 0; j < size - i - 1; ++j)
            if (items[j + 1] < items[j]) {
                Sign temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
}

void SignCollection::displayAll() const {
    if (size == 0) {
        std::cout << "Коллекция пуста\n";
        return;
    }
    for (int i = 0; i < size; ++i) {
        std::cout << "--- Запись #" << i + 1 << " ---\n" << items[i] << "\n";
    }
}

void SignCollection::findBySurname(const std::string& surname) const {
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (items[i].getSurname() == surname) {
            std::cout << items[i] << "\n";
            found = true;
        }
    }
    if (!found)
        std::cout << "Человек с фамилией \"" << surname << "\" не найден\n";
}

Sign& SignCollection::operator[](int index) {
    if (index < 0 || index >= size)
        throw CollectionException("Ошибка: индекс вне диапазона");
    return items[index];
}