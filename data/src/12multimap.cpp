#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    long long id;
    string value;
    int left = -1;
    int right = -1;
};

// pair<int, long long> の比較

struct MyMultimap {
    vector<Node> nodes;
    int root = -1;
    int sz = 0;
    long long next_id = 0;

    int _new_node(int key, string value) {
        nodes.push_back({key, next_id, value, -1, -1});
        next_id++;
        sz++;
        return nodes.size() - 1;
    }

    void insert(int key , string value) {
        root = _insert(root, key, value);
    }

    int _insert(int v, int key, string value) {
        if(v == -1) return _new_node(key, value);
        else if (nodes[v].key < key) nodes[v].left = _insert(nodes[v].left, , key, value);
        else if (nodes[v].key > key) nodes[v].right = _insert(nodes[v].right, key, value);
        else if (nodes[v].id < next_id) nodes[v].left = _insert(nodes[v].left, key , value);
        else if (nodes[v].id > next_id) nodes[v].right = _insert(nodes[v].right, key , value);
        return v;
    }

    [int , int] equal_range(int key) {
        int l = lower_bound(key);
        int r = upper_bound(key);
        return [l, r];
    }

    int lower_bound(int key) {
        int v = root;
        int ans = -1;
        while(v != -1) {
            if(nodes[v].key <= key) {
                ans = v;
                v = nodes[v].left;
            } else {
                v = nodes[v].right;
            }
        }
        return ans;
    }

    int upper_bound(int key) {
        int v = root;
        int ans = -1;
        while(v != -1) {
            if(nodes[v].key < key) {
                ans = v;
                v = nodes[v].left;
            } else {
                v = nodes[v].right;
            }
        }
    }

}