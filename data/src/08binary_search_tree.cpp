#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    int left;
    int right;
};

struct MyBinarySearchTree {
    vector<Node> nodes;
    int root = -1;

    int new_node(int key) {
        nodes.push_back({key,-1,-1});
        return nodes.size() - 1;
    }

    int find(int x) {
        int v = root;
        while(v != -1) {
            if(nodes[v].key == x) return v;
            else if (nodes[v].key < x) v = nodes[v].right;
            else v = nodes[v].left;
        }
        return v;
    }

    // v : (part) root
    // usage : BST.root = BST.insert(BST.root, x);
    int insert(int v, int x){
        if(v == -1) return new_node(x);
        else if (x < nodes[v].key) {
            int child = insert(nodes[v].left, x);
            nodes[v].left = child;
        } else if (x > nodes[v].key) {
            int child = insert(nodes[v].right, x);
            nodes[v].right = child;
        }
        return v;
    }

    // usage : BST.root = BST.erase(BST.root, x)
    int erase(int v, int x) {
        if (v == -1) return v;
        else if (x < nodes[v].key) {
            nodes[v].left = erase(nodes[v].left, x);
        } else if ( x > nodes[v].key) {
            nodes[v].right = erase(nodes[v].right, x);
        } else {
            if (nodes[v].right == -1) {
                return nodes[v].left;
            } else if (nodes[v].left == -1) {
                return nodes[v].right;
            } else {
                // x より大きい最小値(or x より小さい最大値)
                int u = nodes[v].right;
                while (nodes[u].left != -1) {
                    u = nodes[u].left;
                }
                nodes[v].key = nodes[u].key;
                nodes[v].right = erase(nodes[v].right, nodes[u].key);
            }
        }
        return v;
    }

    void inorder(int v) {
        if(v == -1) return;
        if(nodes[v].left != -1) {
            inorder(nodes[v].left);
        }

        // nodes[v] について処理

        if(nodes[v].right != -1) {
            inorder(nodes[v].right);
        }
    }

    // x 以上の最小値
    int lower_bound(int x) {
        int v = root;
        int ans = -1;
        while(v != -1) {
            if(nodes[v].key >= x) {
                if(ans == -1 || nodes[v].key < nodes[ans].key)ans = v;
                v = nodes[v].left;
            } else {
                v = nodes[v].right;
            }
        }
        return ans;
    }

    // x より大きい最小値
    int upper_bound(int x) {
        int v = root;
        int ans = -1;
        while(v != -1) {
            if(nodes[v].key > x) {
                if(ans == -1 || nodes[v].key < nodes[ans].key)ans = v;
                v = nodes[v].left;
            } else {
                v = nodes[v].right;
            }
        }
        return ans;
    }
};