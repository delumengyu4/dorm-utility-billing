#ifndef DEFS_H
#define DEFS_H

/*
 * 宿舍水电费分摊与账单系统 —— 项目约定（实现任务书）
 *
 * 定位：单用户、单机、控制台 C 程序；仅使用 C 标准库，不引入第三方库。
 * 语言范围：C 语言 + 数据结构；不使用数据库、网络、C++/Java/Python。
 * 配套文档：docs/01-系统分析.md（需求与规则）、docs/02-模块划分.md（接口规格）。
 *
 * 统一接口契约：
 *   1. 状态类 int：OK(0) 成功，ERR(-1) 失败；失败时函数内部打印错误原因。
 *   2. 索引类 int：>=0 为数组下标，-1 为未找到。
 *   3. 计数类 int：>=0 为条数/人数/人天，-1 为参数非法或对象不存在。
 *   4. 金额类 long：单位一律为「分」，非负；非法返回 -1。
 *   5. 所有 const T * 入参不被修改；除 storage 模块外，业务模块只改内存数组，
 *      不自行写文件，由 main.c 在每次变更成功后统一调用 save_all()。
 *
 * 业务规则：
 *   R1 账期按月 YYYYMM，月份天数含闰年自动计算。
 *   R2 用量 = 本月读数 - 上月读数；为负判为抄表异常，拒绝出账。
 *   R3 水统一单价 3.50 元/吨；电按三档阶梯累计：
 *      0-150 度 0.55 元，151-300 度 0.65 元，>300 度 0.85 元；档位可配置。
 *   R4 房号 4 位数字 BFSS：B=号楼(1~6)，F=楼层(1~6)，SS=宿舍号(01~99)，
 *      楼层由房号第 2 位自动推导；宿舍水电费由本宿舍自行承担，不设楼层公摊。
 *   R5 个人应缴 = 房间应缴 * 本人住宿天数 / 全房人天总和；
 *      除不尽的余数补给最后一人，保证总额守恒。
 *   R6 「房号 + 月份」为账单唯一键，禁止重复出账；重算前先删除旧账单。
 *   R7 逾期催缴与断电：账期次月 10 日截止；逾期 1~7 / 8~15 / >=16 天分别发第 1/2/3 次
 *      警告；当前欠费周期累计 3 次警告且仍有逾期欠费时断电；全部账期结清自动复电。
 *   R8 成员电费细分：可按成员分别登记当月用电度数（全房度数之和恒等于电表用量），
 *      按度数比例分摊房间电费总额（余数补最后一人）；成员可按各自不同额度缴费，
 *      每笔成员电费缴费同步计入房间缴费流水，保证总额守恒与 R7 断电口径一致。
 *   R9 消息提醒：新账单（按账期聚合 1 条）、临近截止（截止前 N 天且仍有待结）、
 *      未缴费（已逾期且仍有待结）三类提醒按「类型 + 房号 + 账期」幂等生成，支持已读管理。
 *   R10 数据管理：CSV 主文件（UTF-8 BOM，Excel 可直接打开）与 TXT 全量备份双向导入导出；
 *      导入/恢复前自动备份，失败自动回滚。
 *   R11 系统设置：支持修改登录密码（原密码校验、新密码 >=6 位）、设置默认分摊方式
 *      （0=住宿天数 / 1=成员用电度数，未登记度数时回退天数）与临近截止提醒天数。
 *
 * 文件格式：data/ 下 13 个 .txt（含登录账号、提醒与设置），每行一条记录，字段以 '|' 分隔。
 *   rooms.txt         房号|楼层|水表号|电表号
 *   members.txt       学号|姓名|房号|入住日|退宿日(0=住到月底)
 *   readings.txt      账期|0|楼层|房号|水起|水止|电起|电止
 *   prices.txt        水价(分)|档1上限|档1价(分)|档2上限|档2价(分)|档3上限|档3价(分)
 *   bills.txt         账期|房号|学号|姓名|住宿天数|水费(分)|电费(分)|公摊(分,恒0)|总额(分)
 *   payments.txt      账期|房号|已缴金额(分)|缴费时间|缴费人（学生端缴费流水，累计不超应缴）
 *   warnings.txt      警告时间|房号|账期|警告级别|逾期天数|提示内容（当前欠费周期）
 *   power.txt         房号|供电状态(0正常/1断电)|状态变更时间|原因
 *   users.txt         用户名|密码|角色（管理员/学生）
 *   elec_usage.txt    账期|房号|学号|姓名|用电度数（成员电费细分依据）
 *   elec_payments.txt 账期|房号|学号|姓名|缴费金额(分)|缴费时间|缴费人（成员差异化电费缴费）
 *   notices.txt       提醒时间|类型|房号|账期|已读|标题|内容（类型 1/2/3）
 *   settings.txt      默认分摊方式|临近截止提前天数|启动自动提醒开关
 * 另：iot_store_master.csv 为 CSV 主文件（Excel/CSV 导入导出），backup/ 存 TXT 全量备份。
 *
 * 建议实现顺序（自底向上，每步可编译验证）：
 *   common.c -> lookup.c -> storage.c -> room/member/price/reading.c
 *   -> billing.c -> report.c -> payment.c -> arrears.c -> member_elec.c
 *   -> notice.c -> settings.c -> dataman.c -> main.c
 *
 * 编译示例（GCC / MinGW）：
 *   控制台版：gcc -std=c99 -Wall -Iinclude src/common.c src/lookup.c src/storage.c
 *       src/room.c src/member.c src/price.c src/reading.c src/billing.c
 *       src/report.c src/payment.c src/arrears.c src/member_elec.c
 *       src/notice.c src/settings.c src/dataman.c
 *       src/globals.c src/main.c
 *       -o iot-store.exe
 *   图形版：直接运行 build-gui.bat（生成 iot-store-gui.exe）
 *       使用 -municode -mwindows -lcomctl32，入口 src/gui.c，共用 globals.c
 *
 * 验收标准：
 *   1. 退出重启后档案、读数、账单完整保留。
 *   2. 6321 宿舍算例（data/ 中 202611 示例数据即为此算例）：
 *      水 42.00 + 电 102.00 = 144.00 元；
 *      住宿天数 30/30/30/10 时，各人 43.20/43.20/43.20/14.40 元。
 *   3. 任意除不尽分摊，各成员金额之和恒等于房间应缴总额。
 *   4. 读数倒退、房间人数为 0、重复出账均被拦截并给出明确提示。
 *   5. 1000 名成员规模下查询与出账在 1 秒内完成。
 */

#define OK 0
#define ERR (-1)

#define MAX_ROOMS 200
#define MAX_MEMBERS 1000
#define MAX_READINGS 2400
#define MAX_BILLS 12000
#define MAX_PAYMENTS 12000
#define MAX_WARNINGS 12000
#define MAX_TIERS 3
#define MAX_LINE 256

typedef struct {
    char room_no[16];
    int  floor;
    char water_meter[24];
    char elec_meter[24];
} Room;

typedef struct {
    char student_id[20];
    char name[24];
    char room_no[16];
    int  check_in_day;
    int  check_out_day;
} Member;

typedef struct {
    int  month;
    int  is_public;
    int  floor;
    char room_no[16];
    int  water_prev, water_curr;
    int  elec_prev,  elec_curr;
} Reading;

typedef struct {
    long water_price_cents;
    int  tier_limit[MAX_TIERS];
    long tier_price_cents[MAX_TIERS];
} PriceConfig;

typedef struct {
    int  month;
    char room_no[16];
    char student_id[20];
    char name[24];
    int  days;
    long water_cents, elec_cents, public_cents, total_cents;
} BillRecord;

extern Room rooms[MAX_ROOMS];          extern int room_count;
extern Member members[MAX_MEMBERS];    extern int member_count;
extern Reading readings[MAX_READINGS]; extern int reading_count;
extern PriceConfig price;
extern BillRecord bills[MAX_BILLS];    extern int bill_count;

typedef struct {
    int  month;
    char room_no[16];
    long cents;
    char time_str[24];
    char payer[32];
} PaymentRecord;

extern PaymentRecord payments[MAX_PAYMENTS]; extern int payment_count;

typedef struct {
    char time_str[24];
    char room_no[16];
    int  month;
    int  level;          /* 1=温馨提醒, 2=催缴警告, 3=最后警告 */
    int  overdue_days;
    char message[96];
} WarningRecord;

typedef struct {
    char room_no[16];
    int  power_off;      /* 0=正常供电, 1=已断电 */
    char change_time[24];
    char reason[96];
} PowerState;

extern WarningRecord warnings[MAX_WARNINGS]; extern int warning_count;
extern PowerState power_states[MAX_ROOMS];   extern int power_state_count;

#define MAX_ELEC_USAGE    12000
#define MAX_ELEC_PAYMENTS 12000

typedef struct {
    int  month;
    char room_no[16];
    char student_id[20];
    char name[24];
    int  kwh;          /* 成员当月用电度数（非负整数） */
} ElecUsage;

typedef struct {
    int  month;
    char room_no[16];
    char student_id[20];
    char name[24];
    long cents;        /* 该成员实缴电费（分） */
    char time_str[24];
    char payer[32];
} ElecPayment;

extern ElecUsage elec_usages[MAX_ELEC_USAGE];         extern int elec_usage_count;
extern ElecPayment elec_payments[MAX_ELEC_PAYMENTS];  extern int elec_payment_count;

#endif
