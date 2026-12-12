#include <iostream>
#include <string>

int parseFilePath() {
    std::string path;
    if (!std::getline(std::cin, path)) {
        return 1;
    }

    const auto slash = path.rfind('\\');
    const std::string filename = path.substr(
        slash == std::string::npos ? 0 : slash + 1);

    const auto dot = filename.rfind('.');
    const std::string name = filename.substr(0, dot);
    const std::string extension =
        dot == std::string::npos ? "" : filename.substr(dot + 1);

    std::cout << name << '\n' << extension << '\n';
    return 0;
}

int countOccurrences() {
    std::string text;
    std::string word;
    if (!std::getline(std::cin, text) || !std::getline(std::cin, word)) {
        return 1;
    }

    std::string::size_type count = 0;
    if (!word.empty()) {
        auto position = text.find(word, 0);
        while (position != std::string::npos) {
            ++count;
            position = text.find(word, position + word.size());
        }
    }

    std::cout << count << '\n';
    return 0;
}

int main() {
    std::cout << "1. Розбір шляху до файлу\n"
              << "2. Підрахунок входжень\n";

    std::string choice;
    if (!std::getline(std::cin, choice)) {
        return 1;
    }

    if (choice == "1") {
        return parseFilePath();
    }
    if (choice == "2") {
        return countOccurrences();
    }

    std::cerr << "Виберіть 1 або 2.\n";
    return 1;
}
