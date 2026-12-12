/*
题意：
给定每天的温度，求每一天之后还要等多少天才会出现更高温度。
如果之后不会出现更高温度，答案为 0。

ACM 输入：
每组数据第一行为 n，第二行为 n 个温度，多组数据读到 EOF。
每组答案输出一行。

核心招：
栈里存放仍未找到更高温度的日期下标。
先想“当前元素能让哪些旧位置确定答案”，再决定弹栈条件：
当前温度严格更高时，栈顶旧日期的答案就能确定为 i - cur，
因此使用 < 弹栈，相等温度不弹。

我的坑：
没有理解 fill(ans, ans + n, 0) 的意义。
全局数组只会在程序启动时自动清零一次，多组数据会残留旧答案。
本题只给被弹出的位置赋值，其余位置的答案保持 0，
因此每组数据开始前都必须重新初始化 ans。

验证样例：
输入：
8
73 74 75 71 69 72 76 73

输出：
1 1 4 2 1 1 0 0
*/

#include <bits/stdc++.h>
using namespace std;

const int maxn = 100001;

int nums[maxn];
int st[maxn];
int ans[maxn];

int n, r;

void compute() {
    r = 0;

    // 多组数据下清除旧答案；未被弹出的位置保持为 0
    fill(ans, ans + n, 0);

    for (int i = 0; i < n; i++) {
        // 当前温度严格更高时，为旧日期结算答案
        while (r > 0 && nums[st[r - 1]] < nums[i]) {
            int cur = st[--r];
            ans[cur] = i - cur;
        }

        // 当前日期暂时没有找到更高温度
        st[r++] = i;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (cin >> n) {
        for (int i = 0; i < n; i++) {
            cin >> nums[i];
        }

        compute();

        for (int i = 0; i < n; i++) {
            if (i > 0) {
                cout << ' ';
            }
            cout << ans[i];
        }
        cout << '\n';
    }

    return 0;
}