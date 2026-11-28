#pragma once
#include <iostream>
#include <numeric>

class Fraction {
private:
    int num;
    int den;

    void simplify() {
        if (den < 0) {
            num = -num;
            den = -den;
        }

        int common = std::gcd(num, den);
        num /= common;
        den /= common;
    }

public:
    Fraction(int numerator, int denominator)
        : num(numerator), den(denominator) {
        if (den == 0) {
            den = 1;
        }
        simplify();
    }

    Fraction operator+(const Fraction& other) const {
        int newNum = num * other.den + other.num * den;
        int newDen = den * other.den;
        return Fraction(newNum, newDen);
    }

    Fraction operator+(int other) const {
        Fraction r(other, 1);
        return *this + r;
    }

    friend Fraction operator+(int left, const Fraction& other) {
        Fraction l(left, 1);
        return l + other;
    }

    Fraction& operator+=(const Fraction& right) {
        *this = *this + right;
        return *this;
    }

    Fraction operator-(const Fraction& other) const {
        int newNum = num * other.den - other.num * den;
        int newDen = den * other.den;
        return Fraction(newNum, newDen);
    }

    Fraction operator-(int other) const {
        Fraction r(other, 1);
        return *this - r;
    }

    friend Fraction operator-(int left, const Fraction& other) {
        Fraction l(left, 1);
        return l - other;
    }

    Fraction& operator-=(const Fraction& right) {
        *this = *this - right;
        return *this;
    }

    Fraction operator/(const Fraction& other) const {
        if (other.num == 0) {
            std::cout<<"cant divide by zero";
        }

        int newNum = num * other.den;
        int newDen = den * other.num;
        return Fraction(newNum, newDen);
    }

    Fraction operator/(int other) const {
        Fraction r(other, 1);
        return *this / r;
    }

    friend Fraction operator/(int left, const Fraction& other) {
        Fraction l(left, 1);
        return l / other;
    }

    Fraction& operator/=(const Fraction& right) {
        *this = *this / right;
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        if (f.den == 1) {
            os << f.num;
        }
        else {
            os << f.num << '/' << f.den;
        }
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Fraction& f) {
        int n = 0, d = 1;
        char slash = 0;

        is >> n >> slash >> d;

        f.num = n;
        f.den = d == 0 ? 1 : d;
        f.simplify();

        return is;
    }

    Fraction& operator++() {
        num += den;
        return *this;
    }

    Fraction operator++(int) {
        Fraction r(num, den);
        num += den;
        return r;
    }

    Fraction& operator--() {
        num -= den;
        return *this;
    }

    Fraction operator--(int) {
        Fraction r(num, den);
        num -= den;
        return r;
    }

    friend void printFraction(const Fraction& f);
};

void printFraction(const Fraction& f) {
    std::cout << f.num << "/" << f.den << '\n';
}

