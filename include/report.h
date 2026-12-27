#ifndef REPORT_H
#define REPORT_H

#include "defs.h"

void report_menu(void);
void report_by_month(int month);
     /* 打印整月账单汇总 */
void report_by_room(int month, const char *room_no);
     /* 打印某宿舍当月明细 */
void report_room_summary(const char *room_no);
     /* 只按房号汇总该宿舍所有账期的水费、电费与总费用 */
void report_by_student(const char *student_id);
     /* 打印该生所有历史账期 */
int  report_export_txt(int month, const char *path);
     /* 导出为可打印文本；返回 OK/ERR */

#endif
