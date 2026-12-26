import subprocess

data = '5\na\naa\naa\nca\nz\ncaaa\n'
answer = subprocess.check_output(['build/patterns'], input=data, text=True)
assert answer == '3\n2\n2\n1\n0\n'
