//长方形必须以某一行做底的情况下的最大值
/*
题意：
给定一个仅包含字符 '0' 和 '1' 的二维矩阵，
求只包含 '1' 的最大矩形面积。

核心招：
数组压缩 + 柱状图最大矩形。

依次枚举每一行 i，强制矩形以该行作为底边。
height[j] 表示：以当前行为底，第 j 列向上连续 '1' 的高度。

每来到一行：
1. grid[i][j] == '0'：连续高度中断，height[j] = 0；
2. grid[i][j] == '1'：在原有连续高度上加一，height[j]++；
3. 整行更新完后，height 就压缩成了一张一维柱状图；
4. 调用柱状图最大矩形模板，并更新全局最大面积。

我的坑：
1. 多组数据之间必须清空 height，否则上一组积累的连续高度会残留。
   但只能在每组数据开始时清一次，不能每处理一行就清空，
   否则前面行积累的高度会丢失。
2. grid 读入的是字符，必须与 '0'、'1' 比较，而不是数字 0、1。
3. 遇到 '0' 清零是因为连续 '1' 已经中断；
   遇到 '1' 加一是因为当前行给同一列又接上了一个 '1'。
4. 复用柱状图模板时，处理的是当前行的 m 列，
   因此清算阶段的右边界是 m，不是矩阵行数 n。

验证样例：
输入：
4 5
10100
10111
11111
10010

输出：
6
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 201;

char grid[MAXN][MAXN];

int height[MAXN];
int st[MAXN];

int n, m, r;

// 求当前 height[0 ... m-1] 柱状图中的最大矩形面积
int largestRectangleArea() {
    int ans = 0;
    r = 0;

    for (int i = 0; i < m; i++) {
        while (r > 0 && height[st[r - 1]] >= height[i]) {
            int cur = st[--r];
            int left = r > 0 ? st[r - 1] : -1;
            int right = i;

            ans = max(ans, height[cur] * (right - left - 1));
        }

        st[r++] = i;
    }

    while (r > 0) {
        int cur = st[--r];
        int left = r > 0 ? st[r - 1] : -1;
        int right = m;

        ans = max(ans, height[cur] * (right - left - 1));
    }

    return ans;
}

int compute() {
    // 每组数据开始时清空一次，不能每行清空
    fill(height, height + m, 0);

    int ans = 0;

    for (int i = 0; i < n; i++) {
        // 强制矩形以第 i 行作为底边，压缩成高度数组
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '1') {
                height[j]++;
            } else {
                height[j] = 0;
            }
        }

        // 当前压缩结果是一张柱状图
        ans = max(ans, largestRectangleArea());
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (cin >> n >> m) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cin >> grid[i][j];
            }
        }

        cout << compute() << '\n';
    }

    return 0;
}