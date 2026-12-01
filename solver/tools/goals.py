import itertools
# slots: JL=0, JR=1, O1..O14=2..15, U1..U4=16..19, L1..L4=20..23, P1..P14=24..37
Tc=[0]+list(range(2,16))+[1]+[23,22,21,20]      # top circle (around hole): JL,O1..O14,JR,L4..L1
Bc=[0,19,18,17,16]+[1]+list(range(24,38))        # bottom circle (around dish): JL,U4..U1,JR,P1..P14
size={'B':8,'Y':9,'K':10,'R':11}
def arcs(circ,n):
    out=set()
    for s in range(20):
        out.add(frozenset(circ[(s+i)%20] for i in range(n)))
    return out
opts={c:[('T',a) for a in arcs(Tc,n)]+[('B',a) for a in arcs(Bc,n)] for c,n in size.items()}
full=frozenset(range(38))
sols=[]
cols=['R','K','Y','B']
for a in opts['R']:
  for b in opts['K']:
    if a[1]&b[1]: continue
    ab=a[1]|b[1]
    for c in opts['Y']:
      if ab&c[1]: continue
      abc=ab|c[1]
      for d in opts['B']:
        if abc&d[1]: continue
        if (abc|d[1])==full: sols.append((a[0],b[0],c[0],d[0],a[1],b[1],c[1],d[1]))
print(len(sols))
from collections import Counter
print(Counter(s[:4] for s in sols))

names={0:'JL',1:'JR'}
for i in range(14): names[2+i]='O%d'%(i+1)
for i in range(4): names[16+i]='U%d'%(i+1); names[20+i]='L%d'%(i+1)
for i in range(14): names[24+i]='P%d'%(i+1)
def grid(s):
    g=['?']*38
    for col,arc in zip(cols,s[4:]):
        for p in arc: g[p]=col
    return ''.join(g)
for s in sols:
    g=grid(s)
    print(s[:4],'JL,JR=',g[0],g[1],'O=',g[2:16],'U=',g[16:20],'L=',g[20:24],'P=',g[24:])
