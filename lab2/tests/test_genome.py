import subprocess

data = '5\nA\nAA\nAA\nCA\nT\nCAAA\n'
answer = subprocess.check_output(['build/genome'], input=data, text=True)
assert answer == '3 1\n2 1\n2 1\n1 0\n0 -1\n'
