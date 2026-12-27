#ifndef NOTICE_H
#define NOTICE_H

#include "defs.h"

#define MAX_NOTICES 4000

#define NOTICE_NEW_BILL  1   /* 新账单提醒 */
#define NOTICE_DUE_SOON  2   /* 临近截止提醒 */
#define NOTICE_UNPAID    3   /* 未缴费提醒 */

typedef struct {
    char time_str[24];
    int  type;              /* 1=新账单, 2=临近截止, 3=未缴费 */
    char room_no[16];       /* 新账单提醒按账期聚合时为空 */
    int  month;
    int  read_flag;         /* 0=未读, 1=已读 */
    char title[64];
    char content[160];
} NoticeRecord;

extern NoticeRecord notices[MAX_NOTICES];
extern int notice_count;

int  notice_load(const char *path);
int  notice_save(const char *path);
     /* 加载/保存 data/notices.txt；文件不存在视为空表返回 OK */

int  notice_add(int type, const char *room_no, int month,
                const char *title, const char *content);
     /* 追加一条提醒并立即写回；OK/ERR */

int  notice_scan(int today, int *out_new);
     /* 按当前账单、缴费与截止日幂等扫描三类提醒：
      *   新账单   = 同一账期首次发现时生成 1 条汇总提醒
      *   临近截止 = 距截止日 1..settings.remind_before_days 天且仍有待结，按房+账期生成
      *   未缴费   = 已逾期且仍有待结，按房+账期生成（同一级别不重复）
      * today=0 表示使用系统当天；out_new 返回本次新增条数；OK/ERR */

int  notice_unread_count(const char *room_no);
     /* 未读条数；room_no 为 NULL 或空串时统计全部 */

int  notice_mark_read_all(const char *room_no);
     /* 将指定宿舍（NULL=全部）的提醒标为已读，返回本次标记条数 */

int  notice_clear_read(void);
     /* 清除已读提醒，返回清除条数；同时写回文件 */

const char *notice_type_name(int type);
     /* 返回「新账单」「临近截止」「未缴费」 */

#endif
