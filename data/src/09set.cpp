#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    int left;
    int right;
};
struct MySet {
    vector<Node> nodes;
    int root = -1;
    int sz = 0;

    bool _insert_ans;
    bool insert(int x) {
        _insert_ans = true;
        root = _insert(root, x);
        if(_insert_ans) sz++;
        return _insert_ans;
    }

    int _new_node(int x){
        nodes.push_back({x,-1,-1});
        return nodes.size() - 1;
    }

    int _insert(int v, int x) {
        if (v == -1) return _new_node(x);
        else if (nodes[v].key < x) nodes[v].right = _insert(nodes[v].right, x);
        else if (nodes[v].key > x) nodes[v].left = _insert(nodes[v].left, x);
        else _insert_ans = false;
        return v;
    }

    bool _erase_ans;
    bool erase(int x) {
        _erase_ans = true;
        root = _erase(root, x);
        if(_erase_ans) sz--;
        return _erase_ans;
    }

    int _erase(int v, int x) {
        if (v == -1) {
            _erase_ans = false;
            return -1;
        } else if (nodes[v].key < x) nodes[v].right = _erase(nodes[v].right, x);
        else if (nodes[v].key > x) nodes[v].left = _erase(nodes[v].left, x);
        else {
            if(nodes[v].left == -1) {
                return nodes[v].right;
            } else if (nodes[v].right == -1) {
                return nodes[v].left;
            } else {
                // x より大きい最小値(or x より小さい最大値)
                int u = nodes[v].right;
                while(nodes[u].left != -1) {
                    u = nodes[u].left;
                }
                nodes[v].key = nodes[u].key;
                nodes[v].right = _erase(nodes[v].right, nodes[u].key);
            }
        }
        return v;
    }

    // min
    int begin() {
        int v = root;
        if(v == -1) return v;
        while(nodes[v].left != -1) {
            v = nodes[v].left;
        }
        return nodes[v].key;
    }

    // max
    int rbegin() {
        int v = root;
        if(v == -1) return v;
        while(nodes[v].right != -1) {
            v = nodes[v].right;
        }
        return nodes[v].key;
    }

    int near(int x) {
        int v = root;
        int up_ans = INT_MIN;// 以上(INT_MIN範囲内ならbool)
        while(v != -1){
            if(nodes[v].key >= x) {
                up_ans = nodes[v].key;
                v = nodes[v].left;
            } else {
                v = nodes[v].right;
            }
        }
        if(up_ans == x) return up_ans;
        v = root;
        int down_ans = INT_MIN;// 未満(INT_MIN範囲内ならbool)
        while(v != -1){
            if(nodes[v].key < x) {
                down_ans = nodes[v].key;
                v = nodes[v].right;
            } else {
                v = nodes[v].left;
            }
        }
        if(up_ans == INT_MIN) return down_ans;
        else if (down_ans == INT_MIN) return up_ans;
        else if((long long)up_ans - x > (long long)x - down_ans) return down_ans;
        else return up_ans;
    }
};