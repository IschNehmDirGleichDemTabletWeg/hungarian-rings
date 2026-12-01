#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int Tc[20],Bc[20];
struct Key{u64 a,b; bool operator==(const Key&o)const{return a==o.a&&b==o.b;}};
struct KH{size_t operator()(const Key&k)const{return k.a*0x9E3779B97F4A7C15ULL ^ (k.b+0x7F4A7C15)*0xC2B2AE3D27D4EB4FULL;}};
int cmap(char c){return c=='R'?0:c=='K'?1:c=='Y'?2:3;}
Key pack(const uint8_t*s){Key k{0,0};for(int i=0;i<32;i++)k.a|=(u64)s[i]<<(2*i);for(int i=32;i<38;i++)k.b|=(u64)s[i]<<(2*(i-32));return k;}
void rot(const uint8_t*s,uint8_t*o,int loop,int k){memcpy(o,s,38);int*c=loop?Bc:Tc;for(int i=0;i<20;i++)o[c[(i+k)%20]]=s[c[i]];}
vector<array<uint8_t,38>> goals;
int heur(const uint8_t*s){int best=99;for(auto&g:goals){int d=0;for(int i=0;i<38;i++)d+=(s[i]!=g[i]);best=min(best,d);}return best;}
struct Node{array<uint8_t,38> s;int parent;uint8_t move;int h;};
int main(int argc,char**argv){
  int W=atoi(argv[1]);int maxd=atoi(argv[2]);
  int T[20]={0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,1,23,22,21,20};
  int B[20]={0,19,18,17,16,1,24,25,26,27,28,29,30,31,32,33,34,35,36,37};
  memcpy(Tc,T,sizeof T);memcpy(Bc,B,sizeof B);
  ifstream in(argc>3?argv[3]:"goals.txt");string line;getline(in,line);
  array<uint8_t,38> st;for(int i=0;i<38;i++)st[i]=cmap(line[i]);
  while(getline(in,line))if(line.size()==38){array<uint8_t,38> g;for(int i=0;i<38;i++)g[i]=cmap(line[i]);goals.push_back(g);}
  vector<Node> all; all.push_back({st,-1,0,heur(st.data())});
  fprintf(stderr,"start h=%d\n",all[0].h);
  unordered_set<Key,KH> seen; seen.insert(pack(st.data()));
  vector<int> layer={0};
  for(int d=1;d<=maxd;d++){
    vector<Node> cand;
    for(int idx:layer){
      for(int l=0;l<2;l++)for(int k=1;k<20;k++){
        array<uint8_t,38> o;rot(all[idx].s.data(),o.data(),l,k);
        Key kk=pack(o.data());
        if(seen.count(kk))continue;
        seen.insert(kk);
        cand.push_back({o,idx,(uint8_t)(l*32+k),heur(o.data())});
      }
    }
    sort(cand.begin(),cand.end(),[](const Node&a,const Node&b){return a.h<b.h;});
    if((int)cand.size()>W)cand.resize(W);
    layer.clear();
    for(auto&n:cand){all.push_back(n);layer.push_back(all.size()-1);}
    fprintf(stderr,"depth %d best h=%d cands=%zu\n",d,cand.empty()?-1:cand[0].h,cand.size());
    if(!cand.empty()&&cand[0].h==0){
      int idx=layer[0];vector<int> mv;while(all[idx].parent>=0){mv.push_back(all[idx].move);idx=all[idx].parent;}
      reverse(mv.begin(),mv.end());
      printf("turns %zu\n",mv.size());for(int m:mv)printf("%c %d\n",m>=32?'B':'T',m&31);
      return 0;
    }
  }
  puts("none");
}
