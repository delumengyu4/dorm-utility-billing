#include "payment.h"
#include "common.h"
#include "storage.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#define PATH_PAYMENTS "data/payments.txt"

static int room_no_valid(const char *room_no)
{
    int i;
    if (room_no == NULL || strlen(room_no) != 4) return 0;
    for (i = 0; i < 4; i++) {
        if (room_no[i] < '0' || room_no[i] > '9') return 0;
    }
    return 1;
}

long payment_billed_room_month(const char *room_no, int month)
{
    long sum = 0;
    int i;
    if (!room_no_valid(room_no) || !month_valid(month)) return 0;
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month == month && strcmp(bills[i].room_no, room_no) == 0) {
            sum += bills[i].total_cents;
        }
    }
    return sum;
}

long payment_paid_room_month(const char *room_no, int month)
{
    long sum = 0;
    int i;
    if (!room_no_valid(room_no) || !month_valid(month)) return 0;
    for (i = 0; i < payment_count; i++) {
        if (payments[i].month == month && strcmp(payments[i].room_no, room_no) == 0) {
            sum += payments[i].cents;
        }
    }
    return sum;
}

long payment_paid_room(const char *room_no)
{
    long sum = 0;
    int i;
    if (!room_no_valid(room_no)) return 0;
    for (i = 0; i < payment_count; i++) {
        if (strcmp(payments[i].room_no, room_no) == 0) {
            sum += payments[i].cents;
        }
    }
    return sum;
}

long payment_due_room_month(const char *room_no, int month)
{
    long due = payment_billed_room_month(room_no, month) -
               payment_paid_room_month(room_no, month);
    return due > 0 ? due : 0;
}

long payment_due_room(const char *room_no)
{
    long billed = 0;
    int i;
    if (!room_no_valid(room_no)) return 0;
    for (i = 0; i < bill_count; i++) {
        if (strcmp(bills[i].room_no, room_no) == 0) {
            billed += bills[i].total_cents;
        }
    }
    billed -= payment_paid_room(room_no);
    return billed > 0 ? billed : 0;
}

int payment_add(int month, const char *room_no, long cents, const char *payer)
{
    PaymentRecord p;
    long billed, paid;
    time_t now;
    struct tm *lt;

    if (!month_valid(month) || !room_no_valid(room_no) || cents <= 0 ||
        payer == NULL || payer[0] == '\0') {
        printf("错误：缴费参数非法。\n");
        return ERR;
    }
    if (payment_count >= MAX_PAYMENTS) {
        printf("错误：缴费记录已满。\n");
        return ERR;
    }
    billed = payment_billed_room_month(room_no, month);
    if (billed <= 0) {
        printf("错误：%s 账期 %d%02d 没有应缴账单，无法缴费。\n", room_no, month / 100, month % 100);
        return ERR;
    }
    paid = payment_paid_room_month(room_no, month);
    if (paid + cents > billed) {
        printf("错误：缴费金额超出应缴余额（应缴 %.2f 元，已缴 %.2f 元）。\n",
               billed / 100.0, paid / 100.0);
        return ERR;
    }

    memset(&p, 0, sizeof(p));
    p.month = month;
    strcpy(p.room_no, room_no);
    p.cents = cents;
    snprintf(p.payer, sizeof(p.payer), "%s", payer);
    now = time(NULL);
    lt = localtime(&now);
    if (lt != NULL) {
        strftime(p.time_str, sizeof(p.time_str), "%Y-%m-%d %H:%M:%S", lt);
    } else {
        strcpy(p.time_str, "2026-01-01 00:00:00");
    }

    payments[payment_count++] = p;
    if (save_payments(PATH_PAYMENTS) != OK) {
        payment_count--;
        printf("错误：缴费记录写回失败，已撤销本次操作。\n");
        return ERR;
    }
    return OK;
}
