// ============================================================
// 046 Code04：正数和负数个数相等的最长子数组
//
// 【题意】
//   无序数组（可正、可负、可 0），求"正数个数 = 负数个数"的
//   最长子数组的长度。
//
// 【核心招】±1 转化（本题唯一的新东西）
//   正数 → 1，负数 → -1，0 → 0。
//   转化后"正数个数 = 负数个数" 等价于 "子数组和为 0"，
//   直接接入 Code02 的骨架（aim = 0 的特例，查 sum 本身）。
//   信号：见到"两种东西个数相等 / 之差为定值"，先想 ±1 转化。
//
// 【我的坑】
//   初见时不知道"个数相等"怎么变成能算的条件——缺的正是
//   转化这一步。骨架其余部分（预放、先查后插、只记最早）
//   与 Code02 完全相同。
//
// 【表的语义】key = 前缀和，value = 最早出现的位置（最长版）
//   预放 firstPos[0] = 0：空前缀和在位置 0。
//
// 【验证】[3, -2, -5, 7] → 转化后 [1,-1,-1,1] → 答案 4
// ============================================================

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
int arr[MAXN];
int n;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n) {
        for (int i = 1; i <= n; i++) {
            int x;
            cin >> x;
            arr[i] = (x == 0) ? 0 : (x > 0 ? 1 : -1);  // ±1 转化
        }

        unordered_map<long long, int> firstPos;  // 前缀和 -> 最早位置
        firstPos[0] = 0;                         // 预放：空前缀和

        long long sum = 0;
        int ans = 0;
        for (int r = 1; r <= n; r++) {
            sum += arr[r];
            if (firstPos.count(sum)) {           // 先查：aim=0，查 sum 本身
                ans = max(ans, r - firstPos[sum]);
            } else {                             // 后插：只记最早，不覆盖
                firstPos[sum] = r;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
    return 0;
}
