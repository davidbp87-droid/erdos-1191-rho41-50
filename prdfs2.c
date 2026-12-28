#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
// usage: prdfs n p q tlim budget noise tbase tslope seed prefixfile keep
// keep = number of prefix marks b0..b_{keep-1} fixed from file
static int n,capv[128],b[128],keep; static unsigned char diff[65536];
static long long nodes,budget; static double TLIM; static struct timespec T0; static int timedout; static uint64_t rs; static double noise,tslope,tbase;
static uint64_t rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int dfs(int k){
 if(k>n)return 1; if(timedout)return 0;
 if(++nodes>budget)return 0;
 if((nodes&0x3FFFF)==0){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);if(t.tv_sec-T0.tv_sec+(t.tv_nsec-T0.tv_nsec)*1e-9>TLIM){timedout=1;return 0;}}
 int adm[4096],na=0;
 for(int x=b[k-1]+1;x<=capv[k];x++){int ok=1;
   for(int i=0;i<k;i++)if(diff[x-b[i]]){ok=0;break;}
   if(ok)adm[na++]=x;}
 double target=fmin(0.995,tbase+tslope*k);
 static double sc[65536]; static int idx[65536];
 for(int i=0;i<na;i++){sc[adm[i]]=fabs((double)adm[i]/capv[k]-target)+noise*(rnd()%10000)/10000.0; idx[i]=adm[i];}
 int cmp(const void*a,const void*b){double d=sc[*(const int*)a]-sc[*(const int*)b]; return d<0?-1:d>0?1:0;}
 qsort(idx,na,sizeof(int),cmp);
 for(int i=0;i<na;i++)adm[i]=idx[i];
 for(int t=0;t<na;t++){int x=adm[t];b[k]=x;
   for(int i=0;i<k;i++)diff[x-b[i]]=1;
   if(dfs(k+1))return 1;
   for(int i=0;i<k;i++)diff[x-b[i]]=0;
   if(nodes>budget)return 0;}
 return 0;
}
int main(int argc,char**argv){
 n=atoi(argv[1]);long long p=atoll(argv[2]),q=atoll(argv[3]);
 double tlim=atof(argv[4]); TLIM=tlim; clock_gettime(CLOCK_MONOTONIC,&T0); budget=atoll(argv[5]); noise=atof(argv[6]);
 tbase=atof(argv[7]); tslope=atof(argv[8]); rs=strtoull(argv[9],0,10)|1;
 keep=atoi(argv[11]);
 FILE*f=fopen(argv[10],"r"); int pre[128],np=0,x;
 while(fscanf(f,"%d",&x)==1)pre[np++]=x; fclose(f);
 if(keep>np)keep=np;
 for(int k=1;k<=n;k++)capv[k]=(int)(p*(long long)k*k/q);
 struct timespec t0;clock_gettime(CLOCK_MONOTONIC,&t0);
 for(long long restart=0;;restart++){
   memset(diff,0,sizeof diff);nodes=0;
   for(int i=0;i<keep;i++){b[i]=pre[i];for(int j=0;j<i;j++)diff[b[i]-b[j]]=1;}
   if(dfs(keep)){printf("SAT restart=%lld nodes=%lld witness:",restart,nodes);
     for(int i=0;i<=n;i++)printf(" %d",b[i]);printf("\n");return 0;}
   if(nodes<=budget&&!timedout){printf("UNSAT-EXHAUSTIVE prefix nodes=%lld\n",nodes);return 3;}
   struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);
   double el=t.tv_sec-t0.tv_sec+(t.tv_nsec-t0.tv_nsec)*1e-9;
   if(el>tlim){printf("NO SAT restarts=%lld elapsed=%.1f\n",restart,el);return 2;}
 }
}
