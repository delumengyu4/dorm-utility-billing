#ifndef MEMBER_ELEC_H
#define MEMBER_ELEC_H

#include "defs.h"

#define MAX_ELEC_MEMBERS 16
     /* 单宿舍单账期分摊的成员上限（用于栈上输出缓冲） */

int  elec_room_kwh(int month, const char *room_no);
     /* 房间当月电表用电度数 = 电止 - 电起；无有效抄表返回 0 */
long elec_room_fee(int month, const char *room_no);
     /* 房间当月电费总额（分）= 该房该月账单 elec_cents 之和 */
int  elec_room_members(int month, const char *room_no, ElecUsage out[], int max_n);
     /* 按账单顺序返回该房该月成员及度数（无细分记录时 kwh=0）；容量不足返回 ERR */

int  elec_usage_auto_init(int month, const char *room_no);
     /* 按住宿天数把房间总度数分摊给全部成员，写回细分表并立即保存；OK/ERR */
int  elec_usage_set(int month, const char *room_no, const char *student_id, int kwh);
     /* 设置指定成员用电度数，其余成员按原度数比例重新分配剩余度数（总和恒等于房间总度数）；OK/ERR */

int  elec_share_calc(int month, const char *room_no, long out_cents[]);
     /* 按度数比例分摊房间电费总额到各成员（与 elec_room_members 顺序一致），余数补最后一人；返回成员数 */
long elec_share_of(int month, const char *room_no, const char *student_id);
     /* 指定成员当月应缴电费（分）；不存在返回 0 */
long elec_paid_of(int month, const char *room_no, const char *student_id);
     /* 指定成员当月累计已缴电费（分） */
long elec_due_of(int month, const char *room_no, const char *student_id);
     /* 指定成员当月待缴电费（分），不超过房间当前待结金额 */
int  elec_payment_add(int month, const char *room_no, const char *student_id,
                      long cents, const char *payer);
     /* 成员按不同额度缴纳电费，立即写回 elec_payments.txt 并同步计入房间缴费流水；OK/ERR */

#endif
