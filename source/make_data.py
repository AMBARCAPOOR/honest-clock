# Checks every sentence the search found by counting its letters afresh, and keeps the plainest per minute. Run: python3 make_data.py found/c*.txt
import json,re,sys
ONE="zero one two three four five six seven eight nine ten eleven twelve thirteen fourteen fifteen sixteen seventeen eighteen nineteen".split();TEN="0 0 twenty thirty forty fifty sixty seventy eighty ninety".split()
w=lambda n:ONE[n] if n<20 else TEN[n//10]+('-'+ONE[n%10] if n%10 else '')
rank={l.strip():i for i,l in enumerate(open('wordings.txt'))}
best={};n=0
for f in sys.argv[1:]:
    for l in open(f):
        g,t,c=l.rstrip('\n').split('|');c=list(map(int,c.split(',')));n+=1
        if len(c)!=26: continue
        p=[f"{w(k)} {chr(97+i)}"+("'s" if k>1 else '') for i,k in enumerate(c)];s=t+' '+', '.join(p[:-1])+', and '+p[-1]+'.'
        assert all(s.lower().count(chr(97+i))==c[i] for i in range(26)),s     # counted afresh from the finished sentence
        r=rank[f'{g}|{t}'];g=int(g)
        if g not in best or r<best[g][0]: best[g]=(r,t,c)
miss=[g for g in range(720) if g not in best]
print(n,'solutions, all true;',len(best),'of 720 minutes; missing',miss[:20])
json.dump([[best[g][1],best[g][2]] if g in best else 0 for g in range(720)],open('site/clock.json','w'),separators=(',',':'))
