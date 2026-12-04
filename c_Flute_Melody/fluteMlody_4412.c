#include<stdio.h>
#include<string.h>

#define INF 1000000000
int dp[1024][51],nd[1024][51],c[1024];

int main(){
    int n,h,B,i,j,m,b,x,w[12];
    scanf("%d %d %d",&n,&h,&B);
    for(i=0;i<h;i++) scanf("%d",&w[i]);
    int full=1<<h;
    for(x=0;x<full;x++){
        c[x]=0;
        for(j=0;j<h;j++) if(x>>j&1) c[x]+=w[j];
    }
    for(m=0;m<full;m++) for(b=0;b<=B;b++) dp[m][b]=INF;
    dp[0][B]=0;

    for(i=0;i<n;i++){
        char t[5];
        scanf("%4s",t);
        for(m=0;m<full;m++) for(b=0;b<=B;b++) nd[m][b]=INF;
        if(t[0]=='R'){
            scanf("%d",&x);
            for(m=0;m<full;m++) for(b=0;b<=B;b++){
                if(dp[m][b]==INF) continue;
                int nb=b+x<B?b+x:B;
                if(dp[m][b]<nd[m][nb]) nd[m][nb]=dp[m][b];
            }
        }
        else{
            int k,mk[12],br[12];
            scanf("%d",&k);
            for(j=0;j<k;j++) scanf("%d %d",&mk[j],&br[j]);
            for(m=0;m<full;m++) for(b=0;b<=B;b++){
                if(dp[m][b]==INF) continue;
                for(j=0;j<k;j++){
                    if(br[j]>b) continue;
                    int v=dp[m][b]+c[m^mk[j]];
                    if(v<nd[mk[j]][b-br[j]]) nd[mk[j]][b-br[j]]=v;
                }
            }
        }
        memcpy(dp,nd,sizeof(dp));
    }

    int ans=INF;
    for(m=0;m<full;m++) for(b=0;b<=B;b++) if(dp[m][b]<ans) ans=dp[m][b];
    printf("%d\n",ans==INF?-1:ans);
    return 0;
}
