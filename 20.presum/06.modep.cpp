
// 使数组和能被P整除
// 给你一个正整数数组 nums，请你移除 最短 子数组（可以为 空）
// 使得剩余元素的 和 能被 p 整除。 不允许 将整个数组都移除。
// 请你返回你需要移除的最短子数组的长度，如果无法满足题目要求，返回 -1 。
// 子数组 定义为原数组中连续的一组元素。
// 测试链接 : https://leetcode.cn/problems/make-sum-divisible-by-p/#include<bits/stdc++.h>
using namespace std;
int mod;
int arr[100001];
int num[100001];
int cur;
unordered_map<int,int>mp;
int main()
{
ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,p;
    int mode=0;
    cin>>n>>p;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];
        mode=(mode+num[i])%p;
     
    }
    if(mode==0)
    {
        cout<<0;
        return 0;
    }
    int ans=INT_MAX;
    mp[0]=0;
    for(int i=1;i<=n;i++)
    {
        cur=(cur+num[i])%p;
        int find=(cur+p-mode)%p;
        if(mp.count(find))
            ans=min(ans,i-mp[find]);
        mp[cur]=i;
    }
    cout<<(ans==n||ans==INT_MAX?-1:ans);
    return 0;
}