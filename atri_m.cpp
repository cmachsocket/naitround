// D 数据生成器：随机小规模数据，适合暴力对拍
// n ≤ 100（小数据），q ≤ 50，k ≤ n

#include <bits/stdc++.h>
#include <chrono>
using namespace std;

int main(int argc, char** argv) {
    unsigned int seed = argc > 1 ? atoi(argv[1]) : (unsigned int)chrono::steady_clock::now().time_since_epoch().count();
    mt19937 rng(seed);

    int n = 100000;      // 10~39 个数
    int q = 100000;      // 10~39 次操作
    int k = rng() % min(n, 300) + 1; // k ≤ 300
    int ma= 100000;
    cout << n << " " << q << " " << k << "\n";

    // a[i]: 1~9
    for (int i = 1; i <= n; i++) {
        cout << (rng() % ma + 1);
        if (i < n) cout << " ";
    }
    cout << "\n";

    int op3_cnt = 0;
    int max_op3 = 0;
    for (int i = 0; i < q; i++) {
        int op = rng() % 3 + 1;
        // 限制 op3 次数不超过 max_op3
        if (op == 3 && op3_cnt >= max_op3) {
            op = rng() % 2 + 1; // 改成 op1 或 op2
        }
        if (op == 3) op3_cnt++;
        if (op == 1) {
            int L = rng() % n + 1;
            int R = rng() % n + 1;
            if (L > R) swap(L, R);
            int x = rng() % ma + 1;
            cout << op << " " << L << " " << R << " " << x << "\n";
        } else if (op == 2) {
            int L = rng() % n + 1;
            int R = rng() % n + 1;
            if (L > R) swap(L, R);
            cout << op << " " << L << " " << R << "\n";
        } else {
            int nk = rng() % min(n, 300) + 1;
            cout << op << " " << nk << "\n";
        }
    }

    return 0;
}