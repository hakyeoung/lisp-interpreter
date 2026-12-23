#include "eval.h"
#include "env.h"
#include <string.h>
#include <stdio.h>


Data*eval(Data *exp, Data *env) {
    if (exp == NULL) return NULL;

    if(issymbol(exp)) {
        Data *res = envget(env, exp);
        
        if(res == NULL) printf("_UNDEFINED_\n");
        return res;
    }
    
    if (isatom(exp)) return exp;

    if (isduo(exp)) {
        Data* first = fst(exp);
        Data* second = snd(exp);

        if (iskeyword(first)) return evalkw(first, second, env);

        Data *fn = eval(first, env);
        Data *args = evalargs(second, env);

        return apply(fn, args);
    
    }

    

    return NULL;
}

Data* evalbool(Data *exp, Data *env) {
    Data *res = eval(exp, env);
    if (!res) return NULL;
    if (!isbool(res)) {
        fprintf(stderr, "Only boolean type is allowed.\n");
        return NULL;
    }
    return res;
}

Data* evalkw(Data *keyword, Data* args, Data* env) {
    if (strcmp(keyword->sv, "quote") == 0) return fst(args);
    if (strcmp(keyword->sv, "=") == 0) {
        Data* first = fst(args);
        Data* second = eval(fst(snd(args)), env);

        if (second == NULL) return NULL;
        envset(env, first, second);
        return NULL;
    }

    if(strcmp(keyword->sv, "&&") == 0) {
        Data* first = evalbool(fst(args),env);
        if(!first) return NULL;
        if (!first->bv) return mkbool(0);
        Data* second = evalbool(fst(snd(args)), env);
        if(!second) return NULL;
        return second;
    }

    if(strcmp(keyword->sv, "||") == 0) {
        Data* first = evalbool(fst(args), env);
        if(!first) return NULL;
        if (first->bv) return mkbool(1);
        Data* second = evalbool(fst(snd(args)), env);
        if(!second) return NULL;
        return second;
    }

    if(strcmp(keyword->sv, "if") == 0) {
        Data* condition = evalbool(fst(args), env);
        if(!condition) return NULL;
        if(condition->bv) return eval(fst(snd(args)), env);
        return eval(fst(snd(snd(args))), env); 
    }

    if(strcmp(keyword->sv, "cond") == 0) {
        Data* candidates = args;
        while(!isnil(candidates)) {
            Data* candidate = fst(candidates);
            Data* first = fst(candidate);
            Data* second = fst(snd(candidate));
            if(issymbol(first) && strcmp(first->sv, "else") == 0) return eval(second, env);
            Data* condition = evalbool(first, env);
            if(!condition) return NULL;
            if(condition->bv) return eval(second, env);
            candidates = snd(candidates);
        }
        
    }

    if(strcmp(keyword->sv, "lambda") == 0) {
        return mkclo(fst(args), fst(snd(args)),env);
    }
    return NULL;
}

Data* evalargs(Data *args, Data *env) {
    if (args == NULL) return NULL;
    if (isnil(args)) return args;

    Data *first = eval(fst(args), env);
    Data *second = evalargs(snd(args), env);

    if (first == NULL || second == NULL) return NULL;

    return mkduo(first, second);
}

Data *apply(Data *fn, Data *args) {
    if (fn == NULL || args == NULL) return NULL;
    if (fn->tag == TBOP) return fn->fv(args);
    if (fn->tag == TCLO) {
        Data *params = fst(fn);
        Data *body = fst(snd(fn));
        Data *newenv = mkenv(snd(snd(fn)));

        while (!isnil(params) && !isnil(args)) {
            envset(newenv, fst(params) , fst(args));
            params = snd(params);
            args = snd(args);
        }

        if (!isnil(params) || !isnil(args)) {
            fprintf(stderr, "Wrong number of arguments.\n");
            return NULL;
        }
        return eval(body, newenv);
    }
    return NULL;
}