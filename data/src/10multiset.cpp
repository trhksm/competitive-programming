#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    int cnt = 1;
    int left = -1;
    int right = -1;
};
struct MyMultiSet {
    vector<Node> nodes;
    int root = -1;
    int sz = 0;

    int _new_node(int x) {
        nodes.push_back({x, 1, -1, -1});
        return nodes.size() - 1;
    }

    void insert(int x) {
        root = _insert(root, x);
        sz++;
    }

    int _insert(int v, int x) {
        if(v == -1) return _new_node(x);
        else if (nodes[v].key < x) nodes[v].right = _insert(nodes[v].right, x);
        else if (nodes[v].key > x) nodes[v].left = _insert(nodes[v].left, x);
        else nodes[v].cnt++;
        return v;
    }

    bool _erase_one_ans = false;
    bool erase_one(int x) {
        _erase_one_ans = true;
        root = _erase_one(root, x);
        if(_erase_one_ans) sz--;
        return _erase_one_ans;
    }
    int _erase_one(int v, int x) {
        if(v == -1) {
            _erase_one_ans = false;
            return v;
        } else if (nodes[v].key < x) nodes[v].right = _erase_one(nodes[v].right, x);
        else if (nodes[v].key > x) nodes[v].left = _erase_one(nodes[v].left, x);
        else if (nodes[v].cnt > 1) nodes[v].cnt--;
        else {
            if(nodes[v].left == -1) return nodes[v].right;
            else if (nodes[v].right == -1) return nodes[v].left;
            else {
                // x より大きい最小値(or x より小さい最大値)
                int u = nodes[v].right;
                while(nodes[u].left != -1) {
                    u = nodes[u].left;
                }
                nodes[v].key = nodes[u].key;
                nodes[v].cnt = nodes[u].cnt;
                nodes[v].right = _erase_all(nodes[v].right, nodes[u].key);
            }
        }
        return v;
    }

    bool _erase_all_ans = false;
    int _erase_sz = 0;
    bool erase_all(int x) {
        _erase_all_ans = true;
        _erase_sz = 0;
        root = _erase_all(root, x);
        if(_erase_all_ans) sz -= _erase_sz;
        return _erase_all_ans;
}
    int _erase_all(int v, int x) {
        if(v == -1) {
            _erase_all_ans = false;
            return v;
        } else if (nodes[v].key < x) nodes[v].right = _erase_all(nodes[v].right, x);
        else if (nodes[v].key > x) nodes[v].left = _erase_all(nodes[v].left, x);
        else {
            if(_erase_sz == 0)_erase_sz = nodes[v].cnt;
            if(nodes[v].left == -1) return nodes[v].right;
            else if (nodes[v].right == -1) return nodes[v].left;
            else {
                // x より大きい最小値(or x より小さい最大値)
                int u = nodes[v].right;
                while(nodes[u].left != -1) {
                    u = nodes[u].left;
                }
                nodes[v].key = nodes[u].key;
                nodes[v].cnt = nodes[u].cnt;
                nodes[v].right = _erase_all(nodes[v].right, nodes[u].key);
            }
        }
        return v;
    }
};