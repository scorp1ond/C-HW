#include <iostream>
#include <string>

int main() {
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
}
