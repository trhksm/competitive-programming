#include<bits/stdc++.h>
using namespace std;

struct Node {
    long long value;
    int id;
};

struct IndexHeap {
    vector<Node> heap;// [i]ヒープ内の要素
    vector<int> pos; // [id]idの要素が現在存在する添字(-1:削除済み)
    int next_id = 0;
    // pos[heap[i].id] == i を維持

    void _swap_node(int i,int j) {
        swap(heap[i], heap[j]);
        pos[heap[i].id] = i;
        pos[heap[j].id] = j;
    }

    void _sift_up(int i) {
        while(i > 0) {
            int p = (i - 1)/ 2;
            // priority_queueの親と子の条件(default : 最大が0(p))
            if(heap[p].value >= heap[i].value) break;
            _swap_node(p, i);
            i = p;
        }
    }

    void _sift_down(int i) {
        int n = heap.size();
        while(true) {
            int l = 2*i + 1;
            int r = 2*i + 2;
            int best = i;
            // 親子関係で親であるべきもの(default : 値が大きい)
            if(l < n && heap[l].value > heap[best].value) best = l;
            if(r < n && heap[r].value > heap[best].value) best = r;
            // 親子関係が正常
            if(best == i) break;

            _swap_node(i, best);
            i = best;
        }
    }

    bool contains(int id) const {
        return 0 <= id && id <(int)pos.size() && pos[id] != -1;
    }

    int push(long long value) {
        int id = next_id++;
        heap.push_back({value, id});
        pos.push_back(heap.size() - 1);
        _sift_up(heap.size() - 1);
        return id;
    }

    bool update(int id, long long value) {
        if(!contains(id)) return false;

        int i = pos[id];
        long long prv = heap[i].value;
        heap[i].value = value;
        if(value > prv) _sift_up(i);
        else if (value < prv) _sift_down(i);
        return true;
    }

    long long get(int id) const {
        assert(contains(id));
        return heap[pos[id]].value;
    }

    bool erase(int id) {
        if(!contains(id)) return false;
        int i = pos[id];
        _swap_node(i, heap.size() - 1);
        heap.pop_back();
        pos[id] = -1;
        // 末尾の場合
        if(i == (int)heap.size()) return true;

        // default : 親より大きかったら子との関係は満たしている
        if(i > 0 && heap[i].value > heap[(i-1)/2].value) _sift_up(i);
        else _sift_down(i); // 親と子の関係を確認

        return true;
    }

    long long top() const {
        assert(!empty());
        return heap[0].value;
    }

    int top_id() const {
        assert(!empty());
        return heap[0].id;
    }

    void pop() {
        assert(!empty());
        erase(heap[0].id);
    }

    int size() const {
        return heap.size();
    }

    bool empty() const {
        return heap.empty();
    }
};