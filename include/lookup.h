#ifndef LOOKUP_H
#define LOOKUP_H

#include "defs.h"

int find_room_index(const char *room_no);
     /* 返回下标 >=0，不存在 -1 */
int find_member_index(const char *student_id);
     /* 返回下标 >=0，不存在 -1 */
int find_reading_index(int month, int is_public, int floor, const char *room_no);
     /* 按"账期+表"唯一键查找；返回下标 >=0，不存在 -1 */
int find_bill_index(int month, const char *room_no, const char *student_id);
     /* 按"账期+房号+学号"查找；返回下标 >=0，不存在 -1 */
int count_room_members(const char *room_no);
     /* 返回人数 >=0；房号不存在返回 -1 */
int sum_room_person_days(const char *room_no, int month);
     /* 返回该宿舍本月人天 >=0；房号不存在或日期非法 -1 */
int sum_floor_person_days(int floor, int month);
     /* 返回本层本月人天 >=0；无有效成员或日期非法 -1 */

#endif
