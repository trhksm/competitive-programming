#include <bits/stdc++.h>
using namespace std;

struct MapDeletableHeap {
    priority_queue<int> main_heap;
    unordered_map<int, int> deleted, cnt;
    int sz = 0;

    void push(int x) {
        main_heap.push(x);
        cnt[x]++;
        sz++;
    }

    bool erase(int x) {
        auto it = cnt.find(x);
        if(it == cnt.end()) return false;
        if(--(it->second) == 0) cnt.erase(it);
        deleted[x]++;
        sz--;
        return true;
    }

    void clean() {
        while(!main_heap.empty()) {
            int x = main_heap.top();
            auto it = deleted.find(x);
            if(it == deleted.end()) break;
            if(--(it->second) == 0) deleted.erase(it);
            main_heap.pop();
        }
    }

    int top() {
        assert(!empty());
        clean();
        return main_heap.top();
    }

    void pop() {
        assert(!empty());
        clean();
        int x = main_heap.top();
        main_heap.pop();
        if(--cnt[x] == 0) {
            cnt.erase(x);
        }
        sz--;
    }

    int size() const {
        return sz;
    }

    bool empty() const {
        return sz == 0;
    }
};