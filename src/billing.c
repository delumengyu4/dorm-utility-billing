#include "billing.h"
#include "common.h"
#include "lookup.h"
#include "price.h"
#include "settings.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long calc_water_cents(int tons, long price_cents)
{
    if (tons < 0 || price_cents < 0) {
        return -1;
    }
    return (long)((long long)tons * price_cents);
}

long calc_tier_cents(int kwh, const PriceConfig *p)
{
    long long total = 0;
    int remain;
    if (kwh < 0 || !price_validate(p)) {
        return -1;
    }
    remain = kwh;
    if (remain > 0) {
        int a = remain < p->tier_limit[0] ? remain : p->tier_limit[0];
        total += (long long)a * p->tier_price_cents[0];
        remain -= a;
    }
    if (remain > 0) {
        int span = p->tier_limit[1] - p->tier_limit[0];
        int a = remain < span ? remain : span;
        total += (long long)a * p->tier_price_cents[1];
        remain -= a;
    }
    if (remain > 0) {
        /* 第三档无上限 */
        total += (long long)remain * p->tier_price_cents[2];
    }
    return (long)total;
}

int split_by_weight(long total, const int weights[], int n, long out[])
{
    long long sum = 0, allocated = 0;
    int i, last = -1;
    if (total < 0 || n <= 0 || weights == NULL || out == NULL) {
        return ERR;
    }
    for (i = 0; i < n; i++) {
        if (weights[i] < 0) {
            return ERR;
        }
        sum += weights[i];
        if (weights[i] > 0) {
            last = i;
        }
    }
    if (sum <= 0 || last < 0) {
        return ERR;
    }
    for (i = 0; i < n; i++) {
        out[i] = 0;
    }
    for (i = 0; i < last; i++) {
        out[i] = (long)((long long)total * weights[i] / sum);
        allocated += out[i];
    }
    out[last] = total - allocated; /* 余数补最后一个有效份额，保证总额守恒 */
    return OK;
}

int delete_month_bills(int month)
{
    int i = 0, deleted = 0;
    if (!month_valid(month)) {
        printf("错误：账期 %d 非法。\n", month);
        return -1;
    }
    while (i < bill_count) {
        if (bills[i].month == month) {
            int j;
            for (j = i; j < bill_count - 1; j++) {
                bills[j] = bills[j + 1];
            }
            bill_count--;
            deleted++;
        } else {
            i++;
        }
    }
    return deleted;
}

int generate_month_bills(int month)
{
    int dim = days_of_month(month);
    int room_idx[MAX_ROOMS], room_n = 0;
    int member_idx[MAX_MEMBERS], member_weights[MAX_MEMBERS];
    long w_out[MAX_MEMBERS], e_out[MAX_MEMBERS];
    BillRecord *tmp = NULL;
    int i, k, ri, rd, gen = 0;

    if (dim < 0) {
        printf("错误：账期 %d 非法（格式 YYYYMM）。\n", month);
        return -1;
    }
    if (!price_validate(&price)) {
        printf("错误：单价与阶梯配置非法，请先修正。\n");
        return -1;
    }
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month == month) {
            printf("错误：%d%02d 账期已出账，请先删除旧账单再重算。\n", month / 100, month % 100);
            return -1;
        }
    }

    /* 收集本月有宿舍表读数的房间并校验 */
    for (i = 0; i < reading_count; i++) {
        if (readings[i].month != month || readings[i].is_public != 0) {
            continue;
        }
        ri = find_room_index(readings[i].room_no);
        if (ri < 0) {
            printf("错误：抄表引用不存在的房间 %s。\n", readings[i].room_no);
            return -1;
        }
        if (rooms[ri].floor != readings[i].floor) {
            printf("错误：房间 %s 楼层与抄表楼层不符。\n", readings[i].room_no);
            return -1;
        }
        if (count_room_members(readings[i].room_no) <= 0) {
            printf("错误：房间 %s 人数为 0，无法出账。\n", readings[i].room_no);
            return -1;
        }
        if (sum_room_person_days(readings[i].room_no, month) <= 0) {
            printf("错误：房间 %s 本月人天非法或为 0，无法出账。\n", readings[i].room_no);
            return -1;
        }
        room_idx[room_n++] = ri;
    }
    if (room_n == 0) {
        printf("错误：%d%02d 账期没有宿舍表读数，无法出账。\n", month / 100, month % 100);
        return -1;
    }

    /* 逐房间把本宿舍水费、电费按成员住宿天数分摊到个人（无楼层公摊） */
    tmp = (BillRecord *)malloc(sizeof(BillRecord) * MAX_BILLS);
    if (tmp == NULL) {
        printf("错误：内存不足，无法生成账单。\n");
        return -1;
    }
    for (i = 0; i < room_n; i++) {
        long w_total, e_total;
        int n = 0;
        ri = room_idx[i];
        rd = find_reading_index(month, 0, rooms[ri].floor, rooms[ri].room_no);
        w_total = calc_water_cents(readings[rd].water_curr - readings[rd].water_prev,
                                   price.water_price_cents);
        e_total = calc_tier_cents(readings[rd].elec_curr - readings[rd].elec_prev, &price);
        {
            int kwh_sum = 0;
            int use_kwh = (g_settings.default_split_mode == SPLIT_BY_KWH);
            for (k = 0; k < member_count; k++) {
                if (strcmp(members[k].room_no, rooms[ri].room_no) == 0) {
                    int d = stay_days(&members[k], dim);
                    if (d < 0) {
                        printf("错误：成员 %s 住宿日期非法。\n", members[k].student_id);
                        free(tmp);
                        return -1;
                    }
                    member_idx[n] = k;
                    member_weights[n] = d;
                    if (use_kwh) {
                        int u;
                        for (u = 0; u < elec_usage_count; u++) {
                            if (elec_usages[u].month == month &&
                                strcmp(elec_usages[u].room_no, rooms[ri].room_no) == 0 &&
                                strcmp(elec_usages[u].student_id, members[k].student_id) == 0) {
                                member_weights[n] = elec_usages[u].kwh;
                                kwh_sum += elec_usages[u].kwh;
                                break;
                            }
                        }
                    }
                    n++;
                }
            }
            /* 若该房该月尚无成员度数细分，自动回退按住宿天数分摊 */
            if (use_kwh && kwh_sum <= 0) {
                for (k = 0; k < n; k++) {
                    member_weights[k] = stay_days(&members[member_idx[k]], dim);
                }
            }
        }
        if (n == 0) {
            printf("错误：房间 %s 无有效成员。\n", rooms[ri].room_no);
            free(tmp);
            return -1;
        }
        if (split_by_weight(w_total, member_weights, n, w_out) != OK ||
            split_by_weight(e_total, member_weights, n, e_out) != OK) {
            printf("错误：房间 %s 个人分摊失败。\n", rooms[ri].room_no);
            free(tmp);
            return -1;
        }
        for (k = 0; k < n; k++) {
            BillRecord *b;
            if (gen >= MAX_BILLS - bill_count) {
                printf("错误：账单条数将超过上限 %d。\n", MAX_BILLS);
                free(tmp);
                return -1;
            }
            b = &tmp[gen++];
            b->month = month;
            strcpy(b->room_no, rooms[ri].room_no);
            strcpy(b->student_id, members[member_idx[k]].student_id);
            strcpy(b->name, members[member_idx[k]].name);
            b->days = stay_days(&members[member_idx[k]], dim);
            b->water_cents = w_out[k];
            b->elec_cents = e_out[k];
            b->public_cents = 0;
            b->total_cents = w_out[k] + e_out[k];
        }
    }
    for (i = 0; i < gen; i++) {
        bills[bill_count + i] = tmp[i];
    }
    bill_count += gen;
    free(tmp);
    return gen;
}
