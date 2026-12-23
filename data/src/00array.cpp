#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

template<class T, size_t N>
struct MyArray {
    // MyArray<Int, 5> a{1,2,3,4,5};
    T data[N];

    size_t size() const {
        return N;
    };

    T& operator[](size_t i) {
        return data[i];
    };
    const T& operator[](size_t i) const {
        return data[i];
    };

    T& at(size_t i) {
        if (i >= N) throw out_of_range("MyArray::at");
        return data[i];
    };
    const T& at(size_t i) const {
        if (i >= N) throw out_of_range("MyArray::at");
        return data[i];
    };

    T& front() {
        return data[0];
    };
    const T& front() const {
        return data[0];
    };

    T& back() {
        return data[N-1];
    };
    const T& back() const {
        return data[N-1];
    };

    void fill(const T& value) {
        for(size_t i = 0;i < N;i++) {
            data[i] = value;
        }
    };

    T* begin() {
        return data;
    };
    T* end() {
        return data + N;
    };

    const T* begin() const {
        return data;
    };
    const T* end() const {
        return data + N;
    };
};