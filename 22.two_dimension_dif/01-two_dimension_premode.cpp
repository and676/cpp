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


// 【题意】洛谷 P3397 地毯：n×n 地面全 0，m 次操作每次给矩形 (x1,y1)-(x2,y2) +1，
//        输出最终每格被盖次数。
// 【测试链接】https://www.luogu.com.cn/problem/P3397
// 【核心招】矩形 +k 不逐格加，二维差分打四个标记：主对角两点 (x1,y1)、(x2+1,y2+1) 是 +k，
//          副对角两点 (x1,y2+1)、(x2+1,y1) 是 -k；攒完一趟二维前缀和还原。
//          角落 +k 的本质：两个刹车的覆盖区在 (x2+1,y2+1) 重叠，被多刹一次，+k 补偿多减的那次。
//          口诀：启动正、刹车负、角落补偿正。
// 【我的坑】角落符号写成 -=k（应为 +=k）——符号记不准就手推 n=3 单操作样例，(3,3) 应该是 0。
// 【验证样例】输入: 3 2 / 1 1 2 2 / 2 2 3 3  → 输出: 1 1 0 / 1 2 1 / 0 1 1
#include <bits/stdc++.h>
using namespace std;

const int maxn = 1002;   // 标记打到 (x2+1, y2+1) 会到 n+1，开 n+2
int d[maxn][maxn];
int n, m;

// 给矩形 (x1,y1)-(x2,y2) 整体 +k
void add(int x1, int y1, int x2, int y2, int k) {
    d[x1][y1] += k;
    d[x1][y2 + 1] -= k;
    d[x2 + 1][y1] -= k;
    d[x2 + 1][y2 + 1] += k;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (m--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        add(x1, y1, x2, y2, 1);
    }
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            d[i][j] += d[i][j - 1] + d[i - 1][j] - d[i - 1][j - 1];   // 二维前缀和还原
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            cout << d[i][j] << ' ';
        cout << '\n';
    }
    return 0;
}