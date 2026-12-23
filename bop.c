#include "data.h"
#include <stdio.h>




static int countargs(Data *as) {
    int cnt = 0;
    while (!isnil(as)) {
        cnt++;
        as = snd(as);
    }
    return cnt;
}

/* 인자 개수가 n개인지 검사한다. 맞으면 1, 아니면 오류 메시지를 출력하고 0 */
static int checkargc(Data *as, int n) {
    if (countargs(as) != n) {
        fprintf(stderr, "Wrong number of arguments.\n");
        return 0;
    }
    return 1;
}


/* d의 타입이 t인지 검사한다. 맞으면 1, 아니면 오류 메시지를 출력하고 0 */
static int checktype(Data *d, Tag t) {
    if (d->tag == t) return 1;

    switch (t) {
    case TINT:  fprintf(stderr, "Only integer type is allowed.\n"); break;
    case TBOOL: fprintf(stderr, "Only boolean type is allowed.\n"); break;
    case TVEC:  fprintf(stderr, "Only vector type is allowed.\n");  break;
    case TDUO:  fprintf(stderr, "Only pair type is allowed.\n");    break;
    default:    fprintf(stderr, "Type mismatch.\n");                break;
    }
    return 0;
}



/* 리스트 연산 */
Data *bop_car(Data *as) {
    if (!checkargc(as, 1)) return NULL;

    Data *p = fst(as);
    if (!checktype(p, TDUO)) return NULL;

    return fst(p);
}

Data *bop_cdr(Data *as) {
    if (!checkargc(as, 1)) return NULL;

    Data *p = fst(as);
    if (!checktype(p, TDUO)) return NULL;

    return snd(p);
}

Data *bop_cons(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    return mkduo(fst(as), fst(snd(as)));
}

/* 산술 연산: 정수 2개 */
Data *bop_add(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    return mkint(a->iv + b->iv);
}

Data *bop_sub(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    return mkint(a->iv - b->iv);
}

Data *bop_mul(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    return mkint(a->iv * b->iv);
}

Data *bop_div(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    if (b->iv == 0) {
        fprintf(stderr, "Zero division Error\n");
        return NULL;
    }

    return mkint(a->iv / b->iv);
}

/* 비교 연산: 정수 2개, 결과는 boolean */
Data *bop_lt(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    return mkbool(a->iv < b->iv);
}

Data *bop_gt(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    return mkbool(a->iv > b->iv);
}

Data *bop_le(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    return mkbool(a->iv <= b->iv);
}

Data *bop_ge(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    return mkbool(a->iv >= b->iv);
}

Data *bop_equal(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    return mkbool(a->iv == b->iv);
}

Data *bop_nequal(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!checktype(a, TINT) || !checktype(b, TINT)) return NULL;

    return mkbool(a->iv != b->iv);
}

/* 논리 연산: boolean 1개 */
Data *bop_not(Data *as) {
    if (!checkargc(as, 1)) return NULL;

    Data *a = fst(as);
    if (!checktype(a, TBOOL)) return NULL;

    return mkbool(!a->bv);
}

/* 벡터 연산 */
Data *bop_vector(Data *as) {
    int len = countargs(as);
    Data* d = mkvec(len);
    for(int i = 0; i < len; i++) {
        d->vv->elements[i] = fst(as);
        as = snd(as);
    }
    return d;
}

Data *bop_vref(Data *as) {
    if (!checkargc(as, 2)) return NULL;

    Data *v = fst(as);
    Data *i = fst(snd(as));
    if (!checktype(v, TVEC) || !checktype(i, TINT)) return NULL;

    if (i->iv < 0 || i->iv >= v->vv->len) {
        fprintf(stderr, "Index out of range.\n");
        return NULL;
    }

    return v->vv->elements[i->iv];
}

Data *bop_vlen(Data *as) {
    if (!checkargc(as, 1)) return NULL;

    Data *v = fst(as);
    if (!checktype(v, TVEC)) return NULL;

    return mkint(v->vv->len);
}
