#include <bits/stdc++.h>
using namespace std;

template<class T>
struct MyRingBuffer {
    size_t cap = 0;
    vector<T> data;
    size_t head = 0;
    size_t sz = 0;

    void reserve(size_t new_cap) {
        if(new_cap <= cap) return;
        vector<T> new_data = vector<T>(new_cap);
        for(size_t i=0;i<sz;i++) {
            new_data[i] = data[(head + i)%cap];
        }
        head = 0;
        cap = new_cap;
        data = new_data;
    }

    void push_back(T x) {
        if(sz == cap) reserve(cap == 0 ? 1 : cap * 2);
        data[(head + sz++)%cap] = x;
    }
    T pop_front() {
        if(sz == 0) throw out_of_range("MyRingBuffer is empty");
        T out = data[head];
        head = (head+1)%cap;
        sz--;
        return out;
    }
};
