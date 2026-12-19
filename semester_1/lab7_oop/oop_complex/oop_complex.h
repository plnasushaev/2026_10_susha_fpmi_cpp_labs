#pragma once

#include <cmath>
#include <iostream>

class Complex {
private:
    double a{0};
    double b{0};

public:
    Complex(double re = 0, double im = 0) : a(re), b(im) {
    }
    Complex(const Complex& other) = default;
    Complex& operator=(const Complex& other) = default;
    Complex operator+() const {
        return *this;
    }
    Complex operator-() const {
        return Complex(-a, -b);
    }
    Complex& operator+=(const Complex& other) {
        a += other.a;
        b += other.b;
        return *this;
    }
    Complex& operator-=(const Complex& other) {
        a -= other.a;
        b -= other.b;
        return *this;
    }
    Complex& operator*=(const Complex& other) {
        double a1 = a * other.a - b * other.b;
        double b1 = a * other.b + b * other.a;
        a = a1;
        b = b1;
        return *this;
    }
    Complex& operator/=(const Complex& other) {
        double c2_d2 = other.a * other.a + other.b * other.b;
        double a1 = (a * other.a + b * other.b) / c2_d2;
        double b1 = (b * other.a - a * other.b) / c2_d2;
        a = a1;
        b = b1;
        return *this;
    }
    double Real() const {
        return a;
    }
    double Imag() const {
        return b;
    }
    void Real(double re) {
        a = re;
    }
    void Imag(double im) {
        b = im;
    }
    double Abs() const {
        return std::hypot(a, b);
    }
};

bool operator==(const Complex& left, const Complex& right);
bool operator!=(const Complex& left, const Complex& right);
Complex operator+(Complex left, const Complex& right);
Complex operator-(Complex left, const Complex& right);
Complex operator*(Complex left, const Complex& right);
Complex operator/(Complex left, const Complex& right);
std::ostream& operator<<(std::ostream& out, const Complex& z);
std::istream& operator>>(std::istream& in, Complex& z);