#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

template<class T>
struct MyVector{
    T* data = nullptr;
    size_t sz = 0;
    size_t cap = 0;

    ~MyVector() {
        delete[] data;
    }
    
    void reserve(size_t new_cap) {
        if (new_cap <= cap) return;
        T* new_data = new T[new_cap];
        for (size_t i=0;i<sz;i++) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        cap = new_cap;
    }

    void push_back(T x) {
        if (sz == cap) reserve(cap == 0 ? 1 :cap * 2);
        data[sz++] = x;
    }

    T pop_back() {
        if (sz == 0) throw out_of_range("MyVector is empty");
        return data[--sz];
    }
};
