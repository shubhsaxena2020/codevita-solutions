import sys
import heapq
from itertools import permutations

def main():
    t = sys.stdin.read().split()
    R, C, P = int(t[0]), int(t[1]), int(t[2])
    sc, tc, mc = int(t[3]), int(t[4]), int(t[5])
    g = t[6:6 + R]
    p = 6 + R
    k = int(t[p]); p += 1
    body = []
    for _ in range(k):
        body.append((int(t[p]) - 1) * 8 + int(t[p + 1]) - 1)
        p += 2

    # cell info by index r*8+c: kind, item id
    kind = ['#'] * 64
    item = [0] * 64
    foods = []
    np_ = 0
    flick = False
    gate = set()
    ex = 0
    for i in range(R):
        for j in range(C):
            ch = g[i][j]
            x = i * 8 + j
            kind[x] = ch
            if ch == 'f':
                item[x] = len(foods)
                foods.append(x)
            elif ch == 'p':
                item[x] = np_
                np_ += 1
            elif ch == 'E':
                ex = x
            elif ch in '0123':
                flick = True
                item[x] = int(ch)
            elif ch in 'ABC':
                gate.add(ch.lower())
                item[x] = ord(ch) - 65
            elif ch in 'abc':
                item[x] = ord(ch) - 97
    full = (1 << len(foods)) - 1

    # H[cell][eaten] = fewest moves to visit remaining food then reach E (manhattan)
    def md(a, b):
        return abs(a // 8 - b // 8) + abs(a % 8 - b % 8)
    H = [[0] * (full + 1) for _ in range(64)]
    for cell in range(64):
        for m in range(full + 1):
            rest = [foods[i] for i in range(len(foods)) if not m >> i & 1]
            best = 10 ** 9
            for order in permutations(rest):
                d, cur = 0, cell
                for x in order:
                    d += md(cur, x)
                    cur = x
                best = min(best, d + md(cur, ex))
            H[cell][m] = best
    minc = min(sc, tc)
    extra = max(0, tc - sc)

    # 1 if some remaining target is not on the straight ray ahead of the head -> a turn is unavoidable
    def need_turn(h, d, fm):
        hr, hc = h // 8, h % 8
        for i in range(len(foods) + 1):
            if i < len(foods):
                if fm >> i & 1:
                    continue
                x = foods[i]
            else:
                x = ex
            if x == h:
                continue
            r, c = x // 8, x % 8
            if d == 0: on = c == hc and r < hr
            elif d == 1: on = c == hc and r > hr
            elif d == 2: on = r == hr and c < hc
            else: on = r == hr and c > hc
            if not on:
                return 1
        return 0

    # neighbour table: nxt[cell][d] = target cell or -1
    step = [-8, 8, -1, 1]
    nxt = [[-1] * 4 for _ in range(64)]
    for i in range(R):
        for j in range(C):
            if i > 0: nxt[i * 8 + j][0] = (i - 1) * 8 + j
            if i < R - 1: nxt[i * 8 + j][1] = (i + 1) * 8 + j
            if j > 0: nxt[i * 8 + j][2] = i * 8 + j - 1
            if j < C - 1: nxt[i * 8 + j][3] = i * 8 + j + 1
    opp = [1, 0, 3, 2]

    # state = body (6 bits per cell, head lowest) | len | fm | pm | km | cnt | ph packed in one int
    def pack(cells, fm, pm, km, cnt, ph):
        v = 0
        for x in reversed(cells):
            v = v << 6 | x
        return (((((v << 3 | len(cells)) << 3 | fm) << 2 | pm) << 3 | km) << 2 | cnt) << 2 | ph

    s0 = pack(body, 0, 0, 0, 0, 0)
    dist = {s0: (0, 0)}
    h0 = H[body[0]][0]
    d0 = step.index(body[0] - body[1])
    pq = [(minc * h0 + (extra * need_turn(body[0], d0, 0) if extra else 0), h0, 0, 0, s0)]
    while pq:
        _, _, e, mv, s = heapq.heappop(pq)
        if dist[s] != (e, mv):
            continue
        ph = s & 3
        cnt = s >> 2 & 3
        km = s >> 4 & 7
        pm = s >> 7 & 3
        fm = s >> 9 & 7
        ln = s >> 12 & 7
        bits = s >> 15
        hd = bits & 63
        if hd == ex and fm == full:
            print(e, mv)
            return
        occ = 0
        v = bits
        for _ in range(ln):
            occ |= 1 << (v & 63)
            v >>= 6
        tail = bits >> (6 * (ln - 1)) & 63
        last = step.index(hd - (bits >> 6 & 63))
        nphase = (mv + 1) % P

        for d in range(4):
            if d == opp[last] or (cnt and d != last):
                continue
            tg = nxt[hd][d]
            if tg < 0:
                continue
            ch = kind[tg]
            if ch == '#':
                continue
            if ch in 'ABC' and not km >> item[tg] & 1:
                continue
            if ch in '0123' and nphase == item[tg]:
                continue
            food = ch == 'f' and not fm >> item[tg] & 1
            if occ >> tg & 1 and (tg != tail or food):
                continue

            ne = e + (sc if d == last else tc) + (mc if ch == '~' else 0)
            nln = ln + 1 if food else ln
            nfm, npm, nkm = fm, pm, km
            ncnt = cnt - 1 if cnt else 0
            if ch in 'abc' and ch in gate:
                nkm |= 1 << item[tg]
            elif food:
                nfm |= 1 << item[tg]
            elif ch == 'p' and not pm >> item[tg] & 1:
                npm |= 1 << item[tg]
                if nln > 2:
                    nln -= 1
                ncnt = 2
            nb = (bits << 6 | tg) & ((1 << (6 * nln)) - 1)
            ns = (((((nb << 3 | nln) << 3 | nfm) << 2 | npm) << 3 | nkm) << 2 | ncnt) << 2 | (nphase if flick else 0)
            old = dist.get(ns)
            if old is None or (ne, mv + 1) < old:
                dist[ns] = (ne, mv + 1)
                h = H[tg][nfm]
                f1 = ne + minc * h + (extra * need_turn(tg, d, nfm) if extra else 0)
                heapq.heappush(pq, (f1, mv + 1 + h, ne, mv + 1, ns))
    print(-1)

main()
