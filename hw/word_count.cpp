#include <iostream>
#include <string>

int main() {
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
}
