#include <stdio.h>
#include "data.h"
#include "env.h"
#include "eval.h"
#include "bop.h"

extern int yyparse(void);
extern FILE *yyin;
Data *Env = NULL;

int main(int argc, char *argv[]) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if(!yyin) {
            fprintf(stderr, "File Not Found.\n");
            return 1;
        } 
        
    } 
    
    Env = mkenv(mknil());
    Env = envset(Env, mksym("car"), mkbop(bop_car));
    Env = envset(Env, mksym("cdr"), mkbop(bop_cdr));
    Env = envset(Env, mksym("cons"), mkbop(bop_cons));
    Env = envset(Env, mksym("+"), mkbop(bop_add));
    Env = envset(Env, mksym("*"), mkbop(bop_mul));
    Env = envset(Env, mksym("-"), mkbop(bop_sub));
    Env = envset(Env, mksym("/"), mkbop(bop_div));
    Env = envset(Env, mksym("<"), mkbop(bop_lt));
    Env = envset(Env, mksym(">"), mkbop(bop_gt));
    Env = envset(Env, mksym("=="), mkbop(bop_equal));
    Env = envset(Env, mksym("!="), mkbop(bop_nequal));
    Env = envset(Env, mksym(">="), mkbop(bop_ge));
    Env = envset(Env, mksym("<="), mkbop(bop_le));
    Env = envset(Env, mksym("!"), mkbop(bop_not));
    Env = envset(Env, mksym("vector"), mkbop(bop_vector));
    Env = envset(Env, mksym("vref"), mkbop(bop_vref));
    Env = envset(Env, mksym("vlen"), mkbop(bop_vlen));
    yyparse();
    return 0;
}