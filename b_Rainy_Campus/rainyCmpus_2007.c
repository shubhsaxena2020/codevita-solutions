#include<stdio.h>
#include<stdlib.h>

int go[1005][1005],come[1005][1005];
int d[1005],ar[1005],need[1005];

char *buf;
size_t pos,blen;

int readInt(){
    while(pos<blen&&(buf[pos]<'0'||buf[pos]>'9')) pos++;
    int x=0;
    while(pos<blen&&buf[pos]>='0'&&buf[pos]<='9') x=x*10+(buf[pos++]-'0');
    return x;
}

int main(){
    size_t cap=1<<20;
    buf=(char*)malloc(cap);
    size_t got;
    while((got=fread(buf+blen,1,cap-blen,stdin))>0){
        blen+=got;
        if(blen==cap){cap*=2;buf=(char*)realloc(buf,cap);}
    }

    int n,p,m,i,j,t,b;
    n=readInt();p=readInt();m=readInt();
    for(i=0;i<p;i++){
        int last=0;
        for(j=1;j<=m;j++){
            int x=readInt();
            if(x==0) continue;
            if(last&&last!=x){
                go[j-1][last]++;
                come[j-1][x]++;
            }
            last=x;
        }
    }
    for(t=1;t<m;t++)
        for(b=1;b<=n;b++){
            d[b]+=go[t][b];
            if(d[b]-ar[b]>need[b]) need[b]=d[b]-ar[b];
            ar[b]+=come[t][b];
        }
    long long ans=0;
    for(b=1;b<=n;b++) ans+=need[b];
    printf("%lld\n",ans);
    return 0;
}
