typedef unsigned char u8; typedef unsigned int u32; typedef unsigned long long u64; typedef int i32;
#define MAXW 100000
#define MAXD 45
static const int TC[20]={0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,1,23,22,21,20};
static const int BC[20]={0,19,18,17,16,1,24,25,26,27,28,29,30,31,32,33,34,35,36,37};
static u8 goals[16*38]; static int NG=0;
static u8 start[38];
static u8 curS[MAXW*38], nxtS[MAXW*38];
static i32 curId[MAXW], nxtId[MAXW]; static signed char curLast[MAXW], nxtLast[MAXW];
static i32 par[MAXW*MAXD+2]; static u8 mvs[MAXW*MAXD+2];
static i32 cNode[MAXW*19]; static u8 cMove[MAXW*19]; static u8 cH[MAXW*19]; static u64 cKey[MAXW*19]; static i32 ord[MAXW*19];
#define HS (1<<20)
static u64 hset[HS]; static u64 prevKeys[3][MAXW]; static int prevN[3]; static int prevHead=0;
static i32 outPath[MAXD*2+4]; static int outLen;
static u64 zob[38][4];
u8* startPtr(){return start;} u8* goalPtr(){return goals;} void setNG(int n){NG=n;}
int outLenGet(){return outLen;} i32* outPtr(){return outPath;}
static int ham(const u8*s){int best=99;for(int gi=0;gi<NG;gi++){int d=0;const u8*g=goals+gi*38;for(int j=0;j<38;j++){if(s[j]!=g[j]){d++;if(d>=best)break;}}if(d<best)best=d;}return best;}
static u64 rngs=88172645463325252ULL;
static u64 rnd(){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs;}
static int lastDepth=0,lastH=0; int lastDepthGet(){return lastDepth;} int lastHGet(){return lastH;}
static int stepDepth=0;
/* returns 1 found, 0 not found. Runs full search with width W. */
int solve(int W,int maxD){
  for(int i=0;i<38;i++)for(int c=0;c<4;c++)zob[i][c]=0; 
  rngs=88172645463325252ULL;
  for(int i=0;i<38;i++)for(int c=0;c<4;c++)zob[i][c]=rnd()|1;
  outLen=0;
  if(ham(start)==0)return 1;
  for(int i=0;i<38;i++)curS[i]=start[i];
  curId[0]=0;curLast[0]=-1;par[0]=-1;int curN=1,nodeCount=1;
  for(int i=0;i<3;i++)prevN[i]=0;
  u8 tmp[38];
  int found=-1;
  for(int d=1;d<=maxD&&found<0;d++){
    int cn=0;
    for(int ni=0;ni<curN;ni++){
      const u8*s=curS+ni*38;int lr=curLast[ni];
      u64 pk=0;for(int i=0;i<38;i++)pk^=zob[i][s[i]];
      for(int r=0;r<2;r++){if(r==lr)continue;const int*c=r?BC:TC;
        for(int k=1;k<20;k++){
          for(int i=0;i<38;i++)tmp[i]=s[i];
          u64 key=pk;
          for(int i=0;i<20;i++){int dst=c[(i+k)%20],src=c[i];tmp[dst]=s[src];}
          for(int i=0;i<20;i++){int p=c[i];if(tmp[p]!=s[p])key^=zob[p][s[p]]^zob[p][tmp[p]];}
          cKey[cn]=key;cH[cn]=(u8)ham(tmp);cNode[cn]=ni;cMove[cn]=(u8)(r*32+k);cn++;
        }}
    }
    int cnt[40];int pos[40];for(int i=0;i<40;i++)cnt[i]=0;
    for(int i=0;i<cn;i++)cnt[cH[i]]++;
    int acc=0;for(int i=0;i<40;i++){pos[i]=acc;acc+=cnt[i];}
    for(int i=0;i<cn;i++)ord[pos[cH[i]]++]=i;
    for(int i=0;i<HS;i++)hset[i]=0;
    for(int pi=0;pi<3;pi++)for(int t=0;t<prevN[pi];t++){u64 k=prevKeys[pi][t];u32 h=(u32)(k>>20)&(HS-1);while(hset[h])h=(h+1)&(HS-1);hset[h]=k;}
    int nn=0;int sl=prevHead%3;prevN[sl]=0;
    for(int oi=0;oi<cn&&nn<W;oi++){
      int q=ord[oi];u64 key=cKey[q];if(key==0)key=1;
      u32 h=(u32)(key>>20)&(HS-1);int dup=0;
      while(hset[h]){if(hset[h]==key){dup=1;break;}h=(h+1)&(HS-1);}
      if(dup)continue;
      hset[h]=key;prevKeys[sl][prevN[sl]++]=key;
      int pn=cNode[q],mv=cMove[q],rr=mv>>5,kk=mv&31;const int*cc=rr?BC:TC;const u8*ps=curS+pn*38;u8*os=nxtS+nn*38;
      for(int i=0;i<38;i++)os[i]=ps[i];
      for(int i=0;i<20;i++)os[cc[(i+kk)%20]]=ps[cc[i]];
      par[nodeCount]=curId[pn];mvs[nodeCount]=(u8)mv;nxtId[nn]=nodeCount;nxtLast[nn]=(signed char)rr;
      if(cH[q]==0&&found<0)found=nodeCount;
      nodeCount++;nn++;
    }
    prevHead++;
    for(int i=0;i<nn*38;i++)curS[i]=nxtS[i];
    for(int i=0;i<nn;i++){curId[i]=nxtId[i];curLast[i]=nxtLast[i];}
    curN=nn;lastDepth=d;lastH=cH[ord[0]];
    if(nn==0)break;
  }
  if(found>=0){
    int tmpp[MAXD*2+4],n=0,nd=found;
    while(par[nd]>=0&&n<MAXD+2){tmpp[n++]=mvs[nd];nd=par[nd];}
    outLen=n;for(int i=0;i<n;i++)outPath[i]=tmpp[n-1-i];
    return 1;
  }
  return 0;
}
void* memcpy(void*d,const void*s,unsigned long n){u8*a=(u8*)d;const u8*b=(const u8*)s;for(unsigned long i=0;i<n;i++)a[i]=b[i];return d;}
void* memset(void*d,int c,unsigned long n){u8*a=(u8*)d;for(unsigned long i=0;i<n;i++)a[i]=(u8)c;return d;}
