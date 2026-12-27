#ifndef ARREARS_H
#define ARREARS_H

#include "defs.h"

/*
 * 逾期催缴与断电控制模块（规则 R7）
 *   截止日：账期次月 10 日，例如 202611 账单截止 2026-12-10
 *   逾期 1~7 天    -> 第 1 次警告（温馨提醒）
 *   逾期 8~15 天   -> 第 2 次警告（催缴警告）
 *   逾期 >=16 天   -> 第 3 次警告（最后警告）
 *   当前欠费周期累计 3 次警告且仍有逾期欠费 -> 执行断电
 *   全部账期结清 -> 清除本周期警告并自动复电
 */

#define ARREARS_DUE_DAY    10
#define ARREARS_WARN_CUTOFF 3

int  arrears_today(int today);
     /* today>0 且合法时直接返回 today；否则取系统当前日期 YYYYMMDD */
int  arrears_date_to_days(int yyyymmdd);
     /* 1900 年起的累计天数，用于日期差；非法日期返回 -1 */
int  arrears_due_day(int month);
     /* 账期 month(YYYYMM) 的缴费截止日 YYYYMMDD（次月 10 日） */
int  arrears_overdue_days(int month, int today);
     /* 逾期天数；<=0 表示尚未逾期 */
int  arrears_warn_level(int overdue_days);
     /* 0=未达警告, 1/2/3=第几次警告 */

int  arrears_warn_count(const char *room_no);
     /* 某宿舍当前欠费周期已发出的警告次数 */
int  arrears_power_off(const char *room_no);
     /* 1=已断电, 0=正常供电 */
const PowerState *arrears_power_state(const char *room_no);
     /* 供电状态记录指针；未登记返回 NULL */
int  arrears_latest_overdue(const char *room_no, int today, int *out_month, int *out_days);
     /* 最早逾期且未结清账期的逾期天数（无则返回 0），可选输出账期与天数 */

int  arrears_check_room(const char *room_no, int today, int *out_new_warn, int *out_power_change);
     /* 对单个宿舍执行催缴检查：补发应发警告、触发断电或自动复电；OK/ERR */
int  arrears_check_all(int today, int *out_new_warn, int *out_power_change);
     /* 对全部有账单的宿舍执行检查；OK/ERR */
int  arrears_set_power(const char *room_no, int off, const char *reason, int today);
     /* 管理员手动断电/复电，立即写回 data/power.txt；OK/ERR */

#endif
