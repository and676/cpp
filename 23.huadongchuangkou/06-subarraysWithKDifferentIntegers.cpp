// 题意：给定正整数数组 arr 和 k，统计有多少个子数组恰好包含 k 种不同整数
// 测试链接 : https://leetcode.cn/problems/subarrays-with-k-different-integers/
//
// 核心招：恰好 k 种直接做不出来，转成「至多 k」减「至多 k−1」，至多 k 用滑窗统计
//         滑窗三步：定不变量（退出 while 时种数 ≤ limit）→ 循环条件 = 破坏条件
//         （collect > limit）→ 答案累加只依赖不变量（ans += r-l+1）
// 我的坑：① 全局 k（目标）和窗口种数混用一个变量，还写进 collect++
//         ② 缩窗条件写成 collect > k 而不是 > limit，第二次调用 limit=k-1 直接失效
//         ③ 循环条件想不出来——其实先钉不变量，条件就是它的破坏条件
// 验证样例：[1,2,1,2,3] k=2 → 7
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 20001;

int arr[MAXN];
int n, k;

// arr 中有多少子数组，数字种类不超过 limit
int numsofmostkinds(int limit)
{
    int cnts[MAXN] = {0};
    int collect = 0;
    int ans = 0;
    for (int l = 0, r = 0; r < n; r++)
    {
        if (++cnts[arr[r]] == 1)
            collect++;
        while (collect > limit)
        {
            if (--cnts[arr[l++]] == 0)
                collect--;
        }
        ans += r - l + 1;
    }
    return ans;
}

int solution()
{
    return numsofmostkinds(k) - numsofmostkinds(k - 1);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 0; i < n; i++)
        cin >> arr[i];
    cout << solution() << '\n';
    return 0;
}