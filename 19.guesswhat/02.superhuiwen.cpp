#include<bits/stdc++.h>
using namespace std;
bool ispalindrome(long long x)
{
    long long t=x,rev=0;
    while(t>0)
    {
    rev=rev*10+t%10;
    t/=10;
    }
    return rev==x;
}
long long buildeven(long long h)
{
    long long p=h,t=h;
    while(t>0)
   {
    p=p*10+t%10;
        t/=10;
    }
    return p;
}
long long buildodd(long long h)
{
    long long p=h,t=h;
    t/=10;
    while(t)
    {
        p=p*10+t%10;
        t/=10;
    }
    return p;
}

int main()
{
ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long l,r;
    cin>>l>>r;
    long long ans=0;
    for(long long h=1;;h++)
    {
        long long root=buildeven(h);
        if(root*root>r)break;
    if(root*root>=l&&ispalindrome(root*root))
            ans++;
    }
    for(long long h=1;;h++)
    {
        long long root=buildodd(h);
        if(root*root>r)break;
        if(root*root>=l&&ispalindrome(root*root))
            ans++;
    }
    cout<<ans<<'\n';
    return 0;
}


/*t->temp
rev->reverse
h->half  回文数的左半边
*/