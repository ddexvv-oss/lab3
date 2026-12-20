#include <stdint.h>
#include <string.h>
#include "args.h"
#include "constants.h"

static int parse_count(char *s, size_t *out){
    size_t n = 0;
    if(!*s)
        return 1;
    for(;*s;s++){
        if(*s<'0'||*s>'9')
            return 1;
        if(n>(SIZE_MAX - (*s - '0')) / DECIMAL_BASE)
            return 1;
        n = n * DECIMAL_BASE + (*s - '0');
    }
    *out = n;
    return 0;
}

static int set_mode(options_t *opt, run_mode_t mode){
    if(opt->mode!=MODE_NONE)
        return 1;
    opt->mode = mode;
    return 0;
}

static char *value_after(int argc, char **argv, int *i){
    if(*i+1>=argc)
        return NULL;
    (*i)++;
    return argv[*i];
}

static char *value_of(char *arg, char *prefix){
    if(strncmp(arg, prefix, strlen(prefix)))
        return NULL;
    return arg + strlen(prefix);
}

static int check(char *val){
    if(!val||!*val)
        return 1;
    return 0;
}

static int parse_one(int argc, char **argv, int *i, options_t *opt){
    char *arg = argv[*i];
    char *val;
    if(!strcmp(arg, "-g")||!strcmp(arg, "--generate")){
        val = value_after(argc, argv, i);
        if(check(val)||parse_count(val, &opt->count))
            return 1;
        return set_mode(opt, MODE_GENERATE);
    }
    if(!strcmp(arg, "-s")||!strcmp(arg, "--sort"))
        return set_mode(opt, MODE_SORT);
    if(!strcmp(arg, "-P")||!strcmp(arg, "--print"))
        return set_mode(opt, MODE_PRINT);
    if(!strcmp(arg, "-i")){
        opt->in = value_after(argc, argv, i);
        return check(opt->in);
    }
    if(value_of(arg, "--in=")){
        opt->in = value_of(arg, "--in=");
        return check(opt->in);
    }
    if(!strcmp(arg, "-o")){
        opt->out = value_after(argc, argv, i);
        return check(opt->out);
    }
    if(value_of(arg, "--out=")){
        opt->out = value_of(arg, "--out=");
        return check(opt->out);
    }
    if(!strcmp(arg, "-t")){
        val = value_after(argc, argv, i);
        if(check(val)||(strcmp(val, "A")&&strcmp(val, "D")))
            return 1;
        opt->desc = !strcmp(val, "D");
        return 0;
    }
    if(!strcmp(arg, "--type=asc")||!strcmp(arg, "--type=desc")){
        opt->desc = !strcmp(arg, "--type=desc");
        return 0;
    }
    if(!strcmp(arg, "-c")||!strcmp(arg, "--comb")){
        opt->comb = true;
        return 0;
    }
    return 1;
}

int args_parse(int argc, char **argv, options_t *opt){
    int i;
    opt->mode = MODE_NONE;
    opt->count = 0;
    opt->in = NULL;
    opt->out = NULL;
    opt->desc = false;
    opt->comb = false;
    for(i=1;i<argc;i++)
        if(parse_one(argc, argv, &i, opt))
            return 1;
    if(opt->mode==MODE_NONE)
        return 1;
    return 0;
}