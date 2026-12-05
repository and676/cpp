#include <bits/stdc++.h>
using namespace std;

// 最强祝福力场（LeetCode CN: xepqZ5，左程云 class048 Code05）
// 题意：n 个正方形力场，forceField[i] = [x, y, side]，覆盖以 (x,y) 为中心、
//       边长为 side 的正方形（边缘算覆盖）。求任意一点被覆盖次数的最大值。
//
// 核心招：值太大当不了下标，但值的个数少（边界坐标最多 2n 个）
//        → 收集所有边界坐标，排序去重发编号，之后全程用编号当下标（离散化），
//          无限平面压成 2n×2n 网格，套二维差分 + 前缀和取 max。
//        坐标乘 2（(x<<1)±r）消掉 side/2 的小数，全程整数。
//
// 我的坑：
//   1. 第一次接触离散化没看懂，回忆二维前缀和"坐标当下标"的用法才想通：
//      离散化的存在理由就是"值当不了下标时，用编号顶替值去当下标"。
//   2. 去重时误以为 size 从 1 开始是跳过 0 号位——其实排序后 nums[0] 必然
//      留下，size 是"下一个写入位置"（读指针 i / 写指针 size，原地压缩）。
//   3. 三处命名没对齐导致编译报错（num/nums、field/fields、diff/diffarr），
//      教训：写完函数花十秒把标识符和声明对一遍。
//
// 验证样例：n=2，[0 0 1] [1 0 1] → 输出 2
// 时间复杂度 O(n^2)，空间 O(n^2)

const int maxn = 105;
long long xs[maxn << 1];
long long ys[maxn << 1];
int diffarr[(maxn << 1) + 2][(maxn << 1) + 2];

// 排序 + 原地压缩去重，返回有效长度
int sortunique(long long *nums, int len)
{
    sort(nums, nums + len);
    int size = 1;
    for (int i = 1; i < len; i++)
    {
        if (nums[i] != nums[size - 1])
        {
            nums[size++] = nums[i];
        }
    }
    return size;
}

// nums[0..size-1] 有序无重复，v 必在其中，返回离散编号（从 1 开始，配合差分 1-indexed）
int getrank(long long *nums, long long v, int size)
{
    int l = 0, r = size - 1, ans = 0;
    while (l <= r)
    {
        int m = (l + r) >> 1;
        if (nums[m] >= v)
        {
            ans = m;
            r = m - 1;
        }
        else
            l = m + 1;
    }
    return ans + 1;
}

// 二维差分：行 [a..c]、列 [b..d] 闭区间整体 +1
void add(int a, int b, int c, int d)
{
    diffarr[a][b] += 1;
    diffarr[c + 1][d + 1] += 1;
    diffarr[c + 1][b] -= 1;
    diffarr[a][d + 1] -= 1;
}

int solution(vector<vector<int>> &field)
{
    int n = field.size();
    for (int i = 0; i < n; i++)
    {
        long long x = field[i][0];
        long long y = field[i][1];
        long long r = field[i][2];
        xs[i * 2] = (x << 1) - r;
        xs[i * 2 + 1] = (x << 1) + r;
        ys[i * 2] = (y << 1) - r;
        ys[i * 2 + 1] = (y << 1) + r;
    }
    int sizex = sortunique(xs, n << 1);
    int sizey = sortunique(ys, n << 1);
    for (int i = 0; i < n; i++)
    {
        long long x = field[i][0];
        long long y = field[i][1];
        long long r = field[i][2];
        int a = getrank(xs, (x << 1) - r, sizex);
        int c = getrank(xs, (x << 1) + r, sizex);
        int b = getrank(ys, (y << 1) - r, sizey);
        int d = getrank(ys, (y << 1) + r, sizey);
        add(a, b, c, d);
    }
    int ans = 0;
    for (int i = 1; i <= sizex; i++)
        for (int j = 1; j <= sizey; j++)
        {
            diffarr[i][j] += diffarr[i - 1][j] + diffarr[i][j - 1] - diffarr[i - 1][j - 1];
            ans = max(ans, diffarr[i][j]);
        }
    return ans;
}

int main()
{
    int n;
    cin >> n;
    vector<vector<int>> field(n, vector<int>(3));
    for (auto &f : field) cin >> f[0] >> f[1] >> f[2];
    cout << solution(field) << '\n';
    return 0;
}