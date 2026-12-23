#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"

Data *mkint(Int n) {
    Data *temp = malloc(sizeof(Data));
    temp->tag = TINT;
    temp->iv = n;
    return temp;
}

Data *mkchr (Chr c) {
    Data *temp = malloc(sizeof(Data));
    temp->tag = TCHR;
    temp->cv = c;

    return temp;
}

Data *mkstr(Str s) {
    Data *temp = malloc(sizeof(Data));
    temp->tag = TSTR;

    temp->sv = malloc(strlen(s) + 1);
    strcpy(temp->sv, s);

    return temp;
}

Data *mksym(Str s) {
    Data *temp = malloc(sizeof(Data));
    temp->tag = TSYM;

    temp->sv = malloc(strlen(s) + 1);
    strcpy(temp->sv, s);

    return temp;
}

Data *mkduo(Data *fst, Data *snd) {
    Data *d = malloc(sizeof(Data));
    Pair *p = malloc(sizeof(Pair));

    p->d[0] = fst;
    p->d[1] = snd;

    d->tag = TDUO;
    d->pv = p;

    return d;
}

Data *mkbool(Bool b) {
    Data *temp = malloc(sizeof(Data));
    temp->tag = TBOOL;

    temp->bv = b;
    return temp;
}

Data *mkclo(Data *params, Data *body, Data *env) {
    Data *d2 = mkduo(body, env);;
    Data *d1 = mkduo(params, d2);;
    d1->tag = TCLO;
    return d1;
}

Data *mkvec(Int len) {
    Data *d = malloc(sizeof(Data));
    Vector *v = malloc(sizeof(Vector));
    v->elements = malloc(sizeof(Data*) * len);
    v->len = len;
    d->tag = TVEC;
    d->vv = v;
    return d;
}

static Data nil = {.tag = TNIL, .pv = NULL};

Data *mknil(void) {
    return &nil;
}

Data *fst(Data *duo) {
    return duo->pv->d[0];
}
Data *snd(Data *duo) {
    return duo->pv->d[1];
}
Data **pfst(Data *duo) {
    return &(duo->pv->d[0]);
}
Data **psnd(Data *duo) {
    return &(duo->pv->d[1]);
}

int isatom(Data * d) {
    return d->tag != TDUO;
}
int islist(Data * d) {
    while (isduo(d)) {
        d = snd(d);
    }
    return isnil(d);
}
int isnil(Data * d) {
    return d->tag == TNIL;
}
int isduo(Data * d) {
    return d->tag == TDUO;
}
int issymbol(Data * d) {
    return d->tag == TSYM;
}
int iskeyword(Data * d) {
    if (!issymbol(d)) return 0;
    return strcmp(d->sv, "quote") == 0 || strcmp(d->sv, "=") == 0 || strcmp(d->sv, "&&") == 0 || strcmp(d->sv, "||" ) == 0  || strcmp(d->sv, "if") == 0 || strcmp(d->sv, "cond") == 0 || strcmp(d->sv, "lambda") == 0;
}

int isbop(Data *d) {
    return d->tag == TBOP;
}

int isbool(Data *d) {
    return d->tag == TBOOL;
}

int prdata(Data *d) {
    if(isatom(d)) return pratom(d);
    else return prduo(d);
}
int pratom(Data *d) {
    switch (d->tag)
    {
    case TINT:
        printf("%d", d->iv);
        break;
    case TCHR:
        printf("%c", d->cv);
        break;
    case TSTR:
        printf("\"%s\"", d->sv);
        break;
    case TSYM:
        printf("%s", d->sv);
        break;
    case TNIL:
        printf("()");
        break;
    case TBOOL:
        if(d->bv) printf("#t");
        else printf("#f");    
        break;
    case TCLO:
        printf("#lambda");
        break;
    case TVEC:
        printf("[ ");
        for(int i = 0; i < d->vv->len; i++) {
            prdata(d->vv->elements[i]);
            printf(" ");
        }
        printf("]");
        break;
    }
    return 0;
}
int prduo(Data *d) {
    printf("(");
    prdata(fst(d));
    printf(" . ");
    prdata(snd(d));
    printf(")");
    return 0;
}


Data *mkbop(Bop fn) {
    Data *d = malloc(sizeof(Data));
    d->tag = TBOP;
    d->fv = fn;
    return d;
}