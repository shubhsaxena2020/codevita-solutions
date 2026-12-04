#include<bits/stdc++.h>
using namespace std;

int R,C;
vector<string> g;
int rt[105][105],dn[105][105];

bool hz(char ch){return ch=='-'||ch=='+';}
bool vt(char ch){return ch=='|'||ch=='+';}

int main(){
    cin>>R>>C;
    g.resize(R);
    for(int i=0;i<R;i++) cin>>g[i];

    for(int r=0;r<R;r++)
        for(int c=C-1;c>=0;c--){
            rt[r][c]=-1;
            if(hz(g[r][c])) rt[r][c]=(c+1<C&&hz(g[r][c+1]))?rt[r][c+1]:c;
        }
    for(int c=0;c<C;c++)
        for(int r=R-1;r>=0;r--){
            dn[r][c]=-1;
            if(vt(g[r][c])) dn[r][c]=(r+1<R&&vt(g[r+1][c]))?dn[r+1][c]:r;
        }

    vector<array<int,4>> rec;
    for(int r1=0;r1<R;r1++)
        for(int c1=0;c1<C;c1++){
            if(g[r1][c1]!='+') continue;
            for(int c2=c1+1;c2<=rt[r1][c1];c2++){
                if(g[r1][c2]!='+') continue;
                for(int r2=r1+1;r2<=dn[r1][c1];r2++){
                    if(g[r2][c1]!='+'||g[r2][c2]!='+') continue;
                    if(dn[r1][c2]>=r2&&rt[r2][c1]>=c2) rec.push_back({r1,c1,r2,c2});
                }
            }
        }

    int ans=0;
    for(int r=0;r<R;r++)
        for(int c=0;c<C;c++){
            if(g[r][c]!='O') continue;
            for(auto &x:rec){
                if(x[0]<r&&r+2<x[2]&&x[1]<c-1&&c+1<x[3]){ans++;break;}
            }
        }
    cout<<ans<<endl;
    return 0;
}
