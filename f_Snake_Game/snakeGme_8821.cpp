#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;

int R,C,P,sc,tc,mc,nf,ex;
vector<string> g;
vector<int> fc;
int fid[8][8],pid[8][8],H[64][8];
int dr[4]={-1,1,0,0},dc[4]={0,0,-1,1};
int opp[4]={1,0,3,2};

// 1 if some remaining target is not on the straight ray ahead of the head -> a turn is unavoidable
int needTurn(int h,int d,int fm){
    for(int i=0;i<=nf;i++){
        int x;
        if(i<nf){if(fm>>i&1) continue;x=fc[i];}
        else x=ex;
        if(x==h) continue;
        int r=x/8,c=x%8,hr=h/8,hc=h%8;
        bool on=(d==0&&c==hc&&r<hr)||(d==1&&c==hc&&r>hr)||(d==2&&r==hr&&c<hc)||(d==3&&r==hr&&c>hc);
        if(!on) return 1;
    }
    return 0;
}

ull enc(vector<int>&b,int fm,int pm,int km,int cnt,int ph){
    ull k=0;
    for(int x:b) k=k*64+x;
    k=k*8+b.size();
    k=k*8+fm;k=k*4+pm;k=k*8+km;k=k*4+cnt;k=k*4+ph;
    return k;
}

void dec(ull k,vector<int>&b,int &fm,int &pm,int &km,int &cnt,int &ph){
    ph=k%4;k/=4;cnt=k%4;k/=4;km=k%8;k/=8;pm=k%4;k/=4;fm=k%8;k/=8;
    int len=k%8;k/=8;
    b.assign(len,0);
    for(int i=len-1;i>=0;i--){b[i]=k%64;k/=64;}
}

int main(){
    cin>>R>>C>>P>>sc>>tc>>mc;
    g.resize(R);
    for(int i=0;i<R;i++) cin>>g[i];
    int np=0;
    bool flick=false,gate[3]={false,false,false};
    for(int i=0;i<R;i++)
        for(int j=0;j<C;j++){
            char ch=g[i][j];
            if(ch=='f'){fid[i][j]=nf++;fc.push_back(i*8+j);}
            if(ch=='p') pid[i][j]=np++;
            if(ch=='E') ex=i*8+j;
            if(ch>='0'&&ch<='3') flick=true;
            if(ch>='A'&&ch<='C') gate[ch-'A']=true;
        }
    int all=(1<<nf)-1;
    int k;cin>>k;
    vector<int> body(k);
    for(int i=0;i<k;i++){int r,c;cin>>r>>c;body[i]=(r-1)*8+(c-1);}

    // H[cell][eaten] = fewest moves to visit the remaining food and end on E (manhattan)
    auto md=[](int a,int b){return abs(a/8-b/8)+abs(a%8-b%8);};
    for(int cell=0;cell<64;cell++)
        for(int m=0;m<=all;m++){
            vector<int> rest;
            for(int i=0;i<nf;i++) if(!(m>>i&1)) rest.push_back(i);
            int best=INT_MAX;
            do{
                int d=0,cur=cell;
                for(int i:rest){d+=md(cur,fc[i]);cur=fc[i];}
                d+=md(cur,ex);
                best=min(best,d);
            }while(next_permutation(rest.begin(),rest.end()));
            H[cell][m]=best;
        }
    ll minc=min(sc,tc),extra=max(0,tc-sc);

    unordered_map<ull,pair<ll,int>> dist;
    priority_queue<tuple<ll,int,ll,int,ull>,vector<tuple<ll,int,ll,int,ull>>,greater<tuple<ll,int,ll,int,ull>>> pq;
    ull s=enc(body,0,0,0,0,0);
    dist[s]={0,0};
    int d0=0;
    for(int d=0;d<4;d++) if(body[1]/8+dr[d]==body[0]/8&&body[1]%8+dc[d]==body[0]%8) d0=d;
    pq.push({minc*H[body[0]][0]+extra*needTurn(body[0],d0,0),H[body[0]][0],0,0,s});

    while(!pq.empty()){
        auto [f1,f2,e,mv,key]=pq.top();pq.pop();
        if(dist[key]!=make_pair(e,mv)) continue;
        vector<int> b;int fm,pm,km,cnt,ph;
        dec(key,b,fm,pm,km,cnt,ph);
        int hr=b[0]/8,hc=b[0]%8;
        if(g[hr][hc]=='E'&&fm==all){cout<<e<<" "<<mv<<endl;return 0;}

        int nr0=b[1]/8,nc0=b[1]%8,last=0;
        for(int d=0;d<4;d++) if(nr0+dr[d]==hr&&nc0+dc[d]==hc) last=d;

        for(int d=0;d<4;d++){
            if(d==opp[last]) continue;
            if(cnt>0&&d!=last) continue;
            int nr=hr+dr[d],nc=hc+dc[d];
            if(nr<0||nr>=R||nc<0||nc>=C) continue;
            char ch=g[nr][nc];
            if(ch=='#') continue;
            if(ch>='A'&&ch<='C'&&!(km>>(ch-'A')&1)) continue;
            if(ch>='0'&&ch<='3'&&(mv+1)%P==ch-'0') continue;
            bool food=(ch=='f'&&!(fm>>fid[nr][nc]&1));
            int t=nr*8+nc,len=b.size();
            bool ok=true;
            for(int i=0;i<len;i++) if(b[i]==t&&(i!=len-1||food)) ok=false;
            if(!ok) continue;

            ll ne=e+(d==last?sc:tc)+(ch=='~'?mc:0);
            vector<int> nb;
            nb.push_back(t);
            for(int x:b) nb.push_back(x);
            if(!food) nb.pop_back();
            int nfm=fm,npm=pm,nkm=km,ncnt=cnt>0?cnt-1:0;
            if(ch>='a'&&ch<='c'&&gate[ch-'a']) nkm|=1<<(ch-'a');
            if(food) nfm|=1<<fid[nr][nc];
            if(ch=='p'&&!(pm>>pid[nr][nc]&1)){
                npm|=1<<pid[nr][nc];
                if(nb.size()>2) nb.pop_back();
                ncnt=2;
            }
            ull nk=enc(nb,nfm,npm,nkm,ncnt,flick?(mv+1)%P:0);
            auto it=dist.find(nk);
            if(it==dist.end()||make_pair(ne,mv+1)<it->second){
                dist[nk]={ne,mv+1};
                int h=H[t][nfm];
                pq.push({ne+minc*h+extra*needTurn(t,d,nfm),mv+1+h,ne,mv+1,nk});
            }
        }
    }
    cout<<-1<<endl;
    return 0;
}
