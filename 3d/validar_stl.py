"""Auditoria de malhas STL binarias exportadas pelo OpenSCAD; so biblioteca padrao."""
from pathlib import Path
import collections, json, struct

def inspect(path):
    raw=path.read_bytes()
    count=struct.unpack_from('<I',raw,80)[0]
    assert len(raw)==84+count*50, 'STL binario com tamanho inesperado'
    edges=collections.Counter(); directed=collections.Counter(); adj=collections.defaultdict(set)
    low=[float('inf')]*3; high=[-float('inf')]*3; volume=0; degenerate=0
    for i in range(count):
        values=struct.unpack_from('<12f',raw,84+i*50)
        tri=[tuple(round(values[j+k],5) for k in range(3)) for j in (3,6,9)]
        a,b,c=tri
        cross=((b[1]-a[1])*(c[2]-a[2])-(b[2]-a[2])*(c[1]-a[1]),(b[2]-a[2])*(c[0]-a[0])-(b[0]-a[0])*(c[2]-a[2]),(b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0]))
        degenerate+=sum(v*v for v in cross)<1e-16
        volume+=(a[0]*(b[1]*c[2]-b[2]*c[1])+a[1]*(b[2]*c[0]-b[0]*c[2])+a[2]*(b[0]*c[1]-b[1]*c[0]))/6
        for vertex in tri:
            for k in range(3): low[k]=min(low[k],vertex[k]); high[k]=max(high[k],vertex[k])
        for u,v in ((a,b),(b,c),(c,a)):
            edges[tuple(sorted((u,v)))]+=1; directed[(u,v)]+=1; adj[u].add(v);adj[v].add(u)
    remaining=set(adj); components=0
    while remaining:
        components+=1; stack=[remaining.pop()]
        while stack:
            for v in adj[stack.pop()]:
                if v in remaining: remaining.remove(v); stack.append(v)
    report=dict(file=path.name,triangles=count,size_mm=[round(high[k]-low[k],3) for k in range(3)],bounds_mm=[low,high],volume_cm3=round(volume/1000,3),nonmanifold_edges=sum(n!=2 for n in edges.values()),orientation_errors=sum(directed[(v,u)]!=n for (u,v),n in directed.items()),degenerate_triangles=degenerate,components=components)
    assert report['nonmanifold_edges']==0 and report['orientation_errors']==0 and degenerate==0 and components==1 and volume>0, report
    return report

if __name__=='__main__':
    print(json.dumps([inspect(p) for p in sorted(Path(__file__).parent.glob('*.stl'))],indent=2))
