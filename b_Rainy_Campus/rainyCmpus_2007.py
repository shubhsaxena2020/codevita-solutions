import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, p, m = data[0], data[1], data[2]
    fr = [[] for _ in range(m + 1)]
    to = [[] for _ in range(m + 1)]
    idx = 3
    for _ in range(p):
        last = 0
        for j in range(m):
            x = data[idx + j]
            if x == 0:
                continue
            if last and last != x:
                fr[j].append(last)
                to[j].append(x)
            last = x
        idx += m

    d = [0] * (n + 1)
    a = [0] * (n + 1)
    need = [0] * (n + 1)
    for t in range(1, m):
        for f in fr[t]:
            d[f] += 1
            v = d[f] - a[f]
            if v > need[f]:
                need[f] = v
        for x in to[t]:
            a[x] += 1
    print(sum(need))

main()
