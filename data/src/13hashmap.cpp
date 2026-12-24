#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    int next;
};

// 負荷率なし
// 再ハッシュなし
template<int M>
struct MyHashMapChain {
    vector<Node> nodes;
    int sz = 0;
    vector<int> head;

    MyHashMapChain() : head(M, -1) {}

    int hash(int x) {
        return (x%M + M)%M;
    }

    int _contain(int x) {
        int b = hash(x);
        for (int i = head[b];i != -1;i = nodes[i].next) {
            if(nodes[i].key == x) return i;
        }
        return -1;
    }

    bool insert(int x) {
        int v = _contain(x);
        if(v == -1) {
            int b = hash(x);
            nodes.push_back({x, head[b]});
            head[b] = nodes.size() - 1;
            sz++;
            return true;
        } else {
            return false;
        }
    }

    bool erase(int x) {
        int b = hash(x);
        int v = head[b];
        if(v == -1) return false;
        if(nodes[v].key == x) {
            head[b] = nodes[v].next;
            sz--;
            return true;
        }
        for (;nodes[v].next != -1;v = nodes[v].next) {
            if(nodes[nodes[v].next].key == x) {
                nodes[v].next = nodes[nodes[v].next].next;
                sz--;
                return true;
            }
        }
        return false;
    }
};