#include <iostream>
#include <string>

int main() {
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
}
