#include <bits/stdc++.h>
using namespace std;

template<int new_N>
struct MyBitset {
    int W;
    int N;
    int R;
    unsigned long long mask;
    vector<unsigned long long> data;

    MyBitset() {
        N = new_N;
        W = (N-1)/64 + 1;
        data = vector<unsigned long long>(W, 0);
        R = N % 64;
        mask = (R == 0) ? ~0ULL : (1ULL << R) - 1;
    }
    // q = i / 64;
    // r = i % 64;
    // data[q]のr(0-origin)ビット目

    void set(int i) {
        data[i/64] |= 1ULL << (i%64);
    }

    void reset(int i) {
        data[i/64] &= ~(1ULL << (i%64));
    }

    void flip(int i) {
        data[i/64] ^= (1ULL << (i%64));
    }

    bool test(int i) const {
        return (data[i/64] >> (i%64)) & 1ULL;
    }

    int count() const {
        int out = 0;
        for(int i=0;i<W;i++) {
            unsigned long long tmp = data[i];
            while(tmp != 0) {
                tmp &= tmp - 1;
                out++;
            }
        }
        return out;
    }

    MyBitset operator|(const MyBitset& other) const {
        MyBitset<new_N> out;
        for(int i=0;i<other.W;i++) out.data[i] = data[i] | other.data[i];
        return out;
    }

    MyBitset operator&(const MyBitset& other) const {
        MyBitset<new_N> out;
        for(int i=0;i<other.W;i++) out.data[i] = data[i] & other.data[i];
        return out;
    }

    MyBitset operator^(const MyBitset& other) const {
        MyBitset<new_N> out;
        for(int i=0;i<other.W;i++) out.data[i] = data[i] ^ other.data[i];
        return out;
    }

    MyBitset operator~() const {
        MyBitset<new_N> out;
        for(int i=0;i<W;i++) out.data[i] = ~data[i];
        out.data.back() &= mask;
        return out;
    }

    MyBitset operator/(const MyBitset& other) const {
        MyBitset<new_N> out;
        for(int i=0;i<other.W;i++) out.data[i] = data[i] & ~other.data[i];
        return out;
    }

    MyBitset operator<<(const int k) const {
        MyBitset<new_N> out;
        // n = a * 64 + b
        int a = k/64, b = k%64;
        for(int i=0;i < W;i++) {
            if(a+i < W) {
                out.data[a+i] |= data[i] << b;
                if (b != 0 && a+i+1 < W) out.data[a+i+1] |= data[i] >> (64 - b);
            }
        }
        out.data.back() &= mask;
        return out;
    }
    MyBitset operator>>(const int k) const {
        MyBitset<new_N> out;
        // n = a * 64 + b
        int a = k/64, b = k%64;
        for(int i=a;i < W;i++) {
            if(i-a >= 0) {
                out.data[i-a] |= data[i] >> b;
                if (b != 0 && i-a-1 >= 0) out.data[i-a-1] |= data[i] << (64 - b);
            }
        }
        return out;
    }
};