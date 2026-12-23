%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"
#include "env.h"
#include "eval.h"

int yylex();
int yyerror(char *s);
int eval_print(Data *exp, Data *env);

Data *Root = NULL;
extern Data* Env;
%}
%union {
    int ival;
    char *sval;
    Data *pval;
}
%token <ival> NUM BOOL
%token <sval> VAR SYM
%type <pval> Expr Atom List Exprs
%%
Prog    :  Lines
    ;
Lines   :
    | Lines Expr { eval_print($2, Env); }
    ;
Expr    : Atom  {$$ = $1;}
    | List  {$$ = $1;}
    ;
Atom    : NUM   {$$ = mkint($1);}
    |   VAR {$$ = mksym($1);}
    |   SYM   {$$ = mksym($1);}
    |   BOOL    {$$ = mkbool($1);}
    ;
List    : '(' Exprs ')' {$$ = $2;}
    ;
Exprs   :   {$$ = mknil();}
    | Expr Exprs    {$$ = mkduo($1,$2);}
    ;
%%
int eval_print(Data *exp, Data *env) {
    Data *res = eval(exp, env);
    if (res != NULL) prdata(res), puts("");;
    return 0;
}
int yyerror(char *s) {
    printf("%s\n", s);
    return 0;
}