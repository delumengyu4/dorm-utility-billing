#ifndef ROOM_H
#define ROOM_H

#include "defs.h"

void room_menu(void);
int  room_add(const Room *r);
     /* 返回 OK；房号或表号重复、楼层<=0 返回 ERR */
int  room_update(const Room *r);
     /* 按 r->room_no 定位；返回 OK；房间不存在或新表号冲突返回 ERR */
int  room_delete(const char *room_no);
     /* 返回 OK；仍有成员、抄表或账单引用时返回 ERR */
void room_list(void);

#endif
