// A 暴力版：枚举所有顶点排列，判定弱同构
// 弱同构：不关心具体哪条边，只关心度结构和邻居度分布
// 做法：枚举 1~n 的排列 perm，对 G1 的每个顶点 i，
//       按 perm[i] 映射到 G2 的顶点后检查边集合是否完全一致
// 复杂度 O(n! · E)，适合 n ≤ 8

#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n1, m1;
        cin >> n1 >> m1;
        vector<pii> e1(m1);
        for (int i = 0; i < m1; i++) cin >> e1[i].first >> e1[i].second;

        int n2, m2;
        cin >> n2 >> m2;
        vector<pii> e2(m2);
        for (int i = 0; i < m2; i++) cin >> e2[i].first >> e2[i].second;

        bool ok = false;

        if (n1 != n2 || m1 != m2) {
            ok = false;
        } else {
            // 构造邻接矩阵 for G2 (1-indexed)
            vector<vector<char>> adj2(n1 + 1, vector<char>(n1 + 1, 0));
            for (auto [u, v] : e2) {
                adj2[u][v] = adj2[v][u] = 1;
            }

            vector<int> perm(n1 + 1);
            perm[0] = 0;  // 关键：避免未初始化导致 next_permutation 行为未定义
            for (int i = 1; i <= n1; i++) perm[i] = i;  // perm[i] = G1 的顶点 i 映射到 G2 的哪个顶点

            do {
                bool match = true;
                for (auto [u, v] : e1) {
                    int pu = perm[u];
                    int pv = perm[v];
                    if (!adj2[pu][pv]) {
                        match = false;
                        break;
                    }
                }
                if (match) {
                    ok = true;
                    break;
                }
            } while (next_permutation(perm.begin(), perm.end()));
        }

        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}