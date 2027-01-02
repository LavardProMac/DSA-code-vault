// oj.vnoi.info/problem/rbull

#include<bits/stdc++.h>
#define ll long long
#define fo(i,j,n) for(int i=j; i<=n; ++i)
#define file(s) if(fopen(s".inp", "r"))\
        freopen(s".inp", "r", stdin),\
        freopen(s".out", "w", stdout)
using namespace std;

const int N=1005, M=2005;
char a[N][N]; int p[M][M], d[N][N];

inline int calc(int x, int y, int u, int v){
    return p[u][v]-p[u][y]-p[x][v]+p[x][y];
}

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    file("rbull"); int m, n;
    int ans=-1, X, Y, R; cin>>m>>n;
    memset(d, 0x3f, sizeof d);
    fo(i,1,m) fo(j,1,n) cin>>a[i][j];

    fo(i,1,m) fo(j,1,n) if(a[i][j]=='*'){
        p[i+j][j-i+m]=1; if(
        a[i+1][j]=='*'||a[i][j+1]=='*'||
        a[i-1][j]=='*'||a[i][j-1]=='*')
            d[i][j]=0;
    }
    fo(i,1,m) fo(j,1,n) d[i][j]=min
        ({d[i][j], d[i-1][j]+1, d[i][j-1]+1});
    for(int i=m; i; --i)
        for(int j=n; j; --j) d[i][j]=min
        ({d[i][j], d[i+1][j]+1, d[i][j+1]+1});
        
    fo(i,1,m+n) fo(j,1,m+n) p[i][j]+=
        p[i-1][j]+p[i][j-1]-p[i-1][j-1];

    fo(i,1,m) fo(j,1,n){
        int r=min({d[i][j],i-1,m-i,j-1,n-j});
        int x=i+j, y=j-i+m;
        int t=calc(x-r-1, y-r-1, x+r, y+r);
        if(t>ans) ans=t, X=i, Y=j, R=r;
    }
    cout<<ans<<' '<<X<<' '<<Y<<' '<<R;
}
