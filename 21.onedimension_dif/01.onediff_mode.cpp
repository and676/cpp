// 【题意】n 个位置初始有值，s 次操作每次给 [l,r] 整体 +m，输出最终数组
//        
//         测试链接 https://leetcode.cn/problems/corporate-flight-bookings/）
// 【核心招】区间加不逐格加：差分数组上 d[l]+=m、d[r+1]-=m 打标记，攒到最后统一一次前缀和还原。
//          前缀和与差分互为逆运算——先打标后还原，顺序反了全错。
//          关键细节：初始数组不是差分数组！要先原地差分（从后往前 arr[i]-=arr[i-1]），
//          把初值转成"标记"，后面的操作才能和它们叠加。
// 【我的坑】1) 前缀和写进询问循环、原地改 arr——标记打在已还原的数组上：差分是"攒一波再结算"。
//          2) 差分数组要多开一格（r+1 会碰到 n+1）。
//          3) 漏掉"初始数组先差分"这步，初值被前缀和累加（1 2 3 错算成 6 8 11）——
//             存档前的验证样例抓出来的，样例跑不过绝不存档。
// 【验证样例】输入: 3 1 / 1 2 3 / 1 3 5  → 输出: 6 7 8
#include <bits/stdc++.h>
using namespace std;

int arr[100002];   // 差分数组要比 n 多开一格以上

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; i++)
        cin >> arr[i];
    for (int i = n; i >= 1; i--)
        arr[i] -= arr[i - 1];   // 初始数组原地变差分（必须从后往前！）
    while (s--) {
        int l, r, m;
        cin >> l >> r >> m;
        arr[l] += m;        // l 处启动
        arr[r + 1] -= m;    // r+1 处刹车
    }
    for (int i = 1; i <= n; i++) {
        arr[i] = arr[i] + arr[i - 1];   // 统一还原一次
        cout << arr[i] << ' ';
    }
    return 0;
}