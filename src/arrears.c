#include "arrears.h"
#include "common.h"
#include "payment.h"
#include "storage.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#define PATH_WARNINGS "data/warnings.txt"
#define PATH_POWER    "data/power.txt"
#define MAX_ARREARS_MONTHS 64

static int is_leap(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

static int mdays(int y, int m)
{
    static const int dm[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) return 0;
    return dm[m] + ((m == 2 && is_leap(y)) ? 1 : 0);
}

int arrears_date_to_days(int yyyymmdd)
{
    int y = yyyymmdd / 10000;
    int m = (yyyymmdd / 100) % 100;
    int d = yyyymmdd % 100;
    int total = 0, i;
    if (y < 1900 || y > 9999 || d < 1 || d > mdays(y, m)) return -1;
    for (i = 1900; i < y; i++) total += is_leap(i) ? 366 : 365;
    for (i = 1; i < m; i++) total += mdays(y, i);
    return total + d;
}

int arrears_today(int today)
{
    time_t now;
    struct tm *lt;
    if (arrears_date_to_days(today) >= 0) return today;
    now = time(NULL);
    lt = localtime(&now);
    if (lt == NULL) return 20261226;
    return (lt->tm_year + 1900) * 10000 + (lt->tm_mon + 1) * 100 + lt->tm_mday;
}

int arrears_due_day(int month)
{
    int y = month / 100;
    int m = month % 100;
    if (y < 1900 || y > 9999 || m < 1 || m > 12) return 0;
    m++;
    if (m > 12) { m = 1; y++; }
    return y * 10000 + m * 100 + ARREARS_DUE_DAY;
}

int arrears_overdue_days(int month, int today)
{
    int due = arrears_due_day(month);
    int d1 = arrears_date_to_days(due);
    int d2 = arrears_date_to_days(today);
    if (d1 < 0 || d2 < 0) return 0;
    return d2 - d1;
}

int arrears_warn_level(int overdue_days)
{
    if (overdue_days <= 0) return 0;
    if (overdue_days <= 7) return 1;
    if (overdue_days <= 15) return 2;
    return 3;
}

int arrears_warn_count(const char *room_no)
{
    int i, n = 0;
    if (room_no == NULL) return 0;
    for (i = 0; i < warning_count; i++) {
        if (strcmp(warnings[i].room_no, room_no) == 0) n++;
    }
    return n;
}

int arrears_power_off(const char *room_no)
{
    int i;
    if (room_no == NULL) return 0;
    for (i = 0; i < power_state_count; i++) {
        if (strcmp(power_states[i].room_no, room_no) == 0) {
            return power_states[i].power_off;
        }
    }
    return 0;
}

const PowerState *arrears_power_state(const char *room_no)
{
    int i;
    if (room_no == NULL) return NULL;
    for (i = 0; i < power_state_count; i++) {
        if (strcmp(power_states[i].room_no, room_no) == 0) {
            return &power_states[i];
        }
    }
    return NULL;
}

int arrears_latest_overdue(const char *room_no, int today, int *out_month, int *out_days)
{
    int i, j, n = 0, oldest = 0, days = 0;
    int months[MAX_ARREARS_MONTHS];
    if (room_no == NULL || room_no[0] == '\0') return 0;
    today = arrears_today(today);

    for (i = 0; i < bill_count && n < MAX_ARREARS_MONTHS; i++) {
        if (strcmp(bills[i].room_no, room_no) != 0) continue;
        j = 0;
        while (j < n && months[j] != bills[i].month) j++;
        if (j >= n) months[n++] = bills[i].month;
    }
    for (i = 0; i < n; i++) {
        int d;
        if (payment_due_room_month(room_no, months[i]) <= 0) continue;
        d = arrears_overdue_days(months[i], today);
        if (d > 0 && (oldest == 0 || months[i] < oldest)) {
            oldest = months[i];
            days = d;
        }
    }
    if (out_month != NULL) *out_month = oldest;
    if (out_days != NULL) *out_days = days;
    return days;
}

static void stamp_time(char *out, int size, int today)
{
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    int d = arrears_today(today);
    if (lt != NULL) {
        strftime(out, (size_t)size, "%Y-%m-%d %H:%M:%S", lt);
    } else {
        snprintf(out, (size_t)size, "%04d-%02d-%02d 00:00:00",
                 d / 10000, (d / 100) % 100, d % 100);
    }
}

static int set_power_state(const char *room_no, int off, const char *reason, int today)
{
    int i;
    PowerState *ps = NULL;
    for (i = 0; i < power_state_count; i++) {
        if (strcmp(power_states[i].room_no, room_no) == 0) {
            ps = &power_states[i];
            break;
        }
    }
    if (ps == NULL) {
        if (power_state_count >= MAX_ROOMS) {
            printf("错误：供电状态记录已满。\n");
            return ERR;
        }
        ps = &power_states[power_state_count++];
        memset(ps, 0, sizeof(*ps));
        snprintf(ps->room_no, sizeof(ps->room_no), "%s", room_no);
    }
    if (ps->power_off == off) return OK;   /* 状态无变化，不重复写回 */
    ps->power_off = off;
    stamp_time(ps->change_time, sizeof(ps->change_time), today);
    snprintf(ps->reason, sizeof(ps->reason), "%s", reason != NULL ? reason : "");
    if (save_power_states(PATH_POWER) != OK) {
        printf("错误：供电状态写回失败。\n");
        return ERR;
    }
    return OK;
}

int arrears_set_power(const char *room_no, int off, const char *reason, int today)
{
    if (room_no == NULL || room_no[0] == '\0') return ERR;
    return set_power_state(room_no, off ? 1 : 0, reason, today);
}

static int add_warning(const char *room_no, int month, int level, int days,
                       const char *msg, int today)
{
    WarningRecord w;
    if (warning_count >= MAX_WARNINGS) {
        printf("错误：警告记录已满。\n");
        return ERR;
    }
    memset(&w, 0, sizeof(w));
    stamp_time(w.time_str, sizeof(w.time_str), today);
    snprintf(w.room_no, sizeof(w.room_no), "%s", room_no);
    w.month = month;
    w.level = level;
    w.overdue_days = days;
    snprintf(w.message, sizeof(w.message), "%s", msg);
    warnings[warning_count++] = w;
    return OK;
}

static int drop_room_warnings(const char *room_no)
{
    int i, k = 0;
    for (i = 0; i < warning_count; i++) {
        if (strcmp(warnings[i].room_no, room_no) == 0) continue;
        warnings[k++] = warnings[i];
    }
    if (k == warning_count) return OK;
    warning_count = k;
    return save_warnings(PATH_WARNINGS);
}

int arrears_check_room(const char *room_no, int today, int *out_new_warn, int *out_power_change)
{
    int oldest = 0, days = 0, level, k, new_warn = 0, power_change = 0;
    if (out_new_warn != NULL) *out_new_warn = 0;
    if (out_power_change != NULL) *out_power_change = 0;
    if (room_no == NULL || room_no[0] == '\0') return ERR;
    today = arrears_today(today);

    /* 全部账期已结清：清除本周期警告并自动复电 */
    if (payment_due_room(room_no) <= 0) {
        if (drop_room_warnings(room_no) != OK) return ERR;
        if (arrears_power_off(room_no)) {
            if (set_power_state(room_no, 0,
                                "欠费已全部结清，自动恢复供电", today) != OK) return ERR;
            power_change = 1;
        }
        if (out_power_change != NULL) *out_power_change = power_change;
        return OK;
    }

    days = arrears_latest_overdue(room_no, today, &oldest, NULL);
    if (days > 0) {
        level = arrears_warn_level(days);
        for (k = 1; k <= level; k++) {
            int exists = 0, i;
            char msg[96];
            for (i = 0; i < warning_count; i++) {
                if (strcmp(warnings[i].room_no, room_no) == 0 && warnings[i].level == k) {
                    exists = 1;
                    break;
                }
            }
            if (exists) continue;
            if (k == 1) {
                snprintf(msg, sizeof(msg), "温馨提醒：账期 %d%02d 已逾期，请及时缴纳水电费",
                         oldest / 100, oldest % 100);
            } else if (k == 2) {
                snprintf(msg, sizeof(msg), "催缴警告：逾期 %d 天，请尽快结清，否则将执行断电",
                         days);
            } else {
                snprintf(msg, sizeof(msg), "最后警告：逾期 %d 天，已达断电临界，请立即结清欠费",
                         days);
            }
            if (add_warning(room_no, oldest, k, days, msg, today) != OK) return ERR;
            new_warn++;
        }
        if (new_warn > 0 && save_warnings(PATH_WARNINGS) != OK) return ERR;

        if (arrears_warn_count(room_no) >= ARREARS_WARN_CUTOFF && !arrears_power_off(room_no)) {
            if (set_power_state(room_no, 1,
                                "逾期欠费经 3 次警告仍未结清，执行断电", today) != OK) return ERR;
            power_change = 1;
        }
    }

    if (out_new_warn != NULL) *out_new_warn = new_warn;
    if (out_power_change != NULL) *out_power_change = power_change;
    return OK;
}

int arrears_check_all(int today, int *out_new_warn, int *out_power_change)
{
    int i, j, n = 0;
    char rooms_checked[MAX_ROOMS][16];
    int total_warn = 0, total_power = 0;
    for (i = 0; i < bill_count && n < MAX_ROOMS; i++) {
        int exists = 0, w = 0, p = 0;
        for (j = 0; j < n; j++) {
            if (strcmp(rooms_checked[j], bills[i].room_no) == 0) {
                exists = 1;
                break;
            }
        }
        if (exists) continue;
        snprintf(rooms_checked[n], sizeof(rooms_checked[n]), "%s", bills[i].room_no);
        n++;
        if (arrears_check_room(bills[i].room_no, today, &w, &p) != OK) {
            return ERR;
        }
        total_warn += w;
        total_power += p;
    }
    if (out_new_warn != NULL) *out_new_warn = total_warn;
    if (out_power_change != NULL) *out_power_change = total_power;
    return OK;
}
