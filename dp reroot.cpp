// codeforces.com/problemset/problem/1092/F

#include<bits/stdc++.h>
#define ll long long
#define fo(i,j,n) for(int i=j; i<=n; ++i)
using namespace std;

const int N=2e5+5;
int d[N], a[N]; ll sub[N], cost, ans;
vector<int> g[N];

void dfs(int u, int p){
    cost+=1ll*d[u]*a[u];
    for(int v:g[u]) if(v!=p)
        d[v]=d[u]+1, dfs(v, u),
        sub[u]+=sub[v];
}

void solve(int u, int p, ll cur){
    ans=max(ans, cur);
    for(int v:g[u]) if(v!=p)
        solve(v, u, cur+sub[1]-2*sub[v]);
}

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    int n, u, v, r=1; cin>>n;
    fo(i,1,n) cin>>a[i], sub[i]=a[i];
    fo(i,2,n) cin>>u>>v,
        g[u].push_back(v),
        g[v].push_back(u);
    dfs(1, 1); solve(1, 1, cost);
    cout<<ans;
}
