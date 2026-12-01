const fs=require('fs');
const goals=fs.readFileSync('../tools/goals.txt','utf8').split('\n').slice(1).filter(l=>l.length==38);
const CM={R:0,K:1,Y:2,B:3};
const TC=[0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,1,23,22,21,20],BC=[0,19,18,17,16,1,24,25,26,27,28,29,30,31,32,33,34,35,36,37];
function rot(s,c,k){const o=s.slice();for(let i=0;i<20;i++)o[c[(i+k)%20]]=s[c[i]];return o;}
(async()=>{
const {instance}=await WebAssembly.instantiate(fs.readFileSync('beam.wasm'),{});
const e=instance.exports;const mem=new Uint8Array(e.memory.buffer);
const gp=e.goalPtr();goals.forEach((g,i)=>{for(let j=0;j<38;j++)mem[gp+i*38+j]=CM[g[j]];});e.setNG(goals.length);
let seed=12345;function rnd(){seed=(seed*1103515245+12345)&0x7fffffff;return seed/0x7fffffff;}
for(let t=0;t<6;t++){
 let s=goals[Math.floor(rnd()*goals.length)].split('');
 for(let i=0;i<(t<3?30:60);i++)s=rot(s,rnd()<.5?TC:BC,1+Math.floor(rnd()*19));
 const str=s.join('');const sp=e.startPtr();for(let j=0;j<38;j++)mem[sp+j]=CM[str[j]];
 const W=[30000,60000,100000];let ok=0,t0=Date.now(),used=0;
 for(;used<3&&!ok;used++)ok=e.solve(W[used],45);
 let valid=false;
 if(ok){let cs=str.split('');const n=e.outLenGet(),p=new Int32Array(e.memory.buffer,e.outPtr(),n);
  for(const m of p)cs=rot(cs,(m>>5)?BC:TC,m&31);
  valid=goals.includes(cs.join(''));}
 console.log(t,'ok',ok,'valid',valid,'len',e.outLenGet(),'attempts',used,'t',(Date.now()-t0)/1000);
}})();
