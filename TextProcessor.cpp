#include "TextProcessor.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

std::string TextProcessor::readFile(const std::string& filename) {
    std::ifstream fin(filename);
    if (!fin.is_open())
        throw std::runtime_error("Ошибка: не удалось открыть файл для чтения: " + filename);
    std::string text, line;
    while (std::getline(fin, line)) text += line + " ";
    fin.close();
    return text;
}

void TextProcessor::writeFile(const std::string& filename, const std::string& content) {
    std::ofstream fout(filename);
    if (!fout.is_open())
        throw std::runtime_error("Ошибка: не удалось открыть файл для записи: " + filename);
    fout << content;
    fout.close();
}

std::string TextProcessor::cleanWord(const std::string& token) {
    const std::string punctuation = ".,!?;:()\"'«»-—";
    int start = 0, end = (int)token.size() - 1;
    while (start <= end && punctuation.find(token[start]) != std::string::npos) start++;
    while (end >= start && punctuation.find(token[end]) != std::string::npos) end--;
    return token.substr(start, end - start + 1);
}

void TextProcessor::analyzeLongestWord(const std::string& text) {
    // Проход 1: ищем самое длинное слово (строковый поток)
    std::string longest;
    std::istringstream stream1(text);
    std::string token;
    while (stream1 >> token) {
        std::string word = cleanWord(token);
        if (word.length() > longest.length()) longest = word;
    }

    if (longest.empty()) {
        std::cout << "В тексте нет слов\n";
        return;
    }

    // Проход 2: считаем, сколько раз оно встретилось
    int count = 0;
    std::istringstream stream2(text);
    while (stream2 >> token) {
        if (cleanWord(token) == longest) count++;
    }

    std::cout << "Самое длинное слово: \"" << longest << "\"\n";
    std::cout << "Количество повторений в тексте: " << count << "\n";
}