#include <codecvt>
#include <cwctype>
#include <clocale>
#include <iostream>
#include <locale>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

int myStrcmp(const char* first, const char* second) {
    while (*first != '\0' && *first == *second) {
        ++first;
        ++second;
    }

    return static_cast<unsigned char>(*first) -
           static_cast<unsigned char>(*second);
}

int compareStrings() {
    std::string first;
    std::string second;
    std::cout << "Введіть два рядки, кожен з нового рядка:\n";
    if (!std::getline(std::cin, first) || !std::getline(std::cin, second)) {
        return 1;
    }

    std::cout << "Результат порівняння: "
              << myStrcmp(first.c_str(), second.c_str()) << '\n';
    return 0;
}

int countSymbols() {
    std::string text;
    std::cout << "Введіть рядок:\n";
    if (!std::getline(std::cin, text)) {
        return 1;
    }

    std::u32string symbols;
    try {
        std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> converter;
        symbols = converter.from_bytes(text);
        if (converter.converted() != text.size()) {
            throw std::range_error("Incomplete UTF-8 sequence");
        }
    } catch (const std::range_error&) {
        std::cerr << "Введіть рядок у кодуванні UTF-8.\n";
        return 1;
    }

    std::size_t letters = 0;
    std::size_t digits = 0;
    std::size_t others = 0;
    for (char32_t symbol : symbols) {
        if (symbol >= U'0' && symbol <= U'9') {
            ++digits;
#ifdef _WIN32
        } else if (symbol <= 0xFFFF && std::iswalpha(static_cast<wint_t>(symbol))) {
#else
        } else if (std::iswalpha(static_cast<wint_t>(symbol))) {
#endif
            ++letters;
        } else {
            ++others;
        }
    }

    std::cout << "Літери: " << letters << '\n'
              << "Цифри: " << digits << '\n'
              << "Інші символи: " << others << '\n';
    return 0;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    std::setlocale(LC_CTYPE, ".UTF8");
#else
    std::setlocale(LC_CTYPE, "");
#endif

    std::cout << "1. Порівняння рядків\n"
              << "2. Підрахунок символів\n";

    std::string choice;
    if (!std::getline(std::cin, choice)) {
        return 1;
    }

    if (choice == "1") {
        return compareStrings();
    }
    if (choice == "2") {
        return countSymbols();
    }

    std::cerr << "Виберіть 1 або 2.\n";
    return 1;
}
