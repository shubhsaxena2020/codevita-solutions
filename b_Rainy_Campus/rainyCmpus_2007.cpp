#include<bits/stdc++.h>
using namespace std;

int go[1005][1005],come[1005][1005];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    int n,p,m;
    cin>>n>>p>>m;
    for(int i=0;i<p;i++){
        int last=0;
        for(int j=1;j<=m;j++){
            int x;cin>>x;
            if(x==0) continue;
            if(last&&last!=x){
                go[j-1][last]++;
                come[j-1][x]++;
            }
            last=x;
        }
    }
    vector<int> d(n+1,0),a(n+1,0),need(n+1,0);
    for(int t=1;t<m;t++){
        for(int b=1;b<=n;b++){
            d[b]+=go[t][b];
            need[b]=max(need[b],d[b]-a[b]);
            a[b]+=come[t][b];
        }
    }
    long long ans=0;
    for(int b=1;b<=n;b++) ans+=need[b];
    cout<<ans<<endl;
    return 0;
}
