import random
import subprocess

def check(pattern, text):
    data = pattern + b'\n' + text + b'\n'
    result = subprocess.check_output(['build/lab2'], input=data)
    expected = [i + 1 for i in range(len(text) + 1) if text.startswith(pattern, i)]
    assert list(map(int, result.split())) == expected, (pattern, text, result, expected)

check(b'aba', b'qababaz')
check(b'aaa', b'aaaaa')
check(b'ab', b'')
check(b'az', b'azzzzaaz')
check(b'aa', b'aAaa')
check(b'a', b'aaa')
check(b'aa', b'aaa')
check(b'ab', b'abab')
check(b'ab', b'a')
check(b'', b'abc')
check(b'abc', b'xabcabc')
random.seed(42)
for _ in range(1000):
    alphabet = random.choice([b'ab', b'abc', b'az', b'abcdefghijklmnopqrstuvwxyz'])
    pattern = bytes(random.choices(alphabet, k=random.randint(1, 50)))
    text = bytes(random.choices(alphabet, k=100))
    check(pattern, text + pattern + text)
