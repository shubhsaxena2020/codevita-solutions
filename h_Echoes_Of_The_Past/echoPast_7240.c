#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef unsigned long long ull;

int R,C,D,M;
char g[200];
int dr[4]={-1,1,0,0},dc[4]={0,0,-1,1};

int isGate(char ch){return ch>='A'&&ch<='Z'&&ch!='S'&&ch!='T';}
int isSwitch(char ch){return ch>='a'&&ch<='z';}

/* ---------- hash set of visited keys ---------- */
ull *hk;char *hu;size_t hcap,hcnt;
size_t hidx(ull k){k^=k>>33;k*=0xff51afd7ed558ccdULL;k^=k>>33;return (size_t)k&(hcap-1);}
void hinit(size_t cap){hcap=cap;hcnt=0;hk=(ull*)malloc(cap*sizeof(ull));hu=(char*)calloc(cap,1);}
int hadd(ull k);
void hgrow(){
    ull *ok=hk;char *ou=hu;size_t oc=hcap,i;
    hinit(oc*2);
    for(i=0;i<oc;i++) if(ou[i]) hadd(ok[i]);
    free(ok);free(ou);
}
/* returns 1 if newly added */
int hadd(ull k){
    if((hcnt+1)*2>hcap) hgrow();
    size_t i=hidx(k);
    while(hu[i]){if(hk[i]==k) return 0;i=(i+1)&(hcap-1);}
    hu[i]=1;hk[i]=k;hcnt++;
    return 1;
}

typedef struct{int p,e,q,m;} St;
St *cur,*nxt;size_t ncur,nnxt,ccap,ncap;

void addNext(St s){
    if(nnxt==ncap){ncap=ncap?ncap*2:1024;nxt=(St*)realloc(nxt,ncap*sizeof(St));}
    nxt[nnxt++]=s;
}

int main(){
    int i,d,turn;
    scanf("%d %d %d %d",&R,&C,&D,&M);
    char w[64];
    int len=0;
    while(scanf("%63s",w)==1){
        int l=strlen(w);
        if(len+l<200){memcpy(g+len,w,l);len+=l;}
    }
    int start=0,target=0,gateAt[26];
    int traps=0;
    for(i=0;i<R*C;i++){
        char ch=g[i];
        if(ch=='S') start=i;
        else if(ch=='T') target=i;
        else if(ch=='!') traps=1;
        else if(isGate(ch)) gateAt[ch-'A']=i;
    }

    /* quick check: flood fill from S, a gate is passable only if its switch is reachable */
    char reach[200],nr[200];
    int stk[200],cnt=0;
    memset(reach,0,sizeof(reach));
    while(1){
        int sw[26]={0};
        for(i=0;i<R*C;i++) if(reach[i]&&isSwitch(g[i])) sw[g[i]-'a']=1;
        memset(nr,0,sizeof(nr));
        int top=0,c2=1;
        stk[top++]=start;nr[start]=1;
        while(top>0){
            int x=stk[--top];
            for(d=0;d<4;d++){
                int r=x/C+dr[d],c=x%C+dc[d];
                if(r<0||r>=R||c<0||c>=C) continue;
                int y=r*C+c;
                if(nr[y]||g[y]=='#') continue;
                if(isGate(g[y])&&!sw[g[y]-'A']) continue;
                nr[y]=1;c2++;stk[top++]=y;
            }
        }
        memcpy(reach,nr,sizeof(reach));
        if(c2==cnt) break;
        cnt=c2;
    }
    if(!reach[target]){printf("-1\n");return 0;}

    int full=(1<<(2*D))-1;
    hinit(1<<16);
    cur=(St*)malloc(sizeof(St));
    ccap=1;
    cur[0].p=start;cur[0].e=start;cur[0].q=0;cur[0].m=0;
    ncur=1;
    for(turn=1;turn<=M&&ncur>0;turn++){
        int ph=(turn-1)%6;
        int act=ph>=2&&ph<=4;
        size_t k;
        nnxt=0;
        for(k=0;k<ncur;k++){
            St s=cur[k];
            int pr=s.p/C,pc=s.p%C;
            for(d=0;d<4;d++){
                int r=pr+dr[d],c=pc+dc[d];
                if(r<0||r>=R||c<0||c>=C) continue;
                int np=r*C+c;
                char ch=g[np];
                if(ch=='#'||np==s.e) continue;
                if(isGate(ch)&&!(s.m>>(ch-'A')&1)) continue;
                if(ch=='!'&&act) continue;
                int m2=s.m;
                if(isSwitch(ch)){
                    int b=ch-'a';
                    m2^=1<<b;
                    if(!(m2>>b&1)&&(gateAt[b]==np||gateAt[b]==s.e)) continue;
                }
                int q2=s.q<<2|d,ne=s.e;
                if(turn>D){
                    int ed=q2>>(2*D);
                    q2&=full;
                    ne=(s.e/C+dr[ed])*C+(s.e%C+dc[ed]);
                    char eh=g[ne];
                    if(ne==np) continue;
                    if(isGate(eh)&&!(m2>>(eh-'A')&1)) continue;
                    if(eh=='!'&&act) continue;
                    if(isSwitch(eh)){
                        int b=eh-'a';
                        m2^=1<<b;
                        if(!(m2>>b&1)&&(gateAt[b]==np||gateAt[b]==ne)) continue;
                    }
                }
                if(np==target){printf("%d\n",turn);return 0;}
                ull key=(ull)np;
                key=key*256+ne;
                key=key*1024+q2;
                key=(key<<26)|(ull)m2;
                key=key*8+(traps?turn%6:0);
                key=key*8+(turn<D?turn:D);
                if(hadd(key)){
                    St t;t.p=np;t.e=ne;t.q=q2;t.m=m2;
                    addNext(t);
                }
            }
        }
        /* swap the two buffers */
        St *tmp=cur;cur=nxt;nxt=tmp;
        size_t tc=ccap;ccap=ncap;ncap=tc;
        ncur=nnxt;
    }
    printf("-1\n");
    return 0;
}
