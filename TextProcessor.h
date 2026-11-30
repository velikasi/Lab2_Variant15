#pragma once
#include <string>

class TextProcessor {
public:
    // Файловые потоки: чтение и запись файла
    static std::string readFile(const std::string& filename);
    static void writeFile(const std::string& filename, const std::string& content);

    // Строковые потоки: поиск самого длинного слова и подсчёт повторений
    static void analyzeLongestWord(const std::string& text);

private:
    static std::string cleanWord(const std::string& token);
};