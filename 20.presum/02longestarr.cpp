/*题意   和为 aim 的最长子数组
给你一个无序数组 arr，元素可正、可负、可为 0（这三个字是这题的关键，先记住）；
给一个目标值 aim；
在 arr 的所有子数组（连续的一段，不是子序列）里，找出累加和恰好等于 aim 的那些，返回最长的那个的长度；不存在就返回 0。*/


#include<bits/stdc++.h>
using namespace std;
const int maxn=100002;
int arr[maxn];
int n,aim;

int main()
{
ios::sync_with_stdio(false);
    cin.tie(nullptr);
while(cin>>n>>aim)
{
    for(int i=1;i<=n;i++)cin>>arr[i];
    unordered_map<long long,int>firstpos;// key: 前缀和  value: 最早出现的位置

 // map 声明在循环里面：每组数据自动是新的空表，连 clear 都省了

    firstpos[0]=0;   // 预放：空前缀和，位置 0
    long long sum=0;// 滚动累加的前缀和（n 大、元素可负，用 long long 保险）
    int ans=0;
    for(int r=1;r<=n;r++)
    {
        sum+=arr[r];
// 先查：sum - aim 这个前缀和见过吗？
        if(firstpos.count(sum-aim))
            ans=max(ans,r-firstpos[sum-aim]);
 // 后插：sum 第一次见才登记（已有的不覆盖，保住"最早"）
        if(!firstpos.count(sum))
            firstpos[sum]=r;
    }
    cout<<ans<<'\n';
}
    return 0;
}