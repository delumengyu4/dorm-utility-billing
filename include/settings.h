#ifndef SETTINGS_H
#define SETTINGS_H

#include "defs.h"

#define MAX_USERS 16

#define SPLIT_BY_DAYS 0   /* 按住宿天数分摊（R5，默认） */
#define SPLIT_BY_KWH  1   /* 按成员用电度数分摊（R8） */

typedef struct {
    char user[32];
    char pass[32];
    char role[32];
} UserAccount;

typedef struct {
    int default_split_mode;  /* 0=按住宿天数, 1=按成员用电度数 */
    int remind_before_days;  /* 临近截止提醒提前天数，默认 3 */
    int auto_notice;         /* 启动与出账后自动扫描提醒，默认 1 */
} SysSettings;

extern UserAccount g_users[MAX_USERS];
extern int g_user_count;
extern SysSettings g_settings;

int  settings_load(const char *path);
int  settings_save(const char *path);
     /* 加载/保存 settings.txt：分摊方式|临近截止提前天数|自动提醒开关 */

const SysSettings *settings_get(void);
     /* 返回当前设置只读指针 */

int  settings_set(int split_mode, int remind_days, int auto_notice);
     /* 校验并更新系统设置，立即写回 settings.txt；OK/ERR */

int  settings_load_users(const char *path);
int  settings_save_users(const char *path);
     /* 加载/保存 users.txt：用户名|密码|角色 */

int  settings_find_user(const char *user);
     /* 返回用户下标，-1=不存在 */

int  settings_change_password(const char *user, const char *old_pass,
                              const char *new_pass);
     /* 校验旧密码与新密码长度(>=6)，更新并立即写回 users.txt；OK/ERR */

const char *settings_split_name(int mode);
     /* 「住宿天数」/「用电度数」 */

#endif
