#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
int main(int argc,char**argv){
 long X=atol(argv[1]);
 uint8_t *comp=calloc(X+1,1);
 int *seen=calloc(X+1,sizeof(int)); int mark=0;
 FILE *fout=fopen(argv[2],"w");
 long long nprimes=0; double sumratio=0;
 double minr=2,maxr=0; long minp=0,maxp=0; long long minc=0,maxc=0;
 double minr2=2,maxr2=0; long minp2=0,maxp2=0; // p>200000
 for(long p=2;p<=X;p++){
   if(comp[p]) continue;
   if(p*p<=X) for(long j=p*p;j<=X;j+=p) comp[j]=1;
   mark++; long f=1; long cnt=0;
   for(long k=1;k<p;k++){ f=(f*k)%p; if(seen[f]!=mark){seen[f]=mark;cnt++;} }
   if(p>2 && f!=p-1){fprintf(stderr,"Wilson fail p=%ld f=%ld\n",p,f);return 1;}
   fprintf(fout,"%ld %ld\n",p,cnt); if(nprimes%1000==0)fflush(fout);
   nprimes++; double r=(double)cnt/p; sumratio+=r;
   if(r<minr){minr=r;minp=p;minc=cnt;} if(r>maxr){maxr=r;maxp=p;maxc=cnt;}
   if(p>200000){ if(r<minr2){minr2=r;minp2=p;} if(r>maxr2){maxr2=r;maxp2=p;} }
 }
 fclose(fout);
 printf("X=%ld primes=%lld mean_ratio=%.12f\n",X,nprimes,sumratio/nprimes);
 printf("min_ratio=%.12f p=%ld count=%lld\nmax_ratio=%.12f p=%ld count=%lld\n",minr,minp,minc,maxr,maxp,maxc);
 if(maxp2) printf("range_gt200000 min_ratio=%.12f p=%ld max_ratio=%.12f p=%ld\n",minr2,minp2,maxr2,maxp2);
 return 0;
}
