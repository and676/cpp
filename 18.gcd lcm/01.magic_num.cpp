#include<bits/stdc++.h>
using namespace std;
    long long n,a,b;
long long gcd(long long a,long long b)
{
    return b==0?a:gcd(b,a%b);
}
long long lcm(long long a,long long b)
{ return a/gcd(a,b)*b;}
long long f(long long m)
{
    return m/a+m/b-m/lcm(a,b);
}
int main()
{
ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>a>>b>>n;
    long long l=0,r=(long long)n*min(a,b);
    long long ans=0;
    while(l<=r)
    {
        long long m=(l+r)/2;
        if(f(m)>=n)
        {ans=m;
        r=m-1;}
        else l=m+1;
    }
//注意long long 二分答案一般都是long long