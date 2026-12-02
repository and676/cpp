// ============================================================
// 046 Code03：和为 aim 的子数组【个数】（LeetCode 560 的 ACM 写法）
//
// 【题意】
//   无序数组（可正、可负、可 0），统计累加和恰好等于 aim 的
//   连续子数组有多少个。
//
// 【核心招】前缀和 + 哈希表
//   子数组 [l, r] 的和 = sum[r] - sum[l-1] = aim
//   移项 => sum[l-1] = sum[r] - aim
//   扫到 r 时问哈希表：sum-aim 这个前缀和之前出现过几次？
//   出现几次，就有几个以 r 结尾的合法子数组。
//
// 【表的语义】key = 前缀和的值，value = 出现次数
//   对比 Code02（最长版）：那边 value 是"最早位置"，只记第一次；
//   这边 value 是"次数"，每次出现都要 +1。
//
// 【我的坑】
//   1. 预放 cnt[0] = 1：空前缀和（一个数都没取）算出现 1 次，
//      否则会漏掉"从第 1 个数开始"的合法子数组；
//   2. 先查后插：aim = 0 时先插会把"自己"算进去；
//   3. 存和查必须是同一种量：key 存前缀和 sum，
//      不是数组元素本身（第一次写错就在这）。
//
// 【验证】arr = [1, 1, 1], aim = 2  =>  答案 2
// ============================================================

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, aim;
    cin >> n >> aim;

    unordered_map<long long, int> cnt;  // 前缀和 -> 出现次数
    cnt[0] = 1;                         // 预放：空前缀和

    long long sum = 0;  // 滚动前缀和（不开数组，够用且省内存）
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        sum += x;

        // 先查：sum-aim 出现过几次，就有几个以 i 结尾的合法子数组
        if (cnt.count(sum - aim)) {
            ans += cnt[sum - aim];
        }
        // 后插：当前前缀和登记一次（不存在的 key 会先自动插入 0，再 ++ 得 1）
        cnt[sum]++;
    }
    cout << ans << '\n';
    return 0;
}