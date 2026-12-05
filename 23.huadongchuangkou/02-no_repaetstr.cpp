// 【无重复字符的最长子串】(LeetCode 3)
// 题意：给定字符串 s，求不含重复字符的最长子串长度。
// 输入格式：字符串 s，长度 n
//
// 核心招：滑动窗口。arr[c] 记录字符 c 上次出现的位置，
//         右端 r 每扩一格，左端 l = max(l, arr[s[r]] + 1) 直接跳过冲突，
//         同时更新 arr[s[r]] = r。每个字符只被扫一次，O(n)。
//
// 我的坑：数组两个维度要想清楚——
//         下标是字符：大小开字符集 256 就够，不是字符串长度；
//         值是位置：最大 1e5，必须用 int，char(-128~127) 会溢出。
//
// 验证样例：
//   输入：abcabcbb 8
//   输出：3   （"abc"）

#include <bits/stdc++.h>
using namespace std;

int arr[256];   // 下标：字符；值：上次出现的位置

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int n;
    cin >> s >> n;

    for (int i = 0; i < n; i++)
        arr[s[i]] = -1;         // 标记"还没出现过"

    int l = 0, ans = 0;
    for (int r = 0; r < n; r++)
    {
        l = max(l, arr[s[r]] + 1);   // 左端只右移，不回退
        ans = max(ans, r - l + 1);
        arr[s[r]] = r;
    }

    cout << ans;
    return 0;
}