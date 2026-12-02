// ============================================================
// 046 Code05：表现良好的最长时间段（LeetCode 1124）
//
// 【题意】
//   hours[i] > 8 的日子是"劳累的一天"；一个连续时间段若
//   劳累天数 > 不劳累天数，叫"表现良好"。求最长长度。
//
// 【核心招】
//   1. ±1 转化（沿用 Code04）：>8 → 1，否则 → -1，
//      "劳累 > 不劳累" 等价于 "子数组和 > 0"；
//   2. "和 > 0" = "存在比当前小的前缀和" = 查 sum-1：
//      前缀和每步只走 ±1，要想到达 sum-2 必先路过 sum-1，
//      所以 sum-1 的最早位置就是最优配对，一个不漏；
//   3. num > 0 时整段 [1..i] 合法，直接 ans = i。
//
// 【我的坑】
//   1. 转化 arr[i] 算了，累加却写成 num += x（原始工时）——
//      转化后的值才参与运算；
//   2. mp[num-1] 裸用 []：key 不存在会顺手插入 0，
//      必须先 count 再取值。
//
// 【备注】这题无需预放 mp[0]=0：num<=0 时查询目标 num-1
//   恒 <= -1 查不到 0；整段合法由 num>0 分支接管。
//
// 【验证】[9,9,6,0,6,6,9] → [1,1,-1,-1,-1,-1,1] → 答案 3
// ============================================================

#include <bits/stdc++.h>
using namespace std;

int arr[100001];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    unordered_map<int, int> firstPos;  // 前缀和 -> 最早出现位置
    int num = 0, ans = 0;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        arr[i] = (x > 8) ? 1 : -1;   // ±1 转化
        num += arr[i];               // 累加的是转化后的值！

        if (num > 0) {
            ans = i;                                // 整段 [1..i] 都良好
        } else if (firstPos.count(num - 1)) {       // 先查：带 count 守卫
            ans = max(ans, i - firstPos[num - 1]);
        }
        if (!firstPos.count(num)) {                 // 后插：只记最早
            firstPos[num] = i;
        }
    }
    cout << ans << '\n';
    return 0;
}