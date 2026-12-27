#include "settings.h"
#include "common.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PATH_SETTINGS "data/settings.txt"
#define PATH_USERS    "data/users.txt"

static int parse_int_simple(const char *s, int *out)
{
    char *end;
    long v;
    if (s == NULL || *s == 0 || out == NULL) return 0;
    errno = 0;
    v = strtol(s, &end, 10);
    while (*end && isspace((unsigned char)*end)) end++;
    if (errno != 0 || *end != 0 || v < INT_MIN || v > INT_MAX) return 0;
    *out = (int)v;
    return 1;
}

UserAccount g_users[MAX_USERS];
int g_user_count = 0;

SysSettings g_settings = { SPLIT_BY_DAYS, 3, 1 };

const SysSettings *settings_get(void)
{
    return &g_settings;
}

const char *settings_split_name(int mode)
{
    return mode == SPLIT_BY_KWH ? "用电度数" : "住宿天数";
}

int settings_load(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    char *f[8];
    int n;
    int mode, days, auto_n;

    g_settings.default_split_mode = SPLIT_BY_DAYS;
    g_settings.remind_before_days = 3;
    g_settings.auto_notice = 1;
    if (fp == NULL) {
        return OK;   /* 首次运行使用默认设置 */
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        n = split_fields(line, f, 8);
        if (n <= 0) continue;
        if (n < 3) {
            fclose(fp);
            return ERR;
        }
        if (!parse_int_simple(f[0], &mode) || !parse_int_simple(f[1], &days) ||
            !parse_int_simple(f[2], &auto_n)) {
            fclose(fp);
            return ERR;
        }
        if (mode != SPLIT_BY_DAYS && mode != SPLIT_BY_KWH) {
            fclose(fp);
            return ERR;
        }
        if (days < 0 || days > 30 || (auto_n != 0 && auto_n != 1)) {
            fclose(fp);
            return ERR;
        }
        g_settings.default_split_mode = mode;
        g_settings.remind_before_days = days;
        g_settings.auto_notice = auto_n;
        break;
    }
    fclose(fp);
    return OK;
}

int settings_save(const char *path)
{
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        printf("错误：无法写入系统设置 %s\n", path);
        return ERR;
    }
    fprintf(fp, "%d|%d|%d\n", g_settings.default_split_mode,
            g_settings.remind_before_days, g_settings.auto_notice);
    fclose(fp);
    return OK;
}

int settings_set(int split_mode, int remind_days, int auto_notice)
{
    SysSettings bak = g_settings;
    if ((split_mode != SPLIT_BY_DAYS && split_mode != SPLIT_BY_KWH) ||
        remind_days < 0 || remind_days > 30 ||
        (auto_notice != 0 && auto_notice != 1)) {
        printf("错误：系统设置参数非法。\n");
        return ERR;
    }
    g_settings.default_split_mode = split_mode;
    g_settings.remind_before_days = remind_days;
    g_settings.auto_notice = auto_notice;
    if (settings_save(PATH_SETTINGS) != OK) {
        g_settings = bak;
        return ERR;
    }
    return OK;
}

int settings_load_users(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[MAX_LINE];
    char *f[8];
    int n, lineno = 0, ret = OK;
    g_user_count = 0;
    if (fp == NULL) {
        printf("警告：无法打开账号文件 %s\n", path);
        return ERR;
    }
    while (fgets(line, sizeof(line), fp) != NULL && g_user_count < MAX_USERS) {
        n = split_fields(line, f, 8);
        lineno++;
        if (n <= 0) continue;
        if (n != 3 || f[0][0] == 0 || f[1][0] == 0 || f[2][0] == 0) {
            printf("警告：%s 第 %d 行格式错误，已跳过\n", path, lineno);
            ret = ERR;
            continue;
        }
        snprintf(g_users[g_user_count].user, sizeof(g_users[g_user_count].user), "%s", f[0]);
        snprintf(g_users[g_user_count].pass, sizeof(g_users[g_user_count].pass), "%s", f[1]);
        snprintf(g_users[g_user_count].role, sizeof(g_users[g_user_count].role), "%s", f[2]);
        g_user_count++;
    }
    fclose(fp);
    if (g_user_count == 0) {
        snprintf(g_users[0].user, sizeof(g_users[0].user), "admin");
        snprintf(g_users[0].pass, sizeof(g_users[0].pass), "123456");
        snprintf(g_users[0].role, sizeof(g_users[0].role), "管理员");
        snprintf(g_users[1].user, sizeof(g_users[1].user), "student");
        snprintf(g_users[1].pass, sizeof(g_users[1].pass), "123456");
        snprintf(g_users[1].role, sizeof(g_users[1].role), "学生");
        g_user_count = 2;
        settings_save_users(PATH_USERS);
        return OK;
    }
    return ret;
}

int settings_save_users(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;
    if (fp == NULL) {
        printf("错误：无法写入账号文件 %s\n", path);
        return ERR;
    }
    for (i = 0; i < g_user_count; i++) {
        fprintf(fp, "%s|%s|%s\n", g_users[i].user, g_users[i].pass, g_users[i].role);
    }
    fclose(fp);
    return OK;
}

int settings_find_user(const char *user)
{
    int i;
    if (user == NULL || user[0] == 0) return -1;
    for (i = 0; i < g_user_count; i++) {
        if (strcmp(g_users[i].user, user) == 0) return i;
    }
    return -1;
}

int settings_change_password(const char *user, const char *old_pass,
                             const char *new_pass)
{
    int idx;
    char bak[32];
    if (user == NULL || old_pass == NULL || new_pass == NULL) return ERR;
    idx = settings_find_user(user);
    if (idx < 0) {
        printf("错误：账号不存在。\n");
        return ERR;
    }
    if (strcmp(g_users[idx].pass, old_pass) != 0) {
        printf("错误：原密码不正确。\n");
        return ERR;
    }
    if (strlen(new_pass) < 6 || strlen(new_pass) >= sizeof(g_users[idx].pass)) {
        printf("错误：新密码长度须为 6~31 位。\n");
        return ERR;
    }
    if (strcmp(new_pass, old_pass) == 0) {
        printf("错误：新密码不能与原密码相同。\n");
        return ERR;
    }
    snprintf(bak, sizeof(bak), "%s", g_users[idx].pass);
    snprintf(g_users[idx].pass, sizeof(g_users[idx].pass), "%s", new_pass);
    if (settings_save_users(PATH_USERS) != OK) {
        snprintf(g_users[idx].pass, sizeof(g_users[idx].pass), "%s", bak);
        return ERR;
    }
    return OK;
}
