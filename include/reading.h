#ifndef READING_H
#define READING_H

#include "defs.h"

void reading_menu(void);
int  reading_validate(const Reading *r);
     /* 返回 OK；读数倒退、房号/楼层不存在、对应账期已出账返回 ERR */
int  reading_add(const Reading *r);
     /* 返回 OK/ERR；同键已存在返回 ERR */
int  reading_update(const Reading *r);
     /* 按 (month,is_public,floor,room_no) 定位；返回 OK/ERR */
int  reading_delete(int month, int is_public, int floor, const char *room_no);
     /* 返回 OK/ERR；对应账期已出账拒绝删除 */
void reading_list(int month);
     /* month=0 表示列出全部账期 */

#endif
