#include <bits/stdc++.h>
using namespace std;

struct LazyDeletionHeap {
    priority_queue<int> main_heap;
    priority_queue<int> del_heap;
    int sz = 0;

    void push(int x) {
        main_heap.push(x);
        sz++;
    }
    // 残っていない値をeraseしようとすると色々とバグる
    void erase(int x) {
        del_heap.push(x);
        sz--;
    }
    void clean() {
        while(!main_heap.empty() && !del_heap.empty() && main_heap.top() == del_heap.top()) {
            main_heap.pop();
            del_heap.pop();
        }
    }
    int top() {
        assert(!empty());
        clean();
        return main_heap.top();
    }
    void pop() {
        if(empty())return;
        clean();
        main_heap.pop();
        sz--;
    }

    int size() const {
        return sz;
    }

    bool empty() const {
        return sz == 0;
    }
};
