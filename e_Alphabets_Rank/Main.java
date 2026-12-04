import java.util.*;
import java.io.*;

public class Main {
    public static void main(String[] args) throws IOException {
        int[] mir = new int[128], wat = new int[128];
        for (char ch : "AHIMOTUVWXYovwx".toCharArray()) mir[ch] = ch;
        mir['b'] = 'd'; mir['d'] = 'b'; mir['p'] = 'q'; mir['q'] = 'p';
        for (char ch : "BCDEHIOXox".toCharArray()) wat[ch] = ch;
        wat['P'] = 'b'; wat['b'] = 'P'; wat['d'] = 'q'; wat['q'] = 'd';
        wat['M'] = 'W'; wat['W'] = 'M'; wat['p'] = 'b';

        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringBuilder sb = new StringBuilder();
        String line;
        while ((line = br.readLine()) != null) sb.append(line).append(' ');
        StringTokenizer st = new StringTokenizer(sb.toString());

        // r, c, then the cells (with or without spaces), k is the last token
        List<String> tok = new ArrayList<>();
        while (st.hasMoreTokens()) tok.add(st.nextToken());
        int r = Integer.parseInt(tok.get(0)), c = Integer.parseInt(tok.get(1));
        int k = Integer.parseInt(tok.get(tok.size() - 1));
        StringBuilder cells = new StringBuilder();
        for (int i = 2; i + 1 < tok.size(); i++) cells.append(tok.get(i));
        boolean bad = cells.length() != r * c;
        for (int i = 0; i < cells.length(); i++) {
            char ch = cells.charAt(i);
            if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))) bad = true;
        }
        if (bad) { System.out.println(-1); return; }
        List<List<Integer>> a = new ArrayList<>();
        for (int i = 0; i < r; i++) {
            List<Integer> row = new ArrayList<>();
            for (int j = 0; j < c; j++) row.add(cells.charAt(i * c + j) << 2);
            a.add(row);
        }

        // cell = letter<<2 | h<<1 | v
        for (int t = 0; t < k; t++) {
            int op = t % 4;
            if (op == 0 || op == 2) {
                for (int i = 0; i < a.size(); i++) {
                    List<Integer> row = a.get(i);
                    List<Integer> rev = new ArrayList<>();
                    for (int j = row.size() - 1; j >= 0; j--) rev.add(row.get(j) ^ 2);
                    if (op == 0) row.addAll(rev);
                    else { rev.addAll(row); a.set(i, rev); }
                }
            } else {
                List<List<Integer>> rev = new ArrayList<>();
                for (int i = a.size() - 1; i >= 0; i--) {
                    List<Integer> row = new ArrayList<>();
                    for (int x : a.get(i)) row.add(x ^ 1);
                    rev.add(row);
                }
                if (op == 1) a.addAll(rev);
                else { rev.addAll(a); a = rev; }
            }
        }

        int n = a.size(), m = a.get(0).size();
        double[][] b = new double[n][m];
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                int x = a.get(i).get(j), ch = x >> 2;
                if ((x & 2) != 0) ch = mir[ch];
                if (ch != 0 && (x & 1) != 0) ch = wat[ch];
                b[i][j] = ch != 0 ? 0 : 1;
            }

        int rk = 0;
        for (int col = 0; col < m && rk < n; col++) {
            int p = rk;
            for (int i = rk; i < n; i++) if (Math.abs(b[i][col]) > Math.abs(b[p][col])) p = i;
            if (Math.abs(b[p][col]) < 1e-9) continue;
            double[] tmp = b[p]; b[p] = b[rk]; b[rk] = tmp;
            for (int i = rk + 1; i < n; i++) {
                double f = b[i][col] / b[rk][col];
                if (Math.abs(f) < 1e-12) continue;
                for (int j = col; j < m; j++) b[i][j] -= f * b[rk][j];
            }
            rk++;
        }
        System.out.println(rk);
    }
}
