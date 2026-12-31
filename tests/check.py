"""C++ 풀이와 Python 풀이를 독립 실행하고 대화형 문제는 응답을 모의한다."""
from itertools import permutations
from pathlib import Path
import math
import random
import subprocess
import sys
import tempfile

import numpy as np

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root))
from Week09.monte_carlo import estimate_pi
from Week10.knn import KNNModel
from Week11.fibo import fibo
from Week11.golden_rectangle import GoldenRectangle

rng = random.Random(4152)


def run(name, data):
    return subprocess.check_output([folder / name], input=data, text=True, timeout=5).split()


def interactive(name, n, respond):
    proc = subprocess.Popen([folder / name], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                            text=True)
    try:
        print(n, file=proc.stdin, flush=True)
        for line in proc.stdout:
            parts = line.split()
            result = respond(parts[0], *map(int, parts[1:]))
            print(result, file=proc.stdin, flush=True)
        assert proc.wait(timeout=3) == 0
    finally:
        proc.kill()
        proc.wait()


def celebrity(n, edges):
    expected = next((i for i in range(1, n+1)
                     if all((i, j) not in edges and (j, i) in edges
                            for j in range(1, n+1) if i != j)), -1)
    done = []

    def respond(op, i, j=None):
        assert not done
        if op == '!':
            assert i == expected and j is None
            done.append(i)
            return 1
        assert op == '?' and i != j and 1 <= i <= n and 1 <= j <= n
        return int((i, j) in edges)

    interactive('celebrity', n, respond)
    assert done


def hunt(balls):
    count = 0

    def respond(op, y, x):
        nonlocal count
        count += 1
        assert count <= 119 and op == '?' and 0 <= y < 10**7 and 0 <= x < 10**7
        d = min((y-a)**2 + (x-b)**2 for a, b in balls)
        if d == 0:
            balls.remove((y, x))
        return d

    interactive('master_ball', len(balls), respond)
    assert not balls


def check_interactive():
    for n in range(1, 4):
        pairs = list(permutations(range(1, n+1), 2))
        for mask in range(1 << len(pairs)):
            celebrity(n, {p for i, p in enumerate(pairs) if mask >> i & 1})
    hunt([(0, 0), (9999999, 9999999), (0, 1), (1, 0)])
    hunt([(1, x) for x in range(7)])
    for i in range(100):
        hunt([(rng.randrange(10**7), rng.randrange(10**7)) for _ in range(i%7+1)])
    cases = []
    for n in range(3, 8):
        for p in permutations(range(n)):
            cases.append(f'{n} {n} ' + ' '.join(map(str, p)))
    run('wiring', str(len(cases))+'\n'+'\n'.join(cases))


def check_cpp():
    assert run('max_subsequence', '3 -1 -3 -4') == ['0']
    assert run('max_subsequence', '4 -5 2000000000 2000000000 -1') == ['4000000000']
    for n, steps in [(1, 0), (12, 7), (97, 97)]:
        assert run('keyboard', str(n)) == [str(steps)]
    for n, best in enumerate([0, 1, 2, 2, 3, 3, 4, 3, 4, 4, 5, 4, 5, 5, 5, 4], 1):
        length, *path = map(int, run('addition_chain', str(n)))
        assert length == best == len(path)-1 and path[0] == 1 and path[-1] == n
        for i in range(1, len(path)):
            assert any(a+b == path[i] for a in path[:i] for b in path[:i])
    assert run('largest', '2 -4 -1 -2 -3') == ['-1', '-2']
    assert run('maximal_rectangle', '3 1 1 0 1 1 1 0 1 1') == ['4']
    data = '2 1 2 3 4 2 1 1 2 2 0.5 1 2 2 2 -2'
    assert list(map(float, run('matrix_addition', data))) == [1.5, 0.5, 3.5, 2.5]
    run('cards', '')
    assert run('gallery', '2 4 2 0 1 1 2 1 0') == ['2', '1']
    assert run('gifts', '5 1 7 0 1 10 1 0 7 3 345 9997 3333 35 9 8') == [
        '111111', '11', 'IMPOSSIBLE', '35355353545', '35']
    assert run('rainwater', '2 4 2000000000 0 0 2000000000 2 3 2') == ['4000000000', '0']
    for _ in range(60):
        n = rng.randint(1, 15)
        s = ''.join(rng.choices('BW', k=n))
        k = rng.randrange(n+1)
        count, *idx = map(int, run('pebbles', f'{n} {k} {s}'))
        assert count == len(set(idx)) == len(idx) <= k
        assert all(1 <= i <= n and s[i-1] == 'W' for i in idx)
        new = ''.join('B' if i+1 in idx else c for i, c in enumerate(s))
        assert max(map(len, new.split('W'))) == max(
            j-i for i in range(n) for j in range(i, n+1) if s[i:j].count('W') <= k)
    assert run('salesman', '3 2 2 1 2 2 4') == '1 2 2 2 2 4'.split()
    assert run('travelling', '2 0 2000000000 2000000000 0') == ['4000000000']
    assert run('travelling', '3 0 1 5 4 0 1 1 2 0') == ['3']


def check_python():
    random.seed(4152)
    pi = estimate_pi(10**6)
    assert abs(pi/math.pi-1) < 0.001
    print('pi', pi)
    model = KNNModel(1)
    model.fit(np.array([[255], [2]], dtype=np.uint8), [0, 1])
    assert model.predict([[0], [254]]) == [1, 0]
    model = KNNModel(3)
    model.fit([[1], [2], [3]], [1, 0, 0])
    assert model.predict([[1]]) == [0]
    assert fibo(0) == (0, []) and fibo(6) == (8, [1, 1, 2, 3, 5, 8])
    for n in range(12):
        grid = GoldenRectangle(n).get_golden_rectangle()
        assert grid.size == sum(x*x for x in fibo(n)[1])
        assert np.all(grid > 0)
        for x in set(fibo(n)[1]):
            assert np.count_nonzero(grid == x) == x*x*fibo(n)[1].count(x)


with tempfile.TemporaryDirectory() as tmp:
    folder = Path(tmp)
    for src in sorted(root.glob('Week*/*.cpp')) + [root/'tests/cards.cpp']:
        if src.stem == 'alice':
            continue  # cards.cpp에서 포함한다.
        subprocess.run(['g++', '-std=c++17', '-O2', '-Wall', '-Wextra', '-I', root/'tests',
                        src, '-o', folder/src.stem], check=True)
    check_cpp()
    check_interactive()
    check_python()
    subprocess.run([sys.executable, '-B', root/'tests/graphs.py'], check=True)
    print('OK')
