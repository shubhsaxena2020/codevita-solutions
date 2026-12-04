import sys

def main():
    t = sys.stdin.read().split()
    R, C, D, M = int(t[0]), int(t[1]), int(t[2]), int(t[3])
    cells = ''.join(t[4:])
    g = [cells[i * C:(i + 1) * C] for i in range(R)]

    gate_at = {}
    start = target = 0
    traps = False
    for i in range(R):
        for j in range(C):
            ch = g[i][j]
            if ch == 'S':
                start = i * C + j
            elif ch == 'T':
                target = i * C + j
            elif ch == '!':
                traps = True
            elif 'A' <= ch <= 'Z':
                gate_at[ord(ch) - 65] = i * C + j

    dr = [-1, 1, 0, 0]
    dc = [0, 0, -1, 1]
    full = (1 << (2 * D)) - 1

    # quick check: flood fill from S, a gate is passable only if its switch is reachable;
    # repeat until the reachable area stops growing
    reach = set()
    while True:
        sw = {g[y // C][y % C] for y in reach if 'a' <= g[y // C][y % C] <= 'z'}
        nr_set = {start}
        stack = [start]
        while stack:
            x = stack.pop()
            for d in range(4):
                nr, nc = x // C + dr[d], x % C + dc[d]
                if 0 <= nr < R and 0 <= nc < C and nr * C + nc not in nr_set:
                    ch = g[nr][nc]
                    if ch == '#':
                        continue
                    if 'A' <= ch <= 'Z' and ch not in 'ST' and ch.lower() not in sw:
                        continue
                    nr_set.add(nr * C + nc)
                    stack.append(nr * C + nc)
        if len(nr_set) == len(reach):
            break
        reach = nr_set
    if target not in reach:
        print(-1)
        return

    # state: (player, echo, pending moves packed 2 bits each, gate mask)
    cur = [(start, start, 0, 0)]
    seen = set()
    for turn in range(1, M + 1):
        active = (turn - 1) % 6 in (2, 3, 4)
        nxt = []
        for p, e, q, mask in cur:
            pr, pc = divmod(p, C)
            for d in range(4):
                nr, nc = pr + dr[d], pc + dc[d]
                if nr < 0 or nr >= R or nc < 0 or nc >= C:
                    continue
                np = nr * C + nc
                ch = g[nr][nc]
                if ch == '#' or np == e:
                    continue
                if 'A' <= ch <= 'Z' and ch not in 'ST' and not mask >> (ord(ch) - 65) & 1:
                    continue
                if ch == '!' and active:
                    continue
                m2 = mask
                if 'a' <= ch <= 'z':
                    b = ord(ch) - 97
                    m2 ^= 1 << b
                    if not m2 >> b & 1 and gate_at[b] in (np, e):
                        continue

                q2 = q << 2 | d
                ne = e
                if turn > D:
                    ed = q2 >> (2 * D)
                    q2 &= full
                    er, ec = divmod(e, C)
                    er += dr[ed]
                    ec += dc[ed]
                    ne = er * C + ec
                    eh = g[er][ec]
                    if ne == np:
                        continue
                    if 'A' <= eh <= 'Z' and eh not in 'ST' and not m2 >> (ord(eh) - 65) & 1:
                        continue
                    if eh == '!' and active:
                        continue
                    if 'a' <= eh <= 'z':
                        b = ord(eh) - 97
                        m2 ^= 1 << b
                        if not m2 >> b & 1 and gate_at[b] in (np, ne):
                            continue

                if np == target:
                    print(turn)
                    return
                key = (np, ne, q2, m2, turn % 6 if traps else 0, min(turn, D))
                if key in seen:
                    continue
                seen.add(key)
                nxt.append((np, ne, q2, m2))
        cur = nxt
        if not cur:
            break
    print(-1)

main()
