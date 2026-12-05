// 【题意】n×m 矩阵，q 次询问子矩阵 (x1,y1)-(x2,y2) 的元素和048_01，
//        测试链接 https://leetcode.cn/problems/range-sum-query-2d-immutable/ ，此处为 ACM 输入版）
// 【核心招】升维 = 容斥升维。建表"加左、加上、减左上"：sum[i][j] += sum[i-1][j] + sum[i][j-1] - sum[i-1][j-1]；
//          查询"减上、减左、加回左上"：sum[x2][y2] - sum[x2][y1-1] - sum[x1-1][y2] + sum[x1-1][y1-1]。
//          第 0 行/列全 0 的 dummy 边框让边界格免特判（sum[0]=0 约定的二维版）。
// 【我的坑】内层 for 没写花括号，加工语句跑到循环外（j 已是 m+1）——写完循环先数花括号。
// 【验证样例】矩阵 1~9（3×3），询问 (1,1,2,2)/(2,2,3,3)/(1,1,3,3) → 12 / 28 / 45
#include <bits/stdc++.h>
using namespace std;

const int maxn = 1005;
int sum[maxn][maxn];   // sum[i][j] = (1,1) 到 (i,j) 的矩形和
int n, m, q;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> sum[i][j];   // 边读边加工，一趟成型（只依赖上方/左方，合法）
            sum[i][j] = sum[i][j] + sum[i][j - 1] + sum[i - 1][j] - sum[i - 1][j - 1];
        }
    }
    cin >> q;
    while (q--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        cout << sum[x2][y2] - sum[x2][y1 - 1] - sum[x1 - 1][y2] + sum[x1 - 1][y1 - 1] << '\n';
    }
    return 0;
}