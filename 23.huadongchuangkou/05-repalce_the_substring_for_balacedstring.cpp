// 【替换子串得到平衡字符串】(LeetCode 1234)
// 题意：只含 QWER 的字符串，替换一个子串（内容任意）使四种字符各出现 n/4 次，
//       求最短替换长度，已平衡输出 0。
//
// 核心招：欠债表 + 字符映射，和最小覆盖子串同构。
//         映射 0~3 编号，让"遍历四种类型建表"能写成 for；
//         cnts[i] = n/4 - 实际次数（负数=窗口还欠几个），debt = 总欠债；
//         窗口收齐所有超标字符即合法，左端踢盈余，取最短。
//
// 我的坑：
//   1. ans 又初始化成 0（全局变量默认 0），min 永远失效——梅开二度！
//      铁律：写 min(ans,...) 就必须配 INT_MAX；
//   2. 漏了 debt==0 的前置判断：本来就平衡的串直接返回 0，
//      否则滑窗里每轮都"合法"，答案被误更新成 1。
//    3.别忽略 id[] 的用处、别为了省事原地覆盖 s[i]——映射结果另存，输入数据留着，因为后面的阶段可能还需要原始形态的数据；覆盖是单程票。

// 验证样例：
//   输入：4            输入：4
//         QWER               QQQQ
//   输出：0            输出：3

#include <bits/stdc++.h>
using namespace std;

int solution(string s)
{
    int n = s.size();

    vector<int> id(n);            // 字符 -> 编号 Q=0,W=1,E=2,R=3
    int cnts[4] = {0};
    for (int i = 0; i < n; i++) {
        char c = s[i];
        id[i] = c == 'W' ? 1 : (c == 'E' ? 2 : (c == 'R' ? 3 : 0));
        cnts[id[i]]++;
    }

    int debt = 0;
    for (int i = 0; i < 4; i++) { // 建欠债表：负数 = 窗口还欠几个
        if (cnts[i] <= n / 4)
            cnts[i] = 0;
        else {
            cnts[i] = n / 4 - cnts[i];
            debt -= cnts[i];
        }
    }
    if (debt == 0) return 0;      // 本来就平衡，别进滑窗！

    int ans = INT_MAX;            // min 必须配 INT_MAX（梅开二度之坑）
    for (int l = 0, r = 0; r < n; r++) {
        if (cnts[id[r]]++ < 0)
            debt--;
        if (debt == 0) {
            while (cnts[id[l]] > 0)
                cnts[id[l++]]--;
            ans = min(ans, r - l + 1);
        }
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;
    cout << solution(s);
    return 0;
}