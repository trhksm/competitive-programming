#include <bits/stdc++.h>
using namespace std;

// default : 下側中央値
// max(L) <= min(R)
// default : L.size() - R.size()が0,か1
struct DynamicMedian {
    multiset<long long> L,R;
    // L : 小さい側 , R : 大きい側

    void insert(long long x) {
        if(L.empty() || x <= *L.rbegin())L.insert(x);
        else R.insert(x);
        balance();
    }

    bool erase(long long x) {
        if(L.empty()) return false;
        if(*L.rbegin() < x) {
            auto it = R.find(x);
            if(it == R.end()) return false;
            R.erase(it);
        } else {
            auto it = L.find(x);
            if(it == L.end()) return false;
            L.erase(it);
        }
        balance();
        return true;
    }

    void balance() {
        while(L.size() < R.size() || L.size() > R.size() + 1) {
            if(L.size() > R.size() + 1) {
                // Lの最大をRに移す
                auto it = prev(L.end());
                R.insert(*it);
                L.erase(it);
            } else {
                // Rの最小をLに移す
                auto it = R.begin();
                L.insert(*it);
                R.erase(it);
            }
        }
    }
    long long median() const {
        assert(!L.empty());
        return *L.rbegin();
    };

    int size() const {
        return L.size() + R.size();
    };
};