// Erdős #460 finite census: truncated greedy reciprocal sums, n<=N (default 50000).
// Scan d=1..n-1; select d if n-d coprime to n-e for all previously selected e.
// Convention A: no initial term. Convention B: initial e=0 (so gcd(d,n)=1).
// Proper: some prime q<=d divides n-d. Rough: complement (incl. n-d=1).
// Selection test uses only prime factors q<=d of n-d: a prime factor q>d of
// n-d cannot divide any earlier n-e (it would divide d-e<d<q) nor n.
// Distinct prime factors of every m<=N are precomputed (CSR).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 50000;
    if (N < 2 || N > 10000000) return 1;
    const char *outpath = argc > 2 ? argv[2] : "data/sums.csv";
    // spf + distinct prime factors CSR
    int *spf = malloc(sizeof(int) * (N + 1));
    for (int i = 0; i <= N; i++) spf[i] = i;
    for (int i = 2; 1LL * i * i <= N; i++) if (spf[i] == i)
        for (int j = i * i; j <= N; j += i) if (spf[j] == j) spf[j] = i;
    int *foff = malloc(sizeof(int) * (N + 2));
    size_t fcap = (size_t)N * 4; int fn = 0;
    int *factors = malloc(sizeof(int) * fcap);
    foff[0] = 0; foff[1] = 0;
    for (int m = 2; m <= N; m++) {
        foff[m] = fn;
        int x = m;
        while (x > 1) { int p = spf[x]; factors[fn++] = p; while (x % p == 0) x /= p; }
    }
    foff[N + 1] = fn;
    int *used = calloc(N + 1, sizeof(int)); // timestamp token
    FILE *out = fopen(outpath, "w"); if (!out) return 1;
    fprintf(out, "n,total_A,proper_A,rough,total_B,proper_B\n");
    // dyadic minima of total_B, rough, total_A: block [2^k,2^{k+1})
    long double dy_min[3][32], dy_sum[3][32] = {{0}};
    int dy_arg[3][32] = {{0}}, dy_cnt[32] = {0};
    for (int i = 0; i < 3; i++) for (int k = 0; k < 32; k++) dy_min[i][k] = 1e30L;
    for (int n = 2; n <= N; n++) {
        long double tot[2] = {0, 0}, prop[2] = {0, 0}, rough = 0;
        for (int conv = 0; conv < 2; conv++) {
            int token = n * 2 + conv + 1;
            for (int d = 1; d < n; d++) {
                int m = n - d;
                if (conv == 1) { // gcd(d,n)=1 ?
                    int bad = 0;
                    for (int i = foff[n]; i < foff[n + 1]; i++)
                        if (d % factors[i] == 0) { bad = 1; break; }
                    if (bad) continue;
                }
                int conflict = 0;
                for (int i = foff[m]; i < foff[m + 1]; i++) {
                    int q = factors[i];
                    if (q <= d && used[q] == token) { conflict = 1; break; }
                }
                if (conflict) continue;
                for (int i = foff[m]; i < foff[m + 1]; i++) used[factors[i]] = token;
                long double term = 1.0L / d;
                tot[conv] += term;
                int proper = (m > 1 && spf[m] <= d);
                if (proper) prop[conv] += term;
                else if (conv == 0) rough += term;
            }
        }
        fprintf(out, "%d,%.18Lf,%.18Lf,%.18Lf,%.18Lf,%.18Lf\n",
                n, tot[0], prop[0], rough, tot[1], prop[1]);
        int k = 31 - __builtin_clz(n);
        long double vals[3] = {tot[0], rough, tot[1]};
        dy_cnt[k]++;
        for (int i = 0; i < 3; i++) {
            dy_sum[i][k] += vals[i];
            if (vals[i] < dy_min[i][k]) { dy_min[i][k] = vals[i]; dy_arg[i][k] = n; }
        }
    }
    fclose(out);
    const char *names[3] = {"total_A", "rough", "total_B"};
    printf("N=%d\n", N);
    for (int k = 0; k < 32; k++) if (dy_cnt[k]) {
        printf("dyadic [%d,%d) count=%d", 1 << k, 1 << (k + 1), dy_cnt[k]);
        for (int i = 0; i < 3; i++)
            printf(" %s_min=%.12Lf@%d %s_mean=%.12Lf", names[i], dy_min[i][k], dy_arg[i][k],
                   names[i], dy_sum[i][k] / dy_cnt[k]);
        printf("\n");
    }
    return 0;
}
