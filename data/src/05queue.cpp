#include <bits/stdc++.h>
using namespace std;
template<class T>
struct MyQueue {
    vector<T> data;
    size_t cap = 0;
    size_t head = 0;
    size_t sz = 0;

    void reserve(size_t new_cap) {
        if(new_cap <= cap) return;
        vector<T> new_data = vector<T>(new_cap);
        for(size_t i=0;i<sz;i++){
            new_data[i] = data[(head+i)%cap];
        }
        cap = new_cap;
        head = 0;
        data = move(new_data);
    }

    void push(T x) {
        if(sz == cap) reserve(cap == 0 ? 1 : cap * 2);
        data[(head + sz++)%cap] = x;
    }
    T pop() {
        if(sz == 0) throw out_of_range("MyQueue is empty");
        T out = data[head];
        sz--;
        head = (head + 1)%cap;
        return out;
    }
    T& front() {
        if(sz == 0) throw out_of_range("MyQueue is empty");
        return data[head];
    }
    const T& front() const {
        if(sz == 0) throw out_of_range("MyQueue is empty");
        return data[head];
    }
    T& back() {
        if(sz == 0) throw out_of_range("MyQueue is empty");
        return data[(head + sz - 1)%cap];
    }
    const T& back() const {
        if(sz == 0) throw out_of_range("MyQueue is empty");
        return data[(head + sz - 1)%cap];
    }
    bool empty() const {
        return sz == 0;
    }
    size_t size() const {
        return sz;
    }
};