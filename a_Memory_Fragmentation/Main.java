import java.util.*;

public class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt(), q = sc.nextInt();
        int[] a = new int[n + 2];
        int[] st = new int[205], len = new int[205];
        boolean[] used = new boolean[205];

        while (q-- > 0) {
            String s = sc.next();
            if (s.equals("ALLOCATE")) {
                int id = sc.nextInt(), k = sc.nextInt();
                if (used[id] && len[id] == 0) continue;
                if (len[id] > 0) {
                    int e = st[id] + len[id];
                    if (e + k - 1 > n) continue;
                    boolean ok = true;
                    for (int i = e; i < e + k; i++) if (a[i] != 0) ok = false;
                    if (!ok) continue;
                    for (int i = e; i < e + k; i++) a[i] = id;
                    len[id] += k;
                } else {
                    int i = 1;
                    while (i <= n) {
                        if (a[i] != 0) { i++; continue; }
                        int j = i;
                        while (j <= n && a[j] == 0) j++;
                        if (j - i >= k) {
                            for (int x = i; x < i + k; x++) a[x] = id;
                            st[id] = i; len[id] = k; used[id] = true;
                            break;
                        }
                        i = j;
                    }
                }
            } else if (s.equals("FREE")) {
                int id = sc.nextInt(), k = sc.nextInt();
                if (len[id] == 0 || k > len[id]) continue;
                int e = st[id] + len[id] - 1;
                for (int i = e; i > e - k; i--) a[i] = 0;
                len[id] -= k;
            } else if (s.equals("COMPACT")) {
                int p = 1;
                for (int i = 1; i <= n; i++) if (a[i] != 0) a[p++] = a[i];
                while (p <= n) a[p++] = 0;
                for (int i = n; i >= 1; i--) if (a[i] != 0) st[a[i]] = i;
            } else {
                int tot = 0, mx = 0, cnt = 0, c = 0;
                for (int i = 1; i <= n + 1; i++) {
                    if (i <= n && a[i] == 0) { c++; tot++; }
                    else {
                        if (c > 0) { cnt++; mx = Math.max(mx, c); }
                        c = 0;
                    }
                }
                System.out.println(tot + " " + mx + " " + cnt);
            }
        }
    }
}
