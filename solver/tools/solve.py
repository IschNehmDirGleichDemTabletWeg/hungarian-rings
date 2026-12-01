import itertools, sys
from model import mk, S1, S2, FINAL
Tc=[0]+list(range(2,16))+[1]+[23,22,21,20]
Bc=[0,19,18,17,16]+[1]+list(range(24,38))
CIRC={'T':Tc,'B':Bc}
def rot(state,loop,k):
    cyc=CIRC[loop]; s=list(state)
    for i,pos in enumerate(cyc): s[cyc[(i+k)%20]]=state[pos]
    return tuple(s)
if __name__=='__main__':
    print('S1->S2 by T+1:', rot(S1,'T',1)==S2)
    # goals
    exec(open('goals.py').read().split("names={0")[0].replace("print(len(sols))","").replace("print(Counter(s[:4] for s in sols))",""))
    goals=[]
    for s in sols:
        g=['?']*38
        for col,arc in zip(cols,s[4:]):
            for p in arc: g[p]=col
        goals.append(tuple(g))
    goals=list(set(goals)); print(len(goals),'goals')
    moves=[(l,k) for l in 'TB' for k in range(1,20)]
    def inv(m): return (m[0],20-m[1])
    # forward from FINAL depth<=D, backward from goals depth<=D
    D=int(sys.argv[1]) if len(sys.argv)>1 else 3
    def expand(starts,D,forward=True):
        seen={}
        fr=[]
        for s in starts: seen[s]=(); fr.append(s)
        for d in range(D):
            nf=[]
            for st in fr:
                last=seen[st][-1][0] if seen[st] else None
                for m in moves:
                    if m[0]==last: continue
                    ns=rot(st,m[0],m[1])
                    if ns not in seen:
                        seen[ns]=seen[st]+(m,); nf.append(ns)
            fr=nf
        return seen
    F=expand([FINAL],D)
    Bk=expand(goals,D)
    best=None
    for st,pf in F.items():
        if st in Bk:
            pb=Bk[st]  # path from goal to st; invert to go st->goal
            path=pf+tuple(inv(m) for m in reversed(pb))
            # normalise
            cost=(len(path),sum(min(k,20-k) for _,k in path))
            if best is None or cost<best[0]: best=(cost,path,st)
    print(best)
