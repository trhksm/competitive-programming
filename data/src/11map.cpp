#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    long long value;
    int left = -1;
    int right = -1;
};

struct MyMap {
    vector<Node> nodes;
    int root = -1;
    int sz = 0;

    int _new_node(int key, long long value) {
        nodes.push_back({key,value,-1,-1});
        sz++;
        return nodes.size() - 1;
    }

    void insert_or_assign(int key, long long value) {
        root = _insert_or_assign(root, key, value);
    }

    int _insert_or_assign(int v, int key, long long value) {
        if(v == -1) return _new_node(key, value);
        else if (nodes[v].key < key) nodes[v].right = _insert_or_assign(nodes[v].right, key, value);
        else if (nodes[v].key > key) nodes[v].left = _insert_or_assign(nodes[v].left, key, value);
        else nodes[v].value = value;
        return v;
    }

    int find_node(int key) {
        if(root == -1) return root;
        int v = root;
        while(v != -1) {
            if(nodes[v].key > key) {
                v = nodes[v].left;
            } else if (nodes[v].key < key) {
                v = nodes[v].right;
            } else {
                return v;
            }
        }
        return v;
    }

    long long& operator[](int key) {
        int v = find_node(key);
        if(v == -1) {
            insert_or_assign(key, 0);
            return nodes[nodes.size() - 1].value;
        } else {
            return nodes[v].value;
        }
    }

    void erase(int key) {
        root = _erase(root, key);
    }

    int _erase(int v, int key) {
        if(v == -1) return v;
        else if (nodes[v].key > key)nodes[v].left = _erase(nodes[v].left, key);
        else if (nodes[v].key < key)nodes[v].right = _erase(nodes[v].right, key);
        else {
            if(nodes[v].right == -1) {
                sz--;
                return nodes[v].left;
            } else if (nodes[v].left == -1) {
                sz--;
                return nodes[v].right;
            } else {
                // 小さくて最大
                int u = nodes[v].left;
                while(nodes[u].right != -1) {
                    u = nodes[u].right;
                }
                nodes[v].key = nodes[u].key;
                nodes[v].value = nodes[u].value;
                nodes[v].left = _erase(nodes[v]. left,nodes[u].key);
            }
        }
        return v;
    }

    bool contains(int key) {
        int v = root;
        while(v != -1) {
            if(nodes[v].key > key) v = nodes[v].left;
            else if (nodes[v].key < key) v = nodes[v].right;
            else return true;
        }
        return false;
    }
};