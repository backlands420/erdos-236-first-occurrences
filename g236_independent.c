// Independent check: plain odd sieve (byte per odd), then direct loop over k for each odd n.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
int main(int c,char**v){ u64 N=strtoull(v[1],0,10); u64 H=N/2+1; // byte i <-> 2i+1
  unsigned char*s=malloc(H/8+1); memset(s,0xff,H/8+1);
  #define CL(i) s[(i)>>3]&=~(1<<((i)&7))
  #define GT(i) ((s[(i)>>3]>>((i)&7))&1)
  CL(0);
  for(u64 i=1; (2*i+1)*(2*i+1)<=2*H; i++) if(GT(i)){ u64 p=2*i+1; for(u64 j=(p*p-1)/2;j<H;j+=p) CL(j); }
  u64 first[64]={0}; int best=0;
  for(u64 n=5;n<=N;n+=2){ int f=0; for(u64 t=2;t<n;t<<=1){ u64 m=n-t; if(m>=3 && GT((m-1)/2)) f++; }
    if(f>=19 && !first[f]){ first[f]=n; printf("first f=%d n=%llu\n",f,n); fflush(stdout);} if(f>best) best=f; }
  printf("max=%d\n",best); return 0; }
