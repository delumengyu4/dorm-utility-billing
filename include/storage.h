#ifndef STORAGE_H
#define STORAGE_H

#include "defs.h"

int load_all(void);
     /* 依次加载 10 类业务文件；OK=全部成功，ERR=至少一个异常（仍尽量加载其余） */
int save_all(void);
     /* OK=全部写回成功，ERR=有文件写入失败 */

int load_rooms(const char *path);     int save_rooms(const char *path);
int load_members(const char *path);   int save_members(const char *path);
int load_readings(const char *path);  int save_readings(const char *path);
int load_prices(const char *path);    int save_prices(const char *path);
int load_bills(const char *path);     int save_bills(const char *path);
int load_payments(const char *path);  int save_payments(const char *path);
int load_warnings(const char *path);  int save_warnings(const char *path);
int load_power_states(const char *path); int save_power_states(const char *path);
int load_elec_usages(const char *path);  int save_elec_usages(const char *path);
int load_elec_payments(const char *path); int save_elec_payments(const char *path);
     /* 均返回 OK/ERR；load_* 遇文件不存在视为首次运行，建空表返回 OK，格式错误返回 ERR */

#endif
