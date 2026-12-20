#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "args.h"
#include "csv.h"
#include "generator.h"
#include "sort.h"
#include "table.h"

#define USAGE "usage: prog -g N | -s | -P [-i file] [-o file] [-t A|D] [-c]\n"

static int read_input(char *path, vector_t *v){
    FILE *f = stdin;
    size_t line_num;
    int res;
    if(path){
        f = fopen(path, "r");
        if(!f){
            fprintf(stderr, "cannot open %s\n", path);
            return 1;
        }
    }
    res = csv_read(f, v, &line_num);
    if(path)
        fclose(f);
    if(res){
        fprintf(stderr, "bad line %zu\n", line_num);
        return 1;
    }
    return 0;
}

static int write_output(char *path, vector_t *v, bool table){
    FILE *f = stdout;
    int res = 0;
    if(path){
        f = fopen(path, "w");
        if(!f){
            fprintf(stderr, "cannot open %s\n", path);
            return 1;
        }
    }
    if(table)
        table_print(f, v);
    else
        res = csv_write(f, v);
    if(path&&fclose(f))
        res = 1;
    if(res){
        fprintf(stderr, "write error\n");
        return 1;
    }
    return 0;
}

static int read_path(char *path){
    if(!fgets(path, PATH_SIZE, stdin)){
        fprintf(stderr, "no file name\n");
        return 1;
    }
    path[strcspn(path, "\r\n")] = '\0';
    if(!*path){
        fprintf(stderr, "no file name\n");
        return 1;
    }
    return 0;
}

static int run(options_t *opt, vector_t *v){
    char path[PATH_SIZE];
    if(opt->mode==MODE_GENERATE){
        srand(time(NULL));
        if(generator_generate(v, opt->count)){
            fprintf(stderr, "out of memory\n");
            return 1;
        }
        return write_output(opt->out, v, false);
    }
    if(opt->mode==MODE_PRINT&&!opt->in){
        if(read_path(path))
            return 1;
        opt->in = path;
    }
    if(read_input(opt->in, v))
        return 1;
    if(opt->mode==MODE_PRINT)
        return write_output(opt->out, v, true);
    if(opt->comb)
        sort_comb(v, publication_cmp_year, opt->desc);
    else if(sort_merge(v, publication_cmp_year, opt->desc))
        return 1;
    return write_output(opt->out, v, false);
}

int main(int argc, char **argv){
    options_t opt;
    vector_t *v;
    int res;
    if(args_parse(argc, argv, &opt)){
        fprintf(stderr, USAGE);
        return 1;
    }
    if(vector_create(&v)){
        fprintf(stderr, "out of memory\n");
        return 1;
    }
    res = run(&opt, v);
    vector_destroy(v);
    return res;
}