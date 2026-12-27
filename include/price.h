#ifndef PRICE_H
#define PRICE_H

#include "defs.h"

void price_menu(void);
int  price_set_water(long price_cents);
     /* 返回 OK；price_cents<0 返回 ERR */
int  price_set_tier(int idx, int upper, long price_cents);
     /* idx=0..2 档位序号，upper=该档上限度数；返回 OK；idx/upper/单价非法返回 ERR */
int  price_validate(const PriceConfig *p);
     /* 返回 1=档位上限递增且单价非负，0=非法 */
void price_show(void);

#endif
