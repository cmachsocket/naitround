// 小数据生成器：对拍专用，n≤2000, q≤2000
#include <bits/stdc++.h>
#include <chrono>
using namespace std;

int main(int argc, char** argv) {
    unsigned int seed = argc > 1 ? atoi(argv[1]) : (unsigned int)chrono::steady_clock::now().time_since_epoch().count();
    mt19937 rng(seed);

    int n = 2000;
    int q = 2000;
    int k = rng() % min(n, 50) + 1;
    int ma = 100000;

    cout << n << " " << q << " " << k << "\n";

    for (int i = 1; i <= n; i++) {
        cout << (rng() % ma + 1);
        if (i < n) cout << " ";
    }
    cout << "\n";

    for (int i = 0; i < q; i++) {
        int op = rng() % 3 + 1;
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
            int nk = rng() % min(n, 50) + 1;
            cout << op << " " << nk << "\n";
        }
    }

    return 0;
}
