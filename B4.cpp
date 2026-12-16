// Đề: đếm số xâu con khác nhau của s mà ko dc chọn 2 kí tự liên tiếp (MOD 1e9+7)
// sub 1: n <= 10
// sub 1: xâu s chỉ có 3 loại kí tự và ở liền nhau
// sub 3: full

#include<bits/stdc++.h>
#define ll long long
#define fo(i,j,n) for(int i=j; i<=n; ++i)
#define file(s) if(fopen(s".INP", "r"))\
        freopen(s".INP", "r", stdin),\
        freopen(s".OUT", "w", stdout)
using namespace std;
const int M=1e9+7;

string s; int n, p[11];
set<string> st;

void gen(int i){
    if(i>n){
        string t="";
        fo(j,1,n) if(p[j]) t+=s[j-1];
        if(t.size()) st.insert(t);
        return;
    }
    gen(i+1);
    if(!p[i-1]) p[i]=1, gen(i+1), p[i]=0;
}

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    file("B4");
    cin>>s; n=s.size();
    //sub1
    if(n<=10){ 
        gen(1);
        return cout<<st.size(), 0;
    }
    //sub2
    ll a[3]={}, b[3]={}, id=0, ans=0;
    fo(i,0,n-1){
        if(!i || s[i]!=s[i-1]) ++id;
        ++a[id-1];
    }
    if(id>3) return 0;
    fo(i,0,id-1) b[i]=a[i]+1>>1;

    fo(i,0,2) if(a[i]){
        ans=(ans+b[i])%M;
        fo(j,i+1,2) if(a[j]){
            int aj=a[j]+(j-i==2);
            ans=(ans+b[i]*(aj/2))%M;
            if((aj&1)&&j-i<2)
                ans=(ans+a[i]/2)%M;
        }
    }
    if(id==3){
        ans=(ans+b[0]*(a[1]/2)*b[2])%M;
        if(a[1]&1) ans=(ans+a[0]/2*(a[2]/2))%M;
        else if((a[0]&1) && (a[2]&1)) ans=(ans-1+M)%M;
    }
    cout<<ans;
}
