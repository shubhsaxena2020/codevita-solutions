import sys

def main():
    t = sys.stdin.read().split()
    m, k = int(t[0]), int(t[1])
    rank = {'A': 1, 'F': 2, 'P': 3, 'V': 4, 'N': 5}
    v = []
    p = 2
    for _ in range(m):
        vid, ty = int(t[p]), t[p + 1]
        at, ct, mw, rc, rt = (int(x) for x in t[p + 2:p + 7])
        p += 7
        v.append((vid, rank[ty[0]], at, ct, mw, rc, rt))

    res = [[] for _ in range(k + 1)]
    for x in v:
        if x[5] != -1:
            res[x[5]].append(x[6])

    busy = [0] * (k + 1)
    wait = []
    best = left = 0
    for tm in range(501):
        for x in v:
            if x[5] == -1 and x[2] == tm:
                wait.append(x)
        for x in v:
            if x[5] != -1 and x[6] == tm:
                busy[x[5]] = tm + x[3]
                best = max(best, tm - x[2])
        wait.sort(key=lambda x: (x[1], x[2], x[0]))
        for c in range(1, k + 1):
            if busy[c] > tm:
                continue
            later = [r for r in res[c] if r > tm]
            nxt = min(later) if later else None
            for i, x in enumerate(wait):
                if nxt is None or tm + x[3] <= nxt:
                    busy[c] = tm + x[3]
                    best = max(best, tm - x[2])
                    wait.pop(i)
                    break
        keep = []
        for x in wait:
            if x[2] + x[4] == tm:
                left += 1
            else:
                keep.append(x)
        wait = keep
    print(best, left)

main()
