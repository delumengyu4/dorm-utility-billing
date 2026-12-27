#include "reading.h"
#include "common.h"
#include "lookup.h"
#include "storage.h"

#include <stdio.h>
#include <string.h>

/* 检查任意账期是否已存在该月账单 */
static int month_has_bills(int month)
{
    int i;
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month == month) {
            return 1;
        }
    }
    return 0;
}

int reading_validate(const Reading *r)
{
    int i, ri, floor_found = 0;
    if (r == NULL) {
        printf("错误：抄表数据为空。\n");
        return ERR;
    }
    if (!month_valid(r->month)) {
        printf("错误：账期 %d 非法（格式 YYYYMM）。\n", r->month);
        return ERR;
    }
    if (r->is_public != 0 && r->is_public != 1) {
        printf("错误：是否公共表只能为 0 或 1。\n");
        return ERR;
    }
    if (r->floor <= 0) {
        printf("错误：楼层必须大于 0。\n");
        return ERR;
    }
    if (r->water_prev < 0 || r->water_curr < r->water_prev ||
        r->elec_prev < 0 || r->elec_curr < r->elec_prev) {
        printf("错误：水/电读数倒退或为负，属抄表异常。\n");
        return ERR;
    }
    if (r->is_public == 0) {
        ri = find_room_index(r->room_no);
        if (ri < 0) {
            printf("错误：房间 %s 不存在。\n", r->room_no);
            return ERR;
        }
        if (rooms[ri].floor != r->floor) {
            printf("错误：房间 %s 属于 %d 层，与录入楼层 %d 不符。\n",
                   r->room_no, rooms[ri].floor, r->floor);
            return ERR;
        }
    } else {
        if (strcmp(r->room_no, "PUBLIC") != 0) {
            printf("错误：公共表房号必须填 PUBLIC。\n");
            return ERR;
        }
        for (i = 0; i < room_count; i++) {
            if (rooms[i].floor == r->floor) {
                floor_found = 1;
                break;
            }
        }
        if (!floor_found) {
            printf("错误：%d 层不存在任何房间。\n", r->floor);
            return ERR;
        }
    }
    if (month_has_bills(r->month)) {
        printf("错误：%d%02d 账期已出账，不能录入或修改抄表。\n",
               r->month / 100, r->month % 100);
        return ERR;
    }
    return OK;
}

int reading_add(const Reading *r)
{
    if (reading_validate(r) != OK) {
        return ERR;
    }
    if (find_reading_index(r->month, r->is_public, r->floor, r->room_no) >= 0) {
        printf("错误：该账期的此表读数已存在。\n");
        return ERR;
    }
    if (reading_count >= MAX_READINGS) {
        printf("错误：抄表记录已达上限 %d。\n", MAX_READINGS);
        return ERR;
    }
    readings[reading_count++] = *r;
    return OK;
}

int reading_update(const Reading *r)
{
    int idx;
    if (reading_validate(r) != OK) {
        return ERR;
    }
    idx = find_reading_index(r->month, r->is_public, r->floor, r->room_no);
    if (idx < 0) {
        printf("错误：未找到对应的抄表记录。\n");
        return ERR;
    }
    readings[idx] = *r;
    return OK;
}

int reading_delete(int month, int is_public, int floor, const char *room_no)
{
    int idx, i;
    if (room_no == NULL) {
        return ERR;
    }
    if (month_has_bills(month)) {
        printf("错误：%d%02d 账期已出账，不能删除抄表。\n", month / 100, month % 100);
        return ERR;
    }
    idx = find_reading_index(month, is_public, floor, room_no);
    if (idx < 0) {
        printf("错误：未找到对应的抄表记录。\n");
        return ERR;
    }
    for (i = idx; i < reading_count - 1; i++) {
        readings[i] = readings[i + 1];
    }
    reading_count--;
    return OK;
}

void reading_list(int month)
{
    int i, shown = 0;
    print_title("抄表读数列表");
    printf("账期     类型    楼层  房号         水起   水止   电起   电止\n");
    printf("------------------------------------------------------------------\n");
    for (i = 0; i < reading_count; i++) {
        if (month != 0 && readings[i].month != month) {
            continue;
        }
        printf("%d%02d   %-6s  %-4d %-12s %-6d %-6d %-6d %d\n",
               readings[i].month / 100, readings[i].month % 100,
               readings[i].is_public ? "公共表" : "宿舍表",
               readings[i].floor, readings[i].room_no,
               readings[i].water_prev, readings[i].water_curr,
               readings[i].elec_prev, readings[i].elec_curr);
        shown++;
    }
    printf("合计：%d 条\n", shown);
}

static void input_reading(Reading *r)
{
    int ri;
    memset(r, 0, sizeof(*r));
    r->is_public = 0;
    r->month = read_int("输入账期(YYYYMM)：", 100001, 999912);
    read_str("输入房号（4位数字，如 6648）：", r->room_no, sizeof(r->room_no));
    ri = find_room_index(r->room_no);
    r->floor = ri >= 0 ? rooms[ri].floor : 0;
    r->water_prev = read_int("输入水表起数：", 0, 100000000);
    r->water_curr = read_int("输入水表止数：", 0, 100000000);
    r->elec_prev = read_int("输入电表起数：", 0, 100000000);
    r->elec_curr = read_int("输入电表止数：", 0, 100000000);
}

void reading_menu(void)
{
    Reading r;
    char room_no[16];
    int choice, month, ri, floor;
    for (;;) {
        print_title("抄表管理与校验（按宿舍表独立计费）");
        printf("1. 录入抄表   2. 修改抄表   3. 删除抄表   4. 抄表列表   0. 返回\n");
        choice = read_int("请选择：", 0, 4);
        if (choice == 0) {
            break;
        }
        if (choice == 4) {
            month = read_int("输入账期(0=全部)：", 0, 999912);
            reading_list(month);
            pause_screen();
            continue;
        }
        if (choice == 3) {
            month = read_int("输入账期(YYYYMM)：", 100001, 999912);
            read_str("输入房号（4位数字）：", room_no, sizeof(room_no));
            ri = find_room_index(room_no);
            floor = ri >= 0 ? rooms[ri].floor : 0;
            if (reading_delete(month, 0, floor, room_no) == OK) {
                printf("删除成功。\n");
                save_all();
            }
            pause_screen();
            continue;
        }
        input_reading(&r);
        if (choice == 1 ? (reading_add(&r) == OK) : (reading_update(&r) == OK)) {
            printf("操作成功。\n");
            save_all();
        }
        pause_screen();
    }
}
