import sys
inp = sys.stdin.read().split()
n, q = int(inp[0]), int(inp[1])
p = 2

a = [0] * (n + 2)
st = [0] * 205
ln = [0] * 205
used = [False] * 205

for _ in range(q):
    s = inp[p]
    p += 1
    if s == "ALLOCATE":
        idx, k = int(inp[p]), int(inp[p + 1])
        p += 2
        if used[idx] and ln[idx] == 0:
            continue
        if ln[idx] > 0:
            e = st[idx] + ln[idx]
            if e + k - 1 > n or any(a[e:e + k]):
                continue
            for i in range(e, e + k):
                a[i] = idx
            ln[idx] += k
        else:
            i = 1
            while i <= n:
                if a[i]:
                    i += 1
                    continue
                j = i
                while j <= n and a[j] == 0:
                    j += 1
                if j - i >= k:
                    for x in range(i, i + k):
                        a[x] = idx
                    st[idx], ln[idx], used[idx] = i, k, True
                    break
                i = j
    elif s == "FREE":
        idx, k = int(inp[p]), int(inp[p + 1])
        p += 2
        if ln[idx] == 0 or k > ln[idx]:
            continue
        e = st[idx] + ln[idx] - 1
        for i in range(e - k + 1, e + 1):
            a[i] = 0
        ln[idx] -= k
    elif s == "COMPACT":
        b = [x for x in a[1:n + 1] if x]
        a = [0] + b + [0] * (n - len(b) + 1)
        for i in range(n, 0, -1):
            if a[i]:
                st[a[i]] = i
    else:
        tot = mx = cnt = c = 0
        for i in range(1, n + 2):
            if i <= n and a[i] == 0:
                c += 1
                tot += 1
            else:
                if c:
                    cnt += 1
                    mx = max(mx, c)
                c = 0
        print(tot, mx, cnt)
