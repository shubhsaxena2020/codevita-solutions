#include<bits/stdc++.h>
using namespace std;

const int INF=1e9;
int dp[1024][51],nd[1024][51],c[1024];

int main(){
    int n,h,B;
    cin>>n>>h>>B;
    vector<int> w(h);
    for(int i=0;i<h;i++) cin>>w[i];
    int full=1<<h;
    for(int x=0;x<full;x++){
        c[x]=0;
        for(int j=0;j<h;j++) if(x>>j&1) c[x]+=w[j];
    }
    for(int m=0;m<full;m++) for(int b=0;b<=B;b++) dp[m][b]=INF;
    dp[0][B]=0;

    for(int i=0;i<n;i++){
        char t;cin>>t;
        for(int m=0;m<full;m++) for(int b=0;b<=B;b++) nd[m][b]=INF;
        if(t=='R'){
            int x;cin>>x;
            for(int m=0;m<full;m++) for(int b=0;b<=B;b++){
                if(dp[m][b]==INF) continue;
                int nb=min(b+x,B);
                nd[m][nb]=min(nd[m][nb],dp[m][b]);
            }
        }
        else{
            int k;cin>>k;
            vector<int> mk(k),br(k);
            for(int j=0;j<k;j++) cin>>mk[j]>>br[j];
            for(int m=0;m<full;m++) for(int b=0;b<=B;b++){
                if(dp[m][b]==INF) continue;
                for(int j=0;j<k;j++){
                    if(br[j]>b) continue;
                    int v=dp[m][b]+c[m^mk[j]];
                    if(v<nd[mk[j]][b-br[j]]) nd[mk[j]][b-br[j]]=v;
                }
            }
        }
        memcpy(dp,nd,sizeof(dp));
    }

    int ans=INF;
    for(int m=0;m<full;m++) for(int b=0;b<=B;b++) ans=min(ans,dp[m][b]);
    if(ans==INF) cout<<-1<<endl;
    else cout<<ans<<endl;
    return 0;
}
