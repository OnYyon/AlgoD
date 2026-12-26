import random
import subprocess

def check(mask, text):
    starts = [i for i in range(len(text) - len(mask) + 1)
              if all(c == '?' or c == text[i+j] for j, c in enumerate(mask))]
    result = subprocess.check_output(['build/mask'], input=f'{mask}\n{text}\n', text=True)
    assert result == f'{len(starts)} {starts[0] if starts else -1}\n', (mask, text, result)

check('???', 'abcd')
check('a?a', 'aaaaaa')
check('ab?b', 'ababab')
check('?a??b?', 'aa12bc')
check('abc', 'ab')
check('!~', 'A!~!~')
check('x?x', 'abc')
random.seed(42)
for _ in range(500):
    check(''.join(random.choices('ab??', k=random.randint(1, 15))),
          ''.join(random.choices('ab', k=60)))
