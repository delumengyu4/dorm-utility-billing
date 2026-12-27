#include "storage.h"
#include "common.h"
#include "notice.h"
#include "settings.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PATH_ROOMS    "data/rooms.txt"
#define PATH_MEMBERS  "data/members.txt"
#define PATH_READINGS "data/readings.txt"
#define PATH_PRICES   "data/prices.txt"
#define PATH_BILLS    "data/bills.txt"
#define PATH_PAYMENTS "data/payments.txt"
#define PATH_WARNINGS "data/warnings.txt"
#define PATH_POWER    "data/power.txt"
#define PATH_ELEC_USAGE    "data/elec_usage.txt"
#define PATH_ELEC_PAYMENTS "data/elec_payments.txt"

static void copy_field(char *dst, size_t size, const char *src)
{
    snprintf(dst, size, "%s", src != NULL ? src : "");
}

static int parse_int_field(const char *s, int *out)
{
    char *end;
    long v;
    if (s == NULL || *s == '\0' || out == NULL) {
        return 0;
    }
    errno = 0;
    v = strtol(s, &end, 10);
    while (*end && isspace((unsigned char)*end)) {
        end++;
    }
    if (errno != 0 || *end != '\0' || v < INT_MIN || v > INT_MAX) {
        return 0;
    }
    *out = (int)v;
    return 1;
}

static int parse_long_field(const char *s, long *out)
{
    char *end;
    long v;
    if (s == NULL || *s == '\0' || out == NULL) {
        return 0;
    }
    errno = 0;
    v = strtol(s, &end, 10);
    while (*end && isspace((unsigned char)*end)) {
        end++;
    }
    if (errno != 0 || *end != '\0') {
        return 0;
    }
    *out = v;
    return 1;
}

/* 文件不存在视为首次运行，返回 OK；格式错误返回 ERR 并跳过该行 */
int load_rooms(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    room_count = 0;
    if (fp == NULL) {
        if (errno == ENOENT) {
            return OK;
        }
        printf("警告：无法打开房间档案 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[8];
        Room r;
        int n = split_fields(line, f, 8);
        lineno++;
        if (n == 0) {
            continue;
        }
        if (n != 4 || !parse_int_field(f[1], &r.floor) || f[0][0] == '\0') {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        if (room_count >= MAX_ROOMS) {
            printf("警告：房间档案超过容量上限 %d\n", MAX_ROOMS);
            ret = ERR;
            break;
        }
        copy_field(r.room_no, sizeof(r.room_no), f[0]);
        copy_field(r.water_meter, sizeof(r.water_meter), f[2]);
        copy_field(r.elec_meter, sizeof(r.elec_meter), f[3]);
        rooms[room_count++] = r;
    }
    fclose(fp);
    return ret;
}

int load_members(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    member_count = 0;
    if (fp == NULL) {
        if (errno == ENOENT) {
            return OK;
        }
        printf("警告：无法打开成员档案 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[8];
        Member m;
        int n = split_fields(line, f, 8);
        lineno++;
        if (n == 0) {
            continue;
        }
        if (n != 5 || !parse_int_field(f[3], &m.check_in_day) ||
            !parse_int_field(f[4], &m.check_out_day) ||
            f[0][0] == '\0' || f[1][0] == '\0' || f[2][0] == '\0') {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        if (member_count >= MAX_MEMBERS) {
            printf("警告：成员档案超过容量上限 %d\n", MAX_MEMBERS);
            ret = ERR;
            break;
        }
        copy_field(m.student_id, sizeof(m.student_id), f[0]);
        copy_field(m.name, sizeof(m.name), f[1]);
        copy_field(m.room_no, sizeof(m.room_no), f[2]);
        members[member_count++] = m;
    }
    fclose(fp);
    return ret;
}

int load_readings(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    reading_count = 0;
    if (fp == NULL) {
        if (errno == ENOENT) {
            return OK;
        }
        printf("警告：无法打开抄表读数 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[12];
        Reading r;
        int n = split_fields(line, f, 12);
        lineno++;
        if (n == 0) {
            continue;
        }
        if (n != 8 ||
            !parse_int_field(f[0], &r.month) ||
            !parse_int_field(f[1], &r.is_public) ||
            !parse_int_field(f[2], &r.floor) ||
            !parse_int_field(f[4], &r.water_prev) ||
            !parse_int_field(f[5], &r.water_curr) ||
            !parse_int_field(f[6], &r.elec_prev) ||
            !parse_int_field(f[7], &r.elec_curr) ||
            f[3][0] == '\0') {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        if (reading_count >= MAX_READINGS) {
            printf("警告：抄表读数超过容量上限 %d\n", MAX_READINGS);
            ret = ERR;
            break;
        }
        copy_field(r.room_no, sizeof(r.room_no), f[3]);
        readings[reading_count++] = r;
    }
    fclose(fp);
    return ret;
}

int load_prices(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    price.water_price_cents = 350;
    price.tier_limit[0] = 150;  price.tier_price_cents[0] = 55;
    price.tier_limit[1] = 300;  price.tier_price_cents[1] = 65;
    price.tier_limit[2] = 999999; price.tier_price_cents[2] = 85;
    if (fp == NULL) {
        if (errno == ENOENT) {
            return OK;
        }
        printf("警告：无法打开单价配置 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[8];
        PriceConfig p;
        int n = split_fields(line, f, 8);
        lineno++;
        if (n == 0) {
            continue;
        }
        if (n != 7 ||
            !parse_long_field(f[0], &p.water_price_cents) ||
            !parse_int_field(f[1], &p.tier_limit[0]) ||
            !parse_long_field(f[2], &p.tier_price_cents[0]) ||
            !parse_int_field(f[3], &p.tier_limit[1]) ||
            !parse_long_field(f[4], &p.tier_price_cents[1]) ||
            !parse_int_field(f[5], &p.tier_limit[2]) ||
            !parse_long_field(f[6], &p.tier_price_cents[2])) {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        price = p;
    }
    fclose(fp);
    return ret;
}

int load_bills(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    bill_count = 0;
    if (fp == NULL) {
        if (errno == ENOENT) {
            return OK;
        }
        printf("警告：无法打开账单记录 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[12];
        BillRecord b;
        int n = split_fields(line, f, 12);
        lineno++;
        if (n == 0) {
            continue;
        }
        if (n != 9 ||
            !parse_int_field(f[0], &b.month) ||
            !parse_int_field(f[4], &b.days) ||
            !parse_long_field(f[5], &b.water_cents) ||
            !parse_long_field(f[6], &b.elec_cents) ||
            !parse_long_field(f[7], &b.public_cents) ||
            !parse_long_field(f[8], &b.total_cents) ||
            f[1][0] == '\0' || f[2][0] == '\0') {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        if (bill_count >= MAX_BILLS) {
            printf("警告：账单记录超过容量上限 %d\n", MAX_BILLS);
            ret = ERR;
            break;
        }
        copy_field(b.room_no, sizeof(b.room_no), f[1]);
        copy_field(b.student_id, sizeof(b.student_id), f[2]);
        copy_field(b.name, sizeof(b.name), f[3]);
        bills[bill_count++] = b;
    }
    fclose(fp);
    return ret;
}

int load_payments(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    payment_count = 0;
    if (fp == NULL) {
        if (errno == ENOENT) {
            return OK;
        }
        printf("警告：无法打开缴费记录 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[8];
        PaymentRecord p;
        int n = split_fields(line, f, 8);
        lineno++;
        if (n == 0) {
            continue;
        }
        if (n != 5 || !parse_int_field(f[0], &p.month) ||
            !parse_long_field(f[2], &p.cents) || p.cents <= 0 ||
            f[1][0] == '\0') {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        if (payment_count >= MAX_PAYMENTS) {
            printf("警告：缴费记录超过容量上限 %d\n", MAX_PAYMENTS);
            ret = ERR;
            break;
        }
        copy_field(p.room_no, sizeof(p.room_no), f[1]);
        copy_field(p.time_str, sizeof(p.time_str), f[3]);
        copy_field(p.payer, sizeof(p.payer), f[4]);
        payments[payment_count++] = p;
    }
    fclose(fp);
    return ret;
}

int load_warnings(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    warning_count = 0;
    if (fp == NULL) {
        if (errno == ENOENT) {
            return OK;
        }
        printf("警告：无法打开逾期警告记录 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[8];
        WarningRecord w;
        int n = split_fields(line, f, 8);
        lineno++;
        if (n == 0) continue;
        if (n != 6 || !parse_int_field(f[2], &w.month) ||
            !parse_int_field(f[3], &w.level) ||
            !parse_int_field(f[4], &w.overdue_days) || f[1][0] == '\0') {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        if (warning_count >= MAX_WARNINGS) {
            printf("警告：逾期警告记录超过容量上限 %d\n", MAX_WARNINGS);
            ret = ERR;
            break;
        }
        copy_field(w.time_str, sizeof(w.time_str), f[0]);
        copy_field(w.room_no, sizeof(w.room_no), f[1]);
        copy_field(w.message, sizeof(w.message), f[5]);
        warnings[warning_count++] = w;
    }
    fclose(fp);
    return ret;
}

int load_power_states(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    power_state_count = 0;
    if (fp == NULL) {
        if (errno == ENOENT) {
            return OK;
        }
        printf("警告：无法打开供电状态记录 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[8];
        PowerState p;
        int n = split_fields(line, f, 8);
        lineno++;
        if (n == 0) continue;
        if (n != 4 || !parse_int_field(f[1], &p.power_off) || f[0][0] == '\0') {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        if (power_state_count >= MAX_ROOMS) {
            printf("警告：供电状态记录超过容量上限 %d\n", MAX_ROOMS);
            ret = ERR;
            break;
        }
        copy_field(p.room_no, sizeof(p.room_no), f[0]);
        copy_field(p.change_time, sizeof(p.change_time), f[2]);
        copy_field(p.reason, sizeof(p.reason), f[3]);
        power_states[power_state_count++] = p;
    }
    fclose(fp);
    return ret;
}

int load_elec_usages(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    elec_usage_count = 0;
    if (fp == NULL) {
        if (errno == ENOENT) return OK;
        printf("警告：无法打开成员用电细分 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[8];
        ElecUsage u;
        int n = split_fields(line, f, 8);
        lineno++;
        if (n == 0) continue;
        if (n != 5 || !parse_int_field(f[0], &u.month) ||
            !parse_int_field(f[4], &u.kwh) || u.kwh < 0 ||
            f[1][0] == '\0' || f[2][0] == '\0') {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        if (elec_usage_count >= MAX_ELEC_USAGE) {
            printf("警告：成员用电细分超过容量上限 %d\n", MAX_ELEC_USAGE);
            ret = ERR;
            break;
        }
        copy_field(u.room_no, sizeof(u.room_no), f[1]);
        copy_field(u.student_id, sizeof(u.student_id), f[2]);
        copy_field(u.name, sizeof(u.name), f[3]);
        elec_usages[elec_usage_count++] = u;
    }
    fclose(fp);
    return ret;
}

int load_elec_payments(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    int lineno = 0, ret = OK;
    elec_payment_count = 0;
    if (fp == NULL) {
        if (errno == ENOENT) return OK;
        printf("警告：无法打开成员电费缴费流水 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *f[8];
        ElecPayment p;
        int n = split_fields(line, f, 8);
        lineno++;
        if (n == 0) continue;
        if (n != 7 || !parse_int_field(f[0], &p.month) ||
            !parse_long_field(f[4], &p.cents) || p.cents <= 0 ||
            f[1][0] == '\0' || f[2][0] == '\0') {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        if (elec_payment_count >= MAX_ELEC_PAYMENTS) {
            printf("警告：成员电费缴费流水超过容量上限 %d\n", MAX_ELEC_PAYMENTS);
            ret = ERR;
            break;
        }
        copy_field(p.room_no, sizeof(p.room_no), f[1]);
        copy_field(p.student_id, sizeof(p.student_id), f[2]);
        copy_field(p.name, sizeof(p.name), f[3]);
        copy_field(p.time_str, sizeof(p.time_str), f[5]);
        copy_field(p.payer, sizeof(p.payer), f[6]);
        elec_payments[elec_payment_count++] = p;
    }
    fclose(fp);
    return ret;
}

int load_all(void)
{
    int ok = OK;
    if (settings_load("data/settings.txt") != OK) ok = ERR;
    if (notice_load("data/notices.txt") != OK) ok = ERR;
    if (load_rooms(PATH_ROOMS) != OK)    ok = ERR;
    if (load_members(PATH_MEMBERS) != OK)  ok = ERR;
    if (load_readings(PATH_READINGS) != OK) ok = ERR;
    if (load_prices(PATH_PRICES) != OK)   ok = ERR;
    if (load_bills(PATH_BILLS) != OK)    ok = ERR;
    if (load_payments(PATH_PAYMENTS) != OK) ok = ERR;
    if (load_warnings(PATH_WARNINGS) != OK) ok = ERR;
    if (load_power_states(PATH_POWER) != OK) ok = ERR;
    if (load_elec_usages(PATH_ELEC_USAGE) != OK) ok = ERR;
    if (load_elec_payments(PATH_ELEC_PAYMENTS) != OK) ok = ERR;
    return ok;
}

int save_rooms(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入房间档案 %s\n", path);
        return ERR;
    }
    for (i = 0; i < room_count; i++) {
        if (fprintf(fp, "%s|%d|%s|%s\n", rooms[i].room_no, rooms[i].floor,
                    rooms[i].water_meter, rooms[i].elec_meter) < 0) {
            fclose(fp);
            printf("错误：写入房间档案失败\n");
            return ERR;
        }
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭房间档案失败\n");
        return ERR;
    }
    return OK;
}

int save_members(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入成员档案 %s\n", path);
        return ERR;
    }
    for (i = 0; i < member_count; i++) {
        if (fprintf(fp, "%s|%s|%s|%d|%d\n", members[i].student_id, members[i].name,
                    members[i].room_no, members[i].check_in_day, members[i].check_out_day) < 0) {
            fclose(fp);
            printf("错误：写入成员档案失败\n");
            return ERR;
        }
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭成员档案失败\n");
        return ERR;
    }
    return OK;
}

int save_readings(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入抄表读数 %s\n", path);
        return ERR;
    }
    for (i = 0; i < reading_count; i++) {
        if (fprintf(fp, "%d|%d|%d|%s|%d|%d|%d|%d\n", readings[i].month,
                    readings[i].is_public, readings[i].floor, readings[i].room_no,
                    readings[i].water_prev, readings[i].water_curr,
                    readings[i].elec_prev, readings[i].elec_curr) < 0) {
            fclose(fp);
            printf("错误：写入抄表读数失败\n");
            return ERR;
        }
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭抄表读数失败\n");
        return ERR;
    }
    return OK;
}

int save_prices(const char *path)
{
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        printf("错误：无法写入单价配置 %s\n", path);
        return ERR;
    }
    if (fprintf(fp, "%ld|%d|%ld|%d|%ld|%d|%ld\n",
                price.water_price_cents,
                price.tier_limit[0], price.tier_price_cents[0],
                price.tier_limit[1], price.tier_price_cents[1],
                price.tier_limit[2], price.tier_price_cents[2]) < 0) {
        fclose(fp);
        printf("错误：写入单价配置失败\n");
        return ERR;
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭单价配置失败\n");
        return ERR;
    }
    return OK;
}

int save_bills(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入账单记录 %s\n", path);
        return ERR;
    }
    for (i = 0; i < bill_count; i++) {
        if (fprintf(fp, "%d|%s|%s|%s|%d|%ld|%ld|%ld|%ld\n",
                    bills[i].month, bills[i].room_no, bills[i].student_id,
                    bills[i].name, bills[i].days,
                    bills[i].water_cents, bills[i].elec_cents,
                    bills[i].public_cents, bills[i].total_cents) < 0) {
            fclose(fp);
            printf("错误：写入账单记录失败\n");
            return ERR;
        }
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭账单记录失败\n");
        return ERR;
    }
    return OK;
}

int save_payments(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入缴费记录 %s\n", path);
        return ERR;
    }
    for (i = 0; i < payment_count; i++) {
        if (fprintf(fp, "%d|%s|%ld|%s|%s\n",
                    payments[i].month, payments[i].room_no, payments[i].cents,
                    payments[i].time_str, payments[i].payer) < 0) {
            fclose(fp);
            printf("错误：写入缴费记录失败\n");
            return ERR;
        }
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭缴费记录失败\n");
        return ERR;
    }
    return OK;
}

int save_warnings(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入逾期警告记录 %s\n", path);
        return ERR;
    }
    for (i = 0; i < warning_count; i++) {
        if (fprintf(fp, "%s|%s|%d|%d|%d|%s\n",
                    warnings[i].time_str, warnings[i].room_no, warnings[i].month,
                    warnings[i].level, warnings[i].overdue_days, warnings[i].message) < 0) {
            fclose(fp);
            printf("错误：写入逾期警告记录失败\n");
            return ERR;
        }
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭逾期警告记录失败\n");
        return ERR;
    }
    return OK;
}

int save_power_states(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入供电状态记录 %s\n", path);
        return ERR;
    }
    for (i = 0; i < power_state_count; i++) {
        if (fprintf(fp, "%s|%d|%s|%s\n",
                    power_states[i].room_no, power_states[i].power_off,
                    power_states[i].change_time, power_states[i].reason) < 0) {
            fclose(fp);
            printf("错误：写入供电状态记录失败\n");
            return ERR;
        }
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭供电状态记录失败\n");
        return ERR;
    }
    return OK;
}

int save_elec_usages(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入成员用电细分 %s\n", path);
        return ERR;
    }
    for (i = 0; i < elec_usage_count; i++) {
        if (fprintf(fp, "%d|%s|%s|%s|%d\n",
                    elec_usages[i].month, elec_usages[i].room_no,
                    elec_usages[i].student_id, elec_usages[i].name,
                    elec_usages[i].kwh) < 0) {
            fclose(fp);
            printf("错误：写入成员用电细分失败\n");
            return ERR;
        }
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭成员用电细分失败\n");
        return ERR;
    }
    return OK;
}

int save_elec_payments(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入成员电费缴费流水 %s\n", path);
        return ERR;
    }
    for (i = 0; i < elec_payment_count; i++) {
        if (fprintf(fp, "%d|%s|%s|%s|%ld|%s|%s\n",
                    elec_payments[i].month, elec_payments[i].room_no,
                    elec_payments[i].student_id, elec_payments[i].name,
                    elec_payments[i].cents, elec_payments[i].time_str,
                    elec_payments[i].payer) < 0) {
            fclose(fp);
            printf("错误：写入成员电费缴费流水失败\n");
            return ERR;
        }
    }
    if (fclose(fp) != 0) {
        printf("错误：关闭成员电费缴费流水失败\n");
        return ERR;
    }
    return OK;
}

int save_all(void)
{
    int ok = OK;
    if (save_rooms(PATH_ROOMS) != OK)      ok = ERR;
    if (save_members(PATH_MEMBERS) != OK)  ok = ERR;
    if (save_readings(PATH_READINGS) != OK) ok = ERR;
    if (save_prices(PATH_PRICES) != OK)    ok = ERR;
    if (save_bills(PATH_BILLS) != OK)      ok = ERR;
    if (save_payments(PATH_PAYMENTS) != OK) ok = ERR;
    if (save_warnings(PATH_WARNINGS) != OK) ok = ERR;
    if (save_power_states(PATH_POWER) != OK) ok = ERR;
    if (save_elec_usages(PATH_ELEC_USAGE) != OK) ok = ERR;
    if (save_elec_payments(PATH_ELEC_PAYMENTS) != OK) ok = ERR;
    if (settings_save("data/settings.txt") != OK) ok = ERR;
    if (notice_save("data/notices.txt") != OK) ok = ERR;
    return ok;
}
