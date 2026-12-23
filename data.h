#ifndef DATA_H
#define DATA_H
typedef enum { TINT, TCHR, TSTR, TSYM, TNIL, TDUO, TBOP, TBOOL, TCLO, TVEC } Tag;
typedef int Int;
typedef char Chr;
typedef char *Str;
typedef int Bool;
typedef struct _Data * (*Bop) (struct _Data * as);
typedef struct _Pair *Duo;
typedef struct _Vector *Vec;
typedef struct _Data {
    Tag tag;
    union {
        Int iv;
        Chr cv;
        Duo pv;
        Str sv;
        Bop fv;
        Bool bv;
        Vec vv;
    };
} Data;

typedef struct _Pair {
    Data *d[2];
} Pair;

typedef struct _Vector {
    int len;
    Data **elements;
} Vector;

Data *mkint(Int n);
Data *mkchr(Chr c);
Data *mkstr(Str s);
Data *mksym(Str s);
Data *mknil();
Data *mkduo(Data *a, Data *b);
Data *mkbop(Bop fn);
Data *mkbool(Bool b);
Data *mkclo(Data *params, Data *body, Data *env);
Data *mkvec(Int len);

Data *fst(Data *duo);
Data *snd(Data *duo);
Data **pfst(Data *duo);
Data **psnd(Data *duo);

int isatom(Data *);
int islist(Data *);
int isnil(Data *);
int isduo(Data *);
int issymbol(Data *);
int iskeyword(Data *);
int isbool(Data *);

int prast(Data *root);
int prdata(Data *d);
int pratom(Data *d);
int prduo(Data *d);
#endif