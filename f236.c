// f(n)=#{k>=0: n-2^k prime}. For odd n>3 only k>=1 matter. Bit i <-> odd number 2i+1.
// Computes least odd n<=N with f(n)=m for each m, and max f.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef unsigned long long u64;
int main(int argc,char**argv){
  u64 N=strtoull(argv[1],0,10); // max n
  u64 nb=(N+1)/2+64; u64 nw=nb/64+2;
  u64*B=calloc(nw,8); if(!B){puts("nomem");return 1;}
  // segmented odd sieve: set bit for odd primes
  u64 sq=(u64)sqrtl((long double)N)+1; char*sm=calloc(sq+1,1); u64*pr=malloc(8*(sq/2+10)); int np=0;
  for(u64 i=2;i<=sq;i++) if(!sm[i]){ if(i>2) pr[np++]=i; for(u64 j=i*i;j<=sq;j+=i) sm[j]=1; }
  const u64 SEG=1ULL<<21; // bits per segment (odd numbers)
  unsigned char*s=malloc(SEG);
  for(u64 lo=0; lo<nb; lo+=SEG){ // indices [lo,lo+SEG): numbers 2i+1
    u64 hi=lo+SEG; if(hi>nb) hi=nb; memset(s,1,hi-lo);
    u64 nlo=2*lo+1, nhi=2*hi+1;
    for(int t=0;t<np;t++){ u64 p=pr[t]; if(p*p>=nhi) break; u64 st=p*p; if(st<nlo){ st=(nlo+p-1)/p*p; } if((st&1)==0) st+=p; for(u64 m=st;m<nhi;m+=2*p) s[(m-1)/2-lo]=0; }
    for(u64 i=lo;i<hi;i++) if(s[i-lo]) B[i>>6]|=1ULL<<(i&63);
  }
  B[0]&=~1ULL; // 1 not prime
  fprintf(stderr,"sieved\n");
  { u64 c=0; for(u64 w=0;w<nw;w++) c+=__builtin_popcountll(B[w]); fprintf(stderr,"odd primes<=N: %llu\n",c); }
  u64 first[64]; memset(first,0,sizeof first); u64 hist[64]; memset(hist,0,sizeof hist);
  int K=1; while((1ULL<<(K+1))<N) K++; // shifts 2^(k-1) for k=1..K
  u64 maxw=(N+1)/2/64; // words of n indices
  for(u64 w=0; w<=maxw; w++){
    u64 c[6]={0,0,0,0,0,0};
    for(int k=1;k<=K;k++){
      u64 sh=1ULL<<(k-1); // index shift
      u64 base=w*64; if(base+63<sh) continue; // all negative
      // bits at indices base-sh .. base-sh+63
      long long st=(long long)base-(long long)sh; u64 x;
      if(st>=0){ u64 q=st>>6, r=st&63; x= r? (B[q]>>r)|(B[q+1]<<(64-r)) : B[q]; }
      else { u64 q=(u64)(-st); /* first q bits invalid */ x = B[0]<<q; }
      u64 carry=x; for(int j=0;j<6;j++){ u64 t=c[j]&carry; c[j]^=carry; carry=t; }
    }
    u64 hi16=c[4]|c[5];
    // histogram via planes is costly; only examine words with some count>=12: c3&c2 or hi16
    u64 cand=hi16 | (c[3]&c[2]);
    while(cand){ int b=__builtin_ctzll(cand); cand&=cand-1; u64 i=w*64+b; u64 n=2*i+1; if(n>N||n<=3) continue;
      int v=0; for(int j=0;j<6;j++) v|=((c[j]>>b)&1)<<j; hist[v]++; if(!first[v]) first[v]=n; if(v>=21) printf("HIT n=%llu f=%d\n",n,v); }
  }
  for(int m=12;m<64;m++) if(hist[m]) printf("m=%d count=%llu first=%llu\n",m,hist[m],first[m]);
  return 0;
}
