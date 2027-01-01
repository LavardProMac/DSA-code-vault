// Đề: Cho x + y + z = n và 3 mảng a[n], b[n], c[n]
// Chọn x số từ a, y số từ b và z số từ c thỏa mãn:
// - không có 2 số nào trùng chỉ số
// - tổng tất cả các số được chọn là lớn nhất

// Biến đổi bài toán:
// Chọn toàn bộ a[n] và b[i]-=a[i], c[i]-=a[i]
// => Loại bỏ việc chọn a, chỉ cần chọn y số từ b và z số từ c

// Quan tâm: Với 2 chỉ số i và j thì chọn b[i], c[j] hay chọn b[j], c[i]?
// Cần biết b[i]+c[j] và b[j]+c[i] cái nào lớn hơn
// <=> so sánh b[i]-c[i] và b[j]-c[j]

// Với mọi i<j: b[i]-c[i] <= b[j]-c[j] <=> b[i]+c[j] <= b[j]+c[i]
// => Chọn các số trong c có chỉ số nhỏ, b có chỉ số lớn

// Cần đảm bảo: max(idx c) < min(idx b)
// => Tính max(pre i, suf i+1)

// Dùng priority_queue để tính
// ĐPT: O(N log N)

#include<bits/stdc++.h>
#define ll long long
#define f first
#define s second
#define fo(i,j,n) for(int i=j; i<=n; ++i)
#define file(s) if(fopen(s".inp", "r"))\
        freopen(s".inp", "r", stdin),\
        freopen(s".out", "w", stdout)
using namespace std;
ll l[100005], r[100005];

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    int x, y, z; cin>>x>>y>>z;
    int n=x+y+z, a, b, c; ll ans=0;
    pair<int, int> v[n+1]; ll s=0;

    fo(i,1,n) cin>>a>>b>>c,
        ans+=a, v[i]={b-a, c-a};
    sort(v+1, v+n+1, [](auto a, auto b){
        return a.f-a.s<b.f-b.s;
    });
    priority_queue<int> p, q;
    fo(i,1,z) s+=v[i].s, p.push(-v[i].s);
    l[z]=s;
    fo(i,z+1,z+x)
        p.push(-v[i].s), s+=v[i].s,
        l[i]=(s+=p.top()), p.pop();
    ll mx=-1e18; s=0;

    for(int i=n; i>n-y; --i)
        s+=v[i].f, p.push(-v[i].f);
    r[n-y+1]=s;
    for(int i=n-y; i>z; --i)
        q.push(-v[i].f), s+=v[i].f,
        r[i]=(s+=p.top()), p.pop();
    
    fo(i,z,z+x)
        mx=max(mx, l[i]+r[i+1]);
    cout<<ans+mx;
}
