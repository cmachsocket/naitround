// A 数据生成器：随机小图，无重边无自环
// 第一张图由seed决定，第二张图1/3概率同第一张、2/3概率重新生成

#include <bits/stdc++.h>
#include <stdlib.h>
#include <time.h>
#define MAXN 100005
using namespace std;
int u[MAXN], v[MAXN];
// 生成 num_edges 条去重的边（无自环、无重复）写入 u[],v[]
void genEdges(int n, int m) {
    set<pair<int,int>> seen;
    int cnt = 0;
    while (cnt < m) {
        int a = rand() % n + 1;
        int b = rand() % n + 1;
        if (a == b) continue;
        if (a > b) swap(a, b);
        if (seen.count({a, b})) continue;
        seen.insert({a, b});
        u[cnt] = a;
        v[cnt] = b;
        cnt++;
    }
}

int main(int argc, char **argv)
{
    srand(time(NULL));

    int T = 1;
    
    printf("%d\n", T);
    for (int t = 0; t < T; t++)
    {
        int n = 2;  // 4~8 个节点
        int m = 3; // 0~15 条边
        // 第一张图
        cout << n << " " << m << "\n";
        genEdges(n, m);
        for (int i = 0; i < m; i++)
            cout << u[i] << " " << v[i] << "\n";

        // 第二张图：1/3概率同第一张，2/3概率重新生成
        cout << n << " " << m << "\n";
        // if (t || (rand() % 3 == 0)) {
        //     // 同第一张
        //     for (int i = m-1; i >= 0; i--)
        //         cout << u[i] << " " << v[i] << "\n";
        // } else {
            // 重新生成
            genEdges(n, m);
            for (int i = 0; i < m; i++)
                cout << u[i] << " " << v[i] << "\n";
        // }
    }
    return 0;
}
