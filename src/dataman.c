#include "dataman.h"
#include "common.h"
#include "notice.h"
#include "settings.h"
#include "storage.h"

#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static char g_last_err[256] = "";

static const char *const txt_files[] = {
    "rooms.txt", "members.txt", "readings.txt", "prices.txt",
    "bills.txt", "payments.txt", "warnings.txt", "power.txt",
    "elec_usage.txt", "elec_payments.txt", "users.txt",
    "notices.txt", "settings.txt"
};
#define TXT_FILE_COUNT (int)(sizeof(txt_files) / sizeof(txt_files[0]))
#define CSV_COLS 10

const char *dataman_last_error(void)
{
    return g_last_err;
}

static void csv_put(FILE *fp, int n, const char *fields[])
{
    int i;
    for (i = 0; i < n; i++) {
        const char *s = fields[i] != NULL ? fields[i] : "";
        int quote = (strchr(s, ',') != NULL || strchr(s, '"') != NULL ||
                     strchr(s, '\n') != NULL || strchr(s, '\r') != NULL);
        if (i > 0) fputc(',', fp);
        if (quote) {
            fputc('"', fp);
            for (; *s; s++) {
                if (*s == '"') fputc('"', fp);
                fputc(*s, fp);
            }
            fputc('"', fp);
        } else {
            fputs(s, fp);
        }
    }
    fputc('\n', fp);
}

static void csv_row(FILE *fp, const char *kind, int n, const char *f[])
{
    const char *all[CSV_COLS];
    int i;
    all[0] = kind;
    for (i = 0; i < n && i + 1 < CSV_COLS; i++) all[i + 1] = f[i];
    for (i = n + 1; i < CSV_COLS; i++) all[i] = "";
    csv_put(fp, CSV_COLS, all);
}

static int csv_parse_line(char *line, char *out[], int max_fields)
{
    char *p = line, *q = line;
    int n = 0;
    if ((unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBB &&
        (unsigned char)p[2] == 0xBF) p += 3;
    while (1) {
        int more = 0;
        if (n >= max_fields) return -1;
        out[n] = q;
        if (*p == '"') {
            p++;
            while (*p) {
                if (*p == '"') {
                    if (p[1] == '"') { *q++ = '"'; p += 2; }
                    else { p++; break; }
                } else {
                    *q++ = *p++;
                }
            }
            more = (*p == ',');
            *q++ = 0;
            if (more) p++;
        } else {
            while (*p && *p != ',') *q++ = *p++;
            more = (*p == ',');
            *q++ = 0;
            if (more) p++;
        }
        n++;
        if (!more) break;
    }
    return n;
}

static const char *i2s(int v, char *buf)
{
    snprintf(buf, 24, "%d", v);
    return buf;
}

static int file_copy(const char *src, const char *dst)
{
    FILE *fi = fopen(src, "rb");
    FILE *fo;
    char buf[4096];
    size_t n;
    if (fi == NULL) return ERR;
    fo = fopen(dst, "wb");
    if (fo == NULL) {
        fclose(fi);
        return ERR;
    }
    while ((n = fread(buf, 1, sizeof(buf), fi)) > 0) {
        if (fwrite(buf, 1, n, fo) != n) {
            fclose(fi); fclose(fo);
            return ERR;
        }
    }
    fclose(fi);
    fclose(fo);
    return OK;
}

int dataman_export_csv(const char *path)
{
    FILE *fp = fopen(path, "wb");
    char a[24], b[24], c[24], d[24], e[24], f[24], g[24];
    int k;
    if (fp == NULL) {
        snprintf(g_last_err, sizeof(g_last_err), "无法写入 CSV 主文件：%s", path);
        return ERR;
    }
    fputc(0xEF, fp); fputc(0xBB, fp); fputc(0xBF, fp);
    {
        const char *hd[] = {"类别", "字段1", "字段2", "字段3", "字段4",
                            "字段5", "字段6", "字段7", "字段8", "字段9"};
        csv_put(fp, CSV_COLS, hd);
    }

    for (k = 0; k < room_count; k++) {
        const char *fld[] = {rooms[k].room_no, i2s(rooms[k].floor, a),
                             rooms[k].water_meter, rooms[k].elec_meter};
        csv_row(fp, "房间", 4, fld);
    }
    for (k = 0; k < member_count; k++) {
        const char *fld[] = {members[k].student_id, members[k].name, members[k].room_no,
                             i2s(members[k].check_in_day, a),
                             i2s(members[k].check_out_day, b)};
        csv_row(fp, "成员", 5, fld);
    }
    for (k = 0; k < reading_count; k++) {
        const Reading *r = &readings[k];
        const char *fld[] = {i2s(r->month, a), i2s(r->is_public, b),
                             i2s(r->floor, c), r->room_no,
                             i2s(r->water_prev, d), i2s(r->water_curr, e),
                             i2s(r->elec_prev, f), i2s(r->elec_curr, g)};
        csv_row(fp, "抄表", 8, fld);
    }
    {
        const PriceConfig *p = &price;
        const char *fld[] = {i2s((int)p->water_price_cents, a),
                             i2s(p->tier_limit[0], b), i2s((int)p->tier_price_cents[0], c),
                             i2s(p->tier_limit[1], d), i2s((int)p->tier_price_cents[1], e),
                             i2s(p->tier_limit[2], f), i2s((int)p->tier_price_cents[2], g)};
        csv_row(fp, "单价", 7, fld);
    }
    for (k = 0; k < bill_count; k++) {
        const BillRecord *p = &bills[k];
        const char *fld[] = {i2s(p->month, a), p->room_no, p->student_id, p->name,
                             i2s(p->days, b), i2s((int)p->water_cents, c),
                             i2s((int)p->elec_cents, d), i2s((int)p->public_cents, e),
                             i2s((int)p->total_cents, f)};
        csv_row(fp, "账单", 9, fld);
    }
    for (k = 0; k < payment_count; k++) {
        const PaymentRecord *p = &payments[k];
        const char *fld[] = {i2s(p->month, a), p->room_no,
                             i2s((int)p->cents, b), p->time_str, p->payer};
        csv_row(fp, "缴费", 5, fld);
    }
    for (k = 0; k < warning_count; k++) {
        const WarningRecord *p = &warnings[k];
        const char *fld[] = {p->time_str, p->room_no, i2s(p->month, a),
                             i2s(p->level, b), i2s(p->overdue_days, c), p->message};
        csv_row(fp, "警告", 6, fld);
    }
    for (k = 0; k < power_state_count; k++) {
        const PowerState *p = &power_states[k];
        const char *fld[] = {p->room_no, i2s(p->power_off, a), p->change_time, p->reason};
        csv_row(fp, "供电", 4, fld);
    }
    for (k = 0; k < g_user_count; k++) {
        const char *fld[] = {g_users[k].user, g_users[k].pass, g_users[k].role};
        csv_row(fp, "账号", 3, fld);
    }
    for (k = 0; k < elec_usage_count; k++) {
        const ElecUsage *p = &elec_usages[k];
        const char *fld[] = {i2s(p->month, a), p->room_no, p->student_id,
                             p->name, i2s(p->kwh, b)};
        csv_row(fp, "成员度数", 5, fld);
    }
    for (k = 0; k < elec_payment_count; k++) {
        const ElecPayment *p = &elec_payments[k];
        const char *fld[] = {i2s(p->month, a), p->room_no, p->student_id,
                             p->name, i2s((int)p->cents, b), p->time_str, p->payer};
        csv_row(fp, "成员电费缴费", 7, fld);
    }
    for (k = 0; k < notice_count; k++) {
        const NoticeRecord *p = &notices[k];
        const char *fld[] = {p->time_str, i2s(p->type, a), p->room_no,
                             i2s(p->month, b), i2s(p->read_flag, c),
                             p->title, p->content};
        csv_row(fp, "提醒", 7, fld);
    }
    {
        const char *fld[] = {i2s(g_settings.default_split_mode, a),
                             i2s(g_settings.remind_before_days, b),
                             i2s(g_settings.auto_notice, c)};
        csv_row(fp, "设置", 3, fld);
    }
    fclose(fp);
    return OK;
}

static void clear_all_memory(void)
{
    room_count = 0; member_count = 0; reading_count = 0; bill_count = 0;
    payment_count = 0; warning_count = 0; power_state_count = 0;
    elec_usage_count = 0; elec_payment_count = 0;
    notice_count = 0; g_user_count = 0;
    memset(&price, 0, sizeof(price));
}

static int import_row(char *line, int lineno)
{
    char *f[CSV_COLS];
    int n = csv_parse_line(line, f, CSV_COLS);
    if (n <= 0) return OK;
    if (n < 2) return ERR;
    if (strcmp(f[0], "类别") == 0 || strcmp(f[0], "kind") == 0) return OK;

    if (strcmp(f[0], "房间") == 0) {
        Room *p;
        if (n < 4 || room_count >= MAX_ROOMS) return ERR;
        p = &rooms[room_count++];
        memset(p, 0, sizeof(*p));
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[1]);
        p->floor = atoi(f[2]);
        snprintf(p->water_meter, sizeof(p->water_meter), "%s", f[3]);
        snprintf(p->elec_meter, sizeof(p->elec_meter), "%s", f[4]);
    } else if (strcmp(f[0], "成员") == 0) {
        Member *p;
        if (n < 6 || member_count >= MAX_MEMBERS) return ERR;
        p = &members[member_count++];
        memset(p, 0, sizeof(*p));
        snprintf(p->student_id, sizeof(p->student_id), "%s", f[1]);
        snprintf(p->name, sizeof(p->name), "%s", f[2]);
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[3]);
        p->check_in_day = atoi(f[4]);
        p->check_out_day = atoi(f[5]);
    } else if (strcmp(f[0], "抄表") == 0) {
        Reading *p;
        if (n < 9 || reading_count >= MAX_READINGS) return ERR;
        p = &readings[reading_count++];
        memset(p, 0, sizeof(*p));
        p->month = atoi(f[1]); p->is_public = atoi(f[2]); p->floor = atoi(f[3]);
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[4]);
        p->water_prev = atoi(f[5]); p->water_curr = atoi(f[6]);
        p->elec_prev = atoi(f[7]);  p->elec_curr = atoi(f[8]);
    } else if (strcmp(f[0], "单价") == 0) {
        int i;
        if (n < 8) return ERR;
        price.water_price_cents = atol(f[1]);
        for (i = 0; i < MAX_TIERS; i++) {
            price.tier_limit[i] = atoi(f[2 + i * 2]);
            price.tier_price_cents[i] = atol(f[3 + i * 2]);
        }
    } else if (strcmp(f[0], "账单") == 0) {
        BillRecord *p;
        if (n < 10 || bill_count >= MAX_BILLS) return ERR;
        p = &bills[bill_count++];
        memset(p, 0, sizeof(*p));
        p->month = atoi(f[1]);
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[2]);
        snprintf(p->student_id, sizeof(p->student_id), "%s", f[3]);
        snprintf(p->name, sizeof(p->name), "%s", f[4]);
        p->days = atoi(f[5]);
        p->water_cents = atol(f[6]); p->elec_cents = atol(f[7]);
        p->public_cents = atol(f[8]); p->total_cents = atol(f[9]);
    } else if (strcmp(f[0], "缴费") == 0) {
        PaymentRecord *p;
        if (n < 6 || payment_count >= MAX_PAYMENTS) return ERR;
        p = &payments[payment_count++];
        memset(p, 0, sizeof(*p));
        p->month = atoi(f[1]);
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[2]);
        p->cents = atol(f[3]);
        snprintf(p->time_str, sizeof(p->time_str), "%s", f[4]);
        snprintf(p->payer, sizeof(p->payer), "%s", f[5]);
    } else if (strcmp(f[0], "警告") == 0) {
        WarningRecord *p;
        if (n < 7 || warning_count >= MAX_WARNINGS) return ERR;
        p = &warnings[warning_count++];
        memset(p, 0, sizeof(*p));
        snprintf(p->time_str, sizeof(p->time_str), "%s", f[1]);
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[2]);
        p->month = atoi(f[3]); p->level = atoi(f[4]); p->overdue_days = atoi(f[5]);
        snprintf(p->message, sizeof(p->message), "%s", f[6]);
    } else if (strcmp(f[0], "供电") == 0) {
        PowerState *p;
        if (n < 5 || power_state_count >= MAX_ROOMS) return ERR;
        p = &power_states[power_state_count++];
        memset(p, 0, sizeof(*p));
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[1]);
        p->power_off = atoi(f[2]);
        snprintf(p->change_time, sizeof(p->change_time), "%s", f[3]);
        snprintf(p->reason, sizeof(p->reason), "%s", f[4]);
    } else if (strcmp(f[0], "账号") == 0) {
        UserAccount *p;
        if (n < 4 || g_user_count >= MAX_USERS) return ERR;
        p = &g_users[g_user_count++];
        memset(p, 0, sizeof(*p));
        snprintf(p->user, sizeof(p->user), "%s", f[1]);
        snprintf(p->pass, sizeof(p->pass), "%s", f[2]);
        snprintf(p->role, sizeof(p->role), "%s", f[3]);
    } else if (strcmp(f[0], "成员度数") == 0) {
        ElecUsage *p;
        if (n < 6 || elec_usage_count >= MAX_ELEC_USAGE) return ERR;
        p = &elec_usages[elec_usage_count++];
        memset(p, 0, sizeof(*p));
        p->month = atoi(f[1]);
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[2]);
        snprintf(p->student_id, sizeof(p->student_id), "%s", f[3]);
        snprintf(p->name, sizeof(p->name), "%s", f[4]);
        p->kwh = atoi(f[5]);
    } else if (strcmp(f[0], "成员电费缴费") == 0) {
        ElecPayment *p;
        if (n < 8 || elec_payment_count >= MAX_ELEC_PAYMENTS) return ERR;
        p = &elec_payments[elec_payment_count++];
        memset(p, 0, sizeof(*p));
        p->month = atoi(f[1]);
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[2]);
        snprintf(p->student_id, sizeof(p->student_id), "%s", f[3]);
        snprintf(p->name, sizeof(p->name), "%s", f[4]);
        p->cents = atol(f[5]);
        snprintf(p->time_str, sizeof(p->time_str), "%s", f[6]);
        snprintf(p->payer, sizeof(p->payer), "%s", f[7]);
    } else if (strcmp(f[0], "提醒") == 0) {
        NoticeRecord *p;
        if (n < 8 || notice_count >= MAX_NOTICES) return ERR;
        p = &notices[notice_count++];
        memset(p, 0, sizeof(*p));
        snprintf(p->time_str, sizeof(p->time_str), "%s", f[1]);
        p->type = atoi(f[2]);
        snprintf(p->room_no, sizeof(p->room_no), "%s", f[3]);
        p->month = atoi(f[4]);
        p->read_flag = atoi(f[5]);
        snprintf(p->title, sizeof(p->title), "%s", f[6]);
        snprintf(p->content, sizeof(p->content), "%s", f[7]);
    } else if (strcmp(f[0], "设置") == 0) {
        if (n < 4) return ERR;
        g_settings.default_split_mode = atoi(f[1]);
        g_settings.remind_before_days = atoi(f[2]);
        g_settings.auto_notice = atoi(f[3]);
    } else {
        snprintf(g_last_err, sizeof(g_last_err), "CSV 第 %d 行类别未知：%s", lineno, f[0]);
        return ERR;
    }
    return OK;
}

int dataman_backup_txt(char *out_dir, int size)
{
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    char name[64], dir[160], dst[200];
    int i;
    if (lt == NULL) return ERR;
    strftime(name, sizeof(name), "backup_%Y%m%d_%H%M%S", lt);
    _mkdir(BACKUP_DIR);
    snprintf(dir, sizeof(dir), "%s/%s", BACKUP_DIR, name);
    /* 同一秒内多次备份时追加序号，避免目录名冲突 */
    {
        char stamp[32];
        int seq = 2;
        strftime(stamp, sizeof(stamp), "backup_%Y%m%d_%H%M%S", lt);
        while (_mkdir(dir) != 0) {
            if (seq > 999) {
                snprintf(g_last_err, sizeof(g_last_err), "无法创建备份目录：%s", dir);
                return ERR;
            }
            snprintf(name, sizeof(name), "%s_%d", stamp, seq++);
            snprintf(dir, sizeof(dir), "%s/%s", BACKUP_DIR, name);
        }
    }
    for (i = 0; i < TXT_FILE_COUNT; i++) {
        snprintf(dst, sizeof(dst), "%s/%s", dir, txt_files[i]);
        /* 文件不存在视为空表，不视为备份失败 */
        if (_access(dst, 0) == 0) continue;
        {
            char src[160];
            snprintf(src, sizeof(src), "data/%s", txt_files[i]);
            if (_access(src, 0) == 0 && file_copy(src, dst) != OK) {
                snprintf(g_last_err, sizeof(g_last_err), "备份文件失败：%s", src);
                return ERR;
            }
        }
    }
    if (out_dir != NULL && size > 0) {
        snprintf(out_dir, (size_t)size, "%s", name);
    }
    return OK;
}

static int restore_from(const char *dir_name, int make_backup)
{
    char dir[160], src[200];
    int i;
    if (dir_name == NULL || dir_name[0] == 0 ||
        strchr(dir_name, '/') != NULL || strchr(dir_name, '\\') != NULL ||
        strstr(dir_name, "..") != NULL) {
        snprintf(g_last_err, sizeof(g_last_err), "备份目录名非法。");
        return ERR;
    }
    snprintf(dir, sizeof(dir), "%s/%s", BACKUP_DIR, dir_name);
    if (_access(dir, 0) != 0) {
        snprintf(g_last_err, sizeof(g_last_err), "备份目录不存在：%s", dir);
        return ERR;
    }
    /* 恢复前先备份当前数据，避免误操作不可逆 */
    if (make_backup) {
        char safe[64];
        if (dataman_backup_txt(safe, sizeof(safe)) != OK) return ERR;
    }
    for (i = 0; i < TXT_FILE_COUNT; i++) {
        char dst[160];
        snprintf(src, sizeof(src), "%s/%s", dir, txt_files[i]);
        snprintf(dst, sizeof(dst), "data/%s", txt_files[i]);
        if (_access(src, 0) == 0) {
            if (file_copy(src, dst) != OK) {
                snprintf(g_last_err, sizeof(g_last_err), "恢复文件失败：%s", src);
                return ERR;
            }
        } else {
            /* 备份中缺失的文件视为空表 */
            FILE *fp = fopen(dst, "w");
            if (fp) fclose(fp);
        }
    }
    if (load_all() != OK || settings_load_users("data/users.txt") != OK) {
        snprintf(g_last_err, sizeof(g_last_err), "恢复后加载数据异常。");
        return ERR;
    }
    return OK;
}

int dataman_restore_txt(const char *dir_name)
{
    return restore_from(dir_name, 1);
}

int dataman_list_backups(char out[][64], int max_n)
{
    struct _finddata_t fd;
    intptr_t h;
    int n = 0, i, j;
    char pat[160] = BACKUP_DIR "/backup_*";
    h = _findfirst(pat, &fd);
    if (h == -1) return 0;
    do {
        if ((fd.attrib & _A_SUBDIR) && n < max_n &&
            n < MAX_BACKUP_SLOTS) {
            snprintf(out[n], 64, "%s", fd.name);
            n++;
        }
    } while (_findnext(h, &fd) == 0);
    _findclose(h);
    /* 按名称倒序（最新的在前） */
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(out[i], out[j]) < 0) {
                char tmp[64];
                strcpy(tmp, out[i]); strcpy(out[i], out[j]); strcpy(out[j], tmp);
            }
        }
    }
    return n;
}

int dataman_import_csv(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE * 4];
    char backup[64];
    int lineno = 0, ok = 1;

    if (fp == NULL) {
        snprintf(g_last_err, sizeof(g_last_err), "无法打开 CSV 主文件：%s", path);
        return ERR;
    }
    if (dataman_backup_txt(backup, sizeof(backup)) != OK) {
        fclose(fp);
        return ERR;
    }
    clear_all_memory();
    g_settings.default_split_mode = SPLIT_BY_DAYS;
    g_settings.remind_before_days = 3;
    g_settings.auto_notice = 1;

    while (fgets(line, sizeof(line), fp) != NULL) {
        lineno++;
        if (import_row(line, lineno) != OK) {
            if (g_last_err[0] == 0) {
                char *f[CSV_COLS];
                char tmp[MAX_LINE * 4];
                strcpy(tmp, line);
                {
                    int cn = csv_parse_line(tmp, f, CSV_COLS);
                    snprintf(g_last_err, sizeof(g_last_err),
                             "CSV 第 %d 行导入失败（类别=%s，列数=%d）",
                             lineno, cn > 0 ? f[0] : "?", cn);
                }
            }
            ok = 0;
            break;
        }
    }
    fclose(fp);
    if (!ok || g_user_count == 0) {
        if (!ok && g_last_err[0] == 0)
            snprintf(g_last_err, sizeof(g_last_err), "CSV 第 %d 行导入失败。", lineno);
        restore_from(backup, 0);
        return ERR;
    }
    if (save_all() != OK || settings_save_users("data/users.txt") != OK) {
        snprintf(g_last_err, sizeof(g_last_err), "CSV 导入后写回 TXT 失败，已回滚。");
        restore_from(backup, 0);
        return ERR;
    }
    return OK;
}

int dataman_export_bills_csv(int month, const char *path)
{
    FILE *fp = fopen(path, "wb");
    char a[24], b[24], c[24], d[24], e[24], f[24];
    int i;
    if (!month_valid(month) || fp == NULL) {
        snprintf(g_last_err, sizeof(g_last_err), "无法导出账单 CSV。");
        if (fp) fclose(fp);
        return ERR;
    }
    fputc(0xEF, fp); fputc(0xBB, fp); fputc(0xBF, fp);
    {
        const char *hd[] = {"账期", "房号", "学号", "姓名", "住宿天数",
                            "水费(元)", "电费(元)", "公摊(元)", "合计(元)"};
        csv_put(fp, 9, hd);
    }
    for (i = 0; i < bill_count; i++) {
        const BillRecord *p = &bills[i];
        if (p->month != month) continue;
        cents_to_str(p->water_cents, a, sizeof(a));
        cents_to_str(p->elec_cents, b, sizeof(b));
        cents_to_str(p->public_cents, c, sizeof(c));
        cents_to_str(p->total_cents, d, sizeof(d));
        {
            const char *row[] = {i2s(p->month, e), p->room_no, p->student_id, p->name,
                                 i2s(p->days, f), a, b, c, d};
            csv_put(fp, 9, row);
        }
    }
    fclose(fp);
    return OK;
}
