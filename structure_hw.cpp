#include <algorithm>
#include <array>
#include <clocale>
#include <cmath>
#include <cwchar>
#include <cwctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

struct Complex {
    double real;
    double imaginary;
};

struct Book {
    std::string title;
    std::string author;
    std::string publisher;
    std::string genre;
};

struct Car {
    std::string color;
    std::string model;
    std::string number;
};

struct Student {
    std::string surname;
    std::string group;
    std::array<int, 5> grades;
};

bool readLine(const char* prompt, std::string& value) {
    std::cout << prompt;
    if (!std::getline(std::cin, value)) {
        return false;
    }
    const auto first = value.find_first_not_of(" \t\r");
    if (first == std::string::npos) {
        std::cerr << "Введіть непорожнє значення.\n";
        return false;
    }
    value = value.substr(first, value.find_last_not_of(" \t\r") - first + 1);
    return true;
}

template <typename... Values>
bool readNumbers(const char* prompt, Values&... values) {
    std::string line;
    if (!readLine(prompt, line)) {
        return false;
    }

    std::istringstream input(line);
    if (!(input >> ... >> values) || !(input >> std::ws).eof()) {
        std::cerr << "Перевірте введені числа.\n";
        return false;
    }
    return true;
}

Complex add(Complex a, Complex b) {
    return {a.real + b.real, a.imaginary + b.imaginary};
}

Complex subtract(Complex a, Complex b) {
    return {a.real - b.real, a.imaginary - b.imaginary};
}

Complex multiply(Complex a, Complex b) {
    return {a.real * b.real - a.imaginary * b.imaginary,
            a.real * b.imaginary + a.imaginary * b.real};
}

Complex divide(Complex a, Complex b) {
    const double scale = std::max(std::abs(b.real), std::abs(b.imaginary));
    const double real = b.real / scale;
    const double imaginary = b.imaginary / scale;
    const double denominator = real * real + imaginary * imaginary;

    return {(a.real / scale * real + a.imaginary / scale * imaginary) / denominator,
            (a.imaginary / scale * real - a.real / scale * imaginary) / denominator};
}

void printComplex(const char* label, Complex number) {
    std::cout << label << number.real;
    if (number.imaginary < 0) {
        std::cout << " - " << -number.imaginary;
    } else {
        std::cout << " + " << number.imaginary;
    }
    std::cout << "i\n";
}

int complexNumbers() {
    Complex a;
    Complex b;
    if (!readNumbers("Введіть дійсну й уявну частини першого числа: ",
                     a.real, a.imaginary) ||
        !readNumbers("Введіть дійсну й уявну частини другого числа: ",
                     b.real, b.imaginary)) {
        return 1;
    }

    printComplex("Сума: ", add(a, b));
    printComplex("Різниця: ", subtract(a, b));
    printComplex("Добуток: ", multiply(a, b));
    if (b.real == 0 && b.imaginary == 0) {
        std::cout << "Ділення на нуль неможливе.\n";
    } else {
        printComplex("Частка: ", divide(a, b));
    }
    return 0;
}

bool readBook(Book& book) {
    return readLine("Назва: ", book.title) &&
           readLine("Автор: ", book.author) &&
           readLine("Видавництво: ", book.publisher) &&
           readLine("Жанр: ", book.genre);
}

void printBook(const Book& book) {
    std::cout << book.title << " | " << book.author << " | "
              << book.publisher << " | " << book.genre << '\n';
}

bool readIndex(int& index) {
    if (!readNumbers("Введіть позицію від 1 до 10: ", index)) {
        return false;
    }
    if (index < 1 || index > 10) {
        std::cerr << "Виберіть позицію від 1 до 10.\n";
        return false;
    }
    --index;
    return true;
}

void findBooks(const std::array<Book, 10>& books,
               const std::string& query, std::string Book::*field) {
    bool found = false;
    for (const Book& book : books) {
        if ((book.*field).find(query) != std::string::npos) {
            printBook(book);
            found = true;
        }
    }
    if (!found) {
        std::cout << "Книг не знайдено.\n";
    }
}

int library() {
    std::array<Book, 10> books = {{
        {"Кобзар", "Тарас Шевченко", "Веселка", "Поезія"},
        {"Лісова пісня", "Леся Українка", "Навчальна книга – Богдан", "Драма"},
        {"Захар Беркут", "Іван Франко", "Фоліо", "Історична повість"},
        {"Місто", "Валер’ян Підмогильний", "Фоліо", "Роман"},
        {"Тіні забутих предків", "Михайло Коцюбинський", "Веселка", "Повість"},
        {"Кайдашева сім’я", "Іван Нечуй-Левицький", "Школа", "Повість"},
        {"Енеїда", "Іван Котляревський", "Фоліо", "Поема"},
        {"Земля", "Ольга Кобилянська", "Школа", "Повість"},
        {"Маруся Чурай", "Ліна Костенко", "А-БА-БА-ГА-ЛА-МА-ГА", "Роман у віршах"},
        {"Тигролови", "Іван Багряний", "Навчальна книга – Богдан", "Роман"}
    }};

    while (true) {
        std::cout << "\n1. Редагувати книгу\n"
                  << "2. Друкувати всі книги\n"
                  << "3. Шукати за автором\n"
                  << "4. Шукати за назвою\n"
                  << "5. Сортувати за назвою\n"
                  << "6. Сортувати за автором\n"
                  << "7. Сортувати за видавництвом\n"
                  << "0. Вийти\n";
        int choice;
        if (!readNumbers("Виберіть дію: ", choice)) {
            return 1;
        }

        if (choice == 0) {
            return 0;
        }
        if (choice == 1) {
            int index;
            Book book;
            if (readIndex(index) && readBook(book)) {
                books[index] = book;
            }
        } else if (choice == 2) {
            for (std::size_t i = 0; i < books.size(); ++i) {
                std::cout << i + 1 << ". ";
                printBook(books[i]);
            }
        } else if (choice == 3 || choice == 4) {
            std::string query;
            if (readLine(choice == 3 ? "Автор: " : "Назва: ", query)) {
                findBooks(books, query, choice == 3 ? &Book::author : &Book::title);
            }
        } else if (choice >= 5 && choice <= 7) {
            const std::string Book::*field = &Book::title;
            if (choice == 6) {
                field = &Book::author;
            } else if (choice == 7) {
                field = &Book::publisher;
            }
            std::stable_sort(books.begin(), books.end(),
                [field](const Book& a, const Book& b) {
                    return a.*field < b.*field;
                });
            std::cout << "Масив відсортовано.\n";
        } else {
            std::cerr << "Виберіть число від 0 до 7.\n";
        }
    }
}

bool validCarNumber(const std::string& number) {
    if (number.size() == 5 &&
        number.find_first_not_of("0123456789") == std::string::npos) {
        return true;
    }

    std::mbstate_t state{};
    std::size_t length = 0;
    for (std::size_t i = 0; i < number.size();) {
        wchar_t character;
        const std::size_t bytes =
            std::mbrtowc(&character, number.data() + i, number.size() - i, &state);
        if (bytes == 0 || bytes == static_cast<std::size_t>(-1) ||
            bytes == static_cast<std::size_t>(-2) || !std::iswalpha(character)) {
            return false;
        }
        i += bytes;
        ++length;
    }
    return length >= 1 && length <= 8;
}

bool readCar(Car& car) {
    if (!readLine("Колір: ", car.color) ||
        !readLine("Модель: ", car.model) ||
        !readLine("Номер: ", car.number)) {
        return false;
    }
    if (!validCarNumber(car.number)) {
        std::cerr << "Введіть п’ять цифр або слово до восьми літер.\n";
        return false;
    }
    return true;
}

void printCar(const Car& car) {
    std::cout << car.color << " | " << car.model << " | " << car.number << '\n';
}

void findCars(const std::array<Car, 10>& cars, const std::string& number) {
    bool found = false;
    for (const Car& car : cars) {
        if (car.number == number) {
            printCar(car);
            found = true;
        }
    }
    if (!found) {
        std::cout << "Машин не знайдено.\n";
    }
}

int garage() {
    Car car;
    std::array<Car, 10> cars = {{
        {"Білий", "Toyota Corolla", "01234"},
        {"Синій", "Honda Civic", "23456"},
        {"Чорний", "Volkswagen Golf", "34567"},
        {"Сірий", "Ford Focus", "45678"},
        {"Червоний", "Mazda 3", "45789"},
        {"Зелений", "Skoda Octavia", "56789"},
        {"Білий", "Kia Ceed", "67890"},
        {"Синій", "Hyundai i30", "78901"},
        {"Чорний", "Renault Megane", "89012"},
        {"Сірий", "Opel Astra", "Сокіл"}
    }};

    while (true) {
        std::cout << "\n1. Заповнити окрему машину\n"
                  << "2. Друкувати окрему машину\n"
                  << "3. Редагувати машину в масиві\n"
                  << "4. Друкувати всі машини\n"
                  << "5. Шукати машину за номером\n"
                  << "0. Вийти\n";
        int choice;
        if (!readNumbers("Виберіть дію: ", choice)) {
            return 1;
        }

        if (choice == 0) {
            return 0;
        }
        if (choice == 1) {
            Car entered;
            if (readCar(entered)) {
                car = entered;
            }
        } else if (choice == 2) {
            if (car.number.empty()) {
                std::cout << "Спочатку заповніть машину.\n";
            } else {
                printCar(car);
            }
        } else if (choice == 3) {
            int index;
            Car entered;
            if (readIndex(index) && readCar(entered)) {
                cars[index] = entered;
            }
        } else if (choice == 4) {
            for (std::size_t i = 0; i < cars.size(); ++i) {
                std::cout << i + 1 << ". ";
                printCar(cars[i]);
            }
        } else if (choice == 5) {
            std::string number;
            if (readLine("Номер: ", number)) {
                findCars(cars, number);
            }
        } else {
            std::cerr << "Виберіть число від 0 до 5.\n";
        }
    }
}

bool resizeStudents(std::vector<Student>& students) {
    int size;
    if (!readNumbers("Введіть нову кількість студентів: ", size)) {
        return false;
    }
    if (size < 0) {
        std::cerr << "Кількість студентів має бути невід’ємною.\n";
        return false;
    }

    const auto newSize = static_cast<std::size_t>(size);
    if (newSize <= students.size()) {
        students.resize(newSize);
        return true;
    }

    std::vector<Student> added(newSize - students.size());
    for (std::size_t i = 0; i < added.size(); ++i) {
        std::cout << "Студент " << students.size() + i + 1 << '\n';
        Student& student = added[i];
        auto& grades = student.grades;
        if (!readLine("Прізвище: ", student.surname) ||
            !readLine("Група: ", student.group) ||
            !readNumbers("Введіть 5 оцінок: ", grades[0], grades[1],
                         grades[2], grades[3], grades[4])) {
            return false;
        }
    }
    students.insert(students.end(), added.begin(), added.end());
    return true;
}

void printStudents(const std::vector<Student>& students, bool excellent) {
    bool found = false;
    for (const Student& student : students) {
        const auto count = std::count_if(student.grades.begin(), student.grades.end(),
            [excellent](int grade) {
                return excellent ? grade == 5 : grade == 2 || grade == 3;
            });
        const auto percent = count * 100 / static_cast<int>(student.grades.size());
        if (percent > (excellent ? 75 : 50)) {
            std::cout << student.surname << " | " << student.group << " |";
            for (int grade : student.grades) {
                std::cout << ' ' << grade;
            }
            std::cout << '\n';
            found = true;
        }
    }
    if (!found) {
        std::cout << "Студентів не знайдено.\n";
    }
}

int studentList() {
    std::vector<Student> students;
    while (true) {
        std::cout << "\nКількість студентів: " << students.size() << '\n'
                  << "1. Змінити розмір масиву\n"
                  << "2. Друкувати список відмінників\n"
                  << "3. Друкувати список двієчників\n"
                  << "0. Вийти\n";
        int choice;
        if (!readNumbers("Виберіть дію: ", choice)) {
            return 1;
        }

        if (choice == 0) {
            return 0;
        }
        if (choice == 1) {
            resizeStudents(students);
        } else if (choice == 2 || choice == 3) {
            printStudents(students, choice == 2);
        } else {
            std::cerr << "Виберіть число від 0 до 3.\n";
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    std::setlocale(LC_CTYPE, ".UTF8");
#else
    std::setlocale(LC_CTYPE, "");
#endif

    std::cout << "1. Комплексні числа\n"
              << "2. Бібліотека\n"
              << "3. Машини\n"
              << "4. Студенти\n";

    int choice;
    if (!readNumbers("Виберіть завдання: ", choice)) {
        return 1;
    }

    switch (choice) {
    case 1:
        return complexNumbers();
    case 2:
        return library();
    case 3:
        return garage();
    case 4:
        return studentList();
    default:
        std::cerr << "Виберіть число від 1 до 4.\n";
        return 1;
    }
}
