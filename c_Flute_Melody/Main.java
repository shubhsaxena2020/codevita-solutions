import java.util.*;
import java.io.*;

public class Main {
    static BufferedReader br;
    static StringTokenizer st;

    static String next() throws IOException {
        while (st == null || !st.hasMoreTokens()) st = new StringTokenizer(br.readLine());
        return st.nextToken();
    }

    static int nextInt() throws IOException {
        return Integer.parseInt(next());
    }

    public static void main(String[] args) throws IOException {
        br = new BufferedReader(new InputStreamReader(System.in));
        int n = nextInt(), h = nextInt(), B = nextInt();
        int[] w = new int[h];
        for (int i = 0; i < h; i++) w[i] = nextInt();
        int full = 1 << h;
        int[] c = new int[full];
        for (int x = 0; x < full; x++)
            for (int j = 0; j < h; j++) if ((x >> j & 1) == 1) c[x] += w[j];

        final int INF = 1000000000;
        int[][] dp = new int[full][B + 1];
        for (int[] row : dp) Arrays.fill(row, INF);
        dp[0][B] = 0;

        for (int i = 0; i < n; i++) {
            String t = next();
            int[][] nd = new int[full][B + 1];
            for (int[] row : nd) Arrays.fill(row, INF);
            if (t.equals("R")) {
                int x = nextInt();
                for (int m = 0; m < full; m++)
                    for (int b = 0; b <= B; b++) {
                        if (dp[m][b] == INF) continue;
                        int nb = Math.min(b + x, B);
                        nd[m][nb] = Math.min(nd[m][nb], dp[m][b]);
                    }
            } else {
                int k = nextInt();
                int[] mk = new int[k], br2 = new int[k];
                for (int j = 0; j < k; j++) {
                    mk[j] = nextInt();
                    br2[j] = nextInt();
                }
                for (int m = 0; m < full; m++)
                    for (int b = 0; b <= B; b++) {
                        if (dp[m][b] == INF) continue;
                        for (int j = 0; j < k; j++) {
                            if (br2[j] > b) continue;
                            int v = dp[m][b] + c[m ^ mk[j]];
                            if (v < nd[mk[j]][b - br2[j]]) nd[mk[j]][b - br2[j]] = v;
                        }
                    }
            }
            dp = nd;
        }

        int ans = INF;
        for (int m = 0; m < full; m++)
            for (int b = 0; b <= B; b++) ans = Math.min(ans, dp[m][b]);
        System.out.println(ans == INF ? -1 : ans);
    }
}
