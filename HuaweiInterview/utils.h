#pragma once

#include <numeric>
#include <stdexcept>

char my_xor(const char* p, int n);

double polyeval(const double* a, int n, double x);

class Rational {
public:
    int numerator;
    unsigned int denominator;

    Rational(int num = 0, unsigned int den = 1) : numerator(num), denominator(den) {
        if (denominator == 0)
            throw std::invalid_argument("Denominator cannot be zero");
        normalize();
    }

    void normalize() {
        int g = std::gcd(numerator, denominator);
        numerator /= g;
        denominator /= g;
    }

    Rational operator+(const Rational& other) const {
        int num = numerator * other.denominator + other.numerator * denominator;
        unsigned int den = denominator * other.denominator;
        return Rational(num, den);
    }

    bool operator==(const Rational& other) const {
        return numerator == other.numerator && denominator == other.denominator;
    }
};

void mul(const double* A, const double* b, double* x, int n);

void forward_substitution(const double* L, const double* b, double* x, int n);
