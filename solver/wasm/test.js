const fs=require('fs');
const goals=fs.readFileSync('../tools/goals.txt','utf8').split('\n').slice(1).filter(l=>l.length==38);
const CM={R:0,K:1,Y:2,B:3};
(async()=>{
const {instance}=await WebAssembly.instantiate(fs.readFileSync('beam.wasm'),{});
const e=instance.exports;const mem=new Uint8Array(e.memory.buffer);
const gp=e.goalPtr();goals.forEach((g,i)=>{for(let j=0;j<38;j++)mem[gp+i*38+j]=CM[g[j]];});e.setNG(goals.length);
const s=process.argv[2],W=parseInt(process.argv[3]);const sp=e.startPtr();for(let j=0;j<38;j++)mem[sp+j]=CM[s[j]];
const t0=Date.now();const ok=e.solve(W,45);
console.log('ok',ok,'len',e.outLenGet(),'depth',e.lastDepthGet(),'h',e.lastHGet(),'t',(Date.now()-t0)/1000);
if(ok){const n=e.outLenGet(),p=new Int32Array(e.memory.buffer,e.outPtr(),n);console.log(Array.from(p).map(m=>(m>>5?'B':'T')+m%32).join(' '));}
})();
