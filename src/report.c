#include "report.h"
#include "common.h"
#include "lookup.h"
#include "storage.h"

#include <stdio.h>
#include <string.h>

static void print_header(FILE *fp)
{
    fprintf(fp, "账期     房号        学号          姓名          天数  水费(元)  电费(元)  公摊(元)  总额(元)\n");
    fprintf(fp, "----------------------------------------------------------------------------------------\n");
}

static void print_row(FILE *fp, const BillRecord *b)
{
    char w[24], e[24], p[24], t[24];
    cents_to_str(b->water_cents, w, sizeof(w));
    cents_to_str(b->elec_cents, e, sizeof(e));
    cents_to_str(b->public_cents, p, sizeof(p));
    cents_to_str(b->total_cents, t, sizeof(t));
    fprintf(fp, "%d%02d   %-12s %-14s %-14s %-4d %-9s %-9s %-9s %s\n",
            b->month / 100, b->month % 100, b->room_no, b->student_id,
            b->name, b->days, w, e, p, t);
}

static void print_summary(FILE *fp, long w, long e, long p, long t, int count)
{
    char sw[24], se[24], sp[24], st[24];
    cents_to_str(w, sw, sizeof(sw));
    cents_to_str(e, se, sizeof(se));
    cents_to_str(p, sp, sizeof(sp));
    cents_to_str(t, st, sizeof(st));
    fprintf(fp, "----------------------------------------------------------------------------------------\n");
    fprintf(fp, "合计（%d 条）：水费 %s 元，电费 %s 元，公摊 %s 元，总额 %s 元\n",
            count, sw, se, sp, st);
}

void report_by_month(int month)
{
    int i, shown = 0;
    long w = 0, e = 0, p = 0, t = 0;
    print_title("整月账单汇总");
    if (!month_valid(month)) {
        printf("错误：账期 %d 非法。\n", month);
        return;
    }
    print_header(stdout);
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month != month) {
            continue;
        }
        print_row(stdout, &bills[i]);
        w += bills[i].water_cents;
        e += bills[i].elec_cents;
        p += bills[i].public_cents;
        t += bills[i].total_cents;
        shown++;
    }
    if (shown == 0) {
        printf("（%d%02d 账期暂无账单）\n", month / 100, month % 100);
        return;
    }
    print_summary(stdout, w, e, p, t, shown);
}

void report_by_room(int month, const char *room_no)
{
    int i, shown = 0;
    long w = 0, e = 0, p = 0, t = 0;
    print_title("宿舍当月账单明细");
    if (!month_valid(month) || room_no == NULL) {
        printf("错误：账期或房号非法。\n");
        return;
    }
    printf("房号：%s    账期：%d%02d\n", room_no, month / 100, month % 100);
    print_header(stdout);
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month != month || strcmp(bills[i].room_no, room_no) != 0) {
            continue;
        }
        print_row(stdout, &bills[i]);
        w += bills[i].water_cents;
        e += bills[i].elec_cents;
        p += bills[i].public_cents;
        t += bills[i].total_cents;
        shown++;
    }
    if (shown == 0) {
        printf("（该宿舍本月暂无账单）\n");
        return;
    }
    print_summary(stdout, w, e, p, t, shown);
}

void report_room_summary(const char *room_no)
{
    int i, shown = 0;
    long w = 0, e = 0, p = 0, t = 0;
    print_title("宿舍费用汇总（按房号）");
    if (room_no == NULL || room_no[0] == '\0') {
        printf("错误：请输入房号。\n");
        return;
    }
    printf("房号：%s（全部账期）\n", room_no);
    for (i = 0; i < bill_count; i++) {
        char sw[24], se[24], sp[24], st[24];
        if (strcmp(bills[i].room_no, room_no) != 0) continue;
        cents_to_str(bills[i].water_cents, sw, sizeof(sw));
        cents_to_str(bills[i].elec_cents, se, sizeof(se));
        cents_to_str(bills[i].public_cents, sp, sizeof(sp));
        cents_to_str(bills[i].total_cents, st, sizeof(st));
        printf("  %d%02d  水费 %s 元，电费 %s 元，公摊 %s 元，合计 %s 元\n",
               bills[i].month / 100, bills[i].month % 100, sw, se, sp, st);
        w += bills[i].water_cents;
        e += bills[i].elec_cents;
        p += bills[i].public_cents;
        t += bills[i].total_cents;
        shown++;
    }
    if (shown == 0) {
        printf("（该宿舍暂无账单）\n");
        return;
    }
    print_summary(stdout, w, e, p, t, shown);
}

void report_by_student(const char *student_id)
{
    int i, shown = 0;
    long w = 0, e = 0, p = 0, t = 0;
    print_title("学生历史账单查询");
    if (student_id == NULL) {
        return;
    }
    printf("学号：%s\n", student_id);
    print_header(stdout);
    for (i = 0; i < bill_count; i++) {
        if (strcmp(bills[i].student_id, student_id) != 0) {
            continue;
        }
        print_row(stdout, &bills[i]);
        w += bills[i].water_cents;
        e += bills[i].elec_cents;
        p += bills[i].public_cents;
        t += bills[i].total_cents;
        shown++;
    }
    if (shown == 0) {
        printf("（该生暂无账单）\n");
        return;
    }
    print_summary(stdout, w, e, p, t, shown);
}

int report_export_txt(int month, const char *path)
{
    FILE *fp;
    int i, shown = 0;
    long w = 0, e = 0, p = 0, t = 0;
    if (!month_valid(month) || path == NULL || path[0] == '\0') {
        printf("错误：账期或导出路径非法。\n");
        return ERR;
    }
    fp = fopen(path, "w");
    if (fp == NULL) {
        printf("错误：无法创建导出文件 %s。\n", path);
        return ERR;
    }
    fprintf(fp, "宿舍水电费账单（%d%02d）\n\n", month / 100, month % 100);
    print_header(fp);
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month != month) {
            continue;
        }
        print_row(fp, &bills[i]);
        w += bills[i].water_cents;
        e += bills[i].elec_cents;
        p += bills[i].public_cents;
        t += bills[i].total_cents;
        shown++;
    }
    print_summary(fp, w, e, p, t, shown);
    if (fclose(fp) != 0) {
        printf("错误：关闭导出文件失败。\n");
        return ERR;
    }
    printf("导出成功：%s（%d 条记录）\n", path, shown);
    return OK;
}

void report_menu(void)
{
    int choice, month;
    char room_no[16], student_id[20], path[128], def_path[32];
    for (;;) {
        print_title("账单查询与导出");
        printf("1. 按月汇总   2. 按宿舍明细   3. 按学生历史   4. 导出文本   5. 按房号查宿舍费用   0. 返回\n");
        choice = read_int("请选择：", 0, 5);
        if (choice == 0) {
            break;
        }
        if (choice == 1) {
            month = read_int("输入账期(YYYYMM)：", 100001, 999912);
            report_by_month(month);
        } else if (choice == 2) {
            month = read_int("输入账期(YYYYMM)：", 100001, 999912);
            read_str("输入房号：", room_no, sizeof(room_no));
            report_by_room(month, room_no);
        } else if (choice == 3) {
            read_str("输入学号：", student_id, sizeof(student_id));
            report_by_student(student_id);
        } else if (choice == 5) {
            read_str("输入房号（如 6321）：", room_no, sizeof(room_no));
            report_room_summary(room_no);
        } else {
            month = read_int("输入账期(YYYYMM)：", 100001, 999912);
            snprintf(def_path, sizeof(def_path), "bills_%d%02d.txt", month / 100, month % 100);
            printf("导出路径（直接回车使用默认 %s）：", def_path);
            read_str("", path, sizeof(path));
            report_export_txt(month, path[0] ? path : def_path);
        }
        pause_screen();
    }
}
