#include "Sign.h"
#include <stdexcept>

Sign::Sign() : birthDate(new int[3]) {
    surname = "Неизвестно";
    firstName = "Неизвестно";
    zodiac = "Неизвестно";
    birthDate[0] = 1; birthDate[1] = 1; birthDate[2] = 2000;
    std::cout << "[Sign] Конструктор по умолчанию вызван\n";
}

Sign::Sign(const std::string& surname, const std::string& firstName,
           const std::string& zodiac, int day, int month, int year)
    : surname(surname), firstName(firstName), zodiac(zodiac), birthDate(new int[3]) {
    setDate(day, month, year);
    std::cout << "[Sign] Конструктор с параметрами вызван для: " << surname << " " << firstName << "\n";
}

Sign::Sign(const Sign& other)
    : surname(other.surname), firstName(other.firstName), zodiac(other.zodiac), birthDate(new int[3]) {
    for (int i = 0; i < 3; ++i) birthDate[i] = other.birthDate[i];
    std::cout << "[Sign] Конструктор копирования вызван для: " << surname << "\n";
}

Sign::~Sign() {
    std::cout << "[Sign] Деструктор вызван для: " << surname << " " << firstName << "\n";
    delete[] birthDate;
}

Sign& Sign::operator=(const Sign& other) {
    std::cout << "[Sign] Оператор присваивания вызван для: " << other.surname << "\n";
    if (this != &other) {
        surname = other.surname;
        firstName = other.firstName;
        zodiac = other.zodiac;
        for (int i = 0; i < 3; ++i) birthDate[i] = other.birthDate[i];
    }
    return *this;
}

void Sign::setSurname(const std::string& s) {
    if (s.empty()) throw std::invalid_argument("Фамилия не может быть пустой");
    surname = s;
}

void Sign::setFirstName(const std::string& s) {
    if (s.empty()) throw std::invalid_argument("Имя не может быть пустым");
    firstName = s;
}

void Sign::setZodiac(const std::string& z) {
    if (z.empty()) throw std::invalid_argument("Знак зодиака не может быть пустым");
    zodiac = z;
}

void Sign::setDate(int day, int month, int year) {
    if (day < 1 || day > 31) throw std::invalid_argument("Некорректный день: должно быть 1..31");
    if (month < 1 || month > 12) throw std::invalid_argument("Некорректный месяц: должно быть 1..12");
    if (year < 1900 || year > 2100) throw std::invalid_argument("Некорректный год: должно быть 1900..2100");
    birthDate[0] = day; birthDate[1] = month; birthDate[2] = year;
}

bool Sign::operator<(const Sign& other) const {
    if (birthDate[2] != other.birthDate[2]) return birthDate[2] < other.birthDate[2];
    if (birthDate[1] != other.birthDate[1]) return birthDate[1] < other.birthDate[1];
    return birthDate[0] < other.birthDate[0];
}

void Sign::edit() {
    std::cout << "Введите новые данные записи:\n";
    std::cin >> *this;   // используем перегруженный оператор извлечения
}

std::ostream& operator<<(std::ostream& os, const Sign& s) {
    os << "Фамилия и имя: " << s.surname << " " << s.firstName << "\n"
       << "Знак зодиака: " << s.zodiac << "\n"
       << "День рождения: " << s.birthDate[0] << "." << s.birthDate[1] << "." << s.birthDate[2] << "\n";
    return os;
}

std::istream& operator>>(std::istream& is, Sign& s) {
    std::string surname, firstName, zodiac;
    int d, m, y;
    std::cout << "Введите фамилию: "; is >> surname;
    std::cout << "Введите имя: "; is >> firstName;
    std::cout << "Введите знак зодиака: "; is >> zodiac;
    std::cout << "Введите день рождения (день месяц год): "; is >> d >> m >> y;
    s.setDate(d, m, y);          // может выбросить исключение
    s.surname = surname;
    s.firstName = firstName;
    s.zodiac = zodiac;
    return is;
}