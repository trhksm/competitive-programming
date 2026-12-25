#include <bits/stdc++.h>
using namespace std;

struct MonotonicStack {
    // default : 自分より左かつ、自身より大きい値の添字
    vector<long long> a;
    int n;
    // stockされた添え字は単調増加、対応する値は単調変化
    // vector<int> st;

    MonotonicStack(const vector<long long>& o) : a(o), n((int)a.size()) {}

    vector<int> solve() const {
        vector<int> st,ans;
        ans.assign(n, -1);
        for(int i=0;i<n;i++) {
            // 調べている値よりゆるい条件のものを消す(stは添字)
            //default : 自身以下のものは以降使われない
            while (!st.empty() && a[st.back()] <= a[i]) {
                st.pop_back();
            }

            // 残った最後が条件を満たすものの添字(なければ-1)
            if(!st.empty()) ans[i] = st.back();

            //自身を追加
            st.push_back(i);
        }
        return ans;
    }

    vector<int> solve_both_side() const {
        // [L, R) default : 自身より大きい値を含まない範囲
        vector<int> st,ans;
        vector<int> L, R(n, n);
        L = solve();
        ans.assign(n, -1);
        for(int i=n-1;i>=0;i--) {
            // 調べている値よりゆるい条件のものを消す(stは添字)
            //default : 自身以下のものは以降使われない
            while (!st.empty() && a[st.back()] <= a[i]) {
                st.pop_back();
            }

            // 残った最後が条件を満たすものの添字(なければa.size)
            if(!st.empty()) R[i] = st.back();

            //自身を追加
            st.push_back(i);
        }
        for(int i=0;i<n;i++) {
            L[i] += 1;
            ans[i] = R[i] - L[i];
        }
        return ans;
    }
};
