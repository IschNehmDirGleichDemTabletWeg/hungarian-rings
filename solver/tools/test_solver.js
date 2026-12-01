var fs=require("fs");eval(fs.readFileSync("solver_core.js","utf8")+";globalThis.solveBeam=solveBeam;");
var s=process.argv[2],W=parseInt(process.argv[3]);var t0=Date.now();
var r=solveBeam(s,[W],45,function(p){console.log("w",p.w,"d",p.d,"h",p.h,"t",((Date.now()-t0)/1000).toFixed(1));});
console.log(r?r.length+" "+JSON.stringify(r):"null","t",(Date.now()-t0)/1000);
