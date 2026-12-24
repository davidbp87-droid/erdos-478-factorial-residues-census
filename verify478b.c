/* Independent second implementation for Erdős #478 census.
   Uses Wilson pairing: (p-k)! = (-1)^k / (k-1)! (mod p), with batch
   inversion of factorials, instead of the direct forward factorial scan.
   Usage: verify478b X  -> prints "p count" for primes p<=X. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static long modpow(long a,long e,long p){ long r=1; while(e){ if(e&1)r=r*a%p; a=a*a%p; e>>=1;} return r; }
int main(int argc,char**argv){
 long X=atol(argv[1]);
 uint8_t *comp=calloc(X+1,1);
 int *seen=calloc(X+1,sizeof(int)); int mark=0;
 long *fact=malloc((X+1)*sizeof(long));
 for(long p=2;p<=X;p++){
   if(comp[p]) continue;
   if(p*p<=X) for(long j=p*p;j<=X;j+=p) comp[j]=1;
   mark++; long cnt=0;
   if(p==2){ printf("2 1\n"); continue; }
   long half=(p-1)/2;
   fact[0]=1;
   for(long k=1;k<=half;k++){ fact[k]=fact[k-1]*k%p; if(seen[fact[k]]!=mark){seen[fact[k]]=mark;cnt++;} }
   /* residues for k=half+1..p-1: write k=p-j, j=1..half:
      (p-j)! = (-1)^j / (j-1)! ; need inv factorials descending */
   long inv=modpow(fact[half],p-2,p); /* inv(half!) */
   for(long j=half;j>=1;j--){
     /* inv((j-1)!) = inv(j!) * j */
     long invfact_jm1 = inv * j % p;
     long r = (j%2==0)? invfact_jm1 : (p-invfact_jm1)%p;
     if(seen[r]!=mark){seen[r]=mark;cnt++;}
     inv = invfact_jm1;
   }
   printf("%ld %ld\n",p,cnt);
 }
 return 0;
}
