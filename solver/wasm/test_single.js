const fs=require('fs');
const goals=fs.readFileSync('../tools/goals.txt','utf8').split('\n').slice(1).filter(l=>l.length==38);
const CM={R:0,K:1,Y:2,B:3};
(async()=>{
const {instance}=await WebAssembly.instantiate(fs.readFileSync('beam.wasm'),{});
const e=instance.exports;const mem=new Uint8Array(e.memory.buffer);
const s=process.argv[2],DEP=parseInt(process.argv[3]);
for(let gi=0;gi<goals.length;gi++){
const gp=e.goalPtr();for(let j=0;j<38;j++)mem[gp+j]=CM[goals[gi][j]];e.setNG(1);
const sp=e.startPtr();for(let j=0;j<38;j++)mem[sp+j]=CM[s[j]];
let res='fail',t0=Date.now();
for(const W of [30000]){if(e.solve(W,DEP)){res='ok len '+e.outLenGet()+' W'+W;break;}}
console.log(gi,res,(Date.now()-t0)/1000);
}})();
