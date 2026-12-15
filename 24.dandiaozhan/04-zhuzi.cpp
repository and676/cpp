/*
题意：
给定 n 根相邻柱子的非负高度，每根柱子宽度为 1。
求柱状图中能够勾勒出的最大矩形面积。

核心招：
每根柱子被弹出时，以 height[cur] 作为矩形高度，
计算它能够向左右扩展出的最大宽度。

弹出 cur 后：
1. 新栈顶是左边界 left，栈空则 left = -1；
2. 遍历阶段右边界为 i，清算阶段右边界为 n；
3. 左右边界都不能放入矩形，因此宽度为：
   right - left - 1；
4. 用 height[cur] * (right - left - 1) 更新最大面积。

我的坑：
cur = st[--r] 同时完成两件事：
1. 取出栈顶保存的原数组下标；
2. 将该位置弹出栈。

不能写成 st[r--]，因为后减会先访问 st[r]，
而真正的栈顶位于 st[r - 1]。

弹出后还要重新检查 r > 0：
栈空时不能再读栈顶，left 必须设为 -1。

验证样例：
输入：
6
2 1 5 6 2 3
3
2 2 2

输出：
10
6
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;

int height[MAXN];
int st[MAXN];

int n, r;

int compute() {
    int ans = 0;
    r = 0;

    // 遍历阶段：当前 i 是弹出柱子的右边界
    for (int i = 0; i < n; i++) {
        while (r > 0 && height[st[r - 1]] >= height[i]) {
            // 取出栈顶保存的原数组下标，并将其弹出
            int cur = st[--r];

            // 弹出后检查是否还有新栈顶
            int left = r > 0 ? st[r - 1] : -1;
            int right = i;

            ans = max(ans, height[cur] * (right - left - 1));
        }

        st[r++] = i;
    }

    // 清算阶段：剩余柱子的右边界统一为 n
    while (r > 0) {
        int cur = st[--r];
        int left = r > 0 ? st[r - 1] : -1;
        int right = n;

        ans = max(ans, height[cur] * (right - left - 1));
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (cin >> n) {
        for (int i = 0; i < n; i++) {
            cin >> height[i];
        }

        cout << compute() << '\n';
    }

    return 0;
}