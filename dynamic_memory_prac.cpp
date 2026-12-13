#include <cstdlib>
#include <ctime>
#include <iostream>
#include <memory>
#include <new>

const int randomLimit = 100;

void fillArray(int* array, int size) {
    for (int i = 0; i < size; ++i) {
        array[i] = std::rand() % randomLimit;
    }
}

void printArray(const char* label, const int* array, std::size_t size) {
    std::cout << label;
    if (size == 0) {
        std::cout << "порожній";
    }

    for (std::size_t i = 0; i < size; ++i) {
        if (i > 0) {
            std::cout << ' ';
        }
        std::cout << array[i];
    }
    std::cout << '\n';
}

bool readSize(const char* prompt, int& size) {
    std::cout << prompt;
    if (!(std::cin >> size) || size < 0) {
        std::cerr << "Введіть невід’ємне ціле число.\n";
        return false;
    }
    return true;
}

void joinArrays(const int* a, int m, const int* b, int n) {
    const std::size_t size = static_cast<std::size_t>(m) + n;
    std::unique_ptr<int[]> result(new int[size]);

    for (int i = 0; i < m; ++i) {
        result[i] = a[i];
    }
    for (int i = 0; i < n; ++i) {
        result[static_cast<std::size_t>(m) + i] = b[i];
    }

    printArray("Об’єднаний масив: ", result.get(), size);
}

void intersectArrays(const int* a, int m, const int* b, int n) {
    // Кожне випадкове число лежить у межах від 0 до randomLimit - 1.
    bool inB[randomLimit] = {};
    for (int i = 0; i < n; ++i) {
        inB[b[i]] = true;
    }

    bool counted[randomLimit] = {};
    int size = 0;
    for (int i = 0; i < m; ++i) {
        const int value = a[i];
        if (inB[value] && !counted[value]) {
            counted[value] = true;
            ++size;
        }
    }

    std::unique_ptr<int[]> result(new int[size]);
    int index = 0;
    for (int i = 0; i < m; ++i) {
        const int value = a[i];
        if (counted[value]) {
            result[index++] = value;
            counted[value] = false;
        }
    }

    printArray("Спільні елементи: ", result.get(), size);
}

int filterArray(std::unique_ptr<int[]>& array, int size) {
    std::cout << "1. Видалити парні\n"
              << "2. Видалити непарні\n";

    int choice;
    if (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        std::cerr << "Виберіть 1 або 2.\n";
        return 1;
    }

    const int removedParity = choice - 1;
    int newSize = 0;
    for (int i = 0; i < size; ++i) {
        if (array[i] % 2 != removedParity) {
            ++newSize;
        }
    }

    std::unique_ptr<int[]> result(new int[newSize]);
    int index = 0;
    for (int i = 0; i < size; ++i) {
        if (array[i] % 2 != removedParity) {
            result[index++] = array[i];
        }
    }

    array.swap(result);
    printArray("Масив після видалення: ", array.get(), newSize);
    return 0;
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::cout << "1. Заповнення масиву випадковими числами\n"
              << "2. Об’єднання двох масивів\n"
              << "3. Спільні елементи без повторень\n"
              << "4. Видалення парних або непарних елементів\n";

    int choice;
    if (!(std::cin >> choice) || choice < 1 || choice > 4) {
        std::cerr << "Виберіть число від 1 до 4.\n";
        return 1;
    }

    try {
        int m;
        if (!readSize("Введіть M: ", m)) {
            return 1;
        }

        std::unique_ptr<int[]> a(new int[m]);
        fillArray(a.get(), m);
        printArray("A: ", a.get(), m);

        if (choice == 1) {
            return 0;
        }
        if (choice == 4) {
            return filterArray(a, m);
        }

        int n;
        if (!readSize("Введіть N: ", n)) {
            return 1;
        }

        std::unique_ptr<int[]> b(new int[n]);
        fillArray(b.get(), n);
        printArray("B: ", b.get(), n);

        if (choice == 2) {
            joinArrays(a.get(), m, b.get(), n);
        } else {
            intersectArrays(a.get(), m, b.get(), n);
        }
    } catch (const std::bad_alloc&) {
        std::cerr << "Недостатньо пам’яті для масиву.\n";
        return 1;
    }

    return 0;
}
