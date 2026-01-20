#pragma once
#include <cmath>

struct Complex {
    double re;
    double im;

    Complex(double r = 0, double i = 0) : re(r), im(i) {}

    inline Complex operator+(const Complex& other) const {
        return {re + other.re, im + other.im};
    }

    inline Complex operator-(const Complex& other) const {
        return {re - other.re, im - other.im};
    }

    inline Complex operator*(const Complex& other) const {
        return {
            re * other.re - im * other.im,
            re * other.im + im * other.re
        };
    }

    inline Complex operator*(double scalar) const {
        return {re * scalar, im * scalar};
    }
};


