import sys

def main():
    t = sys.stdin.read().split()
    n, h, B = int(t[0]), int(t[1]), int(t[2])
    w = [int(x) for x in t[3:3 + h]]
    p = 3 + h

    c = [0] * (1 << h)
    for x in range(1 << h):
        s = 0
        for j in range(h):
            if x >> j & 1:
                s += w[j]
        c[x] = s

    dp = {(0, B): 0}
    for _ in range(n):
        typ = t[p]
        p += 1
        nd = {}
        if typ == 'R':
            x = int(t[p])
            p += 1
            for (m, b), v in dp.items():
                key = (m, min(b + x, B))
                if key not in nd or v < nd[key]:
                    nd[key] = v
        else:
            k = int(t[p])
            p += 1
            opts = []
            for _ in range(k):
                opts.append((int(t[p]), int(t[p + 1])))
                p += 2
            for (m, b), v in dp.items():
                for mk, r in opts:
                    if r <= b:
                        key = (mk, b - r)
                        nv = v + c[m ^ mk]
                        if key not in nd or nv < nd[key]:
                            nd[key] = nv
        dp = nd

    print(min(dp.values()) if dp else -1)

main()
