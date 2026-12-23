// Independent direct verifier for Erdos #531 witnesses, k=4.
// Enumerates every a<b<c<d with a+b+c+d<=N and tests all 15 subset sums.
// Usage: verify_direct witness.txt
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); if(!f){perror("open");return 1;}
  static unsigned char col[100000]; int N=0,ch;
  while((ch=fgetc(f))!=EOF){ if(ch=='0'||ch=='1') col[++N]=ch-'0'; }
  fclose(f);
  long long tested=0,mono=0;
  for(int a=1;a<=N;a++)for(int b=a+1;a+b<=N;b++){
    // subset sums so far: a,b,a+b -- no pruning by colour: direct enumeration
    for(int c=b+1;a+b+c<=N;c++)for(int d=c+1;a+b+c+d<=N;d++){
      tested++;
      int s[15]={a,b,c,d,a+b,a+c,a+d,b+c,b+d,c+d,a+b+c,a+b+d,a+c+d,b+c+d,a+b+c+d};
      int c0=col[s[0]],ok=1;
      for(int i=1;i<15;i++)if(col[s[i]]!=c0){ok=0;break;}
      if(ok){mono++; if(mono<=5)printf("mono {%d,%d,%d,%d} colour %d\n",a,b,c,d,c0);}
    }
  }
  printf("N=%d tested=%lld mono=%lld\n",N,tested,mono);
  return mono?1:0;
}
