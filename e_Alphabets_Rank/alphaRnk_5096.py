import sys

def main():
    mir = {ch: ch for ch in "AHIMOTUVWXYovwx"}
    mir.update({'b': 'd', 'd': 'b', 'p': 'q', 'q': 'p'})
    wat = {ch: ch for ch in "BCDEHIOXox"}
    wat.update({'P': 'b', 'b': 'P', 'd': 'q', 'q': 'd', 'M': 'W', 'W': 'M', 'p': 'b'})

    # r, c, then the cells (with or without spaces), k is the last token
    t = sys.stdin.read().split()
    r, c = int(t[0]), int(t[1])
    k = int(t[-1])
    cells = ''.join(t[2:-1])
    if len(cells) != r * c or any(not ('A' <= s <= 'Z' or 'a' <= s <= 'z') for s in cells):
        print(-1)
        return

    # cell = (letter, h, v)
    a = [[(cells[i * c + j], 0, 0) for j in range(c)] for i in range(r)]
    for step in range(k):
        op = step % 4
        if op == 0 or op == 2:
            for i in range(len(a)):
                rev = [(ch, h ^ 1, v) for ch, h, v in reversed(a[i])]
                a[i] = a[i] + rev if op == 0 else rev + a[i]
        else:
            rev = [[(ch, h, v ^ 1) for ch, h, v in row] for row in reversed(a)]
            a = a + rev if op == 1 else rev + a

    b = []
    for row in a:
        cur = []
        for ch, h, v in row:
            if h:
                ch = mir.get(ch)
            if ch and v:
                ch = wat.get(ch)
            cur.append(0.0 if ch else 1.0)
        b.append(cur)

    n, m = len(b), len(b[0])
    rk = 0
    for col in range(m):
        if rk == n:
            break
        p = rk
        for i in range(rk, n):
            if abs(b[i][col]) > abs(b[p][col]):
                p = i
        if abs(b[p][col]) < 1e-9:
            continue
        b[p], b[rk] = b[rk], b[p]
        for i in range(rk + 1, n):
            f = b[i][col] / b[rk][col]
            if abs(f) < 1e-12:
                continue
            for j in range(col, m):
                b[i][j] -= f * b[rk][j]
        rk += 1
    print(rk)

main()
