import java.util.*;
import java.io.*;

public class Main {
    static int R, C, P, sc, tc, mc, nf, ex;
    static char[][] g;
    static int[] fc = new int[3];
    static int[][] fid = new int[8][8], pid = new int[8][8], H = new int[64][8];
    static int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1}, opp = {1, 0, 3, 2};

    static long enc(int[] b, int fm, int pm, int km, int cnt, int ph) {
        long k = 0;
        for (int x : b) k = k * 64 + x;
        k = k * 8 + b.length;
        k = k * 8 + fm; k = k * 4 + pm; k = k * 8 + km; k = k * 4 + cnt; k = k * 4 + ph;
        return k;
    }

    static int md(int a, int b) { return Math.abs(a / 8 - b / 8) + Math.abs(a % 8 - b % 8); }

    // fewest moves from cell through the remaining food (any order) to E
    static int tour(int cur, int m, int left) {
        if (left == 0) return md(cur, ex);
        int best = Integer.MAX_VALUE;
        for (int i = 0; i < nf; i++)
            if ((m >> i & 1) == 0) best = Math.min(best, md(cur, fc[i]) + tour(fc[i], m | 1 << i, left - 1));
        return best;
    }

    // 1 if some remaining target is not on the straight ray ahead of the head -> a turn is unavoidable
    static int needTurn(int h, int d, int fm) {
        for (int i = 0; i <= nf; i++) {
            int x;
            if (i < nf) { if ((fm >> i & 1) == 1) continue; x = fc[i]; }
            else x = ex;
            if (x == h) continue;
            int r = x / 8, c = x % 8, hr = h / 8, hc = h % 8;
            boolean on = (d == 0 && c == hc && r < hr) || (d == 1 && c == hc && r > hr)
                    || (d == 2 && r == hr && c < hc) || (d == 3 && r == hr && c > hc);
            if (!on) return 1;
        }
        return 0;
    }

    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringBuilder sb = new StringBuilder();
        String line;
        while ((line = br.readLine()) != null) sb.append(line).append(' ');
        StringTokenizer st = new StringTokenizer(sb.toString());

        R = Integer.parseInt(st.nextToken()); C = Integer.parseInt(st.nextToken()); P = Integer.parseInt(st.nextToken());
        sc = Integer.parseInt(st.nextToken()); tc = Integer.parseInt(st.nextToken()); mc = Integer.parseInt(st.nextToken());
        g = new char[R][];
        for (int i = 0; i < R; i++) g[i] = st.nextToken().toCharArray();
        int np = 0;
        boolean flick = false;
        boolean[] gate = new boolean[3];
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++) {
                char ch = g[i][j];
                if (ch == 'f') { fid[i][j] = nf; fc[nf++] = i * 8 + j; }
                if (ch == 'p') pid[i][j] = np++;
                if (ch == 'E') ex = i * 8 + j;
                if (ch >= '0' && ch <= '3') flick = true;
                if (ch >= 'A' && ch <= 'C') gate[ch - 'A'] = true;
            }
        int all = (1 << nf) - 1;
        int k = Integer.parseInt(st.nextToken());
        int[] body = new int[k];
        for (int i = 0; i < k; i++) {
            int r = Integer.parseInt(st.nextToken()), c = Integer.parseInt(st.nextToken());
            body[i] = (r - 1) * 8 + (c - 1);
        }

        for (int cell = 0; cell < 64; cell++)
            for (int m = 0; m <= all; m++) H[cell][m] = tour(cell, m, nf - Integer.bitCount(m));
        long minc = Math.min(sc, tc), extra = Math.max(0, tc - sc);

        HashMap<Long, long[]> dist = new HashMap<>();
        // entry: {priority energy, priority moves, energy, moves, key}
        PriorityQueue<long[]> pq = new PriorityQueue<>((x, y) -> x[0] != y[0] ? Long.compare(x[0], y[0]) : Long.compare(x[1], y[1]));
        long s = enc(body, 0, 0, 0, 0, 0);
        dist.put(s, new long[]{0, 0});
        int d0 = 0;
        for (int d = 0; d < 4; d++) if (body[1] / 8 + dr[d] == body[0] / 8 && body[1] % 8 + dc[d] == body[0] % 8) d0 = d;
        pq.add(new long[]{minc * H[body[0]][0] + extra * needTurn(body[0], d0, 0), H[body[0]][0], 0, 0, s});

        while (!pq.isEmpty()) {
            long[] cur = pq.poll();
            long e = cur[2], key = cur[4];
            int mv = (int) cur[3];
            long[] best = dist.get(key);
            if (best[0] != e || best[1] != mv) continue;

            long kk = key;
            kk /= 4;
            int cnt = (int) (kk % 4); kk /= 4;
            int km = (int) (kk % 8); kk /= 8;
            int pm = (int) (kk % 4); kk /= 4;
            int fm = (int) (kk % 8); kk /= 8;
            int len = (int) (kk % 8); kk /= 8;
            int[] b = new int[len];
            for (int i = len - 1; i >= 0; i--) { b[i] = (int) (kk % 64); kk /= 64; }

            int hr = b[0] / 8, hc = b[0] % 8;
            if (g[hr][hc] == 'E' && fm == all) {
                System.out.println(e + " " + mv);
                return;
            }
            int last = 0;
            for (int d = 0; d < 4; d++) if (b[1] / 8 + dr[d] == hr && b[1] % 8 + dc[d] == hc) last = d;

            for (int d = 0; d < 4; d++) {
                if (d == opp[last]) continue;
                if (cnt > 0 && d != last) continue;
                int nr = hr + dr[d], nc = hc + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                char ch = g[nr][nc];
                if (ch == '#') continue;
                if (ch >= 'A' && ch <= 'C' && (km >> (ch - 'A') & 1) == 0) continue;
                if (ch >= '0' && ch <= '3' && (mv + 1) % P == ch - '0') continue;
                boolean food = ch == 'f' && (fm >> fid[nr][nc] & 1) == 0;
                int t = nr * 8 + nc;
                boolean ok = true;
                for (int i = 0; i < len; i++) if (b[i] == t && (i != len - 1 || food)) ok = false;
                if (!ok) continue;

                long ne = e + (d == last ? sc : tc) + (ch == '~' ? mc : 0);
                int size = food ? len + 1 : len;
                int nfm = fm, npm = pm, nkm = km, ncnt = cnt > 0 ? cnt - 1 : 0;
                if (ch >= 'a' && ch <= 'c' && gate[ch - 'a']) nkm |= 1 << (ch - 'a');
                if (food) nfm |= 1 << fid[nr][nc];
                if (ch == 'p' && (pm >> pid[nr][nc] & 1) == 0) {
                    npm |= 1 << pid[nr][nc];
                    if (size > 2) size--;
                    ncnt = 2;
                }
                int[] nb = new int[size];
                nb[0] = t;
                for (int i = 1; i < size; i++) nb[i] = b[i - 1];
                long nk = enc(nb, nfm, npm, nkm, ncnt, flick ? (mv + 1) % P : 0);
                long[] old = dist.get(nk);
                if (old == null || ne < old[0] || (ne == old[0] && mv + 1 < old[1])) {
                    dist.put(nk, new long[]{ne, mv + 1});
                    int h = H[t][nfm];
                    pq.add(new long[]{ne + minc * h + extra * needTurn(t, d, nfm), mv + 1 + h, ne, mv + 1, nk});
                }
            }
        }
        System.out.println(-1);
    }
}
