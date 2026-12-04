#include<bits/stdc++.h>
using namespace std;

int a[1005],st[205],len[205];
bool used[205];

int main(){
    int n,q;
    cin>>n>>q;
    while(q--){
        string s;
        cin>>s;
        if(s=="ALLOCATE"){
            int id,k;
            cin>>id>>k;
            if(used[id]&&len[id]==0) continue;
            if(len[id]>0){
                int e=st[id]+len[id];
                if(e+k-1>n) continue;
                bool ok=true;
                for(int i=e;i<e+k;i++) if(a[i]) ok=false;
                if(!ok) continue;
                for(int i=e;i<e+k;i++) a[i]=id;
                len[id]+=k;
            }
            else{
                int i=1;
                while(i<=n){
                    if(a[i]){i++;continue;}
                    int j=i;
                    while(j<=n&&a[j]==0) j++;
                    if(j-i>=k){
                        for(int x=i;x<i+k;x++) a[x]=id;
                        st[id]=i;len[id]=k;used[id]=true;
                        break;
                    }
                    i=j;
                }
            }
        }
        else if(s=="FREE"){
            int id,k;
            cin>>id>>k;
            if(len[id]==0||k>len[id]) continue;
            int e=st[id]+len[id]-1;
            for(int i=e;i>e-k;i--) a[i]=0;
            len[id]-=k;
        }
        else if(s=="COMPACT"){
            int p=1;
            for(int i=1;i<=n;i++) if(a[i]) a[p++]=a[i];
            while(p<=n) a[p++]=0;
            for(int i=n;i>=1;i--) if(a[i]) st[a[i]]=i;
        }
        else{
            int tot=0,mx=0,cnt=0,c=0;
            for(int i=1;i<=n+1;i++){
                if(i<=n&&a[i]==0){c++;tot++;}
                else{
                    if(c){cnt++;mx=max(mx,c);}
                    c=0;
                }
            }
            cout<<tot<<" "<<mx<<" "<<cnt<<endl;
        }
    }
    return 0;
}
