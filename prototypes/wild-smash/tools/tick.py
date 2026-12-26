# Reads a profile of tools/slow.mjs: python3 tools/tick.py FILE [N]. Share of each function in the time inside tick(), rules left out unless a third argument is given
import json,sys
P=json.load(open(sys.argv[1]));N={n['id']:n for n in P['nodes']};par={c:n['id'] for n in P['nodes'] for c in n.get('children',[])};own={}
for s,d in zip(P['samples'],P['timeDeltas']):own[s]=own.get(s,0)+d
nm=lambda i:(N[i]['callFrame']['functionName'] or 'anon')+':'+str(N[i]['callFrame']['lineNumber']+1)
A={};T={};tot=0;rules=len(sys.argv)>3
for i,d in own.items():
    ch=[];j=i
    while j in N:ch.append(nm(j));j=par.get(j)
    if not any(x.startswith('tick') for x in ch)or(any(x.startswith('S.step') for x in ch)!=rules):continue
    tot+=d;A[ch[0]]=A.get(ch[0],0)+d
    for x in set(ch):T[x]=T.get(x,0)+d
f=lambda o:['%5.1f%% %s'%(v/tot*100,k) for k,v in sorted(o.items(),key=lambda x:-x[1])[:int(sys.argv[2]) if len(sys.argv)>2 else 40]]
print('total ms',tot//1000)
for a,b in zip(f(A),f(T)):print(a[:44].ljust(46)+b)
