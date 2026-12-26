import random
import subprocess

def check(ops):
    words = set()
    expected = []
    for line in ops:
        op, s = line.split()
        if op == 'add':
            words.add(s)
        elif op == 'del':
            words.remove(s)
        else:
            expected.append(sum(s.startswith(w, i) for w in words for i in range(len(s))))
    data = str(len(ops)) + '\n' + '\n'.join(ops)
    out = subprocess.check_output(['build/filter'], input=data, text=True)
    assert list(map(int, out.split())) == expected

check(['scan aaa', 'add a', 'add aa', 'scan aaa', 'del a', 'scan aaa',
       'del aa', 'scan aaa', 'add a', 'scan aaa'])
random.seed(42)
words = ['a', 'b', 'ba', 'aba', 'bab', 'aa', 'ab', 'baba']
for _ in range(100):
    ops = []
    active = set()
    for _ in range(100):
        w = random.choice(words)
        ops.append(('del ' if w in active else 'add ') + w)
        active.symmetric_difference_update([w])
        ops.append('scan ' + ''.join(random.choices('ab', k=50)))
    check(ops)
