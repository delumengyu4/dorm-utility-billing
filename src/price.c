#include "price.h"
#include "common.h"
#include "storage.h"

#include <stdio.h>

int price_validate(const PriceConfig *p)
{
    int i;
    if (p == NULL || p->water_price_cents < 0) {
        return 0;
    }
    if (p->tier_limit[0] <= 0) {
        return 0;
    }
    for (i = 0; i < MAX_TIERS; i++) {
        if (p->tier_price_cents[i] < 0) {
            return 0;
        }
        if (i > 0 && p->tier_limit[i] <= p->tier_limit[i - 1]) {
            return 0;
        }
    }
    return 1;
}

int price_set_water(long price_cents)
{
    if (price_cents < 0) {
        printf("错误：水价不能为负。\n");
        return ERR;
    }
    price.water_price_cents = price_cents;
    return OK;
}

int price_set_tier(int idx, int upper, long price_cents)
{
    PriceConfig backup = price;
    if (idx < 0 || idx >= MAX_TIERS) {
        printf("错误：档位序号非法（0~%d）。\n", MAX_TIERS - 1);
        return ERR;
    }
    if (upper <= 0 || price_cents < 0) {
        printf("错误：档位上限须大于 0，单价不能为负。\n");
        return ERR;
    }
    price.tier_limit[idx] = upper;
    price.tier_price_cents[idx] = price_cents;
    if (!price_validate(&price)) {
        price = backup;
        printf("错误：修改后的档位上限必须严格递增，已取消修改。\n");
        return ERR;
    }
    return OK;
}

void price_show(void)
{
    char buf[24];
    print_title("当前单价与阶梯配置");
    cents_to_str(price.water_price_cents, buf, sizeof(buf));
    printf("水价：%s 元/吨\n", buf);
    cents_to_str(price.tier_price_cents[0], buf, sizeof(buf));
    printf("第 1 档：0 ~ %d 度，%s 元/度\n", price.tier_limit[0], buf);
    cents_to_str(price.tier_price_cents[1], buf, sizeof(buf));
    printf("第 2 档：%d ~ %d 度，%s 元/度\n",
           price.tier_limit[0] + 1, price.tier_limit[1], buf);
    cents_to_str(price.tier_price_cents[2], buf, sizeof(buf));
    printf("第 3 档：超过 %d 度，%s 元/度（无上限）\n", price.tier_limit[1], buf);
}

void price_menu(void)
{
    int choice, idx, upper, cents;
    for (;;) {
        print_title("单价与阶梯配置");
        printf("1. 设置水价   2. 设置阶梯档位   3. 显示当前配置   0. 返回\n");
        choice = read_int("请选择：", 0, 3);
        if (choice == 0) {
            break;
        }
        if (choice == 3) {
            price_show();
            pause_screen();
            continue;
        }
        if (choice == 1) {
            cents = read_int("输入水价（分，如 350 = 3.50 元）：", 0, 1000000);
            if (price_set_water(cents) == OK) {
                printf("设置成功。\n");
                save_all();
            }
        } else {
            idx = read_int("输入档位序号(1~3)：", 1, MAX_TIERS) - 1;
            upper = read_int("输入该档上限度数：", 1, 100000000);
            cents = read_int("输入该档单价（分）：", 0, 1000000);
            if (price_set_tier(idx, upper, cents) == OK) {
                printf("设置成功。\n");
                save_all();
            }
        }
        pause_screen();
    }
}
