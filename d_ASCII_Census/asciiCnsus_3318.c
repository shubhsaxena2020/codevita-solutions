#include<stdio.h>

int R,C;
char g[105][105];
int rt[105][105],dn[105][105];
int pr[12000],pc[12000],done[12000],np;

int hz(char ch){return ch=='-'||ch=='+';}
int vt(char ch){return ch=='|'||ch=='+';}

int main(){
    int r,c,i;
    scanf("%d %d",&R,&C);
    for(i=0;i<R;i++) scanf("%104s",g[i]);

    for(r=0;r<R;r++)
        for(c=C-1;c>=0;c--){
            rt[r][c]=-1;
            if(hz(g[r][c])) rt[r][c]=(c+1<C&&hz(g[r][c+1]))?rt[r][c+1]:c;
        }
    for(c=0;c<C;c++)
        for(r=R-1;r>=0;r--){
            dn[r][c]=-1;
            if(vt(g[r][c])) dn[r][c]=(r+1<R&&vt(g[r+1][c]))?dn[r+1][c]:r;
        }

    for(r=0;r<R;r++)
        for(c=0;c<C;c++)
            if(g[r][c]=='O'){pr[np]=r;pc[np]=c;np++;}

    int ans=0,r1,c1,r2,c2;
    for(r1=0;r1<R;r1++)
        for(c1=0;c1<C;c1++){
            if(g[r1][c1]!='+') continue;
            for(c2=c1+1;c2<=rt[r1][c1];c2++){
                if(g[r1][c2]!='+') continue;
                for(r2=r1+1;r2<=dn[r1][c1];r2++){
                    if(g[r2][c1]!='+'||g[r2][c2]!='+') continue;
                    if(dn[r1][c2]<r2||rt[r2][c1]<c2) continue;
                    for(i=0;i<np;i++){
                        if(done[i]) continue;
                        if(r1<pr[i]&&pr[i]+2<r2&&c1<pc[i]-1&&pc[i]+1<c2){done[i]=1;ans++;}
                    }
                }
            }
        }
    printf("%d\n",ans);
    return 0;
}
