import csv, math
from pathlib import Path

with open('../Assignment 6/results/budgets.csv') as f:
    budgets={r['instance']:float(r['msls_mean_ms']) for r in csv.DictReader(f)}
with open('results/runs.csv') as f:
    rows=list(csv.DictReader(f))
assert len(rows)==120
for name in ('TSPA','TSPB'):
    nodes=[tuple(map(int,s.split(';'))) for s in Path('../Assignment 1/data/'+name+'.csv').read_text().splitlines() if s]
    assert len(nodes)==200
    for i in range(20):
        group=[r for r in rows if r['instance']==name and int(r['trial'])==i]
        assert sorted(int(r['method']) for r in group)==[1,2,3]
        assert len({(r['seed'],r['initial'],r['init']) for r in group})==1
        for r in group:
            ids=list(map(int,r['tour'].split()))
            assert len(ids)==len(set(ids))==100 and min(ids)>=0 and max(ids)<200
            total=0
            for u,v in zip(ids,ids[1:]+ids[:1]):
                x,y,c=nodes[u]
                a,b,_=nodes[v]
                total+=c+math.floor(math.hypot(x-a,y-b)+0.5)
            assert total==int(r['score'])<=int(r['initial'])
            assert float(r['ms'])>=float(r['budget'])==budgets[name]
            assert int(r['init'])>=20 and int(r['iterations'])>0
            assert int(r['accepted'])+int(r['duplicates'])<=int(r['iterations'])
print('Verified all 120 runs and tour costs.')
