// 【题意】LeetCode 2132 用邮票贴满网格（ACM 输入版）：n×m 的 0/1 矩阵，邮票尺寸 h×w，
//        邮票必须完整在矩阵内、不许盖任何 1、可重叠、数量不限。能否盖住所有 0？输出 yes/no。
// 【测试链接】https://leetcode.cn/problems/stamping-the-grid/
// 【核心招】一读一写分家：前缀和管"读"（query 查区域和==0 判能不能贴），差分管"写"（add 打标记
//          记贴了几层），原矩阵 grid 全程只读——"能不能贴"永远依赖原始数据，直接改会污染判据。
//          三个数组各司其职：grid(判据) → sum(查询) → diff(计数)，最后逐格对账。
// 【我的坑】1) add 参数顺序连错三轮：实参形参按位置对应，不认名字——声明/调用/函数体三者顺序必须一致。
//          2) h/w 行列方向搞反：h 管行跨度、w 管列跨度，右下角 (i+h-1, j+w-1)。
//          3) query 守卫用 >= 把单格区间误判为空（w=1 或 h=1 时全崩），空区间是 x1>x2 用 >。
// 【验证样例】3 3 2 2 全 0 → yes；3 3 2 2 中心为 1 → no（每个 2×2 都压中心的 1，一张贴不了）
#include <bits/stdc++.h>
using namespace std;

const int maxn = 1005;
int grid[maxn][maxn];   // 原矩阵（只读）
int sum[maxn][maxn];    // 二维前缀和（查"能不能贴"）
int diff[maxn][maxn];   // 差分数组（记"贴了几层"）
int n, m, h, w;

// 子矩阵和；空区间（x1>x2 或 y1>y2）返回 0
int query(int x1, int y1, int x2, int y2) {
    if (x1 > x2 || y1 > y2) return 0;
    return sum[x2][y2] - sum[x2][y1 - 1] - sum[x1 - 1][y2] + sum[x1 - 1][y1 - 1];
}

// diff 上矩形 +1
void add(int x1, int y1, int x2, int y2) {
    diff[x1][y1] += 1;
    diff[x1][y2 + 1] -= 1;
    diff[x2 + 1][y1] -= 1;
    diff[x2 + 1][y2 + 1] += 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> h >> w;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            cin >> grid[i][j];
            sum[i][j] = grid[i][j] + sum[i][j - 1] + sum[i - 1][j] - sum[i - 1][j - 1];
        }
    // 枚举邮票左上角：必须完整在矩阵内 → i≤n-h+1, j≤m-w+1
    for (int i = 1; i <= n - h + 1; i++)
        for (int j = 1; j <= m - w + 1; j++)
            if (query(i, j, i + h - 1, j + w - 1) == 0)   // 区域内无 1，能贴
                add(i, j, i + h - 1, j + w - 1);
    // 还原 diff 并对账
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            diff[i][j] += diff[i][j - 1] + diff[i - 1][j] - diff[i - 1][j - 1];
            if (grid[i][j] == 0 && diff[i][j] == 0) {
                cout << "no";
                return 0;
            }
        }
    cout << "yes";
    return 0;
}