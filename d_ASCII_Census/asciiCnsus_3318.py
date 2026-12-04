import sys

def main():
    t = sys.stdin.read().split()
    R, C = int(t[0]), int(t[1])
    g = t[2:2 + R]
    H = set('-+')
    V = set('|+')

    rt = [[-1] * C for _ in range(R)]
    dn = [[-1] * C for _ in range(R)]
    for r in range(R):
        for c in range(C - 1, -1, -1):
            if g[r][c] in H:
                rt[r][c] = rt[r][c + 1] if c + 1 < C and g[r][c + 1] in H else c
    for c in range(C):
        for r in range(R - 1, -1, -1):
            if g[r][c] in V:
                dn[r][c] = dn[r + 1][c] if r + 1 < R and g[r + 1][c] in V else r

    rec = []
    for r1 in range(R):
        for c1 in range(C):
            if g[r1][c1] != '+':
                continue
            for c2 in range(c1 + 1, rt[r1][c1] + 1):
                if g[r1][c2] != '+':
                    continue
                for r2 in range(r1 + 1, dn[r1][c1] + 1):
                    if g[r2][c1] == '+' and g[r2][c2] == '+' and dn[r1][c2] >= r2 and rt[r2][c1] >= c2:
                        rec.append((r1, c1, r2, c2))

    ans = 0
    for r in range(R):
        for c in range(C):
            if g[r][c] != 'O':
                continue
            for r1, c1, r2, c2 in rec:
                if r1 < r and r + 2 < r2 and c1 < c - 1 and c + 1 < c2:
                    ans += 1
                    break
    print(ans)

main()
