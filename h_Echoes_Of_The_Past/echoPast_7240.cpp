#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int R,C,D,M;
string g;
int dr[4]={-1,1,0,0},dc[4]={0,0,-1,1};

bool isGate(char ch){return ch>='A'&&ch<='Z'&&ch!='S'&&ch!='T';}
bool isSwitch(char ch){return ch>='a'&&ch<='z';}

struct St{int p,e,q,m;};

int main(){
    cin>>R>>C>>D>>M;
    string w;
    while(cin>>w) g+=w;
    int start=0,target=0,gateAt[26];
    bool traps=false;
    for(int i=0;i<R*C;i++){
        char ch=g[i];
        if(ch=='S') start=i;
        else if(ch=='T') target=i;
        else if(ch=='!') traps=true;
        else if(isGate(ch)) gateAt[ch-'A']=i;
    }

    // quick check: flood fill from S, a gate is passable only if its switch is reachable
    vector<char> reach(R*C,0);
    int cnt=0;
    while(true){
        bool sw[26]={};
        for(int i=0;i<R*C;i++) if(reach[i]&&isSwitch(g[i])) sw[g[i]-'a']=true;
        vector<char> nr(R*C,0);
        vector<int> st={start};
        nr[start]=1;
        int c2=1;
        while(!st.empty()){
            int x=st.back();st.pop_back();
            for(int d=0;d<4;d++){
                int r=x/C+dr[d],c=x%C+dc[d];
                if(r<0||r>=R||c<0||c>=C) continue;
                int y=r*C+c;
                if(nr[y]||g[y]=='#') continue;
                if(isGate(g[y])&&!sw[g[y]-'A']) continue;
                nr[y]=1;c2++;st.push_back(y);
            }
        }
        reach=nr;
        if(c2==cnt) break;
        cnt=c2;
    }
    if(!reach[target]){cout<<-1<<endl;return 0;}

    int full=(1<<(2*D))-1;
    vector<St> cur={{start,start,0,0}};
    unordered_set<ull> seen;
    for(int turn=1;turn<=M&&!cur.empty();turn++){
        int ph=(turn-1)%6;
        bool act=ph>=2&&ph<=4;
        vector<St> nxt;
        for(auto s:cur){
            int pr=s.p/C,pc=s.p%C;
            for(int d=0;d<4;d++){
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
                if(np==target){cout<<turn<<endl;return 0;}
                ull key=(ull)np;
                key=key*256+ne;
                key=key*1024+q2;
                key=(key<<26)|m2;
                key=key*8+(traps?turn%6:0);
                key=key*8+min(turn,D);
                if(seen.insert(key).second) nxt.push_back({np,ne,q2,m2});
            }
        }
        cur=nxt;
    }
    cout<<-1<<endl;
    return 0;
}
