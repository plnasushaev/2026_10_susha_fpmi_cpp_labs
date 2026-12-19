#include "vector_impl.h"

void Vector::PushBack(int v) {
    if (size == capacity) {
        size_t newcap = 1;
        if (capacity > 0) {
            newcap = capacity * 2;
        }
        Reserve(newcap);
    }
    data[size] = v;
    ++size;
}

void Vector::Reserve(size_t newcap) {
    if (newcap <= capacity) {
        return;
    }
    int* newdata = new int[newcap];
    if (data != nullptr) {
        std::copy(data, data + size, newdata);
        delete[] data;
    }
    data = newdata;
    capacity = newcap;
}

std::ostream& operator<<(std::ostream& out, const Vector& vector) {
    out << '[';
    for (size_t i = 0; i < vector.Size(); ++i) {
        if (i > 0) {
            out << ", ";
        }
        out << vector[i];
    }
    out << ']';
    return out;
}
