#include <bits/stdc++.h>

using namespace std;
using ll = long long;
int max_n = 100000;
size_t first_sz = 100;
size_t sz = first_sz+1; // 次の作成場所index
vector<ll> value(max_n + 1);
vector<int> prv(max_n + 1);
vector<int> nxt(max_n + 1);
/*
value[0] = 0;
prv[0] = 0;
nxt[0] = 0;
sz++;
*/
// first番兵付き : value pre nxt
for (size_t i=0;i<first_sz;i++) {
    value[i] = (ll)i * i;
    nxt[i] = (i + 1) % (sz);
    prv[i] = (i + sz - 1) % (sz);
}

// pre[nex[i]] == nex[pre[i]] == i

// p(index) の後に value を入れる
void insert_after(int p, ll v) {
    // p x(value) q
    int q = nxt[p];
    
    // x
    value[sz] = v;
    prv[sz] = p;
    nxt[sz] = q;

    nxt[p] = sz;
    prv[q] = sz;

    sz++;
}

void erase(int x) {
    // p x q
    int p = prv[x];
    int q = nxt[x];

    prv[x] = -1;
    nxt[x] = -1;

    nxt[p] = q;
    prv[q] = p;
}

// all search
for(int i = nxt[0];i!=0;i=nxt[i]) {
    // value[i];
}