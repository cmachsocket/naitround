#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        string s;
        int k;
        cin >> s >> k;

        int n = s.size();
        vector<int> dp(k, -1);
        dp[0] = 0; // 空序列长度0，余数0

        for (char ch : s) {
            int d = ch - '0';
            vector<int> ndp = dp; // 不选当前数字（跳过）
            for (int r = 0; r < k; ++r) {
                if (dp[r] != -1) {
                    int nr = (r * 10 + d) % k;
                    ndp[nr] = max(ndp[nr], dp[r] + 1);
                }
            }
            dp.swap(ndp);
        }

        if (dp[0] > 0) {
            cout << n - dp[0] << "\n";
        } else {
            cout << "Not better than nait1988\n";
        }
    }

    return 0;
}
