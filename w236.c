/* My own check for #236: f(n) = #{k>=0 : n-2^k prime}, odd n in [5,N]. Blocks of W odd-n; for each block,
   one sieve window covers shifts 2^k <= 2W (k<=S), each larger shift gets its own window. Bit-sliced counters. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64; typedef long long i64;
static unsigned *P; static int np;
static u64 *buf1,*buf2;
/* bit i <-> odd number lo+2i, i in [0,nb); lo odd, may be negative */
static void sieve(i64 lo,u64 nb,u64*out){
  u64 nw=(nb+63)/64; memset(out,0xff,nw*8);
  if(nb%64) out[nw-1]&=(~0ULL)>>(64-nb%64);
  i64 hi=lo+2*(i64)nb; /* exclusive */
  for(i64 v=lo; v<3 && v<hi; v+=2){ u64 i=(v-lo)/2; out[i>>6]&=~(1ULL<<(i&63)); }
  for(int t=0;t<np;t++){ i64 p=P[t]; if(p*p>=hi) break;
    i64 st=p*p; if(st<lo){ i64 q=(lo+p-1)/p; if(lo<0) q=lo/p; st=q*p; if(st<lo) st+=p; }
    if(((st%2)+2)%2==0) st+=p;
    for(i64 m=st;m<hi;m+=2*p){ u64 i=(u64)(m-lo)/2; out[i>>6]&=~(1ULL<<(i&63)); } }
}
static inline u64 getw(const u64*b,u64 nb,i64 idx){ /* 64 bits starting at bit idx (idx may be <0) */
  if(idx<0){ if(idx<=-64) return 0; return b[0]<<(-idx); }
  u64 q=idx>>6,r=idx&63; u64 lo=b[q]; u64 hi=((q+1)*64<nb+64)? b[q+1]:0; return r? (lo>>r)|(hi<<(64-r)) : lo; }
int main(int argc,char**argv){
  u64 N=strtoull(argv[1],0,10); u64 W=1ULL<<26; /* odd n per block */
  u64 lim=1; while(lim*lim<=N) lim++; char*sm=calloc(lim+1,1); P=malloc(4*lim);
  for(u64 i=2;i<=lim;i++) if(!sm[i]){ if(i>2) P[np++]=i; for(u64 j=i*i;j<=lim;j+=i) sm[j]=1; }
  int S=27; /* 2^k <= 2W = 2^27 handled by window 1 */
  u64 nb1=W+(1ULL<<(S-1))+64; buf1=malloc(((nb1+63)/64+2)*8); buf2=malloc(((W+64)/64+2)*8);
  u64 hist[64]={0},first[64]={0}; u64 *c=malloc(6*(W/64)*8);
  int part=atoi(argv[2]),parts=atoi(argv[3]); u64 blk=0;
  for(u64 A=1; A<=N; A+=2*W,blk++){ if((int)(blk%parts)!=part) continue; /* n = A+2i, i<W */
    memset(c,0,6*(W/64)*8);
    i64 lo1=(i64)A-(1LL<<S); sieve(lo1,nb1,buf1);
    for(int k=1;(1ULL<<k)<A+2*W;k++){
      const u64*b; u64 nb; i64 off; /* bit for n=A+2i is at index off+i */
      if(k<=S){ b=buf1; nb=nb1; off=((i64)A-(1LL<<k)-lo1)/2; }
      else { i64 lo=(i64)A-(1LL<<k); sieve(lo,W+64,buf2); b=buf2; nb=W+64; off=0; }
      for(u64 w=0;w<W/64;w++){ u64 x=getw(b,nb,off+(i64)(w*64)); u64*cc=c+6*w;
        for(int j=0;j<6;j++){ u64 t=cc[j]&x; cc[j]^=x; x=t; } }
    }
    for(u64 w=0;w<W/64;w++){ u64*cc=c+6*w; u64 cand=cc[4]|cc[5]|(cc[3]&cc[2]);
      while(cand){ int b=__builtin_ctzll(cand); cand&=cand-1; u64 n=A+2*(w*64+b); if(n>N||n<5) continue;
        int v=0; for(int j=0;j<6;j++) v|=((cc[j]>>b)&1)<<j; hist[v]++; if(!first[v]) first[v]=n; if(v>=21) printf("HIT n=%llu f=%d\n",n,v); } }
    fprintf(stderr,"%llu\n",A); }
  for(int m=12;m<64;m++) if(hist[m]) printf("m=%d count=%llu first=%llu\n",m,hist[m],first[m]);
  return 0; }
