"""Summarise full simulations. Each row of an input file is one market."""
from pathlib import Path
import csv
import math
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

sizes=(100,200,500,1000,2000,4000)
out=[]
fig, axes=plt.subplots(1,2,figsize=(9.4,3.7),gridspec_kw={'width_ratios':[1.15,1]})
a,b=axes
for n,expected in zip(sizes,[1500,900,400,220,100,45]):
    rows=[]
    with open(f'data/n{n}.csv') as f:
        for i,z in enumerate(csv.reader(f)):
            q,j,*v=map(int,z)
            assert q==n and i==j and all(2<=x<=n for x in v)
            assert v==sorted(v)
            rows.append(v)
    assert len(rows)==expected
    lens=np.concatenate(rows)
    assert len(lens)>0
    x=lens/math.sqrt(n)
    frac=np.array([sum(z<=math.sqrt(n) for z in row) for row in rows])
    nums=np.array([len(row) for row in rows])
    cdf=frac.sum()/nums.sum()
    # Delta method for ratio of sample means, with market as the sampling unit
    se=np.std(frac-cdf*nums,ddof=1)/math.sqrt(expected)/nums.mean()
    out.append([n,expected,len(x),nums.mean(),np.mean(x),cdf,se,lens.sum()/(expected*n*math.log(n)),(lens==2).sum()/expected])
    if n in (100,500,4000):
        labels={100:('#c86835','s'),500:('#3675ae','^'),4000:('#006961','o')}
        color,marker=labels[n]
        step=max(1,round(.125*math.sqrt(n)))
        # Group consecutive lattice points. Bin widths are in units of sqrt(n).
        for left in range(2,int(2.4*math.sqrt(n)),step):
            v=((lens>=left)&(lens<left+step)).mean()*math.sqrt(n)/step
            a.scatter((left+(step-1)*.5)/math.sqrt(n),v,s=20,facecolor='white',linewidth=1.2,edgecolor=color,marker=marker,label=f'n = {n:,}' if left==2 else None,zorder=4)
with open('summary.csv','w') as f:
    print('n,markets,rotations,mean_count,scaled_mean_length,pooled_cdf_one,market_se,total_length_ratio,mean_count_length_two',file=f)
    for row in out:
        print(','.join(str(v) if i<3 else f'{v:.8f}' for i,v in enumerate(row)),file=f)
xx=np.linspace(0,2.45,401)
a.plot(xx,2/math.sqrt(math.pi)*np.exp(-xx**2),c='#192f45',lw=2,label='Limit')
a.set(xlim=(-.025,2.4),ylim=(-.016,1.5),xlabel='Length divided by $\\sqrt{n}$',ylabel='Density')
a.legend(frameon=False,fontsize=8)
a.set_title('A    Distribution of distinct rotations',loc='left',fontsize=11,fontweight='bold',color='#192f45',pad=10)
b.set_title('B    Mean length on the same scale',loc='left',fontsize=11,fontweight='bold',color='#192f45',pad=10)
b.axhline(1/math.sqrt(math.pi),ls='--',lw=1.5,c='#192f45')
b.text(115,.5675,'Limit   0.56419',color='#192f45',fontsize=9)
b.plot(sizes,[t[4] for t in out],'-o',ms=5,c='#007770')
b.set(xscale='log',xlabel='Participants per side',ylim=(.55,.65),xlim=(85,4700))
b.set_xticks(sizes,labels=['100','200','500','1k','2k','4k'])
b.minorticks_off()
for ax in axes:
    ax.grid(axis='y',color='#d4dddf',linewidth=.5)
    ax.set_axisbelow(True)
    ax.spines[['top','right']].set_visible(False)
    ax.spines[['left','bottom']].set_color('#809199')
    ax.tick_params(labelsize=9,colors='#31465a')
fig.tight_layout(w_pad=1.7)
fig.savefig('rotation_law.pdf',bbox_inches='tight',metadata={'CreationDate':None})
print(Path('summary.csv').read_text(),end='')
