#ifndef BILLING_H
#define BILLING_H

#include "defs.h"

long calc_water_cents(int tons, long price_cents);
     /* 返回水费（分）；tons<0 或 price_cents<0 返回 -1 */
long calc_tier_cents(int kwh, const PriceConfig *p);
     /* 按阶梯分段累计，返回电费（分）；kwh<0 或配置非法返回 -1 */
int  split_by_weight(long total, const int weights[], int n, long out[]);
     /* total 按 weights[0..n-1] 分摊，结果写入 out[0..n-1]（余数补最后一份）
        返回 OK；total<0、n<=0、weights 全 0 或 out==NULL 返回 ERR */
int  generate_month_bills(int month);
     /* 校验->公摊->房间->个人->写入 bills[]；返回生成的账单条数 >=0，失败返回 -1 */
int  delete_month_bills(int month);
     /* 删除指定月份全部账单；返回删除条数 >=0，失败返回 -1 */

#endif
