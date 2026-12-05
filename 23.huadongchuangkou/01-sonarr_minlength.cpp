// 【长度最小的子数组】
// 题意：给定 target 和长度为 n 的正整数数组，
//       求和 >= target 的最短连续子数组长度，不存在输出 0。
// 输入格式：target n，接下来 n 个数
//
// 核心招：滑动窗口。外层循环变量是右端点（在滑的一端），
//         每轮"先处理"（sum += 新元素），"后判断"（while 收缩左端 + 更新答案）。
//         每个元素只进出窗口一次，O(n)。
//
// 我的坑：ans 初始化成 0 会让 min(ans, len) 永远等于 0；
//         必须初始化成 INT_MAX，输出前判断 ans == INT_MAX 时输出 0。
//
// 验证样例：
//   输入：7 6
//         2 3 1 2 4 3
//   输出：2   （子数组 [4,3]）

#include <bits/stdc++.h>
using namespace std;

int nums[100002];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int target, n;
    cin >> target >> n;
    for (int i = 0; i < n; i++)
        cin >> nums[i];

    int l = 0, ans = INT_MAX;
    int sum = 0;
    for (int i = 0; i < n; i++)   // i 是右端点：在滑的一端
    {
        sum += nums[i];           // 先处理
        while (sum - nums[l] >= target)
            sum -= nums[l++];     // 左端能收就收
        if (sum >= target)        // 后判断
            ans = min(ans, i - l + 1);
    }

    cout << (ans == INT_MAX ? 0 : ans);
    return 0;
}