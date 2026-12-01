#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int Tc[20],Bc[20];
struct Key{u64 a,b; bool operator<(const Key&o)const{return a<o.a||(a==o.a&&b<o.b);} bool operator==(const Key&o)const{return a==o.a&&b==o.b;}};
int cmap(char c){return c=='R'?0:c=='K'?1:c=='Y'?2:3;}
Key pack(const uint8_t*s){Key k{0,0};for(int i=0;i<32;i++)k.a|=(u64)s[i]<<(2*i);for(int i=32;i<38;i++)k.b|=(u64)s[i]<<(2*(i-32));return k;}
void rot(const uint8_t*s,uint8_t*o,int loop,int k){memcpy(o,s,38);int*c=loop?Bc:Tc;for(int i=0;i<20;i++)o[c[(i+k)%20]]=s[c[i]];}
struct Node{Key k;u64 path;int len;};
vector<Node> F;
int Df,Db;
void genF(const uint8_t*s,int last,int d,u64 path){
  F.push_back({pack(s),path,d});
  if(d==Df)return;
  for(int l=0;l<2;l++){if(l==last)continue;for(int k=1;k<20;k++){uint8_t o[38];rot(s,o,l,k);genF(o,l,d+1,path|((u64)(l*32+k)<<(6*d)));}}
}
struct Best{int turns=99,steps=999;u64 fp,bp;int fl,bl;int goal;}best;
vector<Node> sortedF;
int curGoal;
void check(const uint8_t*s,int bl,u64 bpath){
  Key k=pack(s);
  auto it=lower_bound(sortedF.begin(),sortedF.end(),k,[](const Node&n,const Key&kk){return n.k<kk;});
  for(;it!=sortedF.end()&&it->k==k;++it){
    int turns=it->len+bl;
    // steps
    int steps=0;
    for(int i=0;i<it->len;i++){int kk=(it->path>>(6*i))&31;steps+=min(kk,20-kk);}
    for(int i=0;i<bl;i++){int kk=(bpath>>(6*i))&31;steps+=min(kk,20-kk);}
    if(turns<best.turns||(turns==best.turns&&steps<best.steps)){best={turns,steps,it->path,bpath,it->len,bl,curGoal};}
  }
}
void genB(const uint8_t*s,int last,int d,u64 path){
  check(s,d,path);
  if(d==Db)return;
  for(int l=0;l<2;l++){if(l==last)continue;for(int k=1;k<20;k++){uint8_t o[38];rot(s,o,l,k);genB(o,l,d+1,path|((u64)(l*32+k)<<(6*d)));}}
}
int main(int argc,char**argv){
  Df=atoi(argv[1]);Db=atoi(argv[2]);
  int T[20]={0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,1,23,22,21,20};
  int B[20]={0,19,18,17,16,1,24,25,26,27,28,29,30,31,32,33,34,35,36,37};
  memcpy(Tc,T,sizeof T);memcpy(Bc,B,sizeof B);
  ifstream in(argc>3?argv[3]:"goals.txt");string line;getline(in,line);
  uint8_t st[38];for(int i=0;i<38;i++)st[i]=cmap(line[i]);
  vector<string> goals;while(getline(in,line))if(line.size()==38)goals.push_back(line);
  genF(st,-1,0,0);
  sortedF=F;sort(sortedF.begin(),sortedF.end(),[](const Node&a,const Node&b){return a.k<b.k;});
  fprintf(stderr,"forward %zu\n",sortedF.size());
  for(size_t g=0;g<goals.size();g++){
    curGoal=g;uint8_t gs[38];for(int i=0;i<38;i++)gs[i]=cmap(goals[g][i]);
    genB(gs,-1,0,0);
  }
  if(best.turns==99){puts("none");return 0;}
  printf("turns %d steps %d goal %d\n",best.turns,best.steps,best.goal);
  // output path: forward moves then inverse of backward moves reversed
  for(int i=0;i<best.fl;i++){int m=(best.fp>>(6*i))&63;printf("%c %d\n",m>=32?'B':'T',m&31);}
  for(int i=best.bl-1;i>=0;i--){int m=(best.bp>>(6*i))&63;printf("%c %d\n",m>=32?'B':'T',20-(m&31));}
}
