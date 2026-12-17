// 题目：LeetCode 239. 滑动窗口最大值
// 题意：大小为 k 的窗口每次向右移动一位，返回每个窗口中的最大值。
// 核心招：新下标更晚过期，且新值大于等于旧值，旧下标就永远不可能再成为最大值，
//         因此从队尾删除；队列下标递增、对应值递减，队首就是当前窗口最大值。
// 我的坑：把弹队尾条件记成“新值更大”，漏掉了相等的情况；
//         这里必须用 <=，相等时也删旧留新，因为新下标更晚过期。
// 验证样例：
// 输入：
// 8 3
// 1 3 -1 -3 5 3 6 7
// 输出：
// 3 3 5 5 6 7

#include <bits/stdc++.h>
using namespace std;

const int maxn = 100001;

int arr[maxn];
int q[maxn];
int ans[maxn];
int n, k;
int h, t;

void maxSlidingWindow() {
    h = t = 0;

    for (int i = 0; i < k - 1; i++) {
        while (h < t && arr[q[t - 1]] <= arr[i]) {
            t--;
        }
        q[t++] = i;
    }

    int m = n - k + 1;
    for (int l = 0, r = k - 1; l < m; l++, r++) {
        while (h < t && arr[q[t - 1]] <= arr[r]) {
            t--;
        }
        q[t++] = r;

        ans[l] = arr[q[h]];

        if (q[h] == l) {
            h++;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    maxSlidingWindow();

    int m = n - k + 1;
    for (int i = 0; i < m; i++) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';

    return 0;
}