// 【题意】洛谷 P4231 三步必杀：n 个位置初始全 0，m 次操作给 [l,r] 加上首项 s、末项 e 的等差数列，
//        输出全体异或和与最大值（空格分隔）。n≤1e7。
// 【测试链接】https://www.luogu.com.cn/problem/P4231
// 【核心招】二阶差分：差分的层数 = 数列变化的"阶数"。等差数列一阶差分是常数 d，所以二阶差分只剩 4 个非零点——
//          arr[l]+=s; arr[l+1]+=d-s; arr[r+1]-=d+e; arr[r+2]+=e;
//          两遍前缀和还原：第一遍得一阶差分（一段常数 d），第二遍得原数组。
// 【我的坑】1) 没读题就动手：本题没有初始数组，读 n 个数会把前 n 条操作吃掉。
//          2) d=(e-s)/(r-l)，分母写反符号就反——拿 s=1,e=7,l=2,r=4 手算 30 秒就能抓到。
//          3) 10^9×10^5 必爆 int，开 long long；n=1e7 时 sort 求 max 会 TLE，扫一遍打擂即可。
//          4) 算出 max 却输出 arr[n]——删 sort 时检查所有依赖它的地方。
// 【验证样例】输入: 5 1 / 2 4 1 7  → 数组 0 1 4 7 0，输出: 2 7（异或和 最大值）
#include <bits/stdc++.h>
using namespace std;

long long arr[10000010];   // 累加值可达 1e10，必须 long long；r+2 会到 n+2，多开两格
int n, m;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (m--) {
        long long l, r, s, e;
        cin >> l >> r >> s >> e;
        long long d = (e - s) / (r - l);
        arr[l] += s;
        arr[l + 1] += d - s;
        arr[r + 1] -= d + e;
        arr[r + 2] += e;
    }
    for (int i = 1; i <= n; i++)
        arr[i] = arr[i] + arr[i - 1];   // 第一遍：一阶差分
    long long mx = LLONG_MIN, ans = 0;  // mx 初值用 LLONG_MIN（值可能全负）
    for (int i = 1; i <= n; i++) {
        arr[i] = arr[i - 1] + arr[i];   // 第二遍：原数组
        mx = max(mx, arr[i]);
        ans ^= arr[i];
    }
    cout << ans << " " << mx;
    return 0;
}