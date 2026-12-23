import sys
def ip(n):
    if n<2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n%p==0: return n==p
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    for a in (2,3,5,7,11,13,17,19,23,29,31,37):
        x=pow(a,d,n)
        if x in(1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
bad=0;rows=0
for l in open(sys.argv[1]):
    if not l.startswith("HIT"): continue
    n=int(l.split()[1][2:]); f=int(l.split()[2][2:]); rows+=1
    g=sum(1 for k in range(64) if (1<<k)<n and ip(n-(1<<k)))
    bad+= g!=f
print(rows,"rechecked, mismatches",bad)
