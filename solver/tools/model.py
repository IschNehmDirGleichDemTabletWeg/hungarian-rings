# State: 38 beads. Loop H order (clockwise): JL, O1..O14, JR, U1..U4 ; Loop D order: JL, L1..L4, JR, P1..P14
# slot ids: JL=0, JR=1, O1..O14=2..15, U1..U4=16..19, L1..L4=20..23, P1..P14=24..37
JL,JR=0,1
Hc=[0]+list(range(2,16))+[1]+list(range(16,20))
Dc=[0]+list(range(20,24))+[1]+list(range(24,38))
def rot(state,loop,k):
    # shift every bead k steps forward (clockwise) along loop
    cyc = Hc if loop=='H' else Dc
    s=list(state)
    for i,pos in enumerate(cyc):
        s[cyc[(i+k)%20]] = state[pos]
    return tuple(s)
def mk(JLb,JRb,O,U,L,P):
    s=[None]*38
    s[0]=JLb; s[1]=JRb
    for i,c in enumerate(O): s[2+i]=c
    for i,c in enumerate(U): s[16+i]=c
    for i,c in enumerate(L): s[20+i]=c
    for i,c in enumerate(P): s[24+i]=c
    assert None not in s and len(O)==14 and len(U)==4 and len(L)==4 and len(P)==14
    return tuple(s)
S1=mk('R','B',list('KRRKKK')+['B']*7+['K'],list('KRRK'),list('RKRR'),list('RK')+['Y']*9+list('RRK'))
S2=mk('R','K',list('RKRRKKK')+['B']*7,list('KRRK'),list('KRRB'),list('RK')+['Y']*9+list('RRK'))
FINAL=mk('K','K',['K']*6+['B']*8,list('RKKR'),list('RRRR'),['Y']*9+['R']*5)
if __name__=='__main__':
    from collections import Counter
    for n,s in [('S1',S1),('S2',S2),('FINAL',FINAL)]: print(n,Counter(s))
    # BFS from S1 to S2 up to depth 4 (moves: loop, k in 1..19)
    moves=[(l,k) for l in 'HD' for k in range(1,20)]
    from collections import deque
    seen={S1:[]}; fr=[S1]
    for depth in range(1,5):
        nf=[]
        for st in fr:
            for (l,k) in moves:
                ns=rot(st,l,k)
                if ns not in seen:
                    seen[ns]=seen[st]+[(l,k)]; nf.append(ns)
                    if ns==S2: print('found',seen[ns]); raise SystemExit
        fr=nf; print(depth,len(seen))
