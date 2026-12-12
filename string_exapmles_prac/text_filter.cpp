#include <iostream>
#include <string>

int main() {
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
}
