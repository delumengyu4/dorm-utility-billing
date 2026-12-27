#include "notice.h"
#include "common.h"
#include "payment.h"
#include "arrears.h"
#include "settings.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PATH_NOTICES "data/notices.txt"

NoticeRecord notices[MAX_NOTICES];
int notice_count = 0;

static void stamp_time(char *out, int size)
{
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    if (lt != NULL) {
        strftime(out, (size_t)size, "%Y-%m-%d %H:%M:%S", lt);
    } else {
        snprintf(out, (size_t)size, "2026-01-01 00:00:00");
    }
}

const char *notice_type_name(int type)
{
    switch (type) {
    case NOTICE_NEW_BILL:  return "新账单";
    case NOTICE_DUE_SOON:  return "临近截止";
    case NOTICE_UNPAID:    return "未缴费";
    default:               return "系统消息";
    }
}

int notice_load(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    char *f[10];
    int n, lineno = 0, ret = OK;
    notice_count = 0;
    if (fp == NULL) {
        return OK;   /* 首次运行无提醒文件 */
    }
    while (fgets(line, sizeof(line), fp) != NULL && notice_count < MAX_NOTICES) {
        NoticeRecord *p;
        n = split_fields(line, f, 10);
        lineno++;
        if (n <= 0) continue;
        if (n != 7) {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        p = &notices[notice_count];
        memset(p, 0, sizeof(*p));
        snprintf(p->time_str, sizeof(p->time_str), "%s", f[0]);
        p->type = atoi(f[1]);
        if (p->type < NOTICE_NEW_BILL || p->type > NOTICE_UNPAID) {
            ret = ERR;
            continue;
        }
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[2]);
        p->month = atoi(f[3]);
        p->read_flag = (atoi(f[4]) != 0);
        snprintf(p->title, sizeof(p->title), "%s", f[5]);
        snprintf(p->content, sizeof(p->content), "%s", f[6]);
        notice_count++;
    }
    fclose(fp);
    return ret;
}

int notice_save(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入提醒文件 %s\n", path);
        return ERR;
    }
    for (i = 0; i < notice_count; i++) {
        const NoticeRecord *p = &notices[i];
        fprintf(fp, "%s|%d|%s|%d|%d|%s|%s\n",
                p->time_str, p->type, p->room_no, p->month, p->read_flag,
                p->title, p->content);
    }
    fclose(fp);
    return OK;
}

static int notice_exists(int type, const char *room_no, int month)
{
    int i;
    for (i = 0; i < notice_count; i++) {
        if (notices[i].type == type && notices[i].month == month &&
            strcmp(notices[i].room_no, room_no != NULL ? room_no : "") == 0) {
            return 1;
        }
    }
    return 0;
}

int notice_add(int type, const char *room_no, int month,
               const char *title, const char *content)
{
    NoticeRecord *p;
    if (type < NOTICE_NEW_BILL || type > NOTICE_UNPAID ||
        title == NULL || content == NULL || notice_count >= MAX_NOTICES) {
        return ERR;
    }
    p = &notices[notice_count];
    memset(p, 0, sizeof(*p));
    stamp_time(p->time_str, sizeof(p->time_str));
    p->type = type;
    snprintf(p->room_no, sizeof(p->room_no), "%s", room_no != NULL ? room_no : "");
    p->month = month;
    p->read_flag = 0;
    snprintf(p->title, sizeof(p->title), "%s", title);
    snprintf(p->content, sizeof(p->content), "%s", content);
    notice_count++;
    return notice_save(PATH_NOTICES);
}

int notice_scan(int today, int *out_new)
{
    int months[64], mn = 0, added = 0;
    char rooms[64][16];
    int rn = 0;
    int i, j, k, due_days, left_days, overdue_days;
    char title[64], content[160], money[32];
    long due;

    today = arrears_today(today);

    /* 收集账单中出现过的账期与房号 */
    for (i = 0; i < bill_count; i++) {
        int found = 0;
        for (j = 0; j < mn; j++) {
            if (months[j] == bills[i].month) { found = 1; break; }
        }
        if (!found && mn < 64) months[mn++] = bills[i].month;
        found = 0;
        for (j = 0; j < rn; j++) {
            if (strcmp(rooms[j], bills[i].room_no) == 0) { found = 1; break; }
        }
        if (!found && rn < 64) {
            snprintf(rooms[rn], sizeof(rooms[rn]), "%s", bills[i].room_no);
            rn++;
        }
    }

    /* 1. 新账单提醒：每个账期首次发现时生成 1 条汇总 */
    for (i = 0; i < mn; i++) {
        int m = months[i], rc = 0, bc = 0;
        char seen[64][16];
        char room_list[128] = "";
        if (notice_exists(NOTICE_NEW_BILL, "", m)) continue;
        for (j = 0; j < bill_count; j++) {
            int exists = 0;
            if (bills[j].month != m) continue;
            bc++;
            for (k = 0; k < rc; k++) {
                if (strcmp(seen[k], bills[j].room_no) == 0) { exists = 1; break; }
            }
            if (!exists && rc < 64) {
                snprintf(seen[rc], sizeof(seen[rc]), "%s", bills[j].room_no);
                if (rc < 5) {
                    char tmp[32];
                    snprintf(tmp, sizeof(tmp), "%s%s", room_list[0] ? "、" : "", seen[rc]);
                    strncat(room_list, tmp, sizeof(room_list) - strlen(room_list) - 1);
                }
                rc++;
            }
        }
        snprintf(title, sizeof(title), "%d%02d 新账单已生成", m / 100, m % 100);
        snprintf(content, sizeof(content),
                 "本账期共 %d 间宿舍、%d 条个人账单待核对（如 %s），请确认宿舍费用。",
                 rc, bc, room_list[0] ? room_list : "全部宿舍");
        if (notice_add(NOTICE_NEW_BILL, "", m, title, content) == OK) added++;
    }

    /* 2. 临近截止 / 3. 未缴费提醒：按宿舍 + 账期幂等生成 */
    for (i = 0; i < rn; i++) {
        const char *rn_no = rooms[i];
        for (j = 0; j < mn; j++) {
            int m = months[j];
            due = payment_due_room_month(rn_no, m);
            if (due <= 0) continue;
            cents_to_str(due, money, sizeof(money));
            due_days = arrears_date_to_days(arrears_due_day(m));
            left_days = due_days - arrears_date_to_days(today);

            if (left_days >= 0 && left_days <= g_settings.remind_before_days &&
                !notice_exists(NOTICE_DUE_SOON, rn_no, m)) {
                snprintf(title, sizeof(title), "%s 宿舍 %d%02d 临近缴费截止", rn_no, m / 100, m % 100);
                snprintf(content, sizeof(content),
                         "距截止日仅剩 %d 天（次月 10 日截止），应缴待结 %s 元，请及时缴纳。",
                         left_days, money);
                if (notice_add(NOTICE_DUE_SOON, rn_no, m, title, content) == OK) added++;
            }

            overdue_days = arrears_overdue_days(m, today);
            if (overdue_days > 0 && !notice_exists(NOTICE_UNPAID, rn_no, m)) {
                snprintf(title, sizeof(title), "%s 宿舍 %d%02d 未缴费提醒", rn_no, m / 100, m % 100);
                snprintf(content, sizeof(content),
                         "该账期已逾期 %d 天，仍欠 %s 元；累计 3 次警告将执行断电，缴清自动复电。",
                         overdue_days, money);
                if (notice_add(NOTICE_UNPAID, rn_no, m, title, content) == OK) added++;
            }
        }
    }

    if (added > 0) notice_save(PATH_NOTICES);
    if (out_new != NULL) *out_new = added;
    return OK;
}

int notice_unread_count(const char *room_no)
{
    int i, n = 0;
    for (i = 0; i < notice_count; i++) {
        if (notices[i].read_flag) continue;
        if (room_no != NULL && room_no[0] != 0) {
            /* 学生只看本人宿舍提醒 + 全局新账单汇总 */
            if (notices[i].room_no[0] != 0 && strcmp(notices[i].room_no, room_no) != 0) continue;
        }
        n++;
    }
    return n;
}

int notice_mark_read_all(const char *room_no)
{
    int i, n = 0;
    for (i = 0; i < notice_count; i++) {
        if (notices[i].read_flag) continue;
        if (room_no != NULL && room_no[0] != 0 &&
            notices[i].room_no[0] != 0 && strcmp(notices[i].room_no, room_no) != 0) continue;
        notices[i].read_flag = 1;
        n++;
    }
    if (n > 0) notice_save(PATH_NOTICES);
    return n;
}

int notice_clear_read(void)
{
    NoticeRecord keep[MAX_NOTICES];
    int i, k = 0;
    for (i = 0; i < notice_count; i++) {
        if (notices[i].read_flag) continue;
        if (k >= MAX_NOTICES) break;
        keep[k++] = notices[i];
    }
    i = notice_count - k;
    memcpy(notices, keep, sizeof(NoticeRecord) * (size_t)k);
    notice_count = k;
    if (i > 0) notice_save(PATH_NOTICES);
    return i;
}
