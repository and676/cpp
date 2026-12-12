/*
题意：
给定一个可能含有重复值的数组，求每个位置左右两侧最近的、
值严格小于当前值的位置。不存在则为 -1，下标从 0 开始。

核心招：
单调栈存下标，维护栈内对应值严格递增。
位置 cur 被弹出时：
1. 弹出后的新栈顶就是 cur 的左侧答案；
2. 引发弹出的当前位置 i，暂记为 cur 的右侧答案。
遍历结束后清算栈内位置，右侧答案均为 -1。
相等值可能导致右侧答案不严格，最后从右往左继承修正。

我的坑：
1. 弹栈必须用 while 连续弹，用 if 只能弹出一个位置；
2. 栈里存的是下标，比较时必须写 arr[st[r - 1]]，不能拿下标和值比较；
3. 从右往左是“修正阶段”，不是“清算阶段”；
   它保证继承到的是最终右答案，所以一次 if 修正即可。

验证样例：
输入：
5
3 1 1 4 2

输出：
-1 1
-1 -1
-1 -1
2 4
2 -1
*/

#include <bits/stdc++.h>
using namespace std;

const int maxn = 1000002;

int arr[maxn];
int st[maxn];

// 本题存档使用第 1、2 列：1 为左答案，2 为右答案
int ans[maxn][3];

int n, r;

void compute() {
    r = 0;

    // 遍历阶段
    for (int i = 0; i < n; i++) {
        while (r > 0 && arr[st[r - 1]] >= arr[i]) {
            int cur = st[r - 1];
            r--;

            ans[cur][2] = i;
            ans[cur][1] = r > 0 ? st[r - 1] : -1;
        }
        st[r++] = i;
    }

    // 清算阶段：栈内位置的右侧都没有严格更小值
    while (r > 0) {
        int cur = st[r - 1];
        r--;

        ans[cur][2] = -1;
        ans[cur][1] = r > 0 ? st[r - 1] : -1;
    }

    // 修正阶段：相等值不能作为严格更小的右答案
    for (int i = n - 2; i >= 0; i--) {
        if (ans[i][2] != -1 && arr[ans[i][2]] == arr[i]) {
            ans[i][2] = ans[ans[i][2]][2];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (cin >> n) {
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }

        compute();

        for (int i = 0; i < n; i++) {
            cout << ans[i][1] << ' ' << ans[i][2] << '\n';
        }
    }

    return 0;
}