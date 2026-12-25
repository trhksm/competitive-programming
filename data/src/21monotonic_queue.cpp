#include <bits/stdc++.h>
using namespace std;

struct MyMonotonicQueue {
    vector<long long> a;
    int n;
    int k;

    MyMonotonicQueue(vector<long long> a, int k) : a(a), n(a.size()), k(k) {}

    vector<long long> solve() {
        vector<long long> ans; // default : min
        deque<int> dq;
        for(int i=0;i<n;i++) {
            // 一番古い添字が範囲外(幅の外) になっていないか確認
            while(!dq.empty() && dq.front() < i - k + 1) {
                dq.pop_front();
            }

            // 新しい値によって不要になったゆるい条件を削除
            // default : 新しい値よりも大きければminの時不要
            while(!dq.empty() && a[dq.back()] >= a[i]) {
                dq.pop_back();
            }

            dq.push_back(i);

            // kの範囲が確保できているなら保存(単調性から一番前)
            if (i >= k - 1) ans.push_back(a[dq.front()]);
        }
        return ans;
    }
};