// 【题意】湖泊有 m 个位置(1~m)，n 个"朋友"依次落水：体积 v 的人在 x 落水，激起的水波覆盖
//        [x-3v+1, x+3v-1]，形状为四段折线：1→v 上坡、v-1→-v 过落水点(负谷)、-v+1→v 上坡、v-1→1 下坡。
//        输出 1~m 每个位置的最终水位（左程云 class047 Code03_WaterHeight，n≤1e6, m≤1e6, v≤1e4）
// 【核心招】波形 = 四段等差数列（落水点是负谷，两段直线画不出"峰→谷→峰"），每段二阶差分四标记；
//          下标会到 -3 万：整体 +OFFSET 平移坐标系（平移的是映射不是数组），差分/前缀和只关心相对位置故公式不变；
//          段间首尾相接：下一段起点 = 上一段终点 + 1，首项"接着走一步"。
// 【我的坑】闭区间分段共享端点，接缝位置被两段各加一次（值翻倍）——分段打标前先问"接缝处被加几次"；
//          曾把末项 e 传成位置坐标：e 是"值"不是"下标"，e = s + d*(r-l) 可自检。
// 【验证样例】输入: 1 10 / 1 5  → 输出: 0 0 1 0 -1 0 1 0 0 0
//             输入: 2 10 / 2 6 / 3 1  → 输出: -2 0 0 0 0 0 2 2 2 2
#include <bits/stdc++.h>
using namespace std;

const int maxn = 1000001;
const int offset = 30002;                 // 左/右溢出保护：x-3v+1 最低约 -29998
long long arr[offset + maxn + offset];    // 累计水位可达 1e10，long long
int n, m;

// 在 [l,r] 上叠加首项 s、末项 e、公差 d 的等差数列（二阶差分四标记）
void add(int l, int r, long long s, long long e, long long d) {
    arr[l + offset] += s;
    arr[l + offset + 1] += d - s;
    arr[r + offset + 1] -= d + e;
    arr[r + offset + 2] += e;
}

void fall(int v, int i) {
    add(i - 3 * v + 1, i - 2 * v, 1, v, 1);        // 段①：1 → v，上坡
    add(i - 2 * v + 1, i, v - 1, -v, -1);          // 段②：v-1 → -v，过落水点负谷
    add(i + 1, i + 2 * v, -v + 1, v, 1);           // 段③：-v+1 → v，上坡
    add(i + 2 * v + 1, i + 3 * v - 1, v - 1, 1, -1); // 段④：v-1 → 1，下坡
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (n--) {
        int v, i;
        cin >> v >> i;
        fall(v, i);
    }
    for (int p = 1; p <= offset + m; p++)
        arr[p] += arr[p - 1];   // 第一遍：一阶差分
    for (int p = 1; p <= offset + m; p++)
        arr[p] += arr[p - 1];   // 第二遍：水位
    cout << arr[1 + offset];    // 正式位置 1~m 对应下标 offset+1 ~ offset+m
    for (int p = 2 + offset; p <= m + offset; p++)
        cout << ' ' << arr[p];
    cout << '\n';
    return 0;
}