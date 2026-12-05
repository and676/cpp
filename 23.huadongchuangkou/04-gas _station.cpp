// 【加油站】(LeetCode 134)
// 题意：环形路 n 个加油站，gas[i] 供油、cost[i] 耗油，油箱无限、空箱出发，
//       求能绕环一周的唯一起点，无解输出 -1。
//
// 核心招：余量数组上的滑窗 + 贪心跳起点。
//         diff[i] = gas[i] - cost[i]，环形展开用 r%n 取真实下标。
//         外层管起点 l，内层管探测指针 r：累计余量非负就扩，扩满 n 格返回 l；
//         撑不住时 l 直接跳 r+1——因沿途处处非负，中间起点只会更差。O(n)。
//
// 我的坑：
//   1. 外层循环变量 = 每轮失败要换的东西（起点 l），r 归内层管；
//   2. r 必须初始化为 0，垃圾值会污染第一次比较；
//   3. "转满一圈"的判定要放在内层、加下一站之前——外层更新会销毁证据；
//   4. 所有起点失败要输出 -1，别忘了循环结束后的兜底。
//
// 验证样例：
//   输入：5
//         1 2 3 4 5
//         3 4 5 1 2
//   输出：3
//   输入：3
//         2 3 4
//         3 4 3
//   输出：-1

#include <bits/stdc++.h>
using namespace std;

int n;
int gas[100002], cost[100002];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 0; i < n; i++) cin >> gas[i];
    for (int i = 0; i < n; i++) cin >> cost[i];

    for (int l = 0, r = 0, sum; l < n; l = r + 1, r = l)
    {
        sum = 0;                      // 换起点，余量清零
        while (r - l <= n)
        {
            if (r - l == n)           // 扩满 n 格：转满一圈（先于加站判断！）
            {
                cout << l;
                return 0;
            }
            if (sum + gas[r % n] - cost[r % n] < 0)
                break;                // 撑不住：交给外层 l = r+1
            sum += gas[r % n] - cost[r % n];
            r++;
        }
    }

    cout << -1;                       // 所有起点失败
    return 0;
}