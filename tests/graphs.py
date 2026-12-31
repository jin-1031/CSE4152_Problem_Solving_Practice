"""7주차 풀이를 작은 그래프의 전수 탐색 결과와 대조한다."""
import random
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

rng = random.Random(4152)
root = Path(__file__).resolve().parents[1]


def run(name, data):
    output = subprocess.check_output([folder / name], input=data.encode(), timeout=5)
    return list(map(int, output.split()))


def distances(adj, start):
    dist = {start: 0}
    queue = [start]
    for u in queue:
        for v, w in adj[u]:
            if v not in dist:
                dist[v] = dist[u] + w
                queue.append(v)
    return dist


def check_bfs(n, mode):
    edges = {(rng.randrange(v), v) for v in range(1, n)}
    for _ in range(2*n):
        if n > 1:
            edges.add(tuple(sorted(rng.sample(range(n), 2))))
    adj = [[] for _ in range(n)]
    data = f'{n} {len(edges)}\n'
    for u, v in sorted(edges):
        adj[u].append((v, 1))
        adj[v].append((u, 1))
        data += f'{u+1} {v+1}\n'
    target = distances(adj, rng.randrange(n))
    d = [target[i] if rng.randrange(3) else -1 for i in range(n)]
    if mode == 1:
        d[rng.randrange(n)] = rng.randrange(n+1)
    if mode == 2:
        d = [-1]*n
    data += ' '.join(map(str, d))
    expected = []
    for i in range(n):
        dist = distances(adj, i)
        if all(x == -1 or dist[j] == x for j, x in enumerate(d)):
            expected.append(i+1)
    assert run('make_bfs_faster', data) == [len(expected)] + expected, data


def check_tree(n):
    edges = [(rng.randrange(v), v, rng.randint(1, 10**8)) for v in range(1, n)]
    data = ''.join(f'{u+1} {v+1} {w}\n' for u, v, w in edges)
    # 각 간선을 하나씩 뺀 뒤 모든 정점에서 직접 거리를 계산한다.
    values = []
    for skip in range(-1, n-1):
        adj = [[] for _ in range(n)]
        for i, (u, v, w) in enumerate(edges):
            if i != skip:
                adj[u].append((v, w))
                adj[v].append((u, w))
        values.append(max(max(distances(adj, i).values()) for i in range(n)))
    for k, expected in enumerate([values[0], min(values[1:])], 1):
        assert run('k_fire_station', f'{n} {k}\n'+data) == [expected], data


with TemporaryDirectory() as tmp:
    folder = Path(tmp)
    for src in (root / 'Week07').glob('*.cpp'):
        subprocess.run(['g++', '-std=c++17', '-O2', src, '-o', folder/src.stem], check=True)
    for i in range(500):
        check_bfs(rng.randint(1, 40), i % 5)
        check_tree(rng.randint(2, 16))
    # 별 모양 그래프에서 양방향 전파와 64비트 묶음 경계를 검사한다.
    for k in (63, 64, 65, 128, 129, 160):
        n = 260
        data = f'{n} {n-1}\n'+''.join(f'{i} {n}\n' for i in range(1, n))
        data += '2 '*k + '-1 '*(n-k)
        assert run('make_bfs_faster', data) == [n-k-1]+list(range(k+1, n))
    print('Make BFS Faster 506 / K Fire Station 1000 OK')
