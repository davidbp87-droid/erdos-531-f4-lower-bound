// Exact-gain min-conflicts for Erdos #531 F(4).
// Gain of flipping p computed exactly in one enumeration of monochromatic
// and 1-defect FS(A) sets, |A|=4: gain = created - destroyed.
// Usage: repair_gain N seconds seed initfile
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAXW 16
#define MAXN 1024
static int N,W;
static unsigned char *col,*initcol;
static unsigned long long rngs;
static unsigned rnd(){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return (unsigned)(rngs>>32);}
static int sums[15],nsums;
static unsigned long long sh[2][MAXN+1][MAXW];
static long long created[MAXN+1],destroyed[MAXN+1],V;
static void build(){
  unsigned long long bits[2][MAXW]={0};
  for(int x=1;x<=N;x++)bits[col[x]][x>>6]|=1ULL<<(x&63);
  for(int c=0;c<2;c++)for(int s=0;s<=N;s++){
    int ws=s>>6,bs=s&63;
    for(int w=0;w<W;w++){
      unsigned long long v=0;
      if(w+ws<MAXW)v=bits[c][w+ws]>>bs;
      if(bs&&w+ws+1<MAXW)v|=bits[c][w+ws+1]<<(64-bs);
      sh[c][s][w]=v;
    }
  }
}
static void rec(int k,int sum,int c,int last,int defect){
  int lo=last+1,hi=N-sum;if(hi>N)hi=N;if(lo>hi)return;
  unsigned long long cand[MAXW];
  for(int w=0;w<W;w++)cand[w]=sh[c][0][w];
  for(int i=0;i<nsums;i++){unsigned long long*r=sh[c][sums[i]];for(int w=0;w<W;w++)cand[w]&=r[w];}
  for(int w=0;w<W;w++){int base=w<<6;
    if(base+63<lo||base>hi){cand[w]=0;continue;}
    if(base<lo)cand[w]&=~0ULL<<(lo-base);
    if(base+63>hi)cand[w]&=(hi-base==63)?~0ULL:((1ULL<<(hi-base+1))-1);}
  // collect candidates (x,defect)
  int xs[2048],ds[2048],nx=0;
  for(int w=0;w<W;w++){unsigned long long word=cand[w];
    while(word){int b=__builtin_ctzll(word);word&=word-1;xs[nx]=(w<<6)+b;ds[nx++]=defect;}}
  if(defect==0){
    int ss[16],nss=0;ss[nss++]=0;for(int i=0;i<nsums;i++)ss[nss++]=sums[i];
    for(int j=0;j<nss;j++){
      unsigned long long cand2[MAXW];
      for(int w=0;w<W;w++)cand2[w]=sh[1-c][ss[j]][w];
      for(int t=0;t<nss;t++)if(t!=j){unsigned long long*r=sh[c][ss[t]];for(int w=0;w<W;w++)cand2[w]&=r[w];}
      for(int w=0;w<W;w++){int base=w<<6;
        if(base+63<lo||base>hi){cand2[w]=0;continue;}
        if(base<lo)cand2[w]&=~0ULL<<(lo-base);
        if(base+63>hi)cand2[w]&=(hi-base==63)?~0ULL:((1ULL<<(hi-base+1))-1);
        cand2[w]&=~cand[w];}
      for(int w=0;w<W;w++){unsigned long long word=cand2[w];
        while(word){int b=__builtin_ctzll(word);word&=word-1;int x=(w<<6)+b;
          if(nx<2048){xs[nx]=x;ds[nx++]=x+ss[j];}}}
    }
  }else{
    int ss[16],nss=0;ss[nss++]=0;for(int i=0;i<nsums;i++)ss[nss++]=sums[i];
    for(int j=0;j<nss;j++){
      int x=defect-ss[j];
      if(x<lo||x>hi)continue;
      if(cand[x>>6]>>(x&63)&1ULL)continue;
      int ok=1,dup=0;
      for(int t=0;t<nss;t++)if(col[x+ss[t]]!=c&&x+ss[t]!=defect)ok=0;
      for(int t=0;t<nx;t++)if(xs[t]==x)dup=1;
      if(ok&&!dup&&nx<2048){xs[nx]=x;ds[nx++]=defect;}
    }
  }
  for(int i=0;i<nx;i++){
    int x=xs[i],d=ds[i];
    if(k==3){
      if(d==0){
        V++;
        int all[15],na=0;
        for(int t=0;t<nsums;t++)all[na++]=sums[t];
        all[na++]=x;
        for(int t=0;t<nsums;t++)all[na++]=x+sums[t];
        for(int t=0;t<na;t++){int seen=0;for(int u=0;u<t;u++)if(all[u]==all[t])seen=1;
          if(!seen)destroyed[all[t]]++;}
      }else created[d]++;
    }else{
      int old=nsums;
      for(int t=0;t<old;t++)sums[nsums++]=x+sums[t];
      sums[nsums++]=x;
      rec(k+1,sum+x,c,x,d);
      nsums=old;
    }
  }
}
static void gains(){
  build();V=0;memset(created,0,sizeof(created));memset(destroyed,0,sizeof(destroyed));
  for(int c=0;c<2;c++){nsums=0;rec(0,0,c,0,0);}
}
int main(int argc,char**argv){
  N=atoi(argv[1]);double secs=atof(argv[2]);rngs=strtoull(argv[3],NULL,10)*2654435761ULL+777;
  W=(N+64)/64;col=malloc(N+2);initcol=malloc(N+2);
  FILE*f=fopen(argv[4],"r");int ch,i=1;
  while((ch=fgetc(f))!=EOF&&i<=N){if(ch=='0'||ch=='1')initcol[i++]=ch-'0';}
  fclose(f);int initlen=i-1;for(;i<=N;i++)initcol[i]=0;
  struct timespec t0;clock_gettime(CLOCK_MONOTONIC,&t0);
  int *tabu=calloc(N+2,sizeof(int));
  unsigned char *bestcol=malloc(N+2);long long bestV=1LL<<60;
  long long totalsteps=0;int restart=0;
  while(1){
    struct timespec tn;clock_gettime(CLOCK_MONOTONIC,&tn);
    double el=(tn.tv_sec-t0.tv_sec)+(tn.tv_nsec-t0.tv_nsec)/1e9;
    if(el>secs)break;
    restart++;
    if(restart==1||bestV>1000000||restart%40==0){
      memcpy(col,initcol,N+2);
      for(int j=initlen+1;j<=N;j++)col[j]=rnd()&1;
      if(restart>1){int pert=30+rnd()%60;for(int j=0;j<pert;j++)col[1+rnd()%N]^=1;}
    }else{
      memcpy(col,bestcol,N+2);
      int pert=1+rnd()%6;
      for(int j=0;j<pert;j++){
        gains();
        int candp[1024],nc=0;
        for(int p=1;p<=N;p++)if(!destroyed[p]&&created[p]<=3)candp[nc++]=p;
        if(nc)col[candp[rnd()%nc]]^=1; else col[1+rnd()%N]^=1;
      }
    }
    memset(tabu,0,(N+2)*sizeof(int));
    gains();
    long long localbest=V;int sincebest=0;
    printf("restart %d t=%.1f V0=%lld\n",restart,el,V);fflush(stdout);
    for(int step=1;step<=100000;step++){
      if(V==0)break;
      if((step&15)==0){clock_gettime(CLOCK_MONOTONIC,&tn);el=(tn.tv_sec-t0.tv_sec)+(tn.tv_nsec-t0.tv_nsec)/1e9;if(el>secs)break;}
      int chosen=-1;
      if(rnd()%100<3){
        // random position in a violation: sample p weighted by destroyed
        long long tot=0;for(int p=1;p<=N;p++)tot+=destroyed[p];
        long long r=rnd()%(unsigned)tot;
        for(int p=1;p<=N;p++){r-=destroyed[p];if(r<0){chosen=p;break;}}
      }else{
        long long bestgain=1LL<<60;int ties=0;
        for(int p=1;p<=N;p++){
          if(!destroyed[p])continue;
          long long g=created[p]-destroyed[p];
          if(tabu[p]>step&&V+g>=localbest)g+=1000000;
          if(g<bestgain){bestgain=g;chosen=p;ties=1;}
          else if(g==bestgain&&rnd()%++ties==0)chosen=p;
        }
      }
      col[chosen]^=1;tabu[chosen]=step+5+rnd()%20;totalsteps++;
      gains();
      if(V<localbest){localbest=V;sincebest=0;}else sincebest++;
      if(V<bestV){bestV=V;memcpy(bestcol,col,N+2);
        clock_gettime(CLOCK_MONOTONIC,&tn);el=(tn.tv_sec-t0.tv_sec)+(tn.tv_nsec-t0.tv_nsec)/1e9;
        printf("t=%.1f restart=%d step=%d V=%lld\n",el,restart,step,V);fflush(stdout);
        if(argc>5){FILE*o=fopen(argv[5],"w");for(int j=1;j<=N;j++)fputc('0'+bestcol[j],o);fputc('\n',o);fclose(o);}
        if(V==0)break;
      }
      if(sincebest>250)break;
    }
    if(bestV==0)break;
  }
  printf("DONE N=%d bestV=%lld restarts=%d steps=%lld\n",N,bestV,restart,totalsteps);
  for(int j=1;j<=N;j++)putchar('0'+bestcol[j]);
  printf("\n");
  return bestV==0?0:2;
}
