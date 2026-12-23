#ifndef EVAL_H
#define EVAL_H
#include "data.h"
Data *eval(Data *exp, Data *env);
Data *evalbool(Data *exp, Data *env);
Data *evalkw(Data *keyword, Data *args, Data *env);
Data* evalargs(Data *args, Data *env);
Data* apply(Data *fn, Data *args);
#endif