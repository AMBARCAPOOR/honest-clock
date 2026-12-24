# Writes wordings.txt: every way each of the 720 minutes may be said, plainest first. Line format: minute|text
import itertools
ONE = "zero one two three four five six seven eight nine ten eleven twelve thirteen fourteen fifteen sixteen seventeen eighteen nineteen".split()
TEN = "- - twenty thirty forty fifty sixty seventy eighty ninety".split()
w = lambda n: ONE[n] if n < 20 else TEN[n // 10] + ('-' + ONE[n % 10] if n % 10 else '')
H = lambda x: ONE[(x - 1) % 12 + 1]
def say(h, m):
    if m == 0: return H(h) + " o'clock"
    if m == 15: return "a quarter past " + H(h)
    if m == 30: return "half past " + H(h)
    if m == 45: return "a quarter to " + H(h + 1)
    if m < 30: return f"{w(m)} minute{'s' if m > 1 else ''} past {H(h)}"
    return f"{w(60 - m)} minute{'s' if m < 59 else ''} to {H(h + 1)}"
START = ["It is", "The time is", "Right now it is", "It is now", "At this moment it is"]
JOIN = ["and this sentence", "and this line", "and the sentence you are reading"]
VERB = ["contains", "has", "holds", "uses", "is made of", "is built from"]
rank = sorted(itertools.product(range(5), range(3), range(6)), key=sum)
with open('wordings.txt', 'w') as f:
    for h in range(1, 13):
        for m in range(60):
            for a, b, c in rank: f.write(f"{h % 12 * 60 + m}|{START[a]} {say(h, m)} {JOIN[b]} {VERB[c]}\n")
