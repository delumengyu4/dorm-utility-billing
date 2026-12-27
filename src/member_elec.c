#include "member_elec.h"
#include "common.h"
#include "billing.h"
#include "payment.h"
#include "storage.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#define PATH_ELEC_USAGE    "data/elec_usage.txt"
#define PATH_ELEC_PAYMENTS "data/elec_payments.txt"

static int room_no_valid(const char *room_no)
{
    int i;
    if (room_no == NULL || strlen(room_no) != 4) return 0;
    for (i = 0; i < 4; i++) {
        if (room_no[i] < '0' || room_no[i] > '9') return 0;
    }
    return 1;
}

static int find_usage(int month, const char *room_no, const char *student_id)
{
    int i;
    for (i = 0; i < elec_usage_count; i++) {
        if (elec_usages[i].month == month &&
            strcmp(elec_usages[i].room_no, room_no) == 0 &&
            strcmp(elec_usages[i].student_id, student_id) == 0) {
            return i;
        }
    }
    return -1;
}

static int usage_exists(int month, const char *room_no)
{
    int i;
    for (i = 0; i < elec_usage_count; i++) {
        if (elec_usages[i].month == month &&
            strcmp(elec_usages[i].room_no, room_no) == 0) {
            return 1;
        }
    }
    return 0;
}

/* 取出该房该月账单成员（账单顺序），并附带已登记的用电度数 */
static int collect_members(int month, const char *room_no, ElecUsage out[], int max_n)
{
    int i, n = 0;
    if (!month_valid(month) || !room_no_valid(room_no) || out == NULL || max_n <= 0) return ERR;
    for (i = 0; i < bill_count; i++) {
        int k;
        if (bills[i].month != month || strcmp(bills[i].room_no, room_no) != 0) continue;
        if (n >= max_n) return ERR;
        memset(&out[n], 0, sizeof(out[n]));
        out[n].month = month;
        strcpy(out[n].room_no, room_no);
        strcpy(out[n].student_id, bills[i].student_id);
        strcpy(out[n].name, bills[i].name);
        k = find_usage(month, room_no, bills[i].student_id);
        out[n].kwh = (k >= 0) ? elec_usages[k].kwh : 0;
        n++;
    }
    return n;
}

static int find_bill(int month, const char *room_no, const char *student_id);

int elec_room_kwh(int month, const char *room_no)
{
    int i;
    if (!month_valid(month) || !room_no_valid(room_no)) return 0;
    for (i = 0; i < reading_count; i++) {
        if (readings[i].month == month && readings[i].is_public == 0 &&
            strcmp(readings[i].room_no, room_no) == 0) {
            int kwh = readings[i].elec_curr - readings[i].elec_prev;
            return kwh > 0 ? kwh : 0;
        }
    }
    return 0;
}

long elec_room_fee(int month, const char *room_no)
{
    long sum = 0;
    int i;
    if (!month_valid(month) || !room_no_valid(room_no)) return 0;
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month == month && strcmp(bills[i].room_no, room_no) == 0) {
            sum += bills[i].elec_cents;
        }
    }
    return sum;
}

int elec_room_members(int month, const char *room_no, ElecUsage out[], int max_n)
{
    return collect_members(month, room_no, out, max_n);
}

/* 用新的度数表替换该房该月数据，并立即持久化 */
static int replace_usages(int month, const char *room_no,
                          const ElecUsage list[], int n)
{
    ElecUsage keep[MAX_ELEC_USAGE];
    int keep_n = 0, i;

    for (i = 0; i < elec_usage_count; i++) {
        if (elec_usages[i].month == month &&
            strcmp(elec_usages[i].room_no, room_no) == 0) continue;
        if (keep_n >= MAX_ELEC_USAGE) {
            printf("错误：成员用电细分记录已满。\n");
            return ERR;
        }
        keep[keep_n++] = elec_usages[i];
    }
    if (keep_n + n > MAX_ELEC_USAGE) {
        printf("错误：成员用电细分记录已满。\n");
        return ERR;
    }
    for (i = 0; i < keep_n; i++) elec_usages[i] = keep[i];
    for (i = 0; i < n; i++) elec_usages[keep_n + i] = list[i];
    elec_usage_count = keep_n + n;
    if (save_elec_usages(PATH_ELEC_USAGE) != OK) {
        printf("错误：成员用电细分写回失败。\n");
        return ERR;
    }
    return OK;
}

int elec_usage_auto_init(int month, const char *room_no)
{
    ElecUsage list[MAX_ELEC_MEMBERS];
    int weights[MAX_ELEC_MEMBERS], n, i, k, kwh;
    long alloc[MAX_ELEC_MEMBERS];

    kwh = elec_room_kwh(month, room_no);
    n = collect_members(month, room_no, list, MAX_ELEC_MEMBERS);
    if (n <= 0 || kwh <= 0) {
        printf("错误：该宿舍该账期没有可分配的用电量或账单成员。\n");
        return ERR;
    }
    for (i = 0; i < n; i++) {
        for (k = 0; k < bill_count; k++) {
            if (bills[k].month == month && strcmp(bills[k].room_no, room_no) == 0 &&
                strcmp(bills[k].student_id, list[i].student_id) == 0) {
                weights[i] = bills[k].days;
                break;
            }
        }
    }
    if (split_by_weight(kwh, weights, n, alloc) != OK) return ERR;
    for (i = 0; i < n; i++) list[i].kwh = (int)alloc[i];
    return replace_usages(month, room_no, list, n);
}

int elec_usage_set(int month, const char *room_no, const char *student_id, int kwh)
{
    ElecUsage list[MAX_ELEC_MEMBERS];
    int weights[MAX_ELEC_MEMBERS], total_kwh, n, i, k, target = -1, other = 0;
    long alloc[MAX_ELEC_MEMBERS];

    total_kwh = elec_room_kwh(month, room_no);
    n = collect_members(month, room_no, list, MAX_ELEC_MEMBERS);
    if (n <= 0 || total_kwh <= 0 || student_id == NULL || kwh < 0 || kwh > total_kwh) {
        printf("错误：用电度数或成员参数非法。\n");
        return ERR;
    }
    for (i = 0; i < n; i++) {
        if (strcmp(list[i].student_id, student_id) == 0) target = i;
    }
    if (target < 0) {
        printf("错误：该账期账单中没有此成员。\n");
        return ERR;
    }
    /* 未细分过时先按天数初始化，保证其余成员有合理的初始权重 */
    if (!usage_exists(month, room_no)) {
        int days[MAX_ELEC_MEMBERS];
        long tmp[MAX_ELEC_MEMBERS];
        for (i = 0; i < n; i++) {
            days[i] = 1;
            for (k = 0; k < bill_count; k++) {
                if (bills[k].month == month && strcmp(bills[k].room_no, room_no) == 0 &&
                    strcmp(bills[k].student_id, list[i].student_id) == 0) {
                    days[i] = bills[k].days;
                    break;
                }
            }
        }
        if (split_by_weight(total_kwh, days, n, tmp) != OK) return ERR;
        for (i = 0; i < n; i++) list[i].kwh = (int)tmp[i];
    }

    list[target].kwh = kwh;
    if (n == 1) {
        list[target].kwh = total_kwh;
        return replace_usages(month, room_no, list, n);
    }
    for (i = 0; i < n; i++) {
        if (i == target) continue;
        weights[other] = list[i].kwh > 0 ? list[i].kwh : 1;
        alloc[other] = 0;
        other++;
    }
    if (split_by_weight(total_kwh - kwh, weights, other, alloc) != OK) return ERR;
    other = 0;
    for (i = 0; i < n; i++) {
        if (i == target) continue;
        list[i].kwh = (int)alloc[other++];
    }
    return replace_usages(month, room_no, list, n);
}

int elec_share_calc(int month, const char *room_no, long out_cents[])
{
    ElecUsage list[MAX_ELEC_MEMBERS];
    int weights[MAX_ELEC_MEMBERS], n, i, k, sum = 0;
    long fee;

    n = collect_members(month, room_no, list, MAX_ELEC_MEMBERS);
    if (n <= 0) return 0;
    if (out_cents == NULL) return ERR;

    if (!usage_exists(month, room_no)) {
        int bi;
        for (i = 0; i < n; i++) {
            bi = find_bill(month, room_no, list[i].student_id);
            out_cents[i] = (bi >= 0) ? bills[bi].elec_cents : 0;
        }
        return n;
    }
    for (i = 0; i < n; i++) {
        weights[i] = list[i].kwh;
        sum += weights[i];
    }
    fee = elec_room_fee(month, room_no);
    if (sum <= 0) {
        for (i = 0; i < n; i++) {
            for (k = 0; k < bill_count; k++) {
                if (bills[k].month == month && strcmp(bills[k].room_no, room_no) == 0 &&
                    strcmp(bills[k].student_id, list[i].student_id) == 0) {
                    weights[i] = bills[k].days;
                    sum += weights[i];
                    break;
                }
            }
        }
    }
    if (sum <= 0) return ERR;
    return (split_by_weight(fee, weights, n, out_cents) == OK) ? n : ERR;
}

static int find_bill(int month, const char *room_no, const char *student_id)
{
    int i;
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month == month && strcmp(bills[i].room_no, room_no) == 0 &&
            strcmp(bills[i].student_id, student_id) == 0) {
            return i;
        }
    }
    return -1;
}

long elec_share_of(int month, const char *room_no, const char *student_id)
{
    long shares[MAX_ELEC_MEMBERS];
    ElecUsage list[MAX_ELEC_MEMBERS];
    int n, i;
    if (student_id == NULL) return 0;
    n = elec_share_calc(month, room_no, shares);
    if (n <= 0 || n > MAX_ELEC_MEMBERS) return 0;
    if (collect_members(month, room_no, list, MAX_ELEC_MEMBERS) != n) return 0;
    for (i = 0; i < n; i++) {
        if (strcmp(list[i].student_id, student_id) == 0) return shares[i];
    }
    return 0;
}

long elec_paid_of(int month, const char *room_no, const char *student_id)
{
    long sum = 0;
    int i;
    if (!month_valid(month) || !room_no_valid(room_no) || student_id == NULL) return 0;
    for (i = 0; i < elec_payment_count; i++) {
        if (elec_payments[i].month == month &&
            strcmp(elec_payments[i].room_no, room_no) == 0 &&
            strcmp(elec_payments[i].student_id, student_id) == 0) {
            sum += elec_payments[i].cents;
        }
    }
    return sum;
}

long elec_due_of(int month, const char *room_no, const char *student_id)
{
    long due = elec_share_of(month, room_no, student_id)
               - elec_paid_of(month, room_no, student_id);
    long room_due = payment_due_room_month(room_no, month);
    if (due > room_due) due = room_due;
    return due > 0 ? due : 0;
}

int elec_payment_add(int month, const char *room_no, const char *student_id,
                     long cents, const char *payer)
{
    ElecPayment p;
    char tag_payer[40];
    int bi;
    long due, room_due;
    time_t now;
    struct tm *lt;

    bi = find_bill(month, room_no, student_id);
    if (bi < 0 || cents <= 0 || payer == NULL || payer[0] == '\0') {
        printf("错误：成员电费缴费参数非法。\n");
        return ERR;
    }
    if (elec_payment_count >= MAX_ELEC_PAYMENTS) {
        printf("错误：成员电费缴费流水已满。\n");
        return ERR;
    }
    due = elec_share_of(month, room_no, student_id)
          - elec_paid_of(month, room_no, student_id);
    room_due = payment_due_room_month(room_no, month);
    if (due <= 0 || room_due <= 0 || cents > due || cents > room_due) {
        printf("错误：缴费金额超出该成员电费待缴或房间待结余额。\n");
        return ERR;
    }

    memset(&p, 0, sizeof(p));
    p.month = month;
    strcpy(p.room_no, room_no);
    strcpy(p.student_id, student_id);
    strcpy(p.name, bills[bi].name);
    p.cents = cents;
    now = time(NULL);
    lt = localtime(&now);
    if (lt != NULL) {
        strftime(p.time_str, sizeof(p.time_str), "%Y-%m-%d %H:%M:%S", lt);
    } else {
        strcpy(p.time_str, "2026-01-01 00:00:00");
    }
    snprintf(p.payer, sizeof(p.payer), "%s", payer);

    elec_payments[elec_payment_count++] = p;
    /* 同步计入房间缴费流水，确保房间余额与 R7 逾期断电口径一致 */
    snprintf(tag_payer, sizeof(tag_payer), "%s(电费)", bills[bi].name);
    if (payment_add(month, room_no, cents, tag_payer) != OK) {
        elec_payment_count--;
        return ERR;
    }
    if (save_elec_payments(PATH_ELEC_PAYMENTS) != OK) {
        elec_payment_count--;
        if (payment_count > 0) payment_count--;
        save_payments("data/payments.txt");
        printf("错误：成员电费缴费写回失败，已撤销本次操作。\n");
        return ERR;
    }
    return OK;
}
