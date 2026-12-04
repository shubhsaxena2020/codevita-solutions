import java.util.*;
import java.io.*;

public class Main {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringBuilder sb = new StringBuilder();
        String line;
        while ((line = br.readLine()) != null) sb.append(line).append(' ');
        StringTokenizer st = new StringTokenizer(sb.toString());

        int m = Integer.parseInt(st.nextToken()), k = Integer.parseInt(st.nextToken());
        int[] id = new int[m], pr = new int[m], at = new int[m], ct = new int[m], mw = new int[m], rc = new int[m], rt = new int[m];
        String order = "AFPVN";
        for (int i = 0; i < m; i++) {
            id[i] = Integer.parseInt(st.nextToken());
            pr[i] = order.indexOf(st.nextToken().charAt(0)) + 1;
            at[i] = Integer.parseInt(st.nextToken());
            ct[i] = Integer.parseInt(st.nextToken());
            mw[i] = Integer.parseInt(st.nextToken());
            rc[i] = Integer.parseInt(st.nextToken());
            rt[i] = Integer.parseInt(st.nextToken());
        }

        int[] busy = new int[k + 1];
        List<Integer> wait = new ArrayList<>();
        int best = 0, left = 0;
        for (int t = 0; t <= 500; t++) {
            for (int i = 0; i < m; i++) if (rc[i] == -1 && at[i] == t) wait.add(i);
            for (int i = 0; i < m; i++) if (rc[i] != -1 && rt[i] == t) {
                busy[rc[i]] = t + ct[i];
                best = Math.max(best, t - at[i]);
            }
            wait.sort((a, b) -> pr[a] != pr[b] ? pr[a] - pr[b] : at[a] != at[b] ? at[a] - at[b] : id[a] - id[b]);
            for (int c = 1; c <= k; c++) {
                if (busy[c] > t) continue;
                int nxt = Integer.MAX_VALUE;
                for (int i = 0; i < m; i++) if (rc[i] == c && rt[i] > t) nxt = Math.min(nxt, rt[i]);
                for (int j = 0; j < wait.size(); j++) {
                    int x = wait.get(j);
                    if (t + ct[x] <= nxt) {
                        busy[c] = t + ct[x];
                        best = Math.max(best, t - at[x]);
                        wait.remove(j);
                        break;
                    }
                }
            }
            List<Integer> keep = new ArrayList<>();
            for (int x : wait) {
                if (at[x] + mw[x] == t) left++;
                else keep.add(x);
            }
            wait = keep;
        }
        System.out.println(best + " " + left);
    }
}
