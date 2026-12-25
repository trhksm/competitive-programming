#include <bits/stdc++.h>
using namespace std;

struct MyUnionFind {
    vector<int> parent_or_size;

    MyUnionFind(int n) {
        parent_or_size = vector<int>(n, -1);
    }

    int find(int x) {
        int p = x;
        while(parent_or_size[p] >= 0) {
            p = parent_or_size[p];
        }
        // 以下経路圧縮
        int k = x;
        int tmp;
        while(k != p) {
            tmp = parent_or_size[k];
            parent_or_size[k] = p;
            k = tmp;
        }
        return p;
    }

    bool same(int x, int y) {
        return find(x) == find(y);
    }

    bool unite(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        if(rx == ry) return false;
        // 以下Union by Size
        if(parent_or_size[rx] < parent_or_size[ry]) {
            // sizeは負の数よりrxの方がsizeが大きい
            parent_or_size[rx] += parent_or_size[ry];
            parent_or_size[ry] = rx; 
        } else {
            parent_or_size[ry] += parent_or_size[rx];
            parent_or_size[rx] = ry; 
        }
        return true;
    }
};