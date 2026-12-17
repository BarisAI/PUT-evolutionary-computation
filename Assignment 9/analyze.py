from check import rows, budgets
from statistics import mean, median
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from pathlib import Path

labels=['Op1 + LS','Op2 + LS','Op2 only']
summary=[]
loops=[]
fig,axes=plt.subplots(3,2,figsize=(8,9),layout='constrained')
fig2,ax2=plt.subplots(1,2,figsize=(9,3),layout='constrained')
for j,name in enumerate(budgets):
    pts=[list(map(int,x.split(';'))) for x in Path('../Assignment 1/data/'+name+'.csv').read_text().splitlines() if x]
    groups=[]
    for i,label in enumerate(labels):
        g=sorted([r for r in rows if r['instance']==name and int(r['method'])==i+1],key=lambda r:int(r['trial']))
        def values(key):
            return [float(r[key]) for r in g]
        scores=values('score')
        groups.append(scores)
        best=g[scores.index(min(scores))]
        it=values('iterations')
        summary.append(f"| {name} | {label} | {mean(scores):,.2f} | {median(scores):,.1f} | {min(scores):,.0f} | {max(scores):,.0f} | {best['trial']} |")
        loops.append(f"| {name} | {label} | {mean(values('ms')):.2f} | {mean(it):,.2f} ({min(it):.0f}-{max(it):.0f}) | {mean(values('accepted')):.2f} | {100*sum(values('duplicates'))/sum(it):.1f}% |")
        ax=axes[i,j]
        ids=list(map(int,best['tour'].split()))
        ax.scatter(*zip(*(p[:2] for p in pts)),s=7,color='#bdc6ce')
        ax.plot(*zip(*(pts[k][:2] for k in ids+ids[:1])),'.-',lw=1,ms=4,color='#00766c')
        ax.set_aspect('equal')
        ax.set_title(f'{name}   /   {label}   /   {min(scores):,.0f}',fontsize=10)
        ax.axis('off')
    print(name, 'paired Op2 wins with LS',sum(x<y for x,y in zip(*groups[1:])))
    ax=ax2[j]
    ax.boxplot(groups,vert=False,showmeans=True)
    ax.set_yticks([1,2,3],labels)
    ax.invert_yaxis()
    ax.set_title(name)
    ax.grid(axis='x',alpha=.2)
    ax.tick_params(labelsize=8)
fig.savefig('results/tours.png',dpi=145)
fig2.savefig('results/scores.png',dpi=145)
for key,lines in [('scores',summary),('loops',loops)]:
    Path('results/'+key+'.md').write_text('\n'.join(lines)+'\n')
