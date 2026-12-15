/*
题意：
去除字符串中的重复字母，使每种字母只出现一次，
不能打乱原字符的相对顺序，并保证结果字典序最小。

核心招：
单调栈维护当前已经选出的答案字符，三个数组各司其职：

1. st：当前答案栈，保存已经选择的字符；
2. cnts：每种字符在原字符串中尚未遍历到的剩余词频；
3. enter：每种字符当前是否已经在答案栈中。

遍历到 cur 时，如果栈顶字符满足：
1. 栈顶字符大于 cur；
2. 栈顶字符的剩余词频大于 0；

说明现在删除栈顶可以让更小的 cur 排到前面，
并且栈顶字符后面还能再次补回来，因此执行弹栈。

弹栈后同步清除 enter 标记；cur 入栈后设置 enter 标记。
每次遍历完 cur，无论它是否入栈，cnts[cur] 都要减一。

我的坑：
1. 弹栈条件检查错了字符：
   应该检查栈顶字符的剩余词频，而不是当前 cur 的词频。
   因为需要判断的是“栈顶字符删除后还能不能补回来”。

2. 弹栈时不要减少栈顶字符的词频：
   弹栈只是撤销答案中的选择，并没有遍历到后面的新字符。
   词频只能在实际遍历到一个字符时减少。

验证样例：
输入：
bcabc
cbacdcbc

输出：
abc
acdb
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 26;

string s;

// 每种字符尚未遍历到的剩余词频
int cnts[MAXN];

// 每种字符当前是否已经在答案栈中
bool enter[MAXN];

// 当前答案栈
char st[MAXN];

int r;

string compute() {
    r = 0;
    fill(cnts, cnts + MAXN, 0);
    fill(enter, enter + MAXN, false);

    // 统计整个字符串的词频
    for (char cur : s) {
        cnts[cur - 'a']++;
    }

    for (char cur : s) {
        // 已经在答案中的字符不能重复入栈
        if (!enter[cur - 'a']) {
            // 栈顶更大，并且后面还能补回来，就先删除栈顶
            while (r > 0
                   && st[r - 1] > cur
                   && cnts[st[r - 1] - 'a'] > 0) {
                enter[st[--r] - 'a'] = false;
            }

            st[r++] = cur;
            enter[cur - 'a'] = true;
        }

        // 当前字符已经遍历过去，剩余词频统一减一
        cnts[cur - 'a']--;
    }

    return string(st, st + r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (cin >> s) {
        cout << compute() << '\n';
    }

    return 0;
}