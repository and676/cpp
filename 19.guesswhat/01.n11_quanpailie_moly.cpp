/*递归不要忘了return
数组是全局变量时，列表里没覆盖到的元素，自动0初始化，所以想全部填成同一个非0值，花括号做不到，得用fill或者memset
三目运算符的优先级极低，只比赋值和逗号高，只要她出现在算术表达式或cout<<链里，必须整体套括号*/


#include<bits/stdc++.h>
using namespace std;
const int maxn=11;
int damage[maxn];
int blood[maxn];
bool used[maxn];
int f(int n,int i,int r)
{
    int ans=INT_MAX;
    if(r<=0)return i;
    if(i>=n)return INT_MAX;
    for(int j=0;j<n;j++)
    {
        if(used[j])continue;
        used[j]=true;
        ans=min(ans,f(n,i+1,r-((r<=blood[j])?damage[j]*2:damage[j])));
            used[j]=false;
    }
return ans;
}
int main()
{
ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    while(cin>>t)
    {
        while(t--)
        {
            int n,m;
            cin>>n>>m;
            for(int j=0;j<n;j++)
            {
                cin>>damage[j]>>blood[j];
                used[j]=false;
            }
            int ans=f(n,0,m);
            cout<<(ans==INT_MAX?-1:ans)<<'\n';
        }
    }
  return 0;  
}