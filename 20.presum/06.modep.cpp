#include<bits/stdc++.h>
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