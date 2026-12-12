#include <iostream>
#include <string>

int parseEmail() {
    std::string email;
    if (!std::getline(std::cin, email)) {
        return 1;
    }

    const auto at = email.find('@');
    if (at == std::string::npos) {
        std::cerr << "Помилка: символ @ відсутній.\n";
        return 1;
    }

    std::cout << email.substr(0, at) << '\n'
              << email.substr(at + 1) << '\n';
    return 0;
}

int filterText() {
    std::string sentence;
    std::string forbidden;
    if (!std::getline(std::cin, sentence) ||
        !std::getline(std::cin, forbidden)) {
        return 1;
    }

    const std::string replacement = "****";
    if (!forbidden.empty()) {
        auto position = sentence.find(forbidden);
        while (position != std::string::npos) {
            sentence.replace(position, forbidden.size(), replacement);
            position = sentence.find(forbidden, position + replacement.size());
        }
    }

    sentence += " [Відредаговано]";
    std::cout << sentence << '\n';
    return 0;
}

int main() {
    std::cout << "1. Розбір електронної пошти\n"
              << "2. Текстовий фільтр\n";

    std::string choice;
    if (!std::getline(std::cin, choice)) {
        return 1;
    }

    if (choice == "1") {
        return parseEmail();
    }
    if (choice == "2") {
        return filterText();
    }

    std::cerr << "Виберіть 1 або 2.\n";
    return 1;
}
