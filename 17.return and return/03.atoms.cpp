#include<bits/stdc++.h>
using namespace std;
int where;
map<string,int>f(const string&s,int i)
void fill(map<string ,int>&ans,sting&name,map<string,int>&pre,bool haspre,int cnt)
{
    if(!name.empty()||haspre)
    {
        cnt=(cnt==0?1:cnt);
        if(!name.empty())
            ans[name]+=cnt;
        else
            for(const auto&kv:pre)
                ans[kv.first]+=kv.second*cnt;
    }
}
map<string,int>f(const string&s,int i)
{
    map<string,int>ans;
    string name;
    map<string,int>pre;
    bool haspre=false;
    int cnt=0;
    while(i<(int)s.size()&&s[i]!=')')
    {
        if(s[i]>='A'&&s[i]<='Z'||s[i]=='(')
        {
            fill(ans,name,pre,haspre,cnt);
            name.clear();
            pre.clear();
            haspre=false;
            cnt=0;
            if(s[i]>='A'&&s[i]<='Z')
            {
                name.push_back(s[i++]);
                
            }
            else{
                pre=f(s,i+1);
                haspre=true;
                i=where+1;
            }
            
        }
        else if(s[i]>='a'&&s[i]<='z')
        {
            name.push_back(s[i++]);
        }
        else{
            cnt=cnt*10+(s[i++]-'0');
        }
    }

fill(ans,name,pre,haspre,cnt);
where=i;
return ans;
}
string countofatoms(string str)
{
    where=0;
    map<string,int>mp=f(str,0);
    string ans;
    for(const auto&kv:mp)
    {
        ans+=kv.first;
        if(kv.second>1)
            ans+=to_string(kv.second);
    }
    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    getline(cin,s);
    cout<<countofatoms(s)<<'\n';
return 0;
}
