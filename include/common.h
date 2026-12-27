#ifndef COMMON_H
#define COMMON_H

#include "defs.h"

int  read_int(const char *prompt, int min, int max);
     /* 返回 [min,max] 内的合法整数；循环提示直到合法 */
void read_str(const char *prompt, char *buf, int size);
     /* 读入一行并去掉换行；buf 容量 >= size */
int  read_yes_no(const char *prompt);
     /* 返回 1=是, 0=否 */
void pause_screen(void);
void print_title(const char *title);

int  split_fields(char *line, char *fields[], int max_fields);
     /* 按 '|' 原地拆分 line；返回切出的字段数，0/-1 表示空行或超限 */
void cents_to_str(long cents, char *out, int size);
     /* cents>=0 转为 "159.00"；out 容量建议 >= 24 */
int  days_of_month(int month);
     /* month=YYYYMM；返回 28~31，非法月份返回 -1 */
int  month_valid(int month);
     /* 返回 1=合法, 0=非法 */
int  stay_days(const Member *m, int dim);
     /* dim=当月天数；返回住宿天数 >=1，入住/退宿日非法返回 -1 */

#endif
