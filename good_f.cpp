// 暴力版：枚举所有删除方案，找到删成 k 的倍数的最小删除数
// 适用于 |n| ≤ 20 的小数据

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    vector<string> answers;
    answers.reserve(T);

    while (T--) {
        string n;
        int k;
        cin >> n >> k;
        int len = n.size();

        // 枚举每个数字是删还是保留（2^len 枚举）
        int best = len + 5;
        int total = 1 << len;  // 2^len 种方案

        for (int mask = 0; mask < total; mask++) {
            // 跳过全删（空序列）
            int del = __builtin_popcount(mask);
            if (del == len) continue;

            // 用剩余数字构造新数（高位在前），用取模避免溢出
            int val_mod = 0;
            for (int i = 0; i < len; i++) {
                if (!(mask & (1 << i))) {  // 第 i 位没被删
                    val_mod = (val_mod * 10 + (n[i] - '0')) % k;
                }
            }


            if (val_mod == 0) {
                best = min(best, del);
            }
        }

        if (best > len) answers.push_back("Not better than nait1988");
        else answers.push_back(to_string(best));
    }

    for (const string& s : answers)
        cout << s << '\n';
    return 0;
}