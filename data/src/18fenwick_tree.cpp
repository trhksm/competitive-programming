#include <bits/stdc++.h>
using namespace std;

// Binary Indexed Tree
// bit[i] = a[i-lowbit(i), i) lowbit(i) = i & -i
/* usage : 初期化
    for (int i=1; i<=n; i++) {
        bit[i] = a[i-1];
    }
    for (int i=1; i<=n; i++) {
        int j = i + (i & -i);
        if(j <= n)bit[j] += bit[i];
    }
*/

struct MyFenwickTree {
    // 1-origin
    vector<long long> bit;
    int N;

    MyFenwickTree(int n) {
        bit = vector<long long>(n+1, 0);
        N = n;
    }

    // [0, r)
    long long prefix(int r) {
        long long ans = 0;
        int i = r;
        while(i > 0) {
            ans += bit[i];
            i -= i & -i;
        }
        return ans;
    }

    long long sum(int l, int r) {
        return prefix(r) - prefix(l);
    }

    void add(int p, long long x) {
        int i = p + 1;
        while(i <= N) {
            bit[i] += x;
            i += i & -i;
        }
    }

    void set(int p, long long x) {
        long long a = sum(p, p+1);
        add(p, x - a);
    }
};
