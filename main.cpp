#include <iostream>
#include <limits>
#include <cstdlib>
#include "Sign.h"
#include "SignCollection.h"
#include "TextProcessor.h"

void clearCin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    std::system("chcp 65001 >nul");
    setlocale(LC_ALL, "Russian");

    SignCollection collection;
    int choice;

    do {
        std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n"
                  << "-- Часть 1: записи SIGN --\n"
                  << "1. Добавить запись (с упорядочиванием по дате рождения)\n"
                  << "2. Добавить запись на любую позицию\n"
                  << "3. Редактировать запись\n"
                  << "4. Удалить запись\n"
                  << "5. Вывести все записи\n"
                  << "6. Отсортировать по дате рождения\n"
                  << "7. Найти человека по фамилии\n"
                  << "-- Часть 2: файловые и строковые потоки --\n"
                  << "8. Создать текстовый файл\n"
                  << "9. Найти самое длинное слово в файле\n"
                  << "0. Выход\n"
                  << "Ваш выбор: ";

        if (!(std::cin >> choice)) {
            clearCin();
            std::cout << "Ошибка ввода: введите число\n";
            continue;
        }

        try {
            switch (choice) {
            case 1: {
                Sign s;
                std::cin >> s;
                collection.addSorted(s);
                std::cout << "Запись добавлена с сохранением порядка по дате\n";
                break;
            }
            case 2: {
                Sign s;
                std::cin >> s;
                int pos;
                std::cout << "Введите позицию (от 1 до " << collection.getSize() + 1 << "): ";
                std::cin >> pos;
                collection.addAtPosition(s, pos - 1);
                std::cout << "Запись добавлена на позицию " << pos << "\n";
                break;
            }
            case 3: {
                int idx;
                std::cout << "Введите номер записи (от 1 до " << collection.getSize() << "): ";
                std::cin >> idx;
                collection.editAt(idx - 1);
                std::cout << "Запись изменена\n";
                break;
            }
            case 4: {
                int idx;
                std::cout << "Введите номер записи для удаления: ";
                std::cin >> idx;
                collection.removeAt(idx - 1);
                std::cout << "Запись удалена\n";
                break;
            }
            case 5:
                collection.displayAll();
                break;
            case 6:
                collection.sortByDate();
                std::cout << "Записи отсортированы по дате рождения\n";
                break;
            case 7: {
                std::string surname;
                std::cout << "Введите фамилию для поиска: ";
                std::cin >> surname;
                collection.findBySurname(surname);
                break;
            }
            case 8: {
                std::string filename;
                std::cout << "Введите имя файла: ";
                std::cin >> filename;
                clearCin();
                std::cout << "Вводите текст строками (пустая строка - конец ввода):\n";
                std::string text, line;
                while (std::getline(std::cin, line) && !line.empty())
                    text += line + " ";
                TextProcessor::writeFile(filename, text);
                std::cout << "Файл " << filename << " создан\n";
                break;
            }
            case 9: {
                std::string filename;
                std::cout << "Введите имя файла: ";
                std::cin >> filename;
                std::string text = TextProcessor::readFile(filename);
                std::cout << "\n--- Исходный текст ---\n" << text << "\n--- Результат ---\n";
                TextProcessor::analyzeLongestWord(text);
                break;
            }
            case 0:
                std::cout << "Завершение работы...\n";
                break;
            default:
                std::cout << "Неверный пункт меню\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "Исключение: " << e.what() << "\n";
            clearCin();
        }
    } while (choice != 0);

    return 0;
}