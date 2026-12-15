/*
题意：
每轮中，每条鱼会吃掉右边离自己最近且体重更小的鱼。
所有吃鱼行为同时发生，一条小鱼同一轮可以被多条大鱼吃掉。
求多少轮后鱼的数量固定。

核心招：
从右往左遍历 + 单调栈记录后续任务轮数。

栈中每个元素保存两项信息：
1. st[i][0]：鱼的体重；
2. st[i][1]：这条鱼后续吞食任务需要多少轮。

处理当前鱼 arr[i] 时，curturn 初始为 0。
只要栈顶鱼的体重小于 arr[i]，当前鱼就能吃掉它，
并接替它后面的吞食任务：

curturn = max(curturn + 1, 被弹出鱼的后续轮数)

curturn + 1：当前鱼继续完成一轮吞食；
被弹出鱼的轮数：吃掉它以后，还要接手它尚未完成的任务。

由于不同鱼在同一轮可以同时吃鱼，所以使用 max 合并，
不能把所有后续轮数直接相加。

我的坑：
最初想不到这个算法，是因为只想到了逐轮模拟，
没有想到把“被吃鱼的后续任务”压缩成一个轮数记录。
以后遇到“接替后续过程、多个过程同时发生”的问题，
要考虑记录每个状态的完成代价，并用 max 合并并行过程。

验证样例：
输入：
8
8 3 1 5 6 7 2 4
3
1 2 3

输出：
4
0
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;

int arr[MAXN];

// st[i][0]：鱼的体重
// st[i][1]：该鱼后续吞食任务所需轮数
int st[MAXN][2];

int n, r;

int compute() {
    r = 0;
    int ans = 0;

    for (int i = n - 1; i >= 0; i--) {
        int curturn = 0;

        // 当前鱼能够吃掉栈顶鱼，并接管它的后续任务
        while (r > 0 && st[r - 1][0] < arr[i]) {
            curturn = max(curturn + 1, st[--r][1]);
        }

        // 当前鱼的体重与后续轮数写入同一组栈元素
        st[r][0] = arr[i];
        st[r][1] = curturn;
        r++;

        ans = max(ans, curturn);
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (cin >> n) {
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }

        cout << compute() << '\n';
    }

    return 0;
}