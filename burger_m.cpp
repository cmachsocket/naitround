// C 数据生成器：随机小树
// N ≤ 15（小数据），X ≤ 30

#include <bits/stdc++.h>
#include <cstdlib>
#include <ctime>
using namespace std;

int main(int argc, char** argv) {
    srand(time(NULL));
    int N = 7;        // 4~15 个节点
    int X = 8;        // 5~24 目标值
    
    cout << N << " " << X << "\n";
    
    // a[i]: 1~3
    cout<<1<<" ";
    for (int i = 2; i <= N; i++) {
        cout << (rand() % 3 + 1);
        if (i < N) cout << " ";
    }
    cout << "\n";
    
    // 构造一棵树：每个节点 i (i≥2) 的父亲是 1~(i-1) 中的随机一个
    for (int i = 2; i <= N; i++) {
        int p = rand() % (i - 1) + 1;
        cout << p;
        if (i < N) cout << "\n";
    }
    // for(int i=2;i<=N;i++){
    //     cout<< i-1 <<"\n";
    // }
        
    return 0;
}