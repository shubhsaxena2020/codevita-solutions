#include<bits/stdc++.h>
using namespace std;

int mir[128],wat[128];

int main(){
    string s1="AHIMOTUVWXYovwx";
    for(char ch:s1) mir[(int)ch]=ch;
    mir['b']='d';mir['d']='b';mir['p']='q';mir['q']='p';
    string s2="BCDEHIOXox";
    for(char ch:s2) wat[(int)ch]=ch;
    wat['P']='b';wat['b']='P';wat['d']='q';wat['q']='d';
    wat['M']='W';wat['W']='M';wat['p']='b';

    // read everything: r, c, the cells (with or without spaces), k is the last token
    vector<string> tok;
    string w;
    while(cin>>w) tok.push_back(w);
    int r=stoi(tok[0]),c=stoi(tok[1]),k=stoi(tok.back());
    string cells="";
    for(int i=2;i+1<(int)tok.size();i++) cells+=tok[i];
    bool bad=(int)cells.size()!=r*c;
    for(char ch:cells) if(!isalpha((unsigned char)ch)) bad=true;
    if(bad){cout<<-1<<endl;return 0;}
    vector<vector<int>> a(r,vector<int>(c));
    for(int i=0;i<r;i++)
        for(int j=0;j<c;j++) a[i][j]=cells[i*c+j]<<2;

    // cell = letter<<2 | h<<1 | v
    for(int t=0;t<k;t++){
        int op=t%4;
        if(op==0||op==2){
            for(auto &row:a){
                vector<int> rev(row.rbegin(),row.rend());
                for(auto &x:rev) x^=2;
                if(op==0) row.insert(row.end(),rev.begin(),rev.end());
                else{rev.insert(rev.end(),row.begin(),row.end());row=rev;}
            }
        }
        else{
            vector<vector<int>> rev(a.rbegin(),a.rend());
            for(auto &row:rev) for(auto &x:row) x^=1;
            if(op==1) a.insert(a.end(),rev.begin(),rev.end());
            else{rev.insert(rev.end(),a.begin(),a.end());a=rev;}
        }
    }

    int n=a.size(),m=a[0].size();
    vector<vector<double>> b(n,vector<double>(m));
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++){
            int x=a[i][j],ch=x>>2;
            if(x&2) ch=mir[ch];
            if(ch&&(x&1)) ch=wat[ch];
            b[i][j]=ch?0:1;
        }

    int rk=0;
    for(int col=0;col<m&&rk<n;col++){
        int p=rk;
        for(int i=rk;i<n;i++) if(fabs(b[i][col])>fabs(b[p][col])) p=i;
        if(fabs(b[p][col])<1e-9) continue;
        swap(b[p],b[rk]);
        for(int i=rk+1;i<n;i++){
            double f=b[i][col]/b[rk][col];
            if(fabs(f)<1e-12) continue;
            for(int j=col;j<m;j++) b[i][j]-=f*b[rk][j];
        }
        rk++;
    }
    cout<<rk<<endl;
    return 0;
}
