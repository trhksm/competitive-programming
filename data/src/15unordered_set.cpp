#include <bits/stdc++.h>
using namespace std;

struct MyUnorderedSet {
    int M = 10;
    vector<vector<int>> bucket;
    int sz = 0;

    MyUnorderedSet() : bucket(M) {}

    int _hash(int key) const {
        return (key%M + M)%M;
    }

    bool contains(int x) const {
        int b = _hash(x);
        for(const int& key : bucket[b]) {
            if(key == x) return true;
        }
        return false;
    }

    bool insert(int x) {
        int b = _hash(x);
        for(int& key : bucket[b]) {
            if(key == x) return false;
        }
        bucket[b].push_back(x);
        sz++;
        // if(sz > M) rehash(M*2);
        return true;
    }

    bool erase(int x) {
        int b = _hash(x);
        for(int i=0;i<(int)bucket[b].size();i++){
            if(bucket[b][i] == x) {
                bucket[b][i] = bucket[b].back();
                bucket[b].pop_back();
                sz--;
                return true;
            }
        }
        return false;
    }

    int size() const {
        return sz;
    }

    void rehash(int new_M) {
        if(new_M<=0)return;
        vector<int> tmp;
        for(auto& v : bucket) {
            for(int key : v) {
                tmp.push_back(key);
            }
        }
        M = new_M;
        bucket = vector<vector<int>>(M);
        for(int& key : tmp) {
            bucket[_hash(key)].push_back(key);
        }
    }
};