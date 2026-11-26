#pragma once
#include <iostream>
#include <string>

class Sign {
private:
    std::string surname;    // Фамилия
    std::string firstName;  // Имя
    std::string zodiac;     // Знак зодиака
    int* birthDate;         // Динамический массив из 3 чисел: день, месяц, год

public:
    Sign();
    Sign(const std::string& surname, const std::string& firstName,
         const std::string& zodiac, int day, int month, int year);
    Sign(const Sign& other);
    ~Sign();

    Sign& operator=(const Sign& other);

    // Перегруженные операции вставки и извлечения
    friend std::ostream& operator<<(std::ostream& os, const Sign& s);
    friend std::istream& operator>>(std::istream& is, Sign& s);

    // Get и Set методы
    std::string getSurname() const { return surname; }
    std::string getFirstName() const { return firstName; }
    std::string getZodiac() const { return zodiac; }
    int getDay() const { return birthDate[0]; }
    int getMonth() const { return birthDate[1]; }
    int getYear() const { return birthDate[2]; }

    void setSurname(const std::string& s);
    void setFirstName(const std::string& s);
    void setZodiac(const std::string& z);
    void setDate(int day, int month, int year);

    // Сравнение по дате рождения (для сортировки)
    bool operator<(const Sign& other) const;

    // Редактирование записи
    void edit();
};