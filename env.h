#ifndef ENV_H
#define ENV_H
#include "data.h"
Data *mkenv(Data *up);
Data *envget (Data *env, Data *name);
Data *envset (Data *env, Data *name, Data *value);
#endif