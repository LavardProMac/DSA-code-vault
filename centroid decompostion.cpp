// codeforces.com/problemset/problem/342/E

#include<bits/stdc++.h>
#define ll long long
#define fo(i,j,n) for(int i=j; i<=n; ++i)
using namespace std;
const int N=1e5+5, LOG=18, INF=1e9;

int sz[N], cp[N], lv[N], d[LOG][N];
bool del[N]; int best[N];
vector<int> g[N];

int calc(int u, int p){
    sz[u]=1;
    for(int v:g[u]) if(v!=p && !del[v])
        sz[u]+=calc(v, u);
    return sz[u];
}

int centroid(int u, int p, int n){
    for(int v:g[u])
        if(v!=p && !del[v] && 2*sz[v]>n)
            return centroid(v, u, n);
    return u;
}

void getd(int u, int p, int l){
    for(int v:g[u]) if(v!=p && !del[v])
        d[l][v]=d[l][u]+1, getd(v, u, l);
}

void build(int root, int p, int l){
    int c=centroid(root, 0, calc(root, 0));
    cp[c]=p, lv[c]=l; d[l][c]=0;
  
    getd(c, 0, l); del[c]=1;
    for(int v:g[c]) if(!del[v])
        build(v, c, l+1);
}

void update(int u){
    for(int c=u; c; c=cp[c])
        best[c]=min(best[c], d[lv[c]][u]);
}

int query(int u){
    int res=INF;
    for(int c=u; c; c=cp[c])
        res=min(res, best[c]+d[lv[c]][u]);
    return res;
}

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    int n, q, u, v, t; cin>>n>>q;
    fo(i,2,n) cin>>u>>v,
        g[u].push_back(v),
        g[v].push_back(u);
  
    build(1, 0, 0);
    fo(i,1,n) best[i]=INF;
    update(1);

    while(q--){
        cin>>t>>v;
        if(t==1) update(v);
        else cout<<query(v)<<'\n';
    }
}
