#include <stdio.h>
#include <stdlib.h>

#include "defs.h"
#include "common.h"
#include "storage.h"
#include "room.h"
#include "member.h"
#include "price.h"
#include "reading.h"
#include "billing.h"
#include "report.h"

/* 全局数据定义在 globals.c，供控制台版与图形版共用 */

void show_main_menu(void)
{
    print_title("宿舍水电费分摊与账单系统");
    printf("  1. 房间档案维护\n");
    printf("  2. 成员档案维护\n");
    printf("  3. 单价与阶梯配置\n");
    printf("  4. 抄表管理与校验\n");
    printf("  5. 生成月度账单\n");
    printf("  6. 删除月度账单\n");
    printf("  7. 账单查询与导出\n");
    printf("  0. 退出\n");
}

static void do_generate_bills(void)
{
    int month = read_int("输入要出账的账期(YYYYMM)：", 100001, 999912);
    int n = generate_month_bills(month);
    if (n >= 0) {
        printf("出账成功：%d%02d 共生成 %d 条个人账单。\n", month / 100, month % 100, n);
        save_all();
    }
    pause_screen();
}

static void do_delete_bills(void)
{
    int month = read_int("输入要删除账单的账期(YYYYMM)：", 100001, 999912);
    if (read_yes_no("确认删除该月全部账单？[y/n] ")) {
        int n = delete_month_bills(month);
        if (n >= 0) {
            printf("已删除 %d 条账单。\n", n);
            save_all();
        }
    }
    pause_screen();
}

int dispatch(int choice)
{
    switch (choice) {
    case 0:
        return 1;
    case 1: room_menu();     break;
    case 2: member_menu();   break;
    case 3: price_menu();    break;
    case 4: reading_menu();  break;
    case 5: do_generate_bills(); break;
    case 6: do_delete_bills();   break;
    case 7: report_menu();   break;
    default:
        printf("错误：无效的菜单编号。\n");
        pause_screen();
        break;
    }
    return 0;
}

int main(void)
{
    int choice;
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    if (load_all() != OK) {
        printf("提示：部分数据文件加载异常，已尽量恢复可用数据。\n");
    }
    for (;;) {
        show_main_menu();
        choice = read_int("请选择：", 0, 7);
        if (dispatch(choice)) {
            break;
        }
    }
    save_all();
    printf("感谢使用，再见！\n");
    return 0;
}
