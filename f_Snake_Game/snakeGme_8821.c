#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef unsigned long long ull;
typedef long long ll;

int R,C,P,sc,tc,mc,nf,ex;
char g[10][16];
int fid[8][8],pid[8][8],fc[3],H[64][8];
int dr[4]={-1,1,0,0},dc[4]={0,0,-1,1},opp[4]={1,0,3,2};

/* ---------- hash map: state key -> best (energy, moves) ---------- */
ull *hk;ll *he;int *hm;char *hu;
size_t hcap,hcnt;

size_t hidx(ull k){
    k^=k>>33;k*=0xff51afd7ed558ccdULL;k^=k>>33;
    return (size_t)k&(hcap-1);
}
void hinit(size_t cap){
    hcap=cap;hcnt=0;
    hk=(ull*)malloc(cap*sizeof(ull));he=(ll*)malloc(cap*sizeof(ll));
    hm=(int*)malloc(cap*sizeof(int));hu=(char*)calloc(cap,1);
}
long hfind(ull k){
    size_t i=hidx(k);
    while(hu[i]){
        if(hk[i]==k) return (long)i;
        i=(i+1)&(hcap-1);
    }
    return -1;
}
void hset(ull k,ll e,int m);
void hgrow(){
    ull *ok=hk;ll *oe=he;int *om=hm;char *ou=hu;
    size_t oc=hcap,i;
    hinit(oc*2);
    for(i=0;i<oc;i++) if(ou[i]) hset(ok[i],oe[i],om[i]);
    free(ok);free(oe);free(om);free(ou);
}
void hset(ull k,ll e,int m){
    if((hcnt+1)*2>hcap) hgrow();
    size_t i=hidx(k);
    while(hu[i]&&hk[i]!=k) i=(i+1)&(hcap-1);
    if(!hu[i]){hu[i]=1;hk[i]=k;hcnt++;}
    he[i]=e;hm[i]=m;
}

/* ---------- min-heap ordered by (f1, f2) ---------- */
typedef struct{ll f1;int f2;ll e;int mv;ull key;} Node;
Node *hp;size_t hsz,hcp;

int less(Node *a,Node *b){return a->f1!=b->f1?a->f1<b->f1:a->f2<b->f2;}
void push(Node x){
    if(hsz==hcp){hcp=hcp?hcp*2:1024;hp=(Node*)realloc(hp,hcp*sizeof(Node));}
    size_t i=hsz++;
    hp[i]=x;
    while(i>0){
        size_t p=(i-1)/2;
        if(!less(&hp[i],&hp[p])) break;
        Node t=hp[i];hp[i]=hp[p];hp[p]=t;i=p;
    }
}
Node pop(){
    Node top=hp[0];
    hp[0]=hp[--hsz];
    size_t i=0;
    while(1){
        size_t l=2*i+1,r=l+1,s=i;
        if(l<hsz&&less(&hp[l],&hp[s])) s=l;
        if(r<hsz&&less(&hp[r],&hp[s])) s=r;
        if(s==i) break;
        Node t=hp[i];hp[i]=hp[s];hp[s]=t;i=s;
    }
    return top;
}

/* ---------- helpers ---------- */
ull enc(int *b,int len,int fm,int pm,int km,int cnt,int ph){
    ull k=0;int i;
    for(i=0;i<len;i++) k=k*64+b[i];
    k=k*8+len;
    k=k*8+fm;k=k*4+pm;k=k*8+km;k=k*4+cnt;k=k*4+ph;
    return k;
}
int iabs(int x){return x<0?-x:x;}
int md(int a,int b){return iabs(a/8-b/8)+iabs(a%8-b%8);}

/* fewest moves from cur through the remaining food (any order) to E */
int tour(int cur,int m){
    int i,best=1000000000,any=0;
    for(i=0;i<nf;i++){
        if(m>>i&1) continue;
        any=1;
        int v=md(cur,fc[i])+tour(fc[i],m|1<<i);
        if(v<best) best=v;
    }
    return any?best:md(cur,ex);
}

/* 1 if some remaining target is not on the straight ray ahead of the head -> a turn is unavoidable */
int needTurn(int h,int d,int fm){
    int i;
    for(i=0;i<=nf;i++){
        int x;
        if(i<nf){if(fm>>i&1) continue;x=fc[i];}
        else x=ex;
        if(x==h) continue;
        int r=x/8,c=x%8,hr=h/8,hc=h%8;
        int on=(d==0&&c==hc&&r<hr)||(d==1&&c==hc&&r>hr)||(d==2&&r==hr&&c<hc)||(d==3&&r==hr&&c>hc);
        if(!on) return 1;
    }
    return 0;
}

int main(){
    int i,j,d,k;
    scanf("%d %d %d",&R,&C,&P);
    scanf("%d %d %d",&sc,&tc,&mc);
    for(i=0;i<R;i++) scanf("%15s",g[i]);
    int np=0,flick=0,gate[3]={0,0,0};
    for(i=0;i<R;i++)
        for(j=0;j<C;j++){
            char ch=g[i][j];
            if(ch=='f'){fid[i][j]=nf;fc[nf++]=i*8+j;}
            if(ch=='p') pid[i][j]=np++;
            if(ch=='E') ex=i*8+j;
            if(ch>='0'&&ch<='3') flick=1;
            if(ch>='A'&&ch<='C') gate[ch-'A']=1;
        }
    int all=(1<<nf)-1;
    scanf("%d",&k);
    int body[8];
    for(i=0;i<k;i++){int r,c;scanf("%d %d",&r,&c);body[i]=(r-1)*8+(c-1);}

    int cell,m;
    for(cell=0;cell<64;cell++) for(m=0;m<=all;m++) H[cell][m]=tour(cell,m);
    ll minc=sc<tc?sc:tc,extra=tc>sc?tc-sc:0;

    hinit(1<<16);
    ull s=enc(body,k,0,0,0,0,0);
    hset(s,0,0);
    int d0=0;
    for(d=0;d<4;d++) if(body[1]/8+dr[d]==body[0]/8&&body[1]%8+dc[d]==body[0]%8) d0=d;
    Node st={minc*H[body[0]][0]+extra*needTurn(body[0],d0,0),H[body[0]][0],0,0,s};
    push(st);

    while(hsz>0){
        Node cur=pop();
        ll e=cur.e;int mv=cur.mv;ull key=cur.key;
        long at=hfind(key);
        if(he[at]!=e||hm[at]!=mv) continue;

        ull kk=key;
        kk/=4;
        int cnt=kk%4;kk/=4;
        int km=kk%8;kk/=8;
        int pm=kk%4;kk/=4;
        int fm=kk%8;kk/=8;
        int len=kk%8;kk/=8;
        int b[8];
        for(i=len-1;i>=0;i--){b[i]=kk%64;kk/=64;}

        int hr=b[0]/8,hc=b[0]%8;
        if(g[hr][hc]=='E'&&fm==all){printf("%lld %d\n",e,mv);return 0;}
        int last=0;
        for(d=0;d<4;d++) if(b[1]/8+dr[d]==hr&&b[1]%8+dc[d]==hc) last=d;

        for(d=0;d<4;d++){
            if(d==opp[last]) continue;
            if(cnt>0&&d!=last) continue;
            int nr=hr+dr[d],nc=hc+dc[d];
            if(nr<0||nr>=R||nc<0||nc>=C) continue;
            char ch=g[nr][nc];
            if(ch=='#') continue;
            if(ch>='A'&&ch<='C'&&!(km>>(ch-'A')&1)) continue;
            if(ch>='0'&&ch<='3'&&(mv+1)%P==ch-'0') continue;
            int food=(ch=='f'&&!(fm>>fid[nr][nc]&1));
            int t=nr*8+nc,ok=1;
            for(i=0;i<len;i++) if(b[i]==t&&(i!=len-1||food)) ok=0;
            if(!ok) continue;

            ll ne=e+(d==last?sc:tc)+(ch=='~'?mc:0);
            int size=food?len+1:len;
            int nfm=fm,npm=pm,nkm=km,ncnt=cnt>0?cnt-1:0;
            if(ch>='a'&&ch<='c'&&gate[ch-'a']) nkm|=1<<(ch-'a');
            if(food) nfm|=1<<fid[nr][nc];
            if(ch=='p'&&!(pm>>pid[nr][nc]&1)){
                npm|=1<<pid[nr][nc];
                if(size>2) size--;
                ncnt=2;
            }
            int nb[8];
            nb[0]=t;
            for(i=1;i<size;i++) nb[i]=b[i-1];
            ull nk=enc(nb,size,nfm,npm,nkm,ncnt,flick?(mv+1)%P:0);
            long o=hfind(nk);
            if(o<0||ne<he[o]||(ne==he[o]&&mv+1<hm[o])){
                hset(nk,ne,mv+1);
                int h=H[t][nfm];
                Node x={ne+minc*h+extra*needTurn(t,d,nfm),mv+1+h,ne,mv+1,nk};
                push(x);
            }
        }
    }
    printf("-1\n");
    return 0;
}
