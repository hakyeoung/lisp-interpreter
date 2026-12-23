#ifndef BOP_H
#define BOP_H
Data *bop_car(Data *as);
Data *bop_cdr(Data *as);
Data *bop_cons(Data *as);
Data *bop_add(Data *as);
Data *bop_sub(Data * as);
Data *bop_mul(Data *as);
Data *bop_div(Data *as);
Data *bop_lt(Data *as);
Data *bop_gt(Data *as);
Data *bop_equal(Data *as);
Data *bop_le(Data *as);
Data *bop_ge(Data *as);
Data *bop_not(Data * as);
Data *bop_nequal(Data *as);
Data *bop_vector(Data *as);
Data *bop_vref(Data *as);
Data *bop_vlen(Data *as);
#endif