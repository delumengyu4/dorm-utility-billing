#ifndef DATAMAN_H
#define DATAMAN_H

#include "defs.h"

#define MAX_BACKUP_SLOTS 64
#define MASTER_CSV_PATH  "data/iot_store_master.csv"
#define BACKUP_DIR       "data/backup"

int  dataman_export_csv(const char *path);
     /* 全量导出 CSV 主文件（UTF-8 BOM，Excel 可直接打开）；OK/ERR */

int  dataman_import_csv(const char *path);
     /* 从 CSV 主文件导入全部数据，导入前自动做一次 TXT 备份；失败自动回滚；OK/ERR */

int  dataman_export_bills_csv(int month, const char *path);
     /* 单月账单导出为 Excel 可直接打开的 CSV；OK/ERR */

int  dataman_backup_txt(char *out_dir, int size);
     /* 将 data 下全部 .txt 复制到 data/backup/backup_YYYYMMDD_HHMMSS；out_dir 返回目录名 */

int  dataman_restore_txt(const char *dir_name);
     /* 从 data/backup/<dir_name> 恢复全部 TXT 并重载内存；OK/ERR */

int  dataman_list_backups(char out[][64], int max_n);
     /* 列出已有备份目录名（倒序），返回个数 */

const char *dataman_last_error(void);
     /* 最近一次错误说明 */

#endif
