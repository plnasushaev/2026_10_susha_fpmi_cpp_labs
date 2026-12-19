#pragma once

#include <iostream>
#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>

class Vector {
private:
    int* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;

public:
    Vector() = default;

    explicit Vector(size_t n) : size(n), capacity(n) {
        if (n > 0) {
            data = new int[n]();
        }
    }

    Vector(std::initializer_list<int> list) : size(list.size()), capacity(list.size()) {
        if (list.size() > 0) {
            data = new int[list.size()];
            std::copy(list.begin(), list.end(), data);
        }
    }

    Vector(const Vector& other) : size(other.size), capacity(other.capacity) {
        if (other.capacity > 0) {
            data = new int[other.capacity];
            std::copy(other.data, other.data + other.size, data);
        }
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector temp(other);
            Swap(temp);
        }
        return *this;
    }

    ~Vector() {
        delete[] data;
    }

    void Swap(Vector& other) {
        std::swap(data, other.data);
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
    }

    int& operator[](size_t idx) {
        return data[idx];
    }

    const int& operator[](size_t idx) const {
        return data[idx];
    }

    int& At(size_t idx) {
        if (idx >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[idx];
    }

    const int& At(size_t idx) const {
        if (idx >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[idx];
    }

    size_t Size() const {
        return size;
    }

    size_t Capacity() const {
        return capacity;
    }

    void PushBack(int val);

    void PopBack() {
        if (size > 0) {
            --size;
        }
    }

    void Clear() {
        size = 0;
    }

    void Reserve(size_t new_cap);
};

std::ostream& operator<<(std::ostream& out, const Vector& vec);