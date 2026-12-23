#include <bits/stdc++.h>
using namespace std;

template<class T, class Compare = less<T>>
struct MyPriorityQueue {
    vector<T> heap;
    Compare comp;

    void push(T x) {
        heap.push_back(x);
        sift_up(heap.size()-1);
    }

    T pop() {
        T out = heap[0];
        swap(heap[0],heap[heap.size() - 1]);
        heap.pop_back();
        sift_down(0);
        return out;
    }
    const T& top() const {
        return heap[0];
    }

    void sift_up(size_t i) {
        if (i == 0) return;
        size_t p = (i-1)/2;
        if(comp(heap[p],heap[i])) {
            swap(heap[i],heap[p]);
            sift_up(p);
        }
    };

    void sift_down(size_t i) {
        size_t l = i*2 + 1;
        size_t r = i*2 + 2;
        size_t best = i;

        if (l < heap.size() && comp(heap[best], heap[l])) {
            best = l;
        }
        if (r < heap.size() && comp(heap[best], heap[r])) {
            best = r;
        }

        if (best != i) {
            swap(heap[i], heap[best]);
            sift_down(best);
        }
    }

    bool empty() const {
        return heap.empty();
    }

    size_t size() const {
        return heap.size();
    }
};