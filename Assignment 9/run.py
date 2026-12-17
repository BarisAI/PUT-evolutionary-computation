import csv, subprocess, random, sys
from concurrent.futures import ThreadPoolExecutor

def run(job):
    return subprocess.check_output(['./hea',*map(str,job)],text=True).strip()

if __name__=='__main__':
    with open('../Assignment 6/results/budgets.csv') as f:
        jobs=[(r['instance'],m,i,r['msls_mean_ms']) for r in csv.DictReader(f)
              for m in (1,2,3) for i in range(20)]
    random.Random(9).shuffle(jobs)
    with ThreadPoolExecutor(int(sys.argv[1]) if len(sys.argv)>1 else 1) as pool, open('results/runs.csv','w') as f:
        print('instance,method,trial,seed,budget,ms,init,initial,iterations,accepted,duplicates,score,tour',file=f)
        for row in pool.map(run,jobs):
            print(row,file=f,flush=True)
