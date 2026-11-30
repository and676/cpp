#include<bits/stdc++.h>
using namespace std;
const int maxn=100004;
int n,m;
int nums[maxn];
int sum[maxn];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    for(int i=1;i<=n;i++)
        cin>>nums[i];

    for(int i=1;i<=n;i++)
    {
        sum[i]=nums[i]+sum[i-1];
    }
    cin>>m;
    while(m--)
    {
        int l,r;
        cin>>l>>r;
        cout<<sum[r]-sum[l-1]
    }
    return 0;
}