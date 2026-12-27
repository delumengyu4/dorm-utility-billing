#include "lookup.h"
#include "common.h"

#include <string.h>

int find_room_index(const char *room_no)
{
    int i;
    if (room_no == NULL) {
        return -1;
    }
    for (i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].room_no, room_no) == 0) {
            return i;
        }
    }
    return -1;
}

int find_member_index(const char *student_id)
{
    int i;
    if (student_id == NULL) {
        return -1;
    }
    for (i = 0; i < member_count; i++) {
        if (strcmp(members[i].student_id, student_id) == 0) {
            return i;
        }
    }
    return -1;
}

int find_reading_index(int month, int is_public, int floor, const char *room_no)
{
    int i;
    if (room_no == NULL) {
        return -1;
    }
    for (i = 0; i < reading_count; i++) {
        if (readings[i].month == month && readings[i].is_public == is_public &&
            readings[i].floor == floor && strcmp(readings[i].room_no, room_no) == 0) {
            return i;
        }
    }
    return -1;
}

int find_bill_index(int month, const char *room_no, const char *student_id)
{
    int i;
    if (room_no == NULL || student_id == NULL) {
        return -1;
    }
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month == month &&
            strcmp(bills[i].room_no, room_no) == 0 &&
            strcmp(bills[i].student_id, student_id) == 0) {
            return i;
        }
    }
    return -1;
}

int count_room_members(const char *room_no)
{
    int i, count = 0;
    if (find_room_index(room_no) < 0) {
        return -1;
    }
    for (i = 0; i < member_count; i++) {
        if (strcmp(members[i].room_no, room_no) == 0) {
            count++;
        }
    }
    return count;
}

int sum_room_person_days(const char *room_no, int month)
{
    int dim = days_of_month(month);
    int i, total = 0;
    if (find_room_index(room_no) < 0 || dim < 0) {
        return -1;
    }
    for (i = 0; i < member_count; i++) {
        if (strcmp(members[i].room_no, room_no) == 0) {
            int d = stay_days(&members[i], dim);
            if (d < 0) {
                return -1;
            }
            total += d;
        }
    }
    return total;
}

int sum_floor_person_days(int floor, int month)
{
    int dim = days_of_month(month);
    int i, total = 0, found = 0;
    if (dim < 0 || floor <= 0) {
        return -1;
    }
    for (i = 0; i < member_count; i++) {
        int ri = find_room_index(members[i].room_no);
        if (ri < 0) {
            return -1;
        }
        if (rooms[ri].floor == floor) {
            int d = stay_days(&members[i], dim);
            if (d < 0) {
                return -1;
            }
            total += d;
            found++;
        }
    }
    return found > 0 ? total : -1;
}
