#include <bits/stdc++.h>
using namespace std;

template<class T>
struct MyDeque {
    vector<T> data;
    size_t cap = 0;
    size_t head = 0;
    size_t sz = 0;

    void reserve(size_t new_cap) {
        if(new_cap <= cap) return;
        vector<T> new_data = vector<T>(new_cap);
        for(size_t i=0;i<sz;i++) {
            new_data[i] = data[(head + i)%cap];
        }
        cap = new_cap;
        head = 0;
        data = move(new_data);
    }

    void push_front(T x) {
        if(cap == sz) reserve(cap == 0 ? 1 : cap * 2);
        data[(head + cap - 1)%cap] = x;
        head = (head + cap - 1)%cap;
        sz++;
    }
    void push_back(T x) {
        if(cap == sz) reserve(cap == 0 ? 1 : cap * 2);
        data[(head + sz++)%cap] = x;
    }
    T pop_front() {
        if(sz == 0) throw out_of_range("MyDeque is empty");
        T out = data[head];
        head = (head + 1)%cap;
        sz--;
        return out;
    }
    T pop_back() {
        if(sz == 0) throw out_of_range("MyDeque is empty");
        return data[(head + sz-- - 1)%cap];
    }
    T& front() {
        return data[head];
    }
    const T& front() const {
        return data[head];
    }
    T& back() {
        return data[(head + sz - 1)%cap];
    }
    const T& back() const {
        return data[(head + sz - 1)%cap];
    }
    T& operator[](int i){
        return data[(head + i)%cap];
    }
    const T& operator[](int i) const {
        return data[(head + i)%cap];
    }

    bool empty() const {
        return sz == 0;
    }
    size_t size() const {
        return sz;
    }
};