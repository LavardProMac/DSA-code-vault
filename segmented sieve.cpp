// QHUY GAY

#include<bits/stdc++.h>
#define ll long long
#define fo(i,j,n) for(int i=j; i<=n; ++i)
#define file(s) if(fopen(s".INP", "r"))\
        freopen(s".INP", "r", stdin),\
        freopen(s".OUT", "w", stdout)
using namespace std;

const int N=1e6+5; 
int d[N], cnt; bitset<N> p;

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    file("Bai1");
    ll l, r; cin>>l>>r; int n=r-l;
    // sang phan doan uoc
    for(ll i=1; i*i<=r; ++i){
        ll j=max(i*i, (l+i-1)/i*i);
        for(; j<=r; j+=i)
            d[j-l]+=j==i*i? 1:2;
    }
    // sang nguyen to
    p[1]=1;
    fo(i,2,1000) if(!p[i])
        for(int j=i*i; j<=1e6; j+=i)
            p[j]=1;
    fo(i,0,n) if(!p[d[i]]) ++cnt;
    cout<<cnt;
}
