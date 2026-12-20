#include <bits/stdc++.h>
using namespace std;

int n, q, k;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q >> k;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    while (q--) {
        int op; cin >> op;
        if (op == 1) {
            int L, R, x; cin >> L >> R >> x;
            for (int i = L; i <= R; i++) a[i] = x;
        } else if (op == 2) {
            int L, R; cin >> L >> R;
            long long ans = 0;
            for (int i = L; i <= R - k + 1; i++) {
                int mx = a[i];
                for (int j = 1; j < k; j++) mx = max(mx, a[i + j]);
                ans += mx;
            }
            cout << ans << '\n';
        } else {
            cin >> k;
        }
    }

    return 0;
}
