#ifndef MEMBER_H
#define MEMBER_H

#include "defs.h"

void member_menu(void);
int  member_add(const Member *m);
     /* 返回 OK；学号重复、房号不存在、入住/退宿日非法返回 ERR */
int  member_update(const Member *m);
     /* 按 m->student_id 定位；返回 OK；不存在或新日期/房号非法返回 ERR */
int  member_delete(const char *student_id);
     /* 返回 OK；该生当月已出账时返回 ERR */
void member_list(const char *room_no);
     /* room_no=NULL 表示列出全部 */

#endif
