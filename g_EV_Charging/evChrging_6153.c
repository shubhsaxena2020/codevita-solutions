#include<stdio.h>

int id[105],pr[105],at[105],ct[105],mw[105],rc[105],rt[105];
int busy[105],wait[105],nw;

int before(int a,int b){
    if(pr[a]!=pr[b]) return pr[a]<pr[b];
    if(at[a]!=at[b]) return at[a]<at[b];
    return id[a]<id[b];
}

int main(){
    int m,k,i,j,c,t;
    scanf("%d %d",&m,&k);
    for(i=0;i<m;i++){
        char ty[5];
        scanf("%d %4s %d %d %d %d %d",&id[i],ty,&at[i],&ct[i],&mw[i],&rc[i],&rt[i]);
        if(ty[0]=='A') pr[i]=1;
        else if(ty[0]=='F') pr[i]=2;
        else if(ty[0]=='P') pr[i]=3;
        else if(ty[0]=='V') pr[i]=4;
        else pr[i]=5;
    }

    int best=0,left=0;
    for(t=0;t<=500;t++){
        for(i=0;i<m;i++) if(rc[i]==-1&&at[i]==t) wait[nw++]=i;
        for(i=0;i<m;i++) if(rc[i]!=-1&&rt[i]==t){
            busy[rc[i]]=t+ct[i];
            if(t-at[i]>best) best=t-at[i];
        }
        /* insertion sort the waiting list */
        for(i=1;i<nw;i++){
            int x=wait[i];
            j=i-1;
            while(j>=0&&before(x,wait[j])){wait[j+1]=wait[j];j--;}
            wait[j+1]=x;
        }
        for(c=1;c<=k;c++){
            if(busy[c]>t) continue;
            int nxt=1000000000;
            for(i=0;i<m;i++) if(rc[i]==c&&rt[i]>t&&rt[i]<nxt) nxt=rt[i];
            for(j=0;j<nw;j++){
                int x=wait[j];
                if(t+ct[x]<=nxt){
                    busy[c]=t+ct[x];
                    if(t-at[x]>best) best=t-at[x];
                    for(i=j;i+1<nw;i++) wait[i]=wait[i+1];
                    nw--;
                    break;
                }
            }
        }
        int cnt=0;
        for(j=0;j<nw;j++){
            int x=wait[j];
            if(at[x]+mw[x]==t) left++;
            else wait[cnt++]=x;
        }
        nw=cnt;
    }
    printf("%d %d\n",best,left);
    return 0;
}
