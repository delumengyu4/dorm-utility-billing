#include "member.h"
#include "common.h"
#include "lookup.h"
#include "storage.h"

#include <stdio.h>
#include <string.h>

int member_add(const Member *m)
{
    int dim;
    if (m == NULL) {
        printf("错误：成员数据为空。\n");
        return ERR;
    }
    if (m->student_id[0] == '\0' || m->name[0] == '\0' || m->room_no[0] == '\0') {
        printf("错误：学号、姓名、房号不能为空。\n");
        return ERR;
    }
    if (find_member_index(m->student_id) >= 0) {
        printf("错误：学号 %s 已存在。\n", m->student_id);
        return ERR;
    }
    if (find_room_index(m->room_no) < 0) {
        printf("错误：房号 %s 不存在。\n", m->room_no);
        return ERR;
    }
    dim = 31;
    if (stay_days(m, dim) < 0) {
        printf("错误：入住/退宿日非法（入住 1~31，退宿 0 表示住到月底且不得早于入住日）。\n");
        return ERR;
    }
    if (member_count >= MAX_MEMBERS) {
        printf("错误：成员数量已达上限 %d。\n", MAX_MEMBERS);
        return ERR;
    }
    members[member_count++] = *m;
    return OK;
}

int member_update(const Member *m)
{
    int idx;
    if (m == NULL) {
        printf("错误：成员数据为空。\n");
        return ERR;
    }
    idx = find_member_index(m->student_id);
    if (idx < 0) {
        printf("错误：学号 %s 不存在。\n", m->student_id);
        return ERR;
    }
    if (m->name[0] == '\0' || m->room_no[0] == '\0') {
        printf("错误：姓名、房号不能为空。\n");
        return ERR;
    }
    if (find_room_index(m->room_no) < 0) {
        printf("错误：房号 %s 不存在。\n", m->room_no);
        return ERR;
    }
    if (stay_days(m, 31) < 0) {
        printf("错误：入住/退宿日非法。\n");
        return ERR;
    }
    members[idx] = *m;
    return OK;
}

int member_delete(const char *student_id)
{
    int idx, i;
    if (student_id == NULL) {
        return ERR;
    }
    idx = find_member_index(student_id);
    if (idx < 0) {
        printf("错误：学号 %s 不存在。\n", student_id);
        return ERR;
    }
    for (i = 0; i < bill_count; i++) {
        if (strcmp(bills[i].student_id, student_id) == 0) {
            printf("错误：该生 %d%02d 账期已出账，不能删除。\n", bills[i].month / 100, bills[i].month % 100);
            return ERR;
        }
    }
    for (i = idx; i < member_count - 1; i++) {
        members[i] = members[i + 1];
    }
    member_count--;
    return OK;
}

void member_list(const char *room_no)
{
    int i, shown = 0;
    print_title("成员档案列表");
    if (room_no != NULL && find_room_index(room_no) < 0) {
        printf("错误：房间 %s 不存在。\n", room_no);
        return;
    }
    printf("学号          姓名          房号        入住日  退宿日(0=月底)\n");
    printf("----------------------------------------------------------------\n");
    for (i = 0; i < member_count; i++) {
        if (room_no != NULL && strcmp(members[i].room_no, room_no) != 0) {
            continue;
        }
        printf("%-14s %-14s %-12s %-6d %d\n", members[i].student_id, members[i].name,
               members[i].room_no, members[i].check_in_day, members[i].check_out_day);
        shown++;
    }
    printf("合计：%d 人\n", shown);
}

void member_menu(void)
{
    Member m;
    char student_id[20], room_no[16];
    int choice;
    for (;;) {
        print_title("成员档案维护");
        printf("1. 新增成员   2. 修改成员   3. 删除成员   4. 成员列表   0. 返回\n");
        choice = read_int("请选择：", 0, 4);
        if (choice == 0) {
            break;
        }
        if (choice == 4) {
            read_str("输入房号（4位数字，留空列出全部）：", room_no, sizeof(room_no));
            member_list(room_no[0] ? room_no : NULL);
            pause_screen();
            continue;
        }
        if (choice == 3) {
            read_str("输入要删除的学号：", student_id, sizeof(student_id));
            if (member_delete(student_id) == OK) {
                printf("删除成功。\n");
                save_all();
            }
            pause_screen();
            continue;
        }
        memset(&m, 0, sizeof(m));
        if (choice == 2) {
            read_str("输入要修改的学号：", m.student_id, sizeof(m.student_id));
            if (find_member_index(m.student_id) < 0) {
                printf("错误：学号 %s 不存在。\n", m.student_id);
                pause_screen();
                continue;
            }
        } else {
            read_str("输入学号：", m.student_id, sizeof(m.student_id));
        }
        read_str("输入姓名：", m.name, sizeof(m.name));
        read_str("输入房号（4位数字，如 6648）：", m.room_no, sizeof(m.room_no));
        m.check_in_day = read_int("输入入住日(1~31)：", 1, 31);
        m.check_out_day = read_int("输入退宿日(0=住到月底)：", 0, 31);
        if (choice == 1 ? (member_add(&m) == OK) : (member_update(&m) == OK)) {
            printf("操作成功。\n");
            save_all();
        }
        pause_screen();
    }
}
