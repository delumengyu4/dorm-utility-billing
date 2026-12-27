#ifndef PAYMENT_H
#define PAYMENT_H

#include "defs.h"

long payment_billed_room_month(const char *room_no, int month);
     /* 某宿舍某账期账单应缴总额（分）；房号或账期非法返回 0 */
long payment_paid_room_month(const char *room_no, int month);
     /* 某宿舍某账期累计已缴（分） */
long payment_paid_room(const char *room_no);
     /* 某宿舍所有账期累计已缴（分） */
long payment_due_room_month(const char *room_no, int month);
     /* 某宿舍某账期应缴待结（分）= 应缴 - 已缴，不小于 0 */
long payment_due_room(const char *room_no);
     /* 某宿舍所有账期累计应缴待结（分） */
int  payment_add(int month, const char *room_no, long cents, const char *payer);
     /* 记一笔缴费并立即写回 data/payments.txt；校验房号/账期/金额及累计不超应缴；OK/ERR */

#endif
