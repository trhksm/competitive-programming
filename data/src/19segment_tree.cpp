#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long minimum;
    long long sum;
};

struct MySegmentTree {
    int N;
    int S;
    vector<Node> tree;
    // 1-origin
    // p = i/2;l = 2i; r = 2i+1;
    MySegmentTree(int n) {
        N = n;
        S = 1;
        while(S < n) S *= 2;
        tree.assign(2*S, e());
    }

    Node e() {
        return {LLONG_MAX, 0};
    }

    Node op(Node a, Node b) {
        return {
            a.minimum > b.minimum ? b.minimum : a.minimum,
            a.sum + b.sum,
        };
    }

    void build(const vector<Node>& a) {
        for(int i=0;i<N;i++) {
            tree[S+i] = a[i];
        }
        for(int i=S-1;i>=1;i--) {
            tree[i] = op(tree[2*i], tree[2*i+1]);
        }
    }

    void set(int p, Node x) {
        int i = S + p;
        tree[i] = x;
        while(i > 1) {
            i = i/2;
            tree[i] = op(tree[2*i], tree[2*i+1]);
        }
    }

    Node prod(int l, int r) {
        Node left_ans = e();
        Node right_ans = e();
        l+=S; r+=S;
        while(l < r) {
            if(l&1) left_ans = op(left_ans,tree[l++]);
            if(r&1) right_ans = op(tree[--r],right_ans);
            l/=2; r/=2;
        }
        return op(left_ans, right_ans);
    }
};