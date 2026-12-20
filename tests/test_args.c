#include <string.h>
#include "test.h"
#include "args.h"

static int test_good(void){
    options_t opt;
    char *gen[] = {"prog", "-g", "25", "-o", "out.csv"};
    char *sort[] = {"prog", "--sort", "--in=data.csv", "--type=desc", "-c"};
    char *print[] = {"prog", "-P", "-i", "data.csv", "--out=table.txt"};
    CHECK(!args_parse(COUNT_OF(gen), gen, &opt));
    CHECK(opt.mode==MODE_GENERATE&&opt.count==25&&!strcmp(opt.out, "out.csv")&&!opt.in);
    CHECK(!args_parse(COUNT_OF(sort), sort, &opt));
    CHECK(opt.mode==MODE_SORT&&!strcmp(opt.in, "data.csv")&&opt.desc&&opt.comb&&!opt.out);
    CHECK(!args_parse(COUNT_OF(print), print, &opt));
    CHECK(opt.mode==MODE_PRINT&&!strcmp(opt.in, "data.csv")&&!strcmp(opt.out, "table.txt")&&!opt.desc);
    return 0;
}

static int test_bad(void){
    options_t opt;
    char *none[] = {"prog"};
    char *no_count[] = {"prog", "-g"};
    char *bad_count[] = {"prog", "-g", "12x"};
    char *big_count[] = {"prog", "-g", "999999999999999999999999"};
    char *two_modes[] = {"prog", "-g", "5", "-s"};
    char *bad_type[] = {"prog", "-s", "-t", "X"};
    char *no_file[] = {"prog", "-s", "--in="};
    char *unknown[] = {"prog", "-s", "-x"};
    CHECK(args_parse(COUNT_OF(none), none, &opt));
    CHECK(args_parse(COUNT_OF(no_count), no_count, &opt));
    CHECK(args_parse(COUNT_OF(bad_count), bad_count, &opt));
    CHECK(args_parse(COUNT_OF(big_count), big_count, &opt));
    CHECK(args_parse(COUNT_OF(two_modes), two_modes, &opt));
    CHECK(args_parse(COUNT_OF(bad_type), bad_type, &opt));
    CHECK(args_parse(COUNT_OF(no_file), no_file, &opt));
    CHECK(args_parse(COUNT_OF(unknown), unknown, &opt));
    return 0;
}

int test_args_run(void){
    int cnt = 0;
    cnt += test_good();
    cnt += test_bad();
    return cnt;
}