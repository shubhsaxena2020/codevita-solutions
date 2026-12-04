import java.util.*;
import java.io.*;

public class Main {
    static BufferedReader br;
    static StringTokenizer st;

    static int nextInt() throws IOException {
        while (st == null || !st.hasMoreTokens()) st = new StringTokenizer(br.readLine());
        return Integer.parseInt(st.nextToken());
    }

    public static void main(String[] args) throws IOException {
        br = new BufferedReader(new InputStreamReader(System.in));
        int n = nextInt(), p = nextInt(), m = nextInt();
        int[][] go = new int[m + 1][n + 1];
        int[][] come = new int[m + 1][n + 1];

        for (int i = 0; i < p; i++) {
            int last = 0;
            for (int j = 1; j <= m; j++) {
                int x = nextInt();
                if (x == 0) continue;
                if (last != 0 && last != x) {
                    go[j - 1][last]++;
                    come[j - 1][x]++;
                }
                last = x;
            }
        }

        int[] d = new int[n + 1], a = new int[n + 1], need = new int[n + 1];
        for (int t = 1; t < m; t++) {
            for (int b = 1; b <= n; b++) {
                d[b] += go[t][b];
                need[b] = Math.max(need[b], d[b] - a[b]);
                a[b] += come[t][b];
            }
        }
        long ans = 0;
        for (int b = 1; b <= n; b++) ans += need[b];
        System.out.println(ans);
    }
}
