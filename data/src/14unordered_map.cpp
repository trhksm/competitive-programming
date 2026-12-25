#include <bits/stdc++.h>
using namespace std;

struct Entry {
    int key;
    long long value;
};

struct MyUnorderedMap {
    size_t M = 10;
    vector<vector<Entry>> bucket;
    int sz = 0;

    MyUnorderedMap() : bucket(M) {}

    size_t _hash(int key) {
        int m = M;
        return (key%m + m)%m;
    }

    long long* find(int key) {
        size_t b = _hash(key);
        for(Entry& e: bucket[b]) {
            if(e.key == key) return &e.value;
        }
        return nullptr;
    }

    void insert_or_assign(int key, long long value) {
        size_t b = _hash(key);
        for(Entry& e: bucket[b]) {
            if(e.key == key) {
                e.value = value;
                return;
            }
        }
        bucket[b].push_back({key, value});
        sz++;
    }

    long long& operator[](int key) {
        size_t b = _hash(key);
        for(Entry& e : bucket[b]) {
            if(e.key == key) return e.value;
        }
        bucket[b].push_back({key, 0});
        sz++;
        return bucket[b].back().value;
    }
};