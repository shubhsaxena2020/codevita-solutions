#include<stdio.h>
#include<string.h>

int a[1005],st[205],len[205],used[205];

int main(){
    int n,q,i,j;
    char s[20];
    if(scanf("%d %d",&n,&q)!=2) return 0;
    while(q-->0&&scanf("%19s",s)==1){
        if(!strcmp(s,"ALLOCATE")){
            int id,k;
            scanf("%d %d",&id,&k);
            if(used[id]&&len[id]==0) continue;
            if(len[id]>0){
                int e=st[id]+len[id],ok=1;
                if(e+k-1>n) continue;
                for(i=e;i<e+k;i++) if(a[i]) ok=0;
                if(!ok) continue;
                for(i=e;i<e+k;i++) a[i]=id;
                len[id]+=k;
            }
            else{
                i=1;
                while(i<=n){
                    if(a[i]){i++;continue;}
                    j=i;
                    while(j<=n&&a[j]==0) j++;
                    if(j-i>=k){
                        int x;
                        for(x=i;x<i+k;x++) a[x]=id;
                        st[id]=i;len[id]=k;used[id]=1;
                        break;
                    }
                    i=j;
                }
            }
        }
        else if(!strcmp(s,"FREE")){
            int id,k;
            scanf("%d %d",&id,&k);
            if(len[id]==0||k>len[id]) continue;
            int e=st[id]+len[id]-1;
            for(i=e;i>e-k;i--) a[i]=0;
            len[id]-=k;
        }
        else if(!strcmp(s,"COMPACT")){
            int p=1;
            for(i=1;i<=n;i++) if(a[i]) a[p++]=a[i];
            while(p<=n) a[p++]=0;
            for(i=n;i>=1;i--) if(a[i]) st[a[i]]=i;
        }
        else{
            int tot=0,mx=0,cnt=0,c=0;
            for(i=1;i<=n+1;i++){
                if(i<=n&&a[i]==0){c++;tot++;}
                else{
                    if(c){cnt++;if(c>mx) mx=c;}
                    c=0;
                }
            }
            printf("%d %d %d\n",tot,mx,cnt);
        }
    }
    return 0;
}
