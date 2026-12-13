#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <new>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using Row = std::vector<long long>;
using Matrix = std::vector<Row>;

bool readSize(const char* prompt, int& size) {
    std::cout << prompt;
    if (!(std::cin >> size) || size <= 0) {
        std::cerr << "Введіть додатне ціле число.\n";
        return false;
    }
    return true;
}

Matrix randomMatrix(int rows, int columns) {
    Matrix matrix(rows, Row(columns));
    for (Row& row : matrix) {
        for (long long& value : row) {
            value = std::rand() % 10;
        }
    }
    return matrix;
}

void printMatrix(const char* label, const Matrix& matrix) {
    std::cout << label << '\n';
    if (matrix.empty()) {
        std::cout << "Матриця порожня.\n";
    }

    for (const Row& row : matrix) {
        for (std::size_t column = 0; column < row.size(); ++column) {
            if (column > 0) {
                std::cout << ' ';
            }
            std::cout << row[column];
        }
        std::cout << '\n';
    }
}

void insertRow(Matrix& matrix, const Row& row, int position) {
    matrix.insert(matrix.begin() + (position - 1), row);
}

void appendRow(Matrix& matrix, const Row& row) {
    matrix.push_back(row);
}

void prependRow(Matrix& matrix, const Row& row) {
    insertRow(matrix, row, 1);
}

int addRow(int choice, int rows, int columns) {
    Matrix matrix = randomMatrix(rows, columns);
    printMatrix("Початкова матриця:", matrix);

    int position = 1;
    if (choice == 3) {
        std::cout << "Введіть позицію від 1 до " << rows + 1LL << ": ";
        if (!(std::cin >> position) || position < 1 || position - 1 > rows) {
            std::cerr << "Некоректна позиція.\n";
            return 1;
        }
    }

    Row row(columns);
    std::cout << "Введіть " << columns << " елементів нового рядка:\n";
    for (long long& value : row) {
        if (!(std::cin >> value)) {
            std::cerr << "Введіть ціле число.\n";
            return 1;
        }
    }

    if (choice == 1) {
        appendRow(matrix, row);
    } else if (choice == 2) {
        prependRow(matrix, row);
    } else {
        insertRow(matrix, row, position);
    }

    printMatrix("Матриця після додавання:", matrix);
    return 0;
}

void removeRowsWithZero(Matrix& matrix) {
    const auto firstRemoved = std::remove_if(matrix.begin(), matrix.end(),
        [](const Row& row) {
            return std::find(row.begin(), row.end(), 0) != row.end();
        });
    matrix.erase(firstRemoved, matrix.end());
}

Matrix addMatrices(const Matrix& a, const Matrix& b) {
    Matrix result(a.size(), Row(a.front().size()));
    for (std::size_t i = 0; i < a.size(); ++i) {
        for (std::size_t j = 0; j < a[i].size(); ++j) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
    return result;
}

Matrix multiplyMatrices(const Matrix& a, const Matrix& b) {
    Matrix result(a.size(), Row(b.front().size(), 0));
    for (std::size_t i = 0; i < result.size(); ++i) {
        for (std::size_t j = 0; j < result[i].size(); ++j) {
            for (std::size_t k = 0; k < b.size(); ++k) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return result;
}

Matrix reshapeArray(const Row& array, int rows, int columns) {
    Matrix result(rows, Row(columns));
    std::size_t index = 0;
    for (Row& row : result) {
        for (long long& value : row) {
            value = array[index++];
        }
    }
    return result;
}

int convertArray() {
    int size;
    if (!readSize("Введіть кількість елементів масиву: ", size)) {
        return 1;
    }

    std::cout << "Можлива кількість рядків:";
    int divisor = 1;
    for (; divisor <= size / divisor; ++divisor) {
        if (size % divisor == 0) {
            std::cout << ' ' << divisor;
        }
    }
    for (--divisor; divisor >= 1; --divisor) {
        if (size % divisor == 0 && size / divisor != divisor) {
            std::cout << ' ' << size / divisor;
        }
    }
    std::cout << '\n';

    int rows;
    int columns;
    if (!readSize("Введіть кількість рядків: ", rows) ||
        !readSize("Введіть кількість стовпців: ", columns)) {
        return 1;
    }
    if (size % rows != 0 || size / rows != columns) {
        std::cerr << "Добуток розмірів має дорівнювати кількості елементів.\n";
        return 1;
    }

    Row array(size);
    std::cout << "Введіть елементи масиву:\n";
    for (long long& value : array) {
        if (!(std::cin >> value)) {
            std::cerr << "Введіть ціле число.\n";
            return 1;
        }
    }

    printMatrix("Двовимірний масив:", reshapeArray(array, rows, columns));
    return 0;
}

std::size_t surnameLength(const std::string& surname) {
    std::size_t length = 0;
    for (unsigned char byte : surname) {
        // Продовження символу UTF-8 не збільшує довжину.
        if ((byte & 0xC0) != 0x80) {
            ++length;
        }
    }
    return length;
}

int longestSurname() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string longest;
    std::size_t longestLength = 0;
    for (int i = 1; i <= 5; ++i) {
        std::cout << "Введіть прізвище студента " << i << ": ";
        std::string surname;
        if (!std::getline(std::cin, surname) ||
            surname.find_first_not_of(" \t\r") == std::string::npos) {
            std::cerr << "Введіть непорожнє прізвище.\n";
            return 1;
        }

        const std::size_t length = surnameLength(surname);
        if (length > longestLength) {
            longest = surname;
            longestLength = length;
        }
    }

    std::cout << "Найдовше прізвище: " << longest << '\n';
    return 0;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::cout << "1. Додати рядок у кінець\n"
              << "2. Додати рядок на початок\n"
              << "3. Вставити рядок у зазначену позицію\n"
              << "4. Видалити рядки з нулями\n"
              << "5. Додати дві матриці\n"
              << "6. Помножити дві матриці\n"
              << "7. Перетворити одновимірний масив у двовимірний\n"
              << "8. Знайти найдовше прізвище\n";

    int choice;
    if (!(std::cin >> choice) || choice < 1 || choice > 8) {
        std::cerr << "Виберіть число від 1 до 8.\n";
        return 1;
    }

    try {
        if (choice == 7) {
            return convertArray();
        }
        if (choice == 8) {
            return longestSurname();
        }

        int rows;
        int columns;
        if (!readSize("Введіть кількість рядків: ", rows) ||
            !readSize("Введіть кількість стовпців: ", columns)) {
            return 1;
        }
        if (choice <= 3) {
            return addRow(choice, rows, columns);
        }

        Matrix a = randomMatrix(rows, columns);
        if (choice == 4) {
            printMatrix("Початкова матриця:", a);
            removeRowsWithZero(a);
            printMatrix("Матриця після видалення:", a);
            return 0;
        }

        int bColumns = columns;
        if (choice == 6 &&
            !readSize("Введіть кількість стовпців матриці B: ", bColumns)) {
            return 1;
        }

        const Matrix b = choice == 5 ? randomMatrix(rows, columns)
                                     : randomMatrix(columns, bColumns);
        const Matrix c = choice == 5 ? addMatrices(a, b)
                                     : multiplyMatrices(a, b);

        printMatrix("A:", a);
        printMatrix("B:", b);
        printMatrix("C:", c);
    } catch (const std::bad_alloc&) {
        std::cerr << "Недостатньо пам’яті для масиву.\n";
        return 1;
    }
    return 0;
}
