import java.util.*;
import java.io.*;

public class Main {
    static int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};

    static boolean isGate(char ch) { return ch >= 'A' && ch <= 'Z' && ch != 'S' && ch != 'T'; }
    static boolean isSwitch(char ch) { return ch >= 'a' && ch <= 'z'; }

    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringBuilder sb = new StringBuilder();
        String line;
        while ((line = br.readLine()) != null) sb.append(line).append(' ');
        StringTokenizer st = new StringTokenizer(sb.toString());
        int R = Integer.parseInt(st.nextToken()), C = Integer.parseInt(st.nextToken());
        int D = Integer.parseInt(st.nextToken()), M = Integer.parseInt(st.nextToken());
        StringBuilder cells = new StringBuilder();
        while (st.hasMoreTokens()) cells.append(st.nextToken());
        char[] g = cells.toString().toCharArray();

        int start = 0, target = 0;
        int[] gateAt = new int[26];
        boolean traps = false;
        for (int i = 0; i < R * C; i++) {
            char ch = g[i];
            if (ch == 'S') start = i;
            else if (ch == 'T') target = i;
            else if (ch == '!') traps = true;
            else if (isGate(ch)) gateAt[ch - 'A'] = i;
        }

        // quick check: flood fill from S, a gate is passable only if its switch is reachable
        boolean[] reach = new boolean[R * C];
        int cnt = 0;
        while (true) {
            boolean[] sw = new boolean[26];
            for (int i = 0; i < R * C; i++) if (reach[i] && isSwitch(g[i])) sw[g[i] - 'a'] = true;
            boolean[] nr = new boolean[R * C];
            ArrayDeque<Integer> stack = new ArrayDeque<>();
            stack.push(start);
            nr[start] = true;
            int c2 = 1;
            while (!stack.isEmpty()) {
                int x = stack.pop();
                for (int d = 0; d < 4; d++) {
                    int r = x / C + dr[d], c = x % C + dc[d];
                    if (r < 0 || r >= R || c < 0 || c >= C) continue;
                    int y = r * C + c;
                    if (nr[y] || g[y] == '#') continue;
                    if (isGate(g[y]) && !sw[g[y] - 'A']) continue;
                    nr[y] = true; c2++; stack.push(y);
                }
            }
            reach = nr;
            if (c2 == cnt) break;
            cnt = c2;
        }
        if (!reach[target]) { System.out.println(-1); return; }

        int full = (1 << (2 * D)) - 1;
        // state = {player, echo, pending moves, gate mask}
        List<int[]> cur = new ArrayList<>();
        cur.add(new int[]{start, start, 0, 0});
        HashSet<Long> seen = new HashSet<>();
        for (int turn = 1; turn <= M && !cur.isEmpty(); turn++) {
            int ph = (turn - 1) % 6;
            boolean act = ph >= 2 && ph <= 4;
            List<int[]> nxt = new ArrayList<>();
            for (int[] s : cur) {
                int pr = s[0] / C, pc = s[0] % C;
                for (int d = 0; d < 4; d++) {
                    int r = pr + dr[d], c = pc + dc[d];
                    if (r < 0 || r >= R || c < 0 || c >= C) continue;
                    int np = r * C + c;
                    char ch = g[np];
                    if (ch == '#' || np == s[1]) continue;
                    if (isGate(ch) && (s[3] >> (ch - 'A') & 1) == 0) continue;
                    if (ch == '!' && act) continue;
                    int m2 = s[3];
                    if (isSwitch(ch)) {
                        int b = ch - 'a';
                        m2 ^= 1 << b;
                        if ((m2 >> b & 1) == 0 && (gateAt[b] == np || gateAt[b] == s[1])) continue;
                    }
                    int q2 = s[2] << 2 | d, ne = s[1];
                    if (turn > D) {
                        int ed = q2 >> (2 * D);
                        q2 &= full;
                        ne = (s[1] / C + dr[ed]) * C + (s[1] % C + dc[ed]);
                        char eh = g[ne];
                        if (ne == np) continue;
                        if (isGate(eh) && (m2 >> (eh - 'A') & 1) == 0) continue;
                        if (eh == '!' && act) continue;
                        if (isSwitch(eh)) {
                            int b = eh - 'a';
                            m2 ^= 1 << b;
                            if ((m2 >> b & 1) == 0 && (gateAt[b] == np || gateAt[b] == ne)) continue;
                        }
                    }
                    if (np == target) { System.out.println(turn); return; }
                    long key = np;
                    key = key * 256 + ne;
                    key = key * 1024 + q2;
                    key = (key << 26) | m2;
                    key = key * 8 + (traps ? turn % 6 : 0);
                    key = key * 8 + Math.min(turn, D);
                    if (seen.add(key)) nxt.add(new int[]{np, ne, q2, m2});
                }
            }
            cur = nxt;
        }
        System.out.println(-1);
    }
}
