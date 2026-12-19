#include "oop_complex.h"

#include <iostream>

bool operator==(const Complex& left, const Complex& right) {
    return left.Real() == right.Real() && left.Imag() == right.Imag();
}

bool operator!=(const Complex& left, const Complex& right) {
    return !(left == right);
}

Complex operator+(Complex left, const Complex& right) {
    left += right;
    return left;
}

Complex operator-(Complex left, const Complex& right) {
    left -= right;
    return left;
}

Complex operator*(Complex left, const Complex& right) {
    left *= right;
    return left;
}

Complex operator/(Complex left, const Complex& right) {
    left /= right;
    return left;
}

std::ostream& operator<<(std::ostream& out, const Complex& z) {
    if (z.Real() == 0) {
        if (z.Imag() == 0) {
            out << 0;
        } else {
            out << z.Imag() << 'i';
        }
    } else {
        out << z.Real();
        if (z.Imag() > 0) {
            out << '+' << z.Imag() << 'i';
        } else if (z.Imag() < 0) {
            out << z.Imag() << 'i';
        }
    }
    return out;
}

std::istream& operator>>(std::istream& in, Complex& z) {
    double re = 0;
    double im = 0;
    if (in >> re >> im) {
        z.Real(re);
        z.Imag(im);
    }
    return in;
}