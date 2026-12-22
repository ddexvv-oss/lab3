#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "generator.h"
#include "sort.h"

static int measure(int n, bool comb, int seed, double *sec){
    vector_t *v;
    clock_t start;
    if(vector_create(&v))
        return 1;
    srand(seed);
    if(generator_generate(v, n)){
        vector_destroy(v);
        return 1;
    }
    start = clock();
    if(comb)
        sort_comb(v, publication_cmp_year, false);
    else if(sort_merge(v, publication_cmp_year, false)){
        vector_destroy(v);
        return 1;
    }
    *sec = (double)(clock() - start) / CLOCKS_PER_SEC;
    vector_destroy(v);
    return 0;
}

static int series(int n, bool comb, double *mean, double *err){
    double t[BENCH_REPEATS];
    double sum = 0, sq = 0;
    int i;
    for(i=0;i<BENCH_REPEATS;i++){
        if(measure(n, comb, BENCH_SEED + i, &t[i]))
            return 1;
        sum += t[i];
    }
    *mean = sum / BENCH_REPEATS;
    for(i=0;i<BENCH_REPEATS;i++)
        sq += (t[i] - *mean) * (t[i] - *mean);
    *err = BENCH_STUDENT * sqrt(sq / BENCH_DEGREES) / sqrt(BENCH_REPEATS);
    return 0;
}

static double fit(double *x, double *t){
    double sum = 0, sq = 0;
    int i;
    for(i=0;i<BENCH_SIZES;i++){
        sum += x[i] / t[i];
        sq += x[i] * x[i] / (t[i] * t[i]);
    }
    return sum / sq;
}

static double max_error(double *x, double *t, double c){
    double res = 0, cur;
    int i;
    for(i=0;i<BENCH_SIZES;i++){
        cur = fabs(t[i] - c * x[i]) / t[i] * PERCENT_MAX;
        if(cur>res)
            res = cur;
    }
    return res;
}

int main(void){
    static int n[BENCH_SIZES];
    static double x[BENCH_SIZES], comb[BENCH_SIZES], comb_err[BENCH_SIZES], merge[BENCH_SIZES], merge_err[BENCH_SIZES];
    double comb_c, merge_c, instr;
    FILE *f;
    int i;
    instr = BENCH_HALF_TICK / CLOCKS_PER_SEC;
    for(i=0;i<BENCH_SIZES;i++){
        n[i] = BENCH_MIN_N + i * BENCH_STEP;
        x[i] = n[i] * log2(n[i]);
        printf("N = %d\n", n[i]);
        if(series(n[i], true, &comb[i], &comb_err[i])||series(n[i], false, &merge[i], &merge_err[i])){
            fprintf(stderr, "out of memory\n");
            return 1;
        }
    }
    comb_c = fit(x, comb);
    merge_c = fit(x, merge);
    f = fopen(BENCH_FILE, "w");
    if(!f){
        fprintf(stderr, "cannot open %s\n", BENCH_FILE);
        return 1;
    }
    fprintf(f, "sep=;\nN;instr_us;comb_us;comb_rand_us;comb_err_us;comb_fit_us;merge_us;merge_rand_us;merge_err_us;merge_fit_us\n");
    for(i=0;i<BENCH_SIZES;i++)
        fprintf(f, "%d;%.0f;%.0f;%.0f;%.0f;%.0f;%.0f;%.0f;%.0f;%.0f\n", n[i], instr * US_PER_SEC,
                                comb[i] * US_PER_SEC, comb_err[i] * US_PER_SEC, sqrt(comb_err[i] * comb_err[i] + instr * instr) * US_PER_SEC, comb_c * x[i] * US_PER_SEC,
                merge[i] * US_PER_SEC, merge_err[i] * US_PER_SEC, sqrt(merge_err[i] * merge_err[i] + instr * instr) * US_PER_SEC, merge_c * x[i] * US_PER_SEC);
    fclose(f);
    printf("comb:  t = %.2f ns * N*log2(N), max error %.1f%%\n", comb_c * NS_PER_SEC, max_error(x, comb, comb_c));
    printf("merge: t = %.2f ns * N*log2(N), max error %.1f%%\n", merge_c * NS_PER_SEC, max_error(x, merge, merge_c));
    return 0;
}