/*
题意：
给定整数数组 arr，求所有连续子数组的最小值之和。
答案对 1e9 + 7 取模。

核心招：
把“枚举所有子数组”转化为“统计每个元素作为最小值的贡献”。
cur 被弹出时：
1. 新栈顶是左边界 left，栈空则 left = -1；
2. 当前 i 或清算时的 n 是右边界 right；
3. 贡献为：
   (cur - left) * (right - cur) * arr[cur]。

>= 表示相等值也要弹出，把跨相等值的子数组统一交给
更右的相等元素统计，从而避免重复计算或遗漏。

我的坑：
1. 混用栈槽位和原数组下标：
   r - 1 是槽位，st[r - 1] 才是原数组下标。
   存档统一使用 cur = st[--r]，让 cur 直接表示原数组下标。
2. 访问栈顶前必须确认栈非空：
   弹出前用 r > 0 检查；弹出后再次检查 r > 0，
   若栈已空，left 必须设为 -1。

验证样例：
输入：
4
3 1 2 4
2
1 1

输出：
17
3
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 30001;
const long long MOD = 1000000007;

int arr[MAXN];
int st[MAXN];

int n, r;

long long compute() {
    long long ans = 0;
    r = 0;

    // 遍历阶段：当前 i 是弹出位置的右边界
    for (int i = 0; i < n; i++) {
        while (r > 0 && arr[st[r - 1]] >= arr[i]) {
            // cur 直接保存弹出的原数组下标
            int cur = st[--r];

            // 弹出后再次检查栈是否为空
            int left = r > 0 ? st[r - 1] : -1;

            long long contribution =
                1LL * (cur - left) * (i - cur) % MOD
                * arr[cur] % MOD;

            ans = (ans + contribution) % MOD;
        }

        st[r++] = i;
    }

    // 清算阶段：剩余位置的右边界统一为 n
    while (r > 0) {
        int cur = st[--r];
        int left = r > 0 ? st[r - 1] : -1;

        long long contribution =
            1LL * (cur - left) * (n - cur) % MOD
            * arr[cur] % MOD;

        ans = (ans + contribution) % MOD;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (cin >> n) {
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }

        cout << compute() << '\n';
    }

    return 0;
}