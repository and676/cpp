// 【最小覆盖子串】(LeetCode 76)
// 题意：给定 s 和 target，求 s 中包含 target 所有字符的最短子串。
// 输入格式：s target n m
//
// 核心招：欠债表模型。arr[c] < 0 表示还欠几个字符 c，debt 为总欠债数。
//         右端 r 收字符：arr[s[r]]++，若收之前 < 0 说明还得上，debt--。
//         debt == 0 时窗口合法：左端把盈余字符(arr>0)全吐出，再更新答案。
//         关键不变量：加入(++)与还债(--)方向必须相反配套。O(n)。
//
// 我的坑：
//   1. 欠债名单要用 target 建，别用 s 的前 m 个字符；
//   2. 加入/收缩的增减方向必须相反，同向债越还越多；
//   3. 更新答案必须包在 debt==0 里，不合法窗口不能抢答；
//   4. 输出从 start 起共 ans 个字符：i < start + ans（不是 -1）。
//
// 验证样例：
//   输入：ADOBECODEBANC ABC 13 3
//   输出：BANC

#include <bits/stdc++.h>
using namespace std;

int arr[256];   // 下标：字符；值：负数=还欠几个，正数=盈余几个

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, target;
    int n, m;
    cin >> s >> target >> n >> m;

    int debt = m;
    for (int i = 0; i < m; i++)
        arr[target[i]]--;        // 建欠债名单

    int l = 0, ans = INT_MAX, start = 0;
    for (int r = 0; r < n; r++)
    {
        if (arr[s[r]]++ < 0)     // 收进来的字符还得上债
            debt--;
        if (debt == 0)           // 只有合法窗口才能更新答案
        {
            while (arr[s[l]] > 0)   // 左端吐出盈余字符
                arr[s[l++]]--;
            if (r - l + 1 < ans)
            {
                ans = r - l + 1;
                start = l;
            }
        }
    }

    if (ans != INT_MAX)
        for (int i = start; i < start + ans; i++)
            cout << s[i];
    return 0;
}