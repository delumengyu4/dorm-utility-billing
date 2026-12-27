#include "defs.h"

/* 全局数据定义，控制台版(main.c)与图形版(gui.c)共用 */
Room rooms[MAX_ROOMS];          int room_count = 0;
Member members[MAX_MEMBERS];    int member_count = 0;
Reading readings[MAX_READINGS]; int reading_count = 0;
PriceConfig price;
BillRecord bills[MAX_BILLS];    int bill_count = 0;
PaymentRecord payments[MAX_PAYMENTS]; int payment_count = 0;
WarningRecord warnings[MAX_WARNINGS]; int warning_count = 0;
PowerState power_states[MAX_ROOMS];   int power_state_count = 0;
ElecUsage elec_usages[MAX_ELEC_USAGE];       int elec_usage_count = 0;
ElecPayment elec_payments[MAX_ELEC_PAYMENTS]; int elec_payment_count = 0;
