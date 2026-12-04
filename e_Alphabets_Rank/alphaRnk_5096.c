#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<math.h>

int mir[128],wat[128];
int a[165][165];
double b[165][165];
char tok[2000][105];
char cells[20000];

int main(){
    int i,j,t;
    const char *s1="AHIMOTUVWXYovwx",*s2="BCDEHIOXox";
    for(i=0;s1[i];i++) mir[(int)s1[i]]=s1[i];
    mir['b']='d';mir['d']='b';mir['p']='q';mir['q']='p';
    for(i=0;s2[i];i++) wat[(int)s2[i]]=s2[i];
    wat['P']='b';wat['b']='P';wat['d']='q';wat['q']='d';
    wat['M']='W';wat['W']='M';wat['p']='b';

    /* read r, c, the cells (with or without spaces), k is the last token */
    int nt=0;
    while(nt<2000&&scanf("%100s",tok[nt])==1) nt++;
    int r,c,k;
    sscanf(tok[0],"%d",&r);
    sscanf(tok[1],"%d",&c);
    sscanf(tok[nt-1],"%d",&k);
    int len=0,bad=0;
    for(i=2;i+1<nt;i++){
        int l=strlen(tok[i]);
        if(len+l>=20000){bad=1;break;}
        memcpy(cells+len,tok[i],l);
        len+=l;
    }
    if(len!=r*c) bad=1;
    for(i=0;i<len;i++) if(!isalpha((unsigned char)cells[i])) bad=1;
    if(bad){printf("-1\n");return 0;}

    /* cell = letter<<2 | h<<1 | v */
    int n=r,m=c;
    for(i=0;i<n;i++)
        for(j=0;j<m;j++) a[i][j]=cells[i*c+j]<<2;

    for(t=0;t<k;t++){
        int op=t%4;
        if(op==0){
            for(i=0;i<n;i++)
                for(j=0;j<m;j++) a[i][m+j]=a[i][m-1-j]^2;
            m*=2;
        }
        else if(op==1){
            for(i=0;i<n;i++)
                for(j=0;j<m;j++) a[n+i][j]=a[n-1-i][j]^1;
            n*=2;
        }
        else if(op==2){
            for(i=0;i<n;i++){
                for(j=m-1;j>=0;j--) a[i][j+m]=a[i][j];
                for(j=0;j<m;j++) a[i][j]=a[i][2*m-1-j]^2;
            }
            m*=2;
        }
        else{
            for(i=n-1;i>=0;i--)
                for(j=0;j<m;j++) a[i+n][j]=a[i][j];
            for(i=0;i<n;i++)
                for(j=0;j<m;j++) a[i][j]=a[2*n-1-i][j]^1;
            n*=2;
        }
    }

    for(i=0;i<n;i++)
        for(j=0;j<m;j++){
            int x=a[i][j],ch=x>>2;
            if(x&2) ch=mir[ch];
            if(ch&&(x&1)) ch=wat[ch];
            b[i][j]=ch?0:1;
        }

    int rk=0,col;
    for(col=0;col<m&&rk<n;col++){
        int p=rk;
        for(i=rk;i<n;i++) if(fabs(b[i][col])>fabs(b[p][col])) p=i;
        if(fabs(b[p][col])<1e-9) continue;
        for(j=0;j<m;j++){double tmp=b[p][j];b[p][j]=b[rk][j];b[rk][j]=tmp;}
        for(i=rk+1;i<n;i++){
            double f=b[i][col]/b[rk][col];
            if(fabs(f)<1e-12) continue;
            for(j=col;j<m;j++) b[i][j]-=f*b[rk][j];
        }
        rk++;
    }
    printf("%d\n",rk);
    return 0;
}
