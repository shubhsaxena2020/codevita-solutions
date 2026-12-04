#include<bits/stdc++.h>
using namespace std;

struct Car{int id,pr,at,ct,mw,rc,rt;};

int main(){
    int m,k;
    cin>>m>>k;
    vector<Car> v(m);
    map<char,int> pr={{'A',1},{'F',2},{'P',3},{'V',4},{'N',5}};
    for(auto &x:v){
        char ty;
        cin>>x.id>>ty>>x.at>>x.ct>>x.mw>>x.rc>>x.rt;
        x.pr=pr[ty];
    }

    vector<int> busy(k+1,0),wait;
    int best=0,left=0;
    for(int t=0;t<=500;t++){
        for(int i=0;i<m;i++) if(v[i].rc==-1&&v[i].at==t) wait.push_back(i);
        for(int i=0;i<m;i++) if(v[i].rc!=-1&&v[i].rt==t){
            busy[v[i].rc]=t+v[i].ct;
            best=max(best,t-v[i].at);
        }
        sort(wait.begin(),wait.end(),[&](int a,int b){
            if(v[a].pr!=v[b].pr) return v[a].pr<v[b].pr;
            if(v[a].at!=v[b].at) return v[a].at<v[b].at;
            return v[a].id<v[b].id;
        });
        for(int c=1;c<=k;c++){
            if(busy[c]>t) continue;
            int nxt=INT_MAX;
            for(int i=0;i<m;i++) if(v[i].rc==c&&v[i].rt>t) nxt=min(nxt,v[i].rt);
            for(int j=0;j<(int)wait.size();j++){
                Car &x=v[wait[j]];
                if(t+x.ct<=nxt){
                    busy[c]=t+x.ct;
                    best=max(best,t-x.at);
                    wait.erase(wait.begin()+j);
                    break;
                }
            }
        }
        vector<int> keep;
        for(int i:wait){
            if(v[i].at+v[i].mw==t) left++;
            else keep.push_back(i);
        }
        wait=keep;
    }
    cout<<best<<" "<<left<<endl;
    return 0;
}
