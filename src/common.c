#include "common.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 丢弃当前输入行剩余字符，防止非法输入造成死循环 */
static void discard_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* 读取一行并去掉行尾 \r\n；返回 0 表示遇到 EOF */
static int read_line(const char *prompt, char *buf, int size)
{
    size_t len;
    if (buf == NULL || size <= 0) {
        return 0;
    }
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buf, size, stdin) == NULL) {
        return 0;
    }
    len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[--len] = '\0';
    }
    if (len == (size_t)(size - 1)) {
        discard_line();
    }
    return 1;
}

int read_int(const char *prompt, int min, int max)
{
    char buf[MAX_LINE];
    char *p, *end;
    long v;
    for (;;) {
        if (!read_line(prompt, buf, (int)sizeof(buf))) {
            return min;
        }
        p = buf;
        while (*p && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            printf("输入不能为空，请重新输入。\n");
            continue;
        }
        errno = 0;
        v = strtol(p, &end, 10);
        while (*end && isspace((unsigned char)*end)) {
            end++;
        }
        if (errno != 0 || *end != '\0' || v < min || v > max) {
            printf("请输入 %d ~ %d 之间的整数。\n", min, max);
            continue;
        }
        return (int)v;
    }
}

void read_str(const char *prompt, char *buf, int size)
{
    if (!read_line(prompt, buf, size) && buf != NULL && size > 0) {
        buf[0] = '\0';
    }
}

int read_yes_no(const char *prompt)
{
    char buf[MAX_LINE];
    for (;;) {
        read_str(prompt, buf, (int)sizeof(buf));
        if (strcmp(buf, "y") == 0 || strcmp(buf, "Y") == 0 ||
            strcmp(buf, "1") == 0 || strcmp(buf, "是") == 0) {
            return 1;
        }
        if (strcmp(buf, "n") == 0 || strcmp(buf, "N") == 0 ||
            strcmp(buf, "0") == 0 || strcmp(buf, "否") == 0) {
            return 0;
        }
        printf("请输入 y/n。\n");
    }
}

void pause_screen(void)
{
    printf("按回车键继续...");
    fflush(stdout);
    discard_line();
}

void print_title(const char *title)
{
    printf("\n==================================================\n");
    printf("  %s\n", title);
    printf("==================================================\n");
}

int split_fields(char *line, char *fields[], int max_fields)
{
    size_t len;
    char *p, *start;
    char *s, *e;
    int count = 0, i;
    if (line == NULL || fields == NULL || max_fields <= 0) {
        return -1;
    }
    len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[--len] = '\0';
    }
    p = line;
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '\0') {
        return 0;
    }
    start = line;
    for (;;) {
        if (*p == '|' || *p == '\0') {
            if (count >= max_fields) {
                return -1;
            }
            fields[count++] = start;
            if (*p == '\0') {
                break;
            }
            *p = '\0';
            start = p + 1;
        }
        p++;
    }
    for (i = 0; i < count; i++) {
        s = fields[i];
        e = s + strlen(s);
        while (e > s && isspace((unsigned char)*(e - 1))) {
            *(--e) = '\0';
        }
        while (*s && isspace((unsigned char)*s)) {
            s++;
        }
        fields[i] = s;
    }
    return count;
}

void cents_to_str(long cents, char *out, int size)
{
    if (out == NULL || size <= 0) {
        return;
    }
    if (cents < 0) {
        cents = 0;
    }
    snprintf(out, (size_t)size, "%ld.%02ld", cents / 100, cents % 100);
}

int days_of_month(int month)
{
    static const int dm[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int y = month / 100;
    int m = month % 100;
    if (y < 1000 || y > 9999 || m < 1 || m > 12) {
        return -1;
    }
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))) {
        return 29;
    }
    return dm[m];
}

int month_valid(int month)
{
    return days_of_month(month) != -1 ? 1 : 0;
}

int stay_days(const Member *m, int dim)
{
    int out_day, days;
    if (m == NULL || dim < 28 || dim > 31) {
        return -1;
    }
    if (m->check_in_day < 1 || m->check_in_day > dim) {
        return -1;
    }
    out_day = m->check_out_day;
    if (out_day == 0) {
        out_day = dim;
    } else if (out_day < m->check_in_day || out_day > dim) {
        return -1;
    }
    days = out_day - m->check_in_day + 1;
    return days >= 1 ? days : -1;
}
