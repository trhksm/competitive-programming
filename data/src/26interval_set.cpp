#include <bits/stdc++.h>
using namespace std;

struct MyIntervalSet {
    map<long long, long long> seg; // L -> R [L, R)
    long long total = 0;

    bool contains(long long x) {
        auto it = seg.upper_bound(x);
        if(it == seg.begin()) return false;
        --it;
        return x < it->second;
    }

    void insert(long long l, long long r) {
        assert(l < r);
        auto it = seg.lower_bound(l);
        // 元々入っていたL,Rに対してL<l<=Rとなる可能性がある集合を探す(=は重ならないが、結合)
        if(it != seg.begin()) {
            auto p = prev(it);
            if(l <= p->second) {
                it = p;
            }
        }
        // L<=rの限り続ける(rを増やす) L==rは重なりないけど連結
        while (it != seg.end() && it->first <= r) {
            l = min(l, it->first); // 新しく追加する方をどんどん広げてく
            r = max(r, it->second);
            total -= it->second - it->first;
            it = seg.erase(it); // 元々入っていた方を消す+その次のイテレータ取得
        }
        seg[l] = r;
        total += r - l;
    }

    void erase(long long l, long long r) {
        assert(l < r);
        auto it = seg.lower_bound(l);
        // 元々入っていたL,Rに対してL<l<Rとなる可能性がある一番lが小さい集合を探す
        if(it != seg.begin()) {
            auto p = prev(it);
            if(p->second > l) {
                it = p;
            }
        }
        // L<rの限り続ける(rを増やす) L==rは重なりないため削除候補にならない
        while(it != seg.end() && it->first < r) {
            long long L = it->first;
            long long R = it->second;
            total -= it->second - it->first;
            it = seg.erase(it);
            if(L < l) insert(L,l);
            if(r < R) insert(r,R);
        }
    }

    long long size() {
        return total;
    }

    // 非負整数のうち集合に含まれていない最小の値
    long long mex() {
        auto it = seg.upper_bound(0);
        if(it == seg.begin()) return 0;
        --it;
        if(it->second <= 0) return 0;
        return it->second;
    }
};