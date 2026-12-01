function solveBeam(startStr,Ws,maxD,progress){
var TC=[0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,1,23,22,21,20],BC=[0,19,18,17,16,1,24,25,26,27,28,29,30,31,32,33,34,35,36,37];
var RC=[TC,BC],CM={R:0,K:1,Y:2,B:3};
var GS=["BKBBBRRRRRRRRRRRKKKKBBBBKKKKKYYYYYYYYY","BKYYYYYYYYYKKKKKBBBBKKKKRRRRRRRRRRRBBB","BYBBBRRRRRRRRRRRYYYYBBBBYYYYKKKKKKKKKK","BYKKKKKKKKKKYYYYBBBBYYYYRRRRRRRRRRRBBB","KBKKKKKYYYYYYYYYBBBBKKKKBBBRRRRRRRRRRR","KBRRRRRRRRRRRBBBKKKKBBBBYYYYYYYYYKKKKK","KRBBBBBBBBRRRRRRKKKKRRRRYYYYYYYYYKKKKK","KRKKKKKYYYYYYYYYRRRRKKKKRRRRRRBBBBBBBB","RKRRRRRRBBBBBBBBKKKKRRRRKKKKKYYYYYYYYY","RKYYYYYYYYYKKKKKRRRRKKKKBBBBBBBBRRRRRR","RYKKKKKKKKKKYYYYRRRRYYYYBBBBBBBBRRRRRR","RYRRRRRRBBBBBBBBYYYYRRRRYYYYKKKKKKKKKK","YBRRRRRRRRRRRBBBYYYYBBBBKKKKKKKKKKYYYY","YBYYYYKKKKKKKKKKBBBBYYYYBBBRRRRRRRRRRR","YRBBBBBBBBRRRRRRYYYYRRRRKKKKKKKKKKYYYY","YRYYYYKKKKKKKKKKRRRRYYYYRRRRRRBBBBBBBB"];
var NG=GS.length,g=new Uint8Array(NG*38),i,j;
for(i=0;i<NG;i++)for(j=0;j<38;j++)g[i*38+j]=CM[GS[i][j]];
function ham(s){var best=99,gi,d,o;for(gi=0;gi<NG;gi++){d=0;o=gi*38;for(j=0;j<38;j++){if(s[j]!==g[o+j]){d++;if(d>=best)break;}}if(d<best)best=d;}return best;}
var st0=new Uint8Array(38);for(i=0;i<38;i++)st0[i]=CM[startStr[i]];
if(ham(st0)===0)return [];
for(var wi=0;wi<Ws.length;wi++){
var W=Ws[wi];
var cur=new Uint8Array(W*38),nxt=new Uint8Array(W*38);
var curId=new Int32Array(W),curLast=new Int8Array(W),nxtId=new Int32Array(W),nxtLast=new Int8Array(W);
var par=new Int32Array(W*maxD+2),mvs=new Uint8Array(W*maxD+2);
var nodeCount=1;par[0]=-1;
cur.set(st0,0);curId[0]=0;curLast[0]=-1;var curN=1;
var prevSets=[];var tmp=new Uint8Array(38),found=-1;
for(var d=1;d<=maxD&&found<0;d++){
var cap=curN*38;
var cNode=new Int32Array(cap),cMove=new Uint8Array(cap),cH=new Uint8Array(cap),cKey=new Float64Array(cap),cn=0;
for(var ni=0;ni<curN;ni++){
var base=ni*38,lr=curLast[ni];
for(var r=0;r<2;r++){if(r===lr)continue;var c=RC[r];
for(var k=1;k<20;k++){
for(i=0;i<38;i++)tmp[i]=cur[base+i];
for(i=0;i<20;i++)tmp[c[(i+k)%20]]=cur[base+c[i]];
var h1=17,h2=91;
for(i=0;i<38;i++){h1=Math.imul(h1,31)+tmp[i]+1|0;h2=Math.imul(h2,131)+tmp[i]*7+3|0;}
cKey[cn]=(h1>>>0)*2097152+((h2>>>0)&0x1fffff);
cH[cn]=ham(tmp);cNode[cn]=ni;cMove[cn]=r*32+k;cn++;
}}}
var cnt=new Int32Array(40);for(i=0;i<cn;i++)cnt[cH[i]]++;
var pos=new Int32Array(40),acc=0;for(i=0;i<40;i++){pos[i]=acc;acc+=cnt[i];}
var ord=new Int32Array(cn);for(i=0;i<cn;i++)ord[pos[cH[i]]++]=i;
var seen=new Set(),nn=0;
for(var oi=0;oi<cn&&nn<W;oi++){var q=ord[oi],key=cKey[q];
if(seen.has(key))continue;var dup=false;for(var pi=0;pi<prevSets.length;pi++)if(prevSets[pi].has(key)){dup=true;break;}
if(dup)continue;seen.add(key);
var pn=cNode[q],mv=cMove[q],rr=mv>>5,kk=mv&31,cc=RC[rr],pb=pn*38,ob=nn*38;
for(i=0;i<38;i++)nxt[ob+i]=cur[pb+i];
for(i=0;i<20;i++)nxt[ob+cc[(i+kk)%20]]=cur[pb+cc[i]];
par[nodeCount]=curId[pn];mvs[nodeCount]=mv;nxtId[nn]=nodeCount;nxtLast[nn]=rr;
if(cH[q]===0&&found<0)found=nodeCount;
nodeCount++;nn++;}
prevSets.push(seen);if(prevSets.length>3)prevSets.shift();
var t=cur;cur=nxt;nxt=t;var ti=curId;curId=nxtId;nxtId=ti;var tl=curLast;curLast=nxtLast;nxtLast=tl;curN=nn;
if(progress)progress({w:W,d:d,h:cH[ord[0]]});
if(nn===0)break;
}
if(found>=0){var path=[],nd=found;while(par[nd]>=0){var m=mvs[nd];path.push([(m>>5)===0?"T":"B",m&31]);nd=par[nd];}path.reverse();return path;}
}
return null;
}
