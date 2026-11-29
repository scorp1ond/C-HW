#pragma once

#include <compare>
#include <cstring>

class String
{
private:
    char* str;

public:
    String(const char* text = "") {
        if (text == nullptr) {
            text = "";
        }

        int len = 0;
        while (text[len] != '\0') {
            len++;
        }

        str = new char[len + 1];
        for (int i = 0; i <= len; i++) {
            str[i] = text[i];
        }
    }

    String(const String& other) : String(other.str) {
    }

    String& operator=(const String& other) {
        if (this != &other) {
            int len = other.length();
            char* copy = new char[len + 1];

            for (int i = 0; i <= len; i++) {
                copy[i] = other.str[i];
            }

            delete[] str;
            str = copy;
        }

        return *this;
    }

    ~String() {
        delete[] str;
    }

    bool isEmpty() const {
        return str[0] == '\0';
    }

    const char* c_str() const {
        return str;
    }

    int length() const {
        int len = 0;
        while (str[len] != '\0') {
            len++;
        }
        return len;
    }

    void reverse() {
        int left = 0;
        int right = length() - 1;

        while (left < right) {
            char temp = str[left];
            str[left] = str[right];
            str[right] = temp;

            left++;
            right--;
        }
    }

    bool operator==(const String& other) const {
        return std::strcmp(str, other.str) == 0;
    }

    bool operator!=(const String& other) const {
        return !(*this == other);
    }

    std::strong_ordering operator<=>(const String& other) const {
        return std::strcmp(str, other.str) <=> 0;
    }

    char& operator[](int index) {
        return str[index];
    }

    const char& operator[](int index) const {
        return str[index];
    }
};
