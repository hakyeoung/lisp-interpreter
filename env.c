#include <string.h>
#include "env.h"

Data *mkenv(Data *up) {
    return mkduo(up, mknil());
}

Data *envget(Data *env, Data *name) {
    if (isnil(env)) return NULL;

    Data *list = snd(env);

    while (!isnil(list)) {
        Data *d = fst(list);

        if (strcmp(fst(d)->sv, name->sv) == 0) return snd(d);
        list = snd(list);
    }

    return envget(fst(env), name);
}

Data *envset(Data *env, Data *name, Data *value) {
    Data *d = mkduo(name, value);
    
    *psnd(env) = mkduo(d, snd(env));
    return env;
}