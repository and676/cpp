/*
题意：
给定整数数组 arr，寻找 i < j 且 arr[i] <= arr[j] 的元组，
求最大宽度 j - i。不存在则返回 0。

核心招：
单调栈筛选候选左端点 + 从右往左结算。

第一阶段：
栈中保存可能成为最佳左端点的原数组下标。
只有 arr[i] 严格小于栈顶对应值时，才将 i 入栈。

如果栈顶对应值已经小于等于 arr[i]：
栈顶位置的下标更小，作为左端点不会比 i 差，
因此 i 没有入栈的必要。

第二阶段：
从右往左枚举右端点 j。
当栈顶候选左端点满足 arr[左端点] <= arr[j] 时：
1. 用 j - 左端点更新最大宽度；
2. 弹出该左端点。

弹出是安全的，因为当前 j 是该左端点之后能遇到的
最靠右的可用右端点，不可能再获得更大的宽度。

我的坑：
第二阶段循环写成 j > 0 时没有主动分析边界，只是顺手写的。
实际上 j = 0 左边没有任何位置，不能作为坡的右端点，
所以从 n - 1 枚举到 1 是正确的。
以后循环边界必须根据题意推导，不能靠顺手或猜测。

验证样例：
输入：
6
6 0 8 2 1 5
3
3 2 1

输出：
4
0
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 50001;

int arr[MAXN];
int st[MAXN];

int n, r;

int compute() {
    // 0 号位置先作为候选左端点
    st[0] = 0;
    r = 1;

    // 第一阶段：筛选候选左端点
    for (int i = 1; i < n; i++) {
        int top = st[r - 1];

        // 当前值严格更小，才可能成为更优左端点
        if (arr[top] > arr[i]) {
            st[r++] = i;
        }
    }

    int ans = 0;

    // 第二阶段：从右往左枚举右端点
    // j = 0 左边没有位置，不可能形成坡，因此只需枚举到 1
    for (int j = n - 1; j > 0; j--) {
        while (r > 0 && arr[st[r - 1]] <= arr[j]) {
            int left = st[--r];
            ans = max(ans, j - left);
        }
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