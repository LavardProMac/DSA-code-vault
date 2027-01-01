// Đề: Cho x + y + z = n và 3 mảng a[n], b[n], c[n]
// Chọn x số từ a, y số từ b và z số từ c thỏa mãn:
// - không có 2 số nào trùng chỉ số
// - tổng tất cả các số được chọn là lớn nhất

#include<bits/stdc++.h>
#define ll long long
#define Max(a, b) a=a>b? a:b
#define fo(i,j,n) for(int i=j; i<=n; ++i)
using namespace std;

const int N=101;
int a[N], b[N], c[N]; ll dp[N][N][N];
// dp[i][j][k]: tại i, đã chọn:
// j ptu a và k ptu b
// => số ptu c là i-j-k
// ĐPT: O(nxy)

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    int x, y, z; cin>>x>>y>>z;
    memset(dp, -1, sizeof dp);
    int n=x+y+z; dp[0][0][0]=0;
    fo(i,1,n) cin>>a[i]>>b[i]>>c[i];
    
    fo(i,0,n-1) fo(j,0,min(i, x)) fo(k,0,min(i-j, y)){
        ll v=dp[i][j][k]; int t=i-j-k;
        if(v<0) continue;
        if(j<x) Max(dp[i+1][j+1][k], v+a[i+1]);
        if(k<y) Max(dp[i+1][j][k+1], v+b[i+1]);
        if(t<z) Max(dp[i+1][j][k], v+c[i+1]);
    }
    cout<<dp[n][x][y];
}
