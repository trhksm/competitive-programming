#include <bits/stdc++.h>
using namespace std;

template<class T,size_t M>
struct MyStack{
    vector<T> data = vector<T>(M);
    size_t sz = 0;

    void push(T x) {
        data[sz++] = x;
    }

    T pop() {
        return data[--sz];
    }

    T top() const {
        return data[sz-1];
    }

    bool empty() const {
        return sz == 0;
    }
}