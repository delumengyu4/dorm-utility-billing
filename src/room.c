#include "room.h"
#include "common.h"
#include "lookup.h"
#include "storage.h"

#include <stdio.h>
#include <string.h>

/* 房号规则：4 位数字 B F SS，B=号楼(1~6)，F=楼层(1~6)，SS=宿舍号(01~99) */
static int room_no_valid(const char *no, int *floor_out)
{
    int i, building, floor, room;
    if (no == NULL || strlen(no) != 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (no[i] < '0' || no[i] > '9') {
            return 0;
        }
    }
    building = no[0] - '0';
    floor = no[1] - '0';
    room = (no[2] - '0') * 10 + (no[3] - '0');
    if (building < 1 || building > 6 || floor < 1 || floor > 6 || room < 1 || room > 99) {
        return 0;
    }
    if (floor_out != NULL) {
        *floor_out = floor;
    }
    return 1;
}

static int meter_conflict(const char *water_meter, const char *elec_meter, int skip_idx)
{
    int i;
    for (i = 0; i < room_count; i++) {
        if (i == skip_idx) {
            continue;
        }
        if (water_meter[0] && (strcmp(rooms[i].water_meter, water_meter) == 0 ||
                              strcmp(rooms[i].elec_meter, water_meter) == 0)) {
            return 1;
        }
        if (elec_meter[0] && (strcmp(rooms[i].water_meter, elec_meter) == 0 ||
                             strcmp(rooms[i].elec_meter, elec_meter) == 0)) {
            return 1;
        }
    }
    return 0;
}

int room_add(const Room *r)
{
    Room item;
    int floor;
    if (r == NULL) {
        printf("错误：房间数据为空。\n");
        return ERR;
    }
    if (!room_no_valid(r->room_no, &floor)) {
        printf("错误：房号须为 4 位数字（如 6648 = 6号楼6层48室，号楼1~6、楼层1~6、宿舍号01~99）。\n");
        return ERR;
    }
    if (find_room_index(r->room_no) >= 0) {
        printf("错误：房号 %s 已存在。\n", r->room_no);
        return ERR;
    }
    if (meter_conflict(r->water_meter, r->elec_meter, -1)) {
        printf("错误：水表号或电表号与其他房间重复。\n");
        return ERR;
    }
    if (room_count >= MAX_ROOMS) {
        printf("错误：房间数量已达上限 %d。\n", MAX_ROOMS);
        return ERR;
    }
    item = *r;
    item.floor = floor;
    rooms[room_count++] = item;
    return OK;
}

int room_update(const Room *r)
{
    Room item;
    int idx, floor;
    if (r == NULL) {
        printf("错误：房间数据为空。\n");
        return ERR;
    }
    idx = find_room_index(r->room_no);
    if (idx < 0) {
        printf("错误：房间 %s 不存在。\n", r->room_no);
        return ERR;
    }
    if (!room_no_valid(r->room_no, &floor)) {
        printf("错误：房号须为 4 位数字（号楼1~6、楼层1~6、宿舍号01~99）。\n");
        return ERR;
    }
    if (meter_conflict(r->water_meter, r->elec_meter, idx)) {
        printf("错误：水表号或电表号与其他房间重复。\n");
        return ERR;
    }
    item = *r;
    item.floor = floor;
    rooms[idx] = item;
    return OK;
}

int room_delete(const char *room_no)
{
    int idx, i;
    if (room_no == NULL) {
        return ERR;
    }
    idx = find_room_index(room_no);
    if (idx < 0) {
        printf("错误：房间 %s 不存在。\n", room_no);
        return ERR;
    }
    for (i = 0; i < member_count; i++) {
        if (strcmp(members[i].room_no, room_no) == 0) {
            printf("错误：房间 %s 仍有成员引用，不能删除。\n", room_no);
            return ERR;
        }
    }
    for (i = 0; i < reading_count; i++) {
        if (readings[i].is_public == 0 && strcmp(readings[i].room_no, room_no) == 0) {
            printf("错误：房间 %s 仍有抄表记录引用，不能删除。\n", room_no);
            return ERR;
        }
    }
    for (i = 0; i < bill_count; i++) {
        if (strcmp(bills[i].room_no, room_no) == 0) {
            printf("错误：房间 %s 仍有账单引用，不能删除。\n", room_no);
            return ERR;
        }
    }
    for (i = idx; i < room_count - 1; i++) {
        rooms[i] = rooms[i + 1];
    }
    room_count--;
    return OK;
}

void room_list(void)
{
    int i;
    print_title("房间档案列表");
    if (room_count == 0) {
        printf("（暂无房间档案）\n");
        return;
    }
    printf("房号        楼层  水表号            电表号\n");
    printf("------------------------------------------------------------\n");
    for (i = 0; i < room_count; i++) {
        printf("%-12s %-4d %-18s %s\n", rooms[i].room_no, rooms[i].floor,
               rooms[i].water_meter, rooms[i].elec_meter);
    }
    printf("合计：%d 间\n", room_count);
}

void room_menu(void)
{
    Room r;
    char room_no[16];
    int choice;
    for (;;) {
        print_title("房间档案维护");
        printf("1. 新增房间   2. 修改房间   3. 删除房间   4. 房间列表   0. 返回\n");
        choice = read_int("请选择：", 0, 4);
        if (choice == 0) {
            break;
        }
        if (choice == 4) {
            room_list();
            pause_screen();
            continue;
        }
        if (choice == 3) {
            read_str("输入要删除的房号（4位数字，如 6648）：", room_no, sizeof(room_no));
            if (room_delete(room_no) == OK) {
                printf("删除成功。\n");
                save_all();
            }
            pause_screen();
            continue;
        }
        memset(&r, 0, sizeof(r));
        read_str(choice == 2 ? "输入要修改的房号（4位数字）："
                             : "输入房号（4位数字，如 6648 = 6号楼6层48室）：",
                 r.room_no, sizeof(r.room_no));
        if (choice == 2 && find_room_index(r.room_no) < 0) {
            printf("错误：房间 %s 不存在。\n", r.room_no);
            pause_screen();
            continue;
        }
        r.floor = 0; /* 楼层由房号第 2 位自动推导 */
        read_str("输入水表号：", r.water_meter, sizeof(r.water_meter));
        read_str("输入电表号：", r.elec_meter, sizeof(r.elec_meter));
        if (choice == 1 ? (room_add(&r) == OK) : (room_update(&r) == OK)) {
            printf("操作成功。\n");
            save_all();
        }
        pause_screen();
    }
}
