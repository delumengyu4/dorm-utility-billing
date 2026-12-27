#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#ifndef _WIN32_IE
#define _WIN32_IE 0x0600
#endif

#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <math.h>

#include "defs.h"
#include "common.h"
#include "lookup.h"
#include "storage.h"
#include "room.h"
#include "member.h"
#include "price.h"
#include "reading.h"
#include "billing.h"
#include "report.h"
#include "payment.h"
#include "arrears.h"
#include "member_elec.h"
#include "notice.h"
#include "settings.h"
#include "dataman.h"

/* 表头使用 HDF_OWNERDRAW 自绘，避免视觉样式下背景色消息失效 */

/* 设计基准尺寸，运行时按屏幕等比缩放，保证任意分辨率下不裁切、不重叠 */
#define BASE_W 1500
#define BASE_H 920
#define NAV_W 230
#define TOP_H 84
#define STATUS_H 48
#define CX 254
#define CW 1222
#define NAV_COUNT 14
#define NAV_TOP 112
#define NAV_ITEM_H 44
#define MAX_CTRLS 220
#define TIMER_ANIM 1
#define TIMER_LOGIN 2

#define MAIN_ZOOM 1.25    /* 主界面整体放大系数（字号、控件、图表等比放大） */
#define LOGIN_W 640
#define LOGIN_H 474
#define LOGIN_ZOOM 1.30   /* 登录窗口相对主窗口基准再放大 1.3 倍 */
#define STUDENT_NAV_COUNT 8

/* 玻璃拟态浅色主题：冰雾白底 + 柔和极光光晕 + 半透明磨砂玻璃 + 细白高光描边 */
#define CLR_PRIMARY    RGB(88, 124, 232)
#define CLR_PRIMARY_D  RGB(68, 104, 214)
#define CLR_PRIMARY_H  RGB(112, 146, 244)
#define CLR_INDIGO     RGB(142, 114, 236)
#define CLR_CYAN       RGB(52, 188, 210)
#define CLR_AMBER      RGB(236, 162, 74)
#define CLR_TITLE      RGB(28, 40, 62)
#define CLR_BODY       RGB(72, 90, 118)
#define CLR_MUTED      RGB(132, 150, 178)
#define CLR_LINE       RGB(224, 232, 244)
#define CLR_BORDER     RGB(211, 223, 240)
#define CLR_GLASS_EDGE RGB(255, 255, 255)
#define CLR_BG         RGB(240, 244, 251)
#define CLR_BG_BOT     RGB(229, 237, 248)
#define CLR_PANEL      RGB(255, 255, 255)
#define CLR_PANEL_BOT  RGB(248, 251, 255)
#define CLR_PANEL_HI   RGB(244, 248, 254)
#define CLR_INPUT_BG   RGB(255, 255, 255)
#define CLR_SIDEBAR    RGB(246, 249, 254)
#define CLR_NAV_BOT    RGB(238, 244, 252)
#define CLR_NAV_ACTIVE RGB(255, 255, 255)
#define CLR_NAV_HOVER  RGB(241, 246, 255)
#define CLR_NAV_TEXT   RGB(44, 60, 88)
#define CLR_NAV_MUTED  RGB(126, 144, 172)
#define CLR_BLUE_SOFT  RGB(235, 242, 255)
#define CLR_HOVER      RGB(232, 240, 255)
#define CLR_WHITE      RGB(255, 255, 255)
#define CLR_ROW_ALT    RGB(248, 251, 255)
#define CLR_SHADOW     RGB(216, 226, 242)
#define CLR_DANGER     RGB(228, 88, 112)
#define CLR_UP         RGB(230, 78, 108)
#define CLR_DOWN       RGB(26, 172, 134)
#define CLR_BAR_SOFT   RGB(146, 192, 238)

enum {
    IDC_MONTH = 100, IDC_BTN_GEN, IDC_BTN_FIND, IDC_BTN_DELBILL, IDC_BTN_EXPORT, IDC_BTN_REFRESH,
    IDC_STAT_ROOM, IDC_STAT_MEMBER, IDC_STAT_READ, IDC_STAT_BILL,
    IDC_LV_OVERVIEW, IDC_LV_ROOM, IDC_LV_MEMBER, IDC_LV_READING, IDC_LV_BILLQ,
    IDC_LV_RSUM, IDC_LV_RDET,
    IDC_LV_FMONTH, IDC_LV_FDET,

    IDC_R_NO, IDC_R_WM, IDC_R_EM, IDC_R_ADD, IDC_R_UPD, IDC_R_DEL, IDC_R_CLR,

    IDC_M_SID, IDC_M_NAME, IDC_M_ROOM, IDC_M_IN, IDC_M_OUT,
    IDC_M_ADD, IDC_M_UPD, IDC_M_DEL, IDC_M_CLR,

    IDC_P_WATER, IDC_P_L1, IDC_P_P1, IDC_P_L2, IDC_P_P2, IDC_P_P3,
    IDC_P_SAVE, IDC_P_LOAD,

    IDC_D_MONTH, IDC_D_TYPE, IDC_D_FLOOR, IDC_D_ROOM,
    IDC_D_WP, IDC_D_WC, IDC_D_EP, IDC_D_EC,
    IDC_D_ADD, IDC_D_UPD, IDC_D_DEL, IDC_D_CLR,

    IDC_Q_ROOM, IDC_Q_SID, IDC_Q_SEARCH, IDC_Q_ALL,
    IDC_F_ROOM, IDC_F_SEARCH, IDC_F_CLR,
    IDC_B_ROOM, IDC_B_SEARCH, IDC_B_CLR,
    IDC_LV_BMONTH, IDC_LV_BDET,

    /* 管理员「逾期与断电」页 */
    IDC_AR_ROOM, IDC_AR_CHECK, IDC_AR_CUTOFF, IDC_AR_RESUME,
    IDC_LV_AR_ROOM, IDC_LV_AR_WARN,

    /* 管理员「成员电费」页 */
    IDC_E_ROOM, IDC_E_MONTH, IDC_E_AUTO, IDC_E_SET_KWH,
    IDC_E_SID, IDC_E_KWH, IDC_E_AMT, IDC_E_PAY_FULL, IDC_E_PAY_SUBMIT,
    IDC_LV_ELEC_MEM, IDC_LV_ELEC_PAY,

    /* 管理员「消息提醒 / 数据管理 / 系统设置」页 */
    IDC_N_SCAN, IDC_N_READALL, IDC_N_CLEAR, IDC_LV_NOTICE,
    IDC_DM_EXPORT_CSV, IDC_DM_IMPORT_CSV, IDC_DM_BILLS_CSV,
    IDC_DM_BACKUP, IDC_DM_RESTORE, IDC_LV_BACKUP,
    IDC_ST_SPLIT, IDC_ST_DAYS, IDC_ST_AUTO, IDC_ST_SAVE,
    IDC_ST_USER, IDC_ST_OLD, IDC_ST_NEW, IDC_ST_NEW2, IDC_ST_PASS_SUBMIT,

    /* 学生端独立控件 ID 段 */
    IDC_S_ROOM = 300, IDC_S_MONTH, IDC_S_LV_MEM,
    IDC_S_LV_MONTH, IDC_S_LV_DET,
    IDC_S_PAY_MONTH, IDC_S_PAY_AMT, IDC_S_PAY_FULL, IDC_S_PAY_SUBMIT, IDC_S_LV_PAY,
    IDC_S_PAY_ALL, IDC_S_AR_REFRESH, IDC_S_LV_WARN,
    IDC_S_E_MONTH = 350, IDC_S_E_SID, IDC_S_E_KWH, IDC_S_E_AMT,
    IDC_S_E_AUTO, IDC_S_E_SET_KWH, IDC_S_E_PAY_FULL, IDC_S_E_PAY_SUBMIT,
    IDC_S_LV_ELEC_MEM, IDC_S_LV_ELEC_PAY,
    IDC_S_N_SCAN = 360, IDC_S_N_READALL, IDC_S_LV_NOTICE,
    IDC_S_PW_OLD, IDC_S_PW_NEW, IDC_S_PW_NEW2, IDC_S_PW_SUBMIT,

    IDC_LOGOUT = 299,
    IDC_L_USER = 401, IDC_L_PASS, IDC_L_LOGIN = IDOK, IDC_L_CANCEL = IDCANCEL
};

typedef struct {
    HWND hwnd;
    int  tab;
    int  x, y, w, h;   /* 基准坐标，用于按钮悬停命中测试 */
} Ctrl;

static HINSTANCE g_hInst = NULL;
static HWND g_hwnd = NULL;
static HWND g_login_hwnd = NULL;
static int g_winw = BASE_W;
static int g_win_h = BASE_H;
static double g_scale = 1.0;
static double g_base_scale = 1.0;
static int g_is_student = 0;

static HFONT g_font = NULL;
static HFONT g_font_title = NULL;
static HFONT g_font_sub = NULL;
static HFONT g_font_h = NULL;
static HFONT g_font_num = NULL;
static HFONT g_font_stat = NULL;
static HFONT g_font_small = NULL;
static HFONT g_font_btn = NULL;
static HFONT g_font_logo = NULL;
static HBRUSH g_br_input = NULL;
static HBRUSH g_br_bg = NULL;
static HBRUSH g_br_panel = NULL;
static HDC g_memdc = NULL;
static HBITMAP g_membmp = NULL;
static int g_memw = 0;
static int g_memh = 0;
static HDC g_l_memdc = NULL;
static HBITMAP g_l_membmp = NULL;
static int g_l_memw = 0;
static int g_l_memh = 0;
/* 静态背景缓存：光晕与渐变只生成一次，每帧一次 BitBlt 拷贝 */
static HDC g_bgdc = NULL;
static HBITMAP g_bgbmp = NULL;
static int g_bgw = 0;
static int g_bgh = 0;
static HDC g_l_bgdc = NULL;
static HBITMAP g_l_bgbmp = NULL;
static int g_l_bgw = 0;
static int g_l_bgh = 0;
/* GDI 画刷缓存：避免在渐变逐行绘制中反复 CreateSolidBrush / DeleteObject */
#define BRUSH_CACHE_MAX 1024
static HBRUSH g_brush_cache[BRUSH_CACHE_MAX];
static COLORREF g_brush_rgb[BRUSH_CACHE_MAX];
static int g_brush_count = 0;

static Ctrl g_ctrls[MAX_CTRLS];
static int g_ctrl_count = 0;
static int g_cur_tab = 0;

/* 动画状态：时间驱动，按真实经过时间插值，掉帧也不变速 */
#define ANIM_INTERVAL   16
#define ANIM_NAV_DUR    260
#define ANIM_ENTER_DUR  420
#define ANIM_STATUS_DUR 480
#define ANIM_LOGIN_DUR  2600

static wchar_t g_status[256] = L"";
static int g_hover_nav = -1;
static double g_ind_y = NAV_TOP;
static double g_ind_from = NAV_TOP;
static double g_ind_to = NAV_TOP;
static ULONGLONG g_ind_t0 = 0;
static ULONGLONG g_anim_t0 = 0;
static ULONGLONG g_status_t0 = 0;
static ULONGLONG g_hover_t0 = 0;
static char g_find_anim_room[16] = "";
static char g_bal_anim_room[16] = "";
/* 按钮悬停淡入淡出 */
static ULONGLONG g_btn_t0 = 0;
static int g_btn_hover_on = 0;
static int g_btn_fade_old = 0;
static int g_btn_fade_new = 0;
static int g_hover_btn = 0;          /* 主窗口当前悬停按钮的控件 ID */
static int g_login_hover_btn = 0;    /* 登录窗口当前悬停按钮的控件 ID */
static WNDPROC g_old_edit_proc = NULL;

/* 登录状态 */
static int g_login_ok = 0;
static ULONGLONG g_login_t0 = 0;
static int g_login_shake = 0;
static wchar_t g_login_err[128] = L"";
static wchar_t g_user_name[64] = L"admin";
static wchar_t g_user_role[64] = L"管理员";
static wchar_t g_login_last_user[64] = L"admin";
static int g_logout_requested = 0;

/* 房号查询汇总金额（分） */
static long g_q_water = 0;
static long g_q_elec = 0;
static long g_q_total = 0;

/* 查找与月份对比模块状态 */
#define MAX_FIND_MONTHS 64
#define CHART_MONTHS 6
typedef struct {
    int  month;
    char room_no[16];
    int  count;
    long water, elec, total;
    long diff;          /* 较上一账期增减（分） */
    int  has_prev;      /* 是否存在上一账期 */
} FindMonth;
static FindMonth g_find_months[MAX_FIND_MONTHS];
static int g_find_n = 0;
static int g_find_cur = -1;       /* 当前（最新）账期在 g_find_months 中的下标 */
static long g_find_water = 0;
static long g_find_elec = 0;
static long g_find_total = 0;
static long g_find_diff = 0;
static int  g_find_has_prev = 0;
static wchar_t g_find_room[16] = L"6321";
static wchar_t g_find_month_label[16] = L"--";
static wchar_t g_find_tip[256] = L"";

/* 余额查询模块状态（纯查询：应缴待结 = 已出账账单总额，不新增数据文件） */
#define MAX_BAL_MONTHS 64
typedef struct {
    int  month;
    int  count;
    long water, elec, total;
} BalMonth;
static BalMonth g_bal_months[MAX_BAL_MONTHS];
static int g_bal_n = 0;
static long g_bal_cur_total = 0;
static long g_bal_all_total = 0;
static long g_bal_cur_avg = 0;
static int  g_bal_cur_count = 0;
static wchar_t g_bal_room[16] = L"6321";
static wchar_t g_bal_month_label[16] = L"--";
static wchar_t g_bal_tip[256] = L"";

/* 学生端状态：当前查看房号、账期、费用与待结金额（分） */
static char g_s_room[16] = "6321";
static int  g_s_month = 202611;
static long g_s_water = 0, g_s_elec = 0, g_s_total = 0;
static long g_s_paid = 0, g_s_due = 0;
static long g_s_all_billed = 0, g_s_all_paid = 0, g_s_all_due = 0;
static int  g_s_members = 0, g_s_month_count = 0;
static wchar_t g_s_tip[256] = L"";
static wchar_t g_s_pay_tip[256] = L"";

/* 逾期警告与断电状态 */
static int  g_ar_off_count = 0;
static int  g_ar_overdue_count = 0;
static int  g_ar_warn_count = 0;
static long g_ar_due_total = 0;
static wchar_t g_ar_tip[256] = L"";
static int  g_s_warn_count = 0;
static int  g_s_overdue_days = 0;
static int  g_s_overdue_month = 0;
static int  g_s_power_off = 0;
static wchar_t g_s_ar_tip[256] = L"";
static wchar_t g_s_power_badge[48] = L"正常供电";

/* 成员电费细分与饼图状态（管理员端与学生端共用） */
typedef struct {
    char student_id[20];
    char name[24];
    int  days;
    int  kwh;
    long share;
    long paid;
    long due;
} ElecRow;
static ElecRow g_elec_rows[MAX_ELEC_MEMBERS];
static int  g_elec_n = 0;
static int  g_elec_kwh_total = 0;
static long g_elec_fee_total = 0;
static long g_elec_paid_total = 0;
static wchar_t g_elec_room[16] = L"6321";
static wchar_t g_elec_month_label[16] = L"--";
static wchar_t g_elec_tip[256] = L"";

/* 消息提醒 / 数据管理 / 系统设置页状态 */
static int g_notice_total = 0, g_notice_unread = 0;
static int g_notice_new = 0, g_notice_due = 0, g_notice_unpaid = 0;
static wchar_t g_dm_tip[512] = L"";
static wchar_t g_st_tip[256] = L"";
static int g_backup_count = 0;

/* ---------- 自适应缩放 ---------- */

static int sx(int x) { return (int)(x * g_scale + 0.5); }
static int sy(int y) { return (int)(y * g_scale + 0.5); }
static int ix(int x) { return (int)(x / g_scale + 0.5); }
static int iy(int y) { return (int)(y / g_scale + 0.5); }

static void round_box_px(HDC hdc, int x, int y, int w, int h, int r, COLORREF color);

/* ---------- 编码与格式化工具 ---------- */

static void u8_to_w(const char *s, wchar_t *out, int cap)
{
    out[0] = 0;
    if (s == NULL || cap <= 0) return;
    MultiByteToWideChar(CP_UTF8, 0, s, -1, out, cap);
    out[cap - 1] = 0;
}

static void w_to_u8(const wchar_t *s, char *out, int cap)
{
    out[0] = 0;
    if (s == NULL || cap <= 0) return;
    WideCharToMultiByte(CP_UTF8, 0, s, -1, out, cap, NULL, NULL);
    out[cap - 1] = 0;
}

static void money_str(long cents, wchar_t *buf, int cap)
{
    if (cents < 0) {
        swprintf(buf, cap, L"-%.2f", -cents / 100.0);
    } else {
        swprintf(buf, cap, L"%.2f", cents / 100.0);
    }
}

static void start_anim(void)
{
    if (g_hwnd != NULL) SetTimer(g_hwnd, TIMER_ANIM, ANIM_INTERVAL, NULL);
}

/* 缓动曲线：起步快、收尾柔，视觉上比匀速与线性衰减更顺滑 */
static double ease_out_cubic(double t)
{
    double u;
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;
    u = 1.0 - t;
    return 1.0 - u * u * u;
}

static double anim_progress(ULONGLONG t0, int dur_ms)
{
    ULONGLONG now = GetTickCount64();
    if (now <= t0) return 0.0;
    return (double)(now - t0) / (double)dur_ms;
}

static COLORREF lerp_color(COLORREF a, COLORREF b, double t)
{
    int r = (int)(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t + 0.5);
    int g = (int)(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t + 0.5);
    int bl = (int)(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t + 0.5);
    return RGB(r, g, bl);
}

/* 取指定控件当前的悬停强度（0..1），实现按钮柔和过渡 */
static double button_hover_alpha(int ctl_id)
{
    double p = ease_out_cubic(anim_progress(g_btn_t0, 150));
    if (g_btn_hover_on) {
        if (ctl_id == g_btn_fade_new) return p;
        return (ctl_id == g_btn_fade_old) ? (1.0 - p) : 0.0;
    }
    if (ctl_id == g_btn_fade_old) return 1.0 - p;
    return 0.0;
}

/* 画刷缓存：渐变按行复用同色画刷，避免每帧成百上千次 GDI 对象创建 */
static HBRUSH cached_brush(COLORREF c)
{
    int i;
    for (i = 0; i < g_brush_count; i++) {
        if (g_brush_rgb[i] == c) return g_brush_cache[i];
    }
    if (g_brush_count < BRUSH_CACHE_MAX) {
        HBRUSH br = CreateSolidBrush(c);
        g_brush_rgb[g_brush_count] = c;
        g_brush_cache[g_brush_count] = br;
        g_brush_count++;
        return br;
    }
    return (HBRUSH)GetStockObject(WHITE_BRUSH);
}

static void invalidate_base(int x, int y, int w, int h)
{
    RECT rc = { sx(x), sy(y), sx(x + w), sy(y + h) };
    if (g_hwnd != NULL) InvalidateRect(g_hwnd, &rc, FALSE);
}

static void set_status(const wchar_t *msg)
{
    wcsncpy(g_status, msg, 255);
    g_status[255] = 0;
    g_status_t0 = GetTickCount64();
    if (g_hwnd != NULL) {
        invalidate_base(0, BASE_H - STATUS_H, BASE_W, STATUS_H);
        start_anim();
    }
}

static void start_indicator(int target)
{
    g_ind_from = g_ind_y;
    g_ind_to = (double)target;
    g_ind_t0 = GetTickCount64();
    start_anim();
}

static void ensure_buffer(HDC hdc, int w, int h, HDC *pdc, HBITMAP *pbmp, int *pw, int *ph)
{
    if (*pdc != NULL && *pw == w && *ph == h) return;
    if (*pbmp != NULL) DeleteObject(*pbmp);
    if (*pdc != NULL) DeleteDC(*pdc);
    *pdc = CreateCompatibleDC(hdc);
    *pbmp = CreateCompatibleBitmap(hdc, w, h);
    if (*pdc != NULL && *pbmp != NULL) {
        SelectObject(*pdc, *pbmp);
        *pw = w;
        *ph = h;
    } else {
        *pw = 0;
        *ph = 0;
    }
}

static void paint_backdrop_static(HDC hdc);

static void fill_backdrop(HDC hdc)
{
    if (g_bgdc != NULL && g_bgw > 0 && g_bgh > 0) {
        BitBlt(hdc, 0, 0, g_bgw, g_bgh, g_bgdc, 0, 0, SRCCOPY);
    } else {
        paint_backdrop_static(hdc);
    }
}

static void ensure_backdrop(HDC hdc, int w, int h)
{
    if (g_bgdc != NULL && g_bgw == w && g_bgh == h) return;
    ensure_buffer(hdc, w, h, &g_bgdc, &g_bgbmp, &g_bgw, &g_bgh);
    if (g_bgdc != NULL && g_bgbmp != NULL) {
        paint_backdrop_static(g_bgdc);
    }
}

/* 双缓冲上屏前排除不透明子控件（输入框/按钮/表格），防止 BitBlt 覆盖它们；
   透明 STATIC 标签不排除，由父窗口重绘其背景，避免切页签后残留旧文字 */
static void exclude_children(HDC hdc, HWND parent)
{
    HWND child = GetWindow(parent, GW_CHILD);
    while (child != NULL) {
        if (IsWindowVisible(child)) {
            wchar_t cls[64];
            GetClassNameW(child, cls, 64);
            if (wcscmp(cls, L"STATIC") != 0) {
                RECT cr;
                GetWindowRect(child, &cr);
                MapWindowPoints(NULL, parent, (POINT *)&cr, 2);
                ExcludeClipRect(hdc, cr.left, cr.top, cr.right, cr.bottom);
            }
        }
        child = GetWindow(child, GW_HWNDNEXT);
    }
}

/* ---------- 账号文件（由 settings 模块统一读写） ---------- */

static void load_users(void)
{
    settings_load_users("data/users.txt");
}

/* ---------- 控件创建与表单读写 ---------- */

/* 自绘磨砂白输入框：细冷灰描边，聚焦时柔蓝光环 */
static LRESULT CALLBACK ModernEditProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_PAINT) {
        LRESULT ret = CallWindowProcW(g_old_edit_proc, hwnd, msg, wParam, lParam);
        RECT rc;
        HDC hdc = GetDC(hwnd);
        if (hdc != NULL) {
            int focused = (GetFocus() == hwnd);
            HPEN pen, oldpen;
            HBRUSH oldbr;
            int rad = sx(9);
            GetClientRect(hwnd, &rc);
            oldbr = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
            if (focused) {
                pen = CreatePen(PS_SOLID, sx(3), RGB(218, 230, 255));
                oldpen = (HPEN)SelectObject(hdc, pen);
                RoundRect(hdc, -1, -1, rc.right, rc.bottom, rad + 1, rad + 1);
                SelectObject(hdc, oldpen);
                DeleteObject(pen);
            }
            pen = CreatePen(PS_SOLID, 1, focused ? CLR_PRIMARY : CLR_BORDER);
            oldpen = (HPEN)SelectObject(hdc, pen);
            RoundRect(hdc, 0, 0, rc.right - 1, rc.bottom - 1, rad, rad);
            SelectObject(hdc, oldbr);
            SelectObject(hdc, oldpen);
            DeleteObject(pen);
            ReleaseDC(hwnd, hdc);
        }
        return ret;
    } else if (msg == WM_ERASEBKGND) {
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect((HDC)wParam, &rc, g_br_input);
        return 1;
    } else if (msg == WM_SETFOCUS || msg == WM_KILLFOCUS) {
        LRESULT ret = CallWindowProcW(g_old_edit_proc, hwnd, msg, wParam, lParam);
        InvalidateRect(hwnd, NULL, FALSE);
        return ret;
    }
    return CallWindowProcW(g_old_edit_proc, hwnd, msg, wParam, lParam);
}

static void modern_edit(HWND h)
{
    if (h == NULL) return;
    if (g_old_edit_proc == NULL) {
        g_old_edit_proc = (WNDPROC)GetWindowLongPtrW(h, GWLP_WNDPROC);
    }
    SetWindowLongPtrW(h, GWLP_WNDPROC, (LONG_PTR)ModernEditProc);
    SendMessageW(h, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                 MAKELONG(sx(10), sx(8)));
}

/* 静态标签透明背景：阻止控件用窗口类画刷擦除下层玻璃卡片 */
static LRESULT CALLBACK LabelProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_ERASEBKGND) return 1;
    return CallWindowProcW((WNDPROC)GetWindowLongPtrW(hwnd, GWLP_USERDATA),
                           hwnd, msg, wParam, lParam);
}

static HWND add_ctrl(const wchar_t *cls, const wchar_t *text, DWORD style,
                     int x, int y, int width, int height, int id, int tab)
{
    HWND h = CreateWindowExW(0, cls, text, WS_CHILD | style,
                             sx(x), sy(y), sx(width), sy(height),
                             g_hwnd, (HMENU)(INT_PTR)id, g_hInst, NULL);
    if (h != NULL) {
        if (wcscmp(cls, L"STATIC") == 0) {
            WNDPROC oldproc = (WNDPROC)GetWindowLongPtrW(h, GWLP_WNDPROC);
            SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)oldproc);
            SetWindowLongPtrW(h, GWLP_WNDPROC, (LONG_PTR)LabelProc);
        }
        if (g_font != NULL) SendMessageW(h, WM_SETFONT, (WPARAM)g_font, TRUE);
        if (wcscmp(cls, L"BUTTON") == 0) {
            if (g_font_btn != NULL) SendMessageW(h, WM_SETFONT, (WPARAM)g_font_btn, TRUE);
        } else if (wcscmp(cls, L"EDIT") == 0) {
            modern_edit(h);
        }
        if (g_ctrl_count < MAX_CTRLS) {
            g_ctrls[g_ctrl_count].hwnd = h;
            g_ctrls[g_ctrl_count].tab = tab;
            g_ctrls[g_ctrl_count].x = x;
            g_ctrls[g_ctrl_count].y = y;
            g_ctrls[g_ctrl_count].w = width;
            g_ctrls[g_ctrl_count].h = height;
            g_ctrl_count++;
        }
        if (tab != -1 && tab != g_cur_tab) ShowWindow(h, SW_HIDE);
    }
    return h;
}

static HWND add_label(const wchar_t *text, int x, int y, int w, int tab)
{
    return add_ctrl(L"STATIC", text, SS_LEFT | SS_NOPREFIX, x, y, w, 26, 0, tab);
}

static HWND add_edit(int id, int x, int y, int w, int tab)
{
    return add_ctrl(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL,
                    x, y, w, 36, id, tab);
}

static HWND add_button(int id, const wchar_t *text, int x, int y, int w, int tab)
{
    return add_ctrl(L"BUTTON", text, BS_OWNERDRAW | WS_TABSTOP,
                    x, y, w, 38, id, tab);
}

static void get_edit_a(int id, char *buf, int cap)
{
    wchar_t wbuf[256];
    wbuf[0] = 0;
    GetDlgItemTextW(g_hwnd, id, wbuf, 256);
    w_to_u8(wbuf, buf, cap);
}

static int get_edit_int(int id)
{
    wchar_t wbuf[64];
    wbuf[0] = 0;
    GetDlgItemTextW(g_hwnd, id, wbuf, 64);
    return _wtoi(wbuf);
}

static void set_edit_int(int id, int v)
{
    wchar_t wbuf[32];
    swprintf(wbuf, 32, L"%d", v);
    SetDlgItemTextW(g_hwnd, id, wbuf);
}

/* ---------- ListView 辅助 ---------- */

/* 表头子类化：完全自绘浅色磨砂表头，绕开视觉样式忽略背景色消息的局限 */
static LRESULT CALLBACK HeaderProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_ERASEBKGND) {
        RECT rc;
        HBRUSH br;
        GetClientRect(hwnd, &rc);
        br = CreateSolidBrush(CLR_PANEL_HI);
        FillRect((HDC)wParam, &rc, br);
        DeleteObject(br);
        return 1;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc;
        HBRUSH br;
        int cnt, i;
        GetClientRect(hwnd, &rc);
        br = CreateSolidBrush(CLR_PANEL_HI);
        FillRect(hdc, &rc, br);
        DeleteObject(br);
        rc.top = rc.bottom - 1;
        br = CreateSolidBrush(CLR_BORDER);
        FillRect(hdc, &rc, br);
        DeleteObject(br);
        cnt = (int)SendMessageW(hwnd, HDM_GETITEMCOUNT, 0, 0);
        for (i = 0; i < cnt; i++) {
            HDITEMW hi;
            RECT ir, tr;
            wchar_t buf[128];
            HFONT old;
            memset(&hi, 0, sizeof(hi));
            hi.mask = HDI_TEXT;
            hi.pszText = buf;
            hi.cchTextMax = 128;
            if (!SendMessageW(hwnd, HDM_GETITEMW, i, (LPARAM)&hi)) continue;
            if (!SendMessageW(hwnd, HDM_GETITEMRECT, i, (LPARAM)&ir)) continue;
            tr = ir;
            tr.left += sx(10);
            old = (HFONT)SelectObject(hdc, g_font_small);
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, CLR_NAV_TEXT);
            DrawTextW(hdc, buf, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            SelectObject(hdc, old);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    return CallWindowProcW((WNDPROC)GetWindowLongPtrW(hwnd, GWLP_USERDATA),
                           hwnd, msg, wParam, lParam);
}

static void lv_setup(HWND lv, const wchar_t *titles[], const int widths[], int n)
{
    int i;
    HWND hdr;
    SendMessageW(lv, LVM_SETEXTENDEDLISTVIEWSTYLE, 0,
                 LVS_EX_DOUBLEBUFFER | LVS_EX_FULLROWSELECT | LVS_EX_LABELTIP);
    SendMessageW(lv, LVM_SETBKCOLOR, 0, CLR_PANEL);
    SendMessageW(lv, LVM_SETTEXTBKCOLOR, 0, CLR_PANEL);
    SendMessageW(lv, LVM_SETTEXTCOLOR, 0, CLR_BODY);
    hdr = (HWND)SendMessageW(lv, LVM_GETHEADER, 0, 0);
    if (hdr != NULL) {
        SetWindowLongW(hdr, GWL_STYLE, GetWindowLongW(hdr, GWL_STYLE) | HDS_FLAT);
    }
    for (i = 0; i < n; i++) {
        LVCOLUMNW col;
        memset(&col, 0, sizeof(col));
        col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
        col.pszText = (LPWSTR)titles[i];
        col.cx = sx(widths[i]);
        col.iSubItem = i;
        SendMessageW(lv, LVM_INSERTCOLUMNW, i, (LPARAM)&col);
    }
    if (hdr != NULL) {
        WNDPROC oldproc = (WNDPROC)GetWindowLongPtrW(hdr, GWLP_WNDPROC);
        SetWindowLongPtrW(hdr, GWLP_USERDATA, (LONG_PTR)oldproc);
        SetWindowLongPtrW(hdr, GWLP_WNDPROC, (LONG_PTR)HeaderProc);
    }
}

static void lv_clear(HWND lv)
{
    SendMessageW(lv, LVM_DELETEALLITEMS, 0, 0);
}

static void lv_row(HWND lv, int row, wchar_t *cols[], int n)
{
    LVITEMW item;
    int i;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT;
    item.iItem = row;
    item.iSubItem = 0;
    item.pszText = (LPWSTR)cols[0];
    SendMessageW(lv, LVM_INSERTITEMW, 0, (LPARAM)&item);
    for (i = 1; i < n; i++) {
        memset(&item, 0, sizeof(item));
        item.iItem = row;
        item.iSubItem = i;
        item.pszText = (LPWSTR)cols[i];
        SendMessageW(lv, LVM_SETITEMTEXTW, row, (LPARAM)&item);
    }
}

static HWND add_listview(int id, int x, int y, int w, int h, int tab,
                         const wchar_t *titles[], const int widths[], int ncols)
{
    HWND lv = add_ctrl(WC_LISTVIEW, L"",
                       LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS | LVS_NOSORTHEADER,
                       x, y, w, h, id, tab);
    if (lv != NULL) lv_setup(lv, titles, widths, ncols);
    return lv;
}

/* ---------- 各页数据刷新 ---------- */

static void refresh_overview(void)
{
    wchar_t *cols[9];
    wchar_t c0[16], c1[24], c2[24], c3[32], c4[16], c5[24], c6[24], c7[24], c8[24];
    HWND lv = GetDlgItem(g_hwnd, IDC_LV_OVERVIEW);
    int i, month = get_edit_int(IDC_MONTH), count = 0;

    invalidate_base(CX, 140, CW, 120);
    lv_clear(lv);
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month != month) continue;
        swprintf(c0, 16, L"%d%02d", bills[i].month / 100, bills[i].month % 100);
        u8_to_w(bills[i].room_no, c1, 24);
        u8_to_w(bills[i].student_id, c2, 24);
        u8_to_w(bills[i].name, c3, 32);
        swprintf(c4, 16, L"%d", bills[i].days);
        money_str(bills[i].water_cents, c5, 24);
        money_str(bills[i].elec_cents, c6, 24);
        money_str(bills[i].public_cents, c7, 24);
        money_str(bills[i].total_cents, c8, 24);
        cols[0]=c0; cols[1]=c1; cols[2]=c2; cols[3]=c3;
        cols[4]=c4; cols[5]=c5; cols[6]=c6; cols[7]=c7; cols[8]=c8;
        lv_row(lv, count++, cols, 9);
    }
}

static void refresh_rooms(void)
{
    wchar_t *cols[4];
    wchar_t c0[24], c1[16], c2[32], c3[32];
    HWND lv = GetDlgItem(g_hwnd, IDC_LV_ROOM);
    int i;
    lv_clear(lv);
    for (i = 0; i < room_count; i++) {
        u8_to_w(rooms[i].room_no, c0, 24);
        swprintf(c1, 16, L"%d", rooms[i].floor);
        u8_to_w(rooms[i].water_meter, c2, 32);
        u8_to_w(rooms[i].elec_meter, c3, 32);
        cols[0]=c0; cols[1]=c1; cols[2]=c2; cols[3]=c3;
        lv_row(lv, i, cols, 4);
    }
}

static void refresh_members(void)
{
    wchar_t *cols[5];
    wchar_t c0[24], c1[32], c2[24], c3[16], c4[16];
    HWND lv = GetDlgItem(g_hwnd, IDC_LV_MEMBER);
    int i;
    lv_clear(lv);
    for (i = 0; i < member_count; i++) {
        u8_to_w(members[i].student_id, c0, 24);
        u8_to_w(members[i].name, c1, 32);
        u8_to_w(members[i].room_no, c2, 24);
        swprintf(c3, 16, L"%d", members[i].check_in_day);
        swprintf(c4, 16, L"%d", members[i].check_out_day);
        cols[0]=c0; cols[1]=c1; cols[2]=c2; cols[3]=c3; cols[4]=c4;
        lv_row(lv, i, cols, 5);
    }
}

static void refresh_readings(void)
{
    wchar_t *cols[8];
    wchar_t c0[16], c1[16], c2[12], c3[24], c4[16], c5[16], c6[16], c7[16];
    HWND lv = GetDlgItem(g_hwnd, IDC_LV_READING);
    int i;
    lv_clear(lv);
    for (i = 0; i < reading_count; i++) {
        swprintf(c0, 16, L"%d%02d", readings[i].month / 100, readings[i].month % 100);
        wcscpy(c1, readings[i].is_public ? L"公共表" : L"宿舍表");
        swprintf(c2, 12, L"%d", readings[i].floor);
        u8_to_w(readings[i].room_no, c3, 24);
        swprintf(c4, 16, L"%d", readings[i].water_prev);
        swprintf(c5, 16, L"%d", readings[i].water_curr);
        swprintf(c6, 16, L"%d", readings[i].elec_prev);
        swprintf(c7, 16, L"%d", readings[i].elec_curr);
        cols[0]=c0; cols[1]=c1; cols[2]=c2; cols[3]=c3;
        cols[4]=c4; cols[5]=c5; cols[6]=c6; cols[7]=c7;
        lv_row(lv, i, cols, 8);
    }
}

typedef struct {
    int month;
    char room_no[16];
    int count;
    long water, elec, pub, total;
} RoomSum;
static RoomSum g_room_sums[MAX_BILLS];

/* 只输入房号即可汇总该宿舍各账期费用（房号留空则列出全部宿舍） */
static int refresh_room_query(void)
{
    char room[16];
    wchar_t *cols[9], *scols[7];
    wchar_t c0[16], c1[24], c2[24], c3[32], c4[16], c5[24], c6[24], c7[24], c8[24];
    wchar_t s0[16], s1[24], s2[16], s3[24], s4[24], s5[24], s6[24];
    HWND lv_sum = GetDlgItem(g_hwnd, IDC_LV_RSUM);
    HWND lv_det = GetDlgItem(g_hwnd, IDC_LV_RDET);
    int i, j, det = 0, sum_count = 0;
    long tw = 0, te = 0, tt = 0;

    get_edit_a(IDC_Q_ROOM, room, sizeof(room));
    lv_clear(lv_sum);
    lv_clear(lv_det);

    for (i = 0; i < bill_count; i++) {
        if (room[0] && strcmp(bills[i].room_no, room) != 0) continue;

        /* 成员分摊明细 */
        swprintf(c0, 16, L"%d%02d", bills[i].month / 100, bills[i].month % 100);
        u8_to_w(bills[i].room_no, c1, 24);
        u8_to_w(bills[i].student_id, c2, 24);
        u8_to_w(bills[i].name, c3, 32);
        swprintf(c4, 16, L"%d", bills[i].days);
        money_str(bills[i].water_cents, c5, 24);
        money_str(bills[i].elec_cents, c6, 24);
        money_str(bills[i].public_cents, c7, 24);
        money_str(bills[i].total_cents, c8, 24);
        cols[0]=c0; cols[1]=c1; cols[2]=c2; cols[3]=c3;
        cols[4]=c4; cols[5]=c5; cols[6]=c6; cols[7]=c7; cols[8]=c8;
        lv_row(lv_det, det++, cols, 9);

        /* 按「账期 + 房号」汇总整间宿舍费用 */
        j = 0;
        while (j < sum_count && (g_room_sums[j].month != bills[i].month ||
                                 strcmp(g_room_sums[j].room_no, bills[i].room_no) != 0)) {
            j++;
        }
        if (j >= sum_count) {
            g_room_sums[j].month = bills[i].month;
            strncpy(g_room_sums[j].room_no, bills[i].room_no, 15);
            g_room_sums[j].room_no[15] = 0;
            g_room_sums[j].count = 0;
            g_room_sums[j].water = 0;
            g_room_sums[j].elec = 0;
            g_room_sums[j].pub = 0;
            g_room_sums[j].total = 0;
            sum_count++;
        }
        g_room_sums[j].count++;
        g_room_sums[j].water += bills[i].water_cents;
        g_room_sums[j].elec += bills[i].elec_cents;
        g_room_sums[j].pub += bills[i].public_cents;
        g_room_sums[j].total += bills[i].total_cents;
    }

    for (j = 0; j < sum_count; j++) {
        swprintf(s0, 16, L"%d%02d", g_room_sums[j].month / 100, g_room_sums[j].month % 100);
        u8_to_w(g_room_sums[j].room_no, s1, 24);
        swprintf(s2, 16, L"%d 人", g_room_sums[j].count);
        money_str(g_room_sums[j].water, s3, 24);
        money_str(g_room_sums[j].elec, s4, 24);
        money_str(g_room_sums[j].pub, s5, 24);
        money_str(g_room_sums[j].total, s6, 24);
        scols[0]=s0; scols[1]=s1; scols[2]=s2; scols[3]=s3;
        scols[4]=s4; scols[5]=s5; scols[6]=s6;
        lv_row(lv_sum, j, scols, 7);
        tw += g_room_sums[j].water;
        te += g_room_sums[j].elec;
        tt += g_room_sums[j].total;
    }

    g_q_water = tw;
    g_q_elec = te;
    g_q_total = tt;
    invalidate_base(CX, 238, CW, 84);
    return sum_count;
}

/* ---------- 查找与月份对比 ---------- */

static int prev_month(int m)
{
    return (m % 100 == 1) ? (m - 89) : (m - 1);
}

static void month_label(int m, wchar_t *out)
{
    swprintf(out, 16, L"%d%02d", m / 100, m % 100);
}

/* 输入房号后汇总该宿舍各账期费用，计算环比，并刷新对比表与图表 */
static int refresh_find(void)
{
    char room[16];
    wchar_t *mcols[7], *dcols[9];
    wchar_t m0[16], m1[24], m2[24], m3[24], m4[24], m5[24], m6[24];
    wchar_t c0[16], c1[24], c2[24], c3[32], c4[16], c5[24], c6[24], c7[24], c8[24];
    HWND lv_month = GetDlgItem(g_hwnd, IDC_LV_FMONTH);
    HWND lv_det = GetDlgItem(g_hwnd, IDC_LV_FDET);
    int i, j, k, n = 0, det = 0;

    get_edit_a(IDC_F_ROOM, room, sizeof(room));
    while (room[0] == ' ' || room[0] == '\t') {
        for (k = 0; room[k]; k++) room[k] = room[k + 1];
    }
    k = (int)strlen(room);
    while (k > 0 && (room[k - 1] == ' ' || room[k - 1] == '\t')) room[--k] = 0;
    u8_to_w(room, g_find_room, 16);
    lv_clear(lv_month);
    lv_clear(lv_det);
    g_find_n = 0;
    g_find_cur = -1;
    g_find_water = g_find_elec = g_find_total = g_find_diff = 0;
    g_find_has_prev = 0;
    wcscpy(g_find_month_label, L"--");

    if (room[0] == 0) {
        wcscpy(g_find_tip, L"请输入 4 位房号（如 6321），即可查看该宿舍费用并与历史月份对比。");
        invalidate_base(CX, 238, CW, 290);
        return 0;
    }

    for (i = 0; i < bill_count && n < MAX_FIND_MONTHS; i++) {
        if (strcmp(bills[i].room_no, room) != 0) continue;
        j = 0;
        while (j < n && (g_find_months[j].month != bills[i].month ||
                         strcmp(g_find_months[j].room_no, bills[i].room_no) != 0)) j++;
        if (j >= n) {
            g_find_months[j].month = bills[i].month;
            strncpy(g_find_months[j].room_no, bills[i].room_no, 15);
            g_find_months[j].room_no[15] = 0;
            g_find_months[j].count = 0;
            g_find_months[j].water = 0;
            g_find_months[j].elec = 0;
            g_find_months[j].total = 0;
            g_find_months[j].diff = 0;
            g_find_months[j].has_prev = 0;
            n++;
        }
        g_find_months[j].count++;
        g_find_months[j].water += bills[i].water_cents;
        g_find_months[j].elec += bills[i].elec_cents;
        g_find_months[j].total += bills[i].total_cents;
    }

    /* 按账期升序排序 */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (g_find_months[j].month > g_find_months[j + 1].month) {
                FindMonth t = g_find_months[j];
                g_find_months[j] = g_find_months[j + 1];
                g_find_months[j + 1] = t;
            }
        }
    }

    /* 严格按「上一个月」计算差额与环比 */
    for (i = 0; i < n; i++) {
        int pm = prev_month(g_find_months[i].month);
        for (j = 0; j < n; j++) {
            if (g_find_months[j].month == pm) {
                g_find_months[i].diff = g_find_months[i].total - g_find_months[j].total;
                g_find_months[i].has_prev = 1;
                break;
            }
        }
    }
    g_find_n = n;

    if (n > 0) {
        FindMonth *cur = &g_find_months[n - 1];
        g_find_cur = n - 1;
        g_find_water = cur->water;
        g_find_elec = cur->elec;
        g_find_total = cur->total;
        g_find_diff = cur->diff;
        g_find_has_prev = cur->has_prev;
        month_label(cur->month, g_find_month_label);

        /* 对比表：最新账期排在最上方 */
        for (i = n - 1; i >= 0; i--) {
            FindMonth *f = &g_find_months[i];
            int row = n - 1 - i;
            long long pct = 0;
            int p1 = 0, p2 = 0;
            month_label(f->month, m0);
            swprintf(m1, 24, L"%d 人", f->count);
            money_str(f->water, m2, 24);
            money_str(f->elec, m3, 24);
            money_str(f->total, m4, 24);
            if (f->has_prev) {
                money_str(f->diff, m5, 24);
                if (f->diff > 0) wcscat(m5, L" ↑");
                else if (f->diff < 0) wcscat(m5, L" ↓");
                for (j = 0; j < n; j++) {
                    if (g_find_months[j].month == prev_month(f->month) && g_find_months[j].total > 0) {
                        pct = (long long)f->diff * 1000 / g_find_months[j].total;
                        break;
                    }
                }
                p1 = (int)(pct < 0 ? -pct : pct) / 10;
                p2 = (int)(pct < 0 ? -pct : pct) % 10;
                swprintf(m6, 24, L"%ls%d.%d%%", pct < 0 ? L"-" : L"+", p1, p2);
            } else {
                wcscpy(m5, L"--");
                wcscpy(m6, L"--");
            }
            mcols[0]=m0; mcols[1]=m1; mcols[2]=m2; mcols[3]=m3;
            mcols[4]=m4; mcols[5]=m5; mcols[6]=m6;
            lv_row(lv_month, row, mcols, 7);
        }

        /* 当前账期成员分摊明细 */
        for (i = 0; i < bill_count; i++) {
            if (bills[i].month != cur->month || strcmp(bills[i].room_no, room) != 0) continue;
            swprintf(c0, 16, L"%d%02d", bills[i].month / 100, bills[i].month % 100);
            u8_to_w(bills[i].room_no, c1, 24);
            u8_to_w(bills[i].student_id, c2, 24);
            u8_to_w(bills[i].name, c3, 32);
            swprintf(c4, 16, L"%d", bills[i].days);
            money_str(bills[i].water_cents, c5, 24);
            money_str(bills[i].elec_cents, c6, 24);
            money_str(bills[i].public_cents, c7, 24);
            money_str(bills[i].total_cents, c8, 24);
            dcols[0]=c0; dcols[1]=c1; dcols[2]=c2; dcols[3]=c3;
            dcols[4]=c4; dcols[5]=c5; dcols[6]=c6; dcols[7]=c7; dcols[8]=c8;
            lv_row(lv_det, det++, dcols, 9);
        }

        if (cur->has_prev) {
            wchar_t d[24], t[24], wm[16];
            money_str(cur->diff > 0 ? cur->diff : -cur->diff, d, 24);
            money_str(cur->total, t, 24);
            u8_to_w(room, wm, 16);
            swprintf(g_find_tip, 256,
                     L"%ls 宿舍 %ls 总费用 %ls 元，较上月%ls %ls 元；下方柱状图展示最近 %d 个账期趋势。",
                     wm, g_find_month_label, t,
                     cur->diff > 0 ? L"增加" : L"减少", d, n < CHART_MONTHS ? n : CHART_MONTHS);
        } else {
            wchar_t wm[16];
            u8_to_w(room, wm, 16);
            swprintf(g_find_tip, 256,
                     L"%ls 宿舍当前只有 %ls 一个账期，暂无上月数据可比；补录往月抄表并生成账单后即可查看趋势。",
                     wm, g_find_month_label);
        }
    } else {
        wchar_t wm[16];
        u8_to_w(room, wm, 16);
        swprintf(g_find_tip, 256, L"未查到 %ls 的账单，请确认房号或先生成该账期账单。", wm);
    }

    if (strcmp(g_find_anim_room, room) != 0) {
        strcpy(g_find_anim_room, room);
        g_anim_t0 = GetTickCount64();
        start_anim();
    }
    invalidate_base(CX, 238, CW, 290);
    return n;
}

/* 输入房号后汇总各账期应缴待结金额，并刷新待结汇总表与成员明细表 */
static int refresh_balance(void)
{
    char room[16];
    wchar_t *mcols[7], *dcols[8];
    wchar_t m0[16], m1[24], m2[24], m3[24], m4[24], m5[24], m6[24];
    wchar_t c0[16], c1[24], c2[24], c3[32], c4[16], c5[24], c6[24], c7[24];
    HWND lv_month = GetDlgItem(g_hwnd, IDC_LV_BMONTH);
    HWND lv_det = GetDlgItem(g_hwnd, IDC_LV_BDET);
    int i, j, k, n = 0, det = 0;

    get_edit_a(IDC_B_ROOM, room, sizeof(room));
    while (room[0] == ' ' || room[0] == '\t') {
        for (k = 0; room[k]; k++) room[k] = room[k + 1];
    }
    k = (int)strlen(room);
    while (k > 0 && (room[k - 1] == ' ' || room[k - 1] == '\t')) room[--k] = 0;
    u8_to_w(room, g_bal_room, 16);
    lv_clear(lv_month);
    lv_clear(lv_det);
    g_bal_n = 0;
    g_bal_cur_total = g_bal_all_total = g_bal_cur_avg = 0;
    g_bal_cur_count = 0;
    wcscpy(g_bal_month_label, L"--");

    if (room[0] == 0) {
        wcscpy(g_bal_tip, L"请输入 4 位房号（如 6321），即可查看该宿舍各账期应缴待结金额。");
        invalidate_base(CX, 238, CW, 620);
        return 0;
    }

    for (i = 0; i < bill_count && n < MAX_BAL_MONTHS; i++) {
        if (strcmp(bills[i].room_no, room) != 0) continue;
        j = 0;
        while (j < n && g_bal_months[j].month != bills[i].month) j++;
        if (j >= n) {
            g_bal_months[j].month = bills[i].month;
            g_bal_months[j].count = 0;
            g_bal_months[j].water = 0;
            g_bal_months[j].elec = 0;
            g_bal_months[j].total = 0;
            n++;
        }
        g_bal_months[j].count++;
        g_bal_months[j].water += bills[i].water_cents;
        g_bal_months[j].elec += bills[i].elec_cents;
        g_bal_months[j].total += bills[i].total_cents;
    }

    /* 按账期升序排序 */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (g_bal_months[j].month > g_bal_months[j + 1].month) {
                BalMonth t = g_bal_months[j];
                g_bal_months[j] = g_bal_months[j + 1];
                g_bal_months[j + 1] = t;
            }
        }
    }
    g_bal_n = n;

    if (n > 0) {
        BalMonth *cur = &g_bal_months[n - 1];
        wchar_t wm[16], ct[24], at[24];
        month_label(cur->month, g_bal_month_label);
        g_bal_cur_total = payment_due_room_month(room, cur->month);
        g_bal_cur_count = cur->count;
        g_bal_cur_avg = cur->count > 0 ? g_bal_cur_total / cur->count : 0;
        g_bal_all_total = payment_due_room(room);

        /* 各账期待结汇总：应缴待结 = 账单应缴 - 已缴流水，最新账期排在最上方 */
        for (i = n - 1; i >= 0; i--) {
            BalMonth *b = &g_bal_months[i];
            int row = n - 1 - i;
            long paid = payment_paid_room_month(room, b->month);
            month_label(b->month, m0);
            swprintf(m1, 24, L"%d 人", b->count);
            money_str(b->water, m2, 24);
            money_str(b->elec, m3, 24);
            money_str(0, m4, 24);
            money_str(payment_due_room_month(room, b->month), m5, 24);
            wcscpy(m6, paid >= b->total ? L"已结清" : (paid > 0 ? L"部分已缴" : L"待结"));
            mcols[0]=m0; mcols[1]=m1; mcols[2]=m2; mcols[3]=m3;
            mcols[4]=m4; mcols[5]=m5; mcols[6]=m6;
            lv_row(lv_month, row, mcols, 7);
        }

        /* 当前账期成员应缴待结明细 */
        for (i = 0; i < bill_count; i++) {
            if (bills[i].month != cur->month || strcmp(bills[i].room_no, room) != 0) continue;
            swprintf(c0, 16, L"%d%02d", bills[i].month / 100, bills[i].month % 100);
            u8_to_w(bills[i].room_no, c1, 24);
            u8_to_w(bills[i].student_id, c2, 24);
            u8_to_w(bills[i].name, c3, 32);
            swprintf(c4, 16, L"%d", bills[i].days);
            money_str(bills[i].water_cents, c5, 24);
            money_str(bills[i].elec_cents, c6, 24);
            money_str(bills[i].total_cents, c7, 24);
            dcols[0]=c0; dcols[1]=c1; dcols[2]=c2; dcols[3]=c3;
            dcols[4]=c4; dcols[5]=c5; dcols[6]=c6; dcols[7]=c7;
            lv_row(lv_det, det++, dcols, 8);
        }

        {
            wchar_t pa[24];
            long paid_all = payment_paid_room(room);
            u8_to_w(room, wm, 16);
            money_str(g_bal_cur_total, ct, 24);
            money_str(g_bal_all_total, at, 24);
            money_str(paid_all, pa, 24);
            swprintf(g_bal_tip, 256,
                     L"%ls 宿舍 %ls 应缴待结 %ls 元（%d 人，人均 %ld.%02ld 元），%d 个账期累计已缴 %ls 元、待结 %ls 元。",
                     wm, g_bal_month_label, ct, g_bal_cur_count,
                     g_bal_cur_avg / 100, g_bal_cur_avg % 100, n, pa, at);
        }
    } else {
        wchar_t wm[16];
        u8_to_w(room, wm, 16);
        swprintf(g_bal_tip, 256, L"未查到 %ls 的应缴账单，请确认房号或先生成对应账期账单。", wm);
    }

    if (strcmp(g_bal_anim_room, room) != 0) {
        strcpy(g_bal_anim_room, room);
        g_anim_t0 = GetTickCount64();
        start_anim();
    }
    invalidate_base(CX, 238, CW, 620);
    return n;
}

/* 管理员「逾期与断电」页刷新 */
static void refresh_arrears(void)
{
    HWND lv_room = GetDlgItem(g_hwnd, IDC_LV_AR_ROOM);
    HWND lv_warn = GetDlgItem(g_hwnd, IDC_LV_AR_WARN);
    char rooms_list[MAX_ROOMS][16];
    int nrooms = 0, i, j, row = 0, today = arrears_today(0);
    wchar_t c0[64], c1[64], c2[64], c3[64], c4[64], c5[64], c6[64], *cols[7];

    for (i = 0; i < bill_count && nrooms < MAX_ROOMS; i++) {
        int exists = 0;
        for (j = 0; j < nrooms; j++) {
            if (strcmp(rooms_list[j], bills[i].room_no) == 0) { exists = 1; break; }
        }
        if (exists) continue;
        snprintf(rooms_list[nrooms], sizeof(rooms_list[nrooms]), "%s", bills[i].room_no);
        nrooms++;
    }
    /* 按房号排序，便于查看 */
    for (i = 0; i < nrooms - 1; i++) {
        for (j = 0; j < nrooms - 1 - i; j++) {
            if (strcmp(rooms_list[j], rooms_list[j + 1]) > 0) {
                char tmp[16];
                strcpy(tmp, rooms_list[j]);
                strcpy(rooms_list[j], rooms_list[j + 1]);
                strcpy(rooms_list[j + 1], tmp);
            }
        }
    }

    lv_clear(lv_room);
    lv_clear(lv_warn);
    g_ar_off_count = 0;
    g_ar_overdue_count = 0;
    g_ar_warn_count = warning_count;
    g_ar_due_total = 0;

    for (i = 0; i < nrooms; i++) {
        const char *rn = rooms_list[i];
        long due = payment_due_room(rn);
        int mon = 0, days = arrears_latest_overdue(rn, today, &mon, NULL);
        int wc = arrears_warn_count(rn);
        int off = arrears_power_off(rn);
        const PowerState *ps = arrears_power_state(rn);
        g_ar_due_total += due;
        if (days > 0) g_ar_overdue_count++;
        if (off) g_ar_off_count++;

        u8_to_w(rn, c0, 64);
        if (mon > 0) swprintf(c1, 64, L"%d%02d", mon / 100, mon % 100);
        else wcscpy(c1, L"--");
        swprintf(c2, 64, L"%d 天", days);
        swprintf(c3, 64, L"%d / %d 次", wc, ARREARS_WARN_CUTOFF);
        if (off) wcscpy(c4, L"已断电");
        else if (days > 0) wcscpy(c4, L"正常供电（逾期）");
        else wcscpy(c4, L"正常供电");
        money_str(due, c5, 64);
        if (ps != NULL && ps->reason[0] != 0) u8_to_w(ps->reason, c6, 64);
        else wcscpy(c6, L"--");
        cols[0]=c0; cols[1]=c1; cols[2]=c2; cols[3]=c3;
        cols[4]=c4; cols[5]=c5; cols[6]=c6;
        lv_row(lv_room, row++, cols, 7);
    }

    row = 0;
    for (i = warning_count - 1; i >= 0; i--) {
        static const wchar_t *lv_name[4] = { L"", L"温馨提醒", L"催缴警告", L"最后警告" };
        int lv = warnings[i].level;
        u8_to_w(warnings[i].time_str, c0, 64);
        u8_to_w(warnings[i].room_no, c1, 64);
        swprintf(c2, 64, L"%d%02d", warnings[i].month / 100, warnings[i].month % 100);
        wcscpy(c3, (lv >= 1 && lv <= 3) ? lv_name[lv] : L"警告");
        swprintf(c4, 64, L"%d 天", warnings[i].overdue_days);
        u8_to_w(warnings[i].message, c5, 64);
        cols[0]=c0; cols[1]=c1; cols[2]=c2; cols[3]=c3; cols[4]=c4; cols[5]=c5;
        lv_row(lv_warn, row++, cols, 6);
    }

    {
        wchar_t wd[32], wt[32];
        money_str(g_ar_due_total, wd, 32);
        swprintf(wt, 32, L"%04d-%02d-%02d", today / 10000, (today / 100) % 100, today % 100);
        swprintf(g_ar_tip, 256,
                 L"检查日期 %ls：%d 个宿舍逾期、%d 个宿舍已断电、累计发出 %d 次警告，全部宿舍待结合计 %ls 元。"
                 L"点「执行逾期检查」可补发应发警告并触发断电；缴清全部欠费后自动复电。",
                 wt, g_ar_overdue_count, g_ar_off_count, g_ar_warn_count, wd);
    }
    invalidate_base(CX, 164, CW, BASE_H - STATUS_H - 164);
}

static void refresh_student(void);

/* 成员电费细分与饼图刷新（管理员端与学生端共用） */
static void refresh_member_elec(int is_student)
{
    char room[16] = "";
    int month, n, m, i, row = 0, pay_row = 0, kwh_sum = 0;
    long shares[MAX_ELEC_MEMBERS], paid_sum = 0, fee_sum = 0;
    ElecUsage us[MAX_ELEC_MEMBERS];
    HWND lv_mem = GetDlgItem(g_hwnd, is_student ? IDC_S_LV_ELEC_MEM : IDC_LV_ELEC_MEM);
    HWND lv_pay = GetDlgItem(g_hwnd, is_student ? IDC_S_LV_ELEC_PAY : IDC_LV_ELEC_PAY);

    if (is_student) get_edit_a(IDC_S_ROOM, room, sizeof(room));
    else get_edit_a(IDC_E_ROOM, room, sizeof(room));
    month = get_edit_int(is_student ? IDC_S_E_MONTH : IDC_E_MONTH);
    if (month <= 0) month = g_s_month;

    g_elec_n = 0;
    g_elec_kwh_total = 0;
    g_elec_fee_total = 0;
    g_elec_paid_total = 0;
    u8_to_w(room[0] ? room : "--", g_elec_room, 16);
    month_label(month, g_elec_month_label);
    lv_clear(lv_mem);
    lv_clear(lv_pay);
    wcscpy(g_elec_tip, L"请输入 4 位房号（如 6321），即可按成员用电度数细分电费并生成饼状图。");

    if (room[0] == 0) {
        invalidate_base(CX, 164, CW, BASE_H - STATUS_H - 164);
        return;
    }
    n = elec_room_members(month, room, us, MAX_ELEC_MEMBERS);
    m = elec_share_calc(month, room, shares);
    if (n <= 0 || m != n) {
        wchar_t wr[16];
        u8_to_w(room, wr, 16);
        swprintf(g_elec_tip, 256,
                 L"未查到 %ls 宿舍 %ls 的成员电费账单，请确认房号或先生成对应账期账单。",
                 wr, g_elec_month_label);
        invalidate_base(CX, 164, CW, BASE_H - STATUS_H - 164);
        return;
    }

    for (i = 0; i < n; i++) {
        int days = 0, bi;
        long paid, due;
        for (bi = 0; bi < bill_count; bi++) {
            if (bills[bi].month == month && strcmp(bills[bi].room_no, room) == 0 &&
                strcmp(bills[bi].student_id, us[i].student_id) == 0) {
                days = bills[bi].days;
                break;
            }
        }
        paid = elec_paid_of(month, room, us[i].student_id);
        due = elec_due_of(month, room, us[i].student_id);
        strcpy(g_elec_rows[i].student_id, us[i].student_id);
        strcpy(g_elec_rows[i].name, us[i].name);
        g_elec_rows[i].days = days;
        g_elec_rows[i].kwh = us[i].kwh;
        g_elec_rows[i].share = shares[i];
        g_elec_rows[i].paid = paid;
        g_elec_rows[i].due = due;
        kwh_sum += us[i].kwh;
        fee_sum += shares[i];
        paid_sum += paid;
    }
    g_elec_n = n;
    g_elec_kwh_total = kwh_sum;
    g_elec_fee_total = fee_sum;
    g_elec_paid_total = paid_sum;

    for (i = 0; i < n; i++) {
        wchar_t c0[64], c1[64], c2[64], c3[64], c4[64], c5[64], c6[64], c7[64];
        wchar_t *cols[8];
        int permille = (fee_sum > 0) ? (int)(g_elec_rows[i].share * 1000 / fee_sum) : 0;
        u8_to_w(g_elec_rows[i].student_id, c0, 64);
        u8_to_w(g_elec_rows[i].name, c1, 64);
        swprintf(c2, 64, L"%d 天", g_elec_rows[i].days);
        swprintf(c3, 64, L"%d 度", g_elec_rows[i].kwh);
        money_str(g_elec_rows[i].share, c4, 64);
        money_str(g_elec_rows[i].paid, c5, 64);
        money_str(g_elec_rows[i].due, c6, 64);
        swprintf(c7, 64, L"%d.%d%%", permille / 10, permille % 10);
        cols[0]=c0; cols[1]=c1; cols[2]=c2; cols[3]=c3;
        cols[4]=c4; cols[5]=c5; cols[6]=c6; cols[7]=c7;
        lv_row(lv_mem, row++, cols, 8);
    }

    for (i = elec_payment_count - 1; i >= 0; i--) {
        wchar_t c0[64], c1[64], c2[64], c3[64], c4[64], c5[64], *cols[6];
        const ElecPayment *p = &elec_payments[i];
        if (p->month != month || strcmp(p->room_no, room) != 0) continue;
        swprintf(c0, 64, L"%d%02d", p->month / 100, p->month % 100);
        u8_to_w(p->student_id, c1, 64);
        u8_to_w(p->name, c2, 64);
        money_str(p->cents, c3, 64);
        u8_to_w(p->time_str, c4, 64);
        u8_to_w(p->payer, c5, 64);
        cols[0]=c0; cols[1]=c1; cols[2]=c2;
        cols[3]=c3; cols[4]=c4; cols[5]=c5;
        lv_row(lv_pay, pay_row++, cols, 6);
    }

    {
        wchar_t wr[16], wf[32], wp[32];
        u8_to_w(room, wr, 16);
        money_str(fee_sum, wf, 32);
        money_str(paid_sum, wp, 32);
        swprintf(g_elec_tip, 256,
                 L"%ls 宿舍 %ls：电表 %d 度、电费 %ls 元，按 %d 位成员度数分摊（未细分时按住宿天数）；"
                 L"成员已缴电费 %ls 元，点「成员明细」任一行可填入学号与待缴金额。",
                 wr, g_elec_month_label, elec_room_kwh(month, room), wf, n, wp);
    }
    g_anim_t0 = GetTickCount64();
    start_anim();
    invalidate_base(CX, 164, CW, BASE_H - STATUS_H - 164);
}

static void refresh_notice(int is_student)
{
    HWND lv = GetDlgItem(g_hwnd, is_student ? IDC_S_LV_NOTICE : IDC_LV_NOTICE);
    const char *room = is_student ? g_s_room : "";
    wchar_t c0[32], c1[32], c2[24], c3[24], c4[24], c5[128], c6[256];
    wchar_t *cols[7];
    int i, row = 0;

    g_notice_total = 0; g_notice_unread = 0;
    g_notice_new = 0; g_notice_due = 0; g_notice_unpaid = 0;
    for (i = 0; i < notice_count; i++) {
        const NoticeRecord *p = &notices[i];
        if (room[0] && p->room_no[0] && strcmp(p->room_no, room) != 0) continue;
        g_notice_total++;
        if (!p->read_flag) g_notice_unread++;
        if (p->type == NOTICE_NEW_BILL) g_notice_new++;
        else if (p->type == NOTICE_DUE_SOON) g_notice_due++;
        else if (p->type == NOTICE_UNPAID) g_notice_unpaid++;
    }

    if (lv == NULL) return;
    lv_clear(lv);
    for (i = notice_count - 1; i >= 0; i--) {
        const NoticeRecord *p = &notices[i];
        if (room[0] && p->room_no[0] && strcmp(p->room_no, room) != 0) continue;
        u8_to_w(p->time_str, c0, 32);
        u8_to_w(notice_type_name(p->type), c1, 32);
        u8_to_w(p->room_no[0] ? p->room_no : "全部", c2, 24);
        swprintf(c3, 24, L"%d%02d", p->month / 100, p->month % 100);
        u8_to_w(p->read_flag ? "已读" : "未读", c4, 24);
        u8_to_w(p->title, c5, 128);
        u8_to_w(p->content, c6, 256);
        cols[0]=c0; cols[1]=c1; cols[2]=c2; cols[3]=c3;
        cols[4]=c4; cols[5]=c5; cols[6]=c6;
        lv_row(lv, row++, cols, 7);
    }
}

static void refresh_dataman(void)
{
    HWND lv = GetDlgItem(g_hwnd, IDC_LV_BACKUP);
    char dirs[MAX_BACKUP_SLOTS][64];
    wchar_t c0[128], c1[256], *cols[2];
    int i, row = 0;
    g_backup_count = dataman_list_backups(dirs, MAX_BACKUP_SLOTS);
    if (lv == NULL) return;
    lv_clear(lv);
    for (i = 0; i < g_backup_count; i++) {
        u8_to_w(dirs[i], c0, 128);
        u8_to_w("TXT 全量备份（13 个数据文件）", c1, 256);
        cols[0]=c0; cols[1]=c1;
        lv_row(lv, row++, cols, 2);
    }
    if (g_dm_tip[0] == 0) {
        wcscpy(g_dm_tip, L"CSV 主文件可由 Excel 直接打开编辑；导入后自动写回 TXT 并留一份备份，导入失败自动回滚。");
    }
}

static void refresh_settings_ui(void)
{
    set_edit_int(IDC_ST_SPLIT, g_settings.default_split_mode);
    set_edit_int(IDC_ST_DAYS, g_settings.remind_before_days);
    set_edit_int(IDC_ST_AUTO, g_settings.auto_notice);
    SetDlgItemTextW(g_hwnd, IDC_ST_USER, g_user_name);
    if (g_st_tip[0] == 0) {
        swprintf(g_st_tip, 256,
                 L"当前默认分摊方式：%ls；临近截止提前 %d 天提醒；启动自动扫描提醒：%ls。",
                 g_settings.default_split_mode == SPLIT_BY_KWH ? L"按用电度数" : L"按住宿天数",
                 g_settings.remind_before_days,
                 g_settings.auto_notice ? L"开启" : L"关闭");
    }
}

static void refresh_all(void)
{
    if (g_is_student) {
        refresh_student();
        refresh_member_elec(1);
        refresh_notice(1);
        return;
    }
    refresh_overview();
    refresh_rooms();
    refresh_members();
    refresh_readings();
    refresh_room_query();
    refresh_find();
    refresh_balance();
    refresh_arrears();
    refresh_member_elec(0);
    refresh_notice(0);
    refresh_dataman();
    refresh_settings_ui();
}

/* 元字符串转分（最多两位小数，正数） */
static int parse_yuan_to_cents(const wchar_t *s, long *out)
{
    long yuan = 0, cents = 0;
    int i = 0, dot = 0, digits = 0;
    if (s == NULL || *s == 0 || out == NULL) return 0;
    while (s[i] == ' ' || s[i] == '\t') i++;
    if (s[i] == 0) return 0;
    for (; s[i]; i++) {
        if (s[i] == '.') {
            if (dot) return 0;
            dot = 1;
            continue;
        }
        if (s[i] < '0' || s[i] > '9') return 0;
        if (!dot) {
            if (yuan > 100000000L) return 0;
            yuan = yuan * 10 + (s[i] - '0');
        } else {
            if (digits >= 2) return 0;
            cents = cents * 10 + (s[i] - '0');
            digits++;
        }
    }
    while (digits < 2) { cents *= 10; digits++; }
    *out = yuan * 100 + cents;
    return *out > 0;
}

/* 学生端统一刷新：宿舍当前情况、费用余额、缴费流水 */
static void refresh_student(void)
{
    char room[16];
    wchar_t wr[16], wm[24], c0[16], c1[24], c2[24], c3[32], c4[32], c5[24], c6[24], c7[24], c8[24];
    wchar_t *bcols[9], *mcols[6], *pcols[5];
    HWND lv_mem  = GetDlgItem(g_hwnd, IDC_S_LV_MEM);
    HWND lv_mon  = GetDlgItem(g_hwnd, IDC_S_LV_MONTH);
    HWND lv_det  = GetDlgItem(g_hwnd, IDC_S_LV_DET);
    HWND lv_pay  = GetDlgItem(g_hwnd, IDC_S_LV_PAY);
    HWND lv_warn = GetDlgItem(g_hwnd, IDC_S_LV_WARN);
    int i, j, n = 0, row = 0, latest = 0, month, today, mon = 0, days = 0;

    get_edit_a(IDC_S_ROOM, room, sizeof(room));
    for (i = 0; room[i] == ' ' || room[i] == '\t'; i++) {
        int k;
        for (k = 0; room[k + i]; k++) room[k] = room[k + i];
    }
    j = (int)strlen(room);
    while (j > 0 && (room[j - 1] == ' ' || room[j - 1] == '\t')) room[--j] = 0;
    snprintf(g_s_room, sizeof(g_s_room), "%s", room);
    u8_to_w(g_s_room, wr, 16);

    lv_clear(lv_mem); lv_clear(lv_mon); lv_clear(lv_det); lv_clear(lv_pay);
    lv_clear(lv_warn);
    g_s_water = g_s_elec = g_s_total = g_s_paid = g_s_due = 0;
    g_s_all_billed = g_s_all_paid = g_s_all_due = 0;
    g_s_members = g_s_month_count = 0;
    g_s_warn_count = 0; g_s_overdue_days = 0; g_s_overdue_month = 0;
    g_s_power_off = 0;
    wcscpy(g_s_power_badge, L"正常供电");
    wcscpy(g_s_tip, L"请输入 4 位房号（如 6321），即可查看该宿舍的当前费用与余额。");
    wcscpy(g_s_pay_tip, L"缴费按「宿舍 + 账期」记录，金额不得超过该账期应缴待结。");
    wcscpy(g_s_ar_tip, L"请输入 4 位房号查看该宿舍的逾期警告与供电状态。");

    if (room[0] == 0) {
        invalidate_base(CX, 136, CW, BASE_H - STATUS_H - 136);
        return;
    }

    /* 最新账期：未指定账期时取该宿舍最新账单月份 */
    for (i = 0; i < bill_count; i++) {
        if (strcmp(bills[i].room_no, room) == 0 && bills[i].month > latest) {
            latest = bills[i].month;
        }
    }
    month = get_edit_int(IDC_S_MONTH);
    if (month <= 0) month = latest;
    if (month <= 0) month = g_s_month;
    g_s_month = month;
    month_label(month, wm);

    /* 当前账期费用、人数、成员明细 */
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month != month || strcmp(bills[i].room_no, room) != 0) continue;
        g_s_water += bills[i].water_cents;
        g_s_elec += bills[i].elec_cents;
        g_s_total += bills[i].total_cents;
        g_s_members++;
        swprintf(c0, 16, L"%d%02d", bills[i].month / 100, bills[i].month % 100);
        u8_to_w(bills[i].room_no, c1, 24);
        u8_to_w(bills[i].student_id, c2, 24);
        u8_to_w(bills[i].name, c3, 32);
        swprintf(c4, 16, L"%d", bills[i].days);
        money_str(bills[i].water_cents, c5, 24);
        money_str(bills[i].elec_cents, c6, 24);
        money_str(bills[i].public_cents, c7, 24);
        money_str(bills[i].total_cents, c8, 24);
        bcols[0]=c0; bcols[1]=c1; bcols[2]=c2; bcols[3]=c3;
        bcols[4]=c4; bcols[5]=c5; bcols[6]=c6; bcols[7]=c7; bcols[8]=c8;
        lv_row(lv_mem, row++, bcols, 9);
    }

    /* 档案成员数 */
    for (i = 0; i < member_count; i++) {
        if (strcmp(members[i].room_no, room) == 0) g_s_month_count++;
    }

    /* 各账期汇总：应缴 / 已缴 / 待结 */
    for (i = 0; i < bill_count && n < MAX_BAL_MONTHS; i++) {
        if (strcmp(bills[i].room_no, room) != 0) continue;
        j = 0;
        while (j < n && g_bal_months[j].month != bills[i].month) j++;
        if (j >= n) {
            g_bal_months[j].month = bills[i].month;
            g_bal_months[j].count = 0;
            g_bal_months[j].water = 0;
            g_bal_months[j].elec = 0;
            g_bal_months[j].total = 0;
            n++;
        }
        g_bal_months[j].count++;
        g_bal_months[j].water += bills[i].water_cents;
        g_bal_months[j].elec += bills[i].elec_cents;
        g_bal_months[j].total += bills[i].total_cents;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (g_bal_months[j].month > g_bal_months[j + 1].month) {
                BalMonth t = g_bal_months[j];
                g_bal_months[j] = g_bal_months[j + 1];
                g_bal_months[j + 1] = t;
            }
        }
    }
    for (i = n - 1; i >= 0; i--) {
        BalMonth *b = &g_bal_months[i];
        long p = payment_paid_room_month(room, b->month);
        long d = payment_due_room_month(room, b->month);
        month_label(b->month, c0);
        swprintf(c1, 24, L"%d 人", b->count);
        money_str(b->total, c2, 24);
        money_str(p, c3, 24);
        money_str(d, c4, 24);
        wcscpy(c5, p >= b->total ? L"已结清" : (p > 0 ? L"部分已缴" : L"待结"));
        mcols[0]=c0; mcols[1]=c1; mcols[2]=c2; mcols[3]=c3; mcols[4]=c4; mcols[5]=c5;
        lv_row(lv_mon, n - 1 - i, mcols, 6);
    }
    row = 0;
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month != g_s_month || strcmp(bills[i].room_no, room) != 0) continue;
        swprintf(c0, 16, L"%d%02d", bills[i].month / 100, bills[i].month % 100);
        u8_to_w(bills[i].room_no, c1, 24);
        u8_to_w(bills[i].student_id, c2, 24);
        u8_to_w(bills[i].name, c3, 32);
        swprintf(c4, 16, L"%d", bills[i].days);
        money_str(bills[i].water_cents, c5, 24);
        money_str(bills[i].elec_cents, c6, 24);
        money_str(bills[i].public_cents, c7, 24);
        money_str(bills[i].total_cents, c8, 24);
        bcols[0]=c0; bcols[1]=c1; bcols[2]=c2; bcols[3]=c3;
        bcols[4]=c4; bcols[5]=c5; bcols[6]=c6; bcols[7]=c7; bcols[8]=c8;
        lv_row(lv_det, row++, bcols, 9);
    }

    /* 缴费流水（倒序，最新在前） */
    row = 0;
    for (i = payment_count - 1; i >= 0; i--) {
        if (strcmp(payments[i].room_no, room) != 0) continue;
        swprintf(c0, 16, L"%d%02d", payments[i].month / 100, payments[i].month % 100);
        u8_to_w(payments[i].room_no, c1, 24);
        money_str(payments[i].cents, c2, 24);
        u8_to_w(payments[i].time_str, c3, 32);
        u8_to_w(payments[i].payer, c4, 32);
        pcols[0]=c0; pcols[1]=c1; pcols[2]=c2; pcols[3]=c3; pcols[4]=c4;
        lv_row(lv_pay, row++, pcols, 5);
    }

    g_s_paid = payment_paid_room(room);
    g_s_due = payment_due_room(room);
    g_s_all_billed = g_s_total;
    g_s_all_paid = payment_paid_room_month(room, g_s_month);
    g_s_all_due = payment_due_room_month(room, g_s_month);

    /* 逾期警告与供电状态 */
    today = arrears_today(0);
    days = arrears_latest_overdue(room, today, &mon, NULL);
    g_s_overdue_month = mon;
    g_s_overdue_days = days;
    g_s_warn_count = arrears_warn_count(room);
    g_s_power_off = arrears_power_off(room);
    if (g_s_power_off) {
        wcscpy(g_s_power_badge, L"已断电 · 请结清欠费");
    } else if (g_s_warn_count > 0) {
        swprintf(g_s_power_badge, 48, L"已警告 %d 次 · 供电中", g_s_warn_count);
    } else {
        wcscpy(g_s_power_badge, L"正常供电");
    }
    row = 0;
    for (i = warning_count - 1; i >= 0; i--) {
        static const wchar_t *lv_name[4] = { L"", L"温馨提醒", L"催缴警告", L"最后警告" };
        wchar_t w0[64], w1[64], w2[64], w3[64], w4[64], *wcols[5];
        int lv = warnings[i].level;
        if (strcmp(warnings[i].room_no, room) != 0) continue;
        u8_to_w(warnings[i].time_str, w0, 64);
        swprintf(w1, 64, L"%d%02d", warnings[i].month / 100, warnings[i].month % 100);
        wcscpy(w2, (lv >= 1 && lv <= 3) ? lv_name[lv] : L"警告");
        swprintf(w3, 64, L"%d 天", warnings[i].overdue_days);
        u8_to_w(warnings[i].message, w4, 64);
        wcols[0]=w0; wcols[1]=w1; wcols[2]=w2; wcols[3]=w3; wcols[4]=w4;
        lv_row(lv_warn, row++, wcols, 5);
    }

    {
        wchar_t wt[24], wd[24], wa[24], wpaid[24], wppaid[24], wdue[24], wpm[16];
        int pm = get_edit_int(IDC_S_PAY_MONTH);
        long pbilled, ppaid, pdue;
        if (pm <= 0) pm = g_s_month;
        pbilled = payment_billed_room_month(room, pm);
        ppaid = payment_paid_room_month(room, pm);
        pdue = payment_due_room_month(room, pm);
        money_str(g_s_total, wt, 24);
        money_str(g_s_due, wd, 24);
        money_str(g_s_paid, wa, 24);
        money_str(pbilled, wpaid, 24);
        money_str(ppaid, wppaid, 24);
        money_str(pdue, wdue, 24);
        month_label(pm, wpm);
        swprintf(g_s_tip, 256,
                 L"%ls 宿舍 %ls 当前账期水费与电费合计 %ls 元（档案 %d 人、当期账单 %d 人）；"
                 L"累计已缴 %ls 元，全部账期应缴待结 %ls 元。",
                 wr, wm, wt, g_s_month_count, g_s_members, wa, wd);
        swprintf(g_s_pay_tip, 256,
                 L"%ls 宿舍 %ls 账期应缴 %ls 元、已缴 %ls 元、待结 %ls 元；"
                 L"点「全额结清」自动填入待结金额，缴费流水实时写入 data/payments.txt。",
                 wr, wpm, wpaid, wppaid, wdue);
        if (g_s_power_off) {
            wchar_t wdall[24];
            money_str(g_s_due, wdall, 24);
            swprintf(g_s_ar_tip, 256,
                     L"%ls 宿舍已断电：逾期欠费经 %d 次警告仍未结清（最早逾期账期 %d%02d，已逾期 %d 天）。"
                     L"请缴清全部 %ls 元欠费，系统将自动恢复供电。",
                     wr, g_s_warn_count, g_s_overdue_month / 100, g_s_overdue_month % 100,
                     g_s_overdue_days, wdall);
            wcsncat(g_s_pay_tip, L" 当前宿舍已断电，点「结清全部欠费」可一次缴清并自动复电。",
                    255 - wcslen(g_s_pay_tip));
        } else if (g_s_warn_count > 0) {
            swprintf(g_s_ar_tip, 256,
                     L"%ls 宿舍已发出 %d 次逾期警告（最早逾期账期 %d%02d，已逾期 %d 天），"
                     L"累计 %d 次警告后仍欠费将执行断电；结清全部欠费可清除警告并恢复供电。",
                     wr, g_s_warn_count, g_s_overdue_month / 100, g_s_overdue_month % 100,
                     g_s_overdue_days, ARREARS_WARN_CUTOFF);
        } else {
            swprintf(g_s_ar_tip, 256,
                     L"%ls 宿舍当前无逾期警告，供电正常。账期次月 10 日截止，"
                     L"逾期 1~7 / 8~15 / >=16 天分别发第 1/2/3 次警告，累计 3 次警告后断电。", wr);
        }
    }
    invalidate_base(CX, 136, CW, BASE_H - STATUS_H - 136);
}

/* 学生端确认缴费 */
static void on_student_pay(int fill_only)
{
    wchar_t amt[64] = L"", msg[256];
    long cents = 0, due;
    char room[16], payer[64] = "";
    int month;

    if (fill_only) {
        get_edit_a(IDC_S_ROOM, room, sizeof(room));
        month = get_edit_int(IDC_S_PAY_MONTH);
        if (month <= 0) month = g_s_month;
        due = payment_due_room_month(room, month);
        if (due <= 0) {
            set_status(L"该房号当前账期没有待结金额，无需缴费。");
            return;
        }
        swprintf(amt, 64, L"%.2f", due / 100.0);
        SetDlgItemTextW(g_hwnd, IDC_S_PAY_AMT, amt);
        set_status(L"已填入该账期应缴待结金额，点「确认缴费」完成缴费。");
        return;
    }

    get_edit_a(IDC_S_ROOM, room, sizeof(room));
    month = get_edit_int(IDC_S_PAY_MONTH);
    if (month <= 0) month = g_s_month;
    GetDlgItemTextW(g_hwnd, IDC_S_PAY_AMT, amt, 64);
    if (room[0] == 0) {
        set_status(L"请先输入 4 位房号。");
        return;
    }
    if (!parse_yuan_to_cents(amt, &cents)) {
        set_status(L"请输入合法的缴费金额（正数，最多两位小数）。");
        return;
    }
    w_to_u8(g_user_name, payer, sizeof(payer));
    if (payment_add(month, room, cents, payer) == OK) {
        wchar_t wr[16], wm[16], wc[24];
        int nw = 0, pc = 0;
        u8_to_w(room, wr, 16);
        month_label(month, wm);
        money_str(cents, wc, 24);
        arrears_check_room(room, 0, &nw, &pc);
        swprintf(msg, 256, L"缴费成功：%ls 宿舍 %ls 已缴 %ls 元，流水已保存%s。",
                 wr, wm, wc,
                 (pc && !arrears_power_off(room)) ? L"，已自动恢复供电" : L"");
        SetDlgItemTextW(g_hwnd, IDC_S_PAY_AMT, L"");
        refresh_student();
        set_status(msg);
    } else {
        swprintf(msg, 256, L"缴费失败：请核对房号、账期与金额（累计已缴不得超过应缴）。");
        set_status(msg);
    }
}

/* 学生端：一次性结清该宿舍所有账期欠费并触发自动复电 */
static void on_student_pay_all(void)
{
    char room[16], payer[64] = "";
    int months[MAX_BAL_MONTHS], n = 0, i, j, ok = 1, nw = 0, pc = 0;
    long total = 0;
    wchar_t wr[16], wc[24], msg[256];

    get_edit_a(IDC_S_ROOM, room, sizeof(room));
    if (room[0] == 0) {
        set_status(L"请先输入 4 位房号。");
        return;
    }
    for (i = 0; i < bill_count && n < MAX_BAL_MONTHS; i++) {
        if (strcmp(bills[i].room_no, room) != 0) continue;
        j = 0;
        while (j < n && months[j] != bills[i].month) j++;
        if (j >= n) months[n++] = bills[i].month;
    }
    for (i = 0; i < n; i++) {
        long due = payment_due_room_month(room, months[i]);
        if (due > 0) total += due;
    }
    if (total <= 0) {
        set_status(L"该宿舍所有账期均已结清，无需缴费。");
        return;
    }
    w_to_u8(g_user_name, payer, sizeof(payer));
    for (i = 0; i < n; i++) {
        long due = payment_due_room_month(room, months[i]);
        if (due > 0 && payment_add(months[i], room, due, payer) != OK) {
            ok = 0;
            break;
        }
    }
    if (ok) arrears_check_room(room, 0, &nw, &pc);
    u8_to_w(room, wr, 16);
    money_str(total, wc, 24);
    if (ok) {
        swprintf(msg, 256, L"已结清 %ls 宿舍全部欠费 %ls 元%ls。",
                 wr, wc,
                 arrears_power_off(room) ? L"（仍存在异常，请联系管理员）" : L"，供电正常");
        SetDlgItemTextW(g_hwnd, IDC_S_PAY_AMT, L"");
        refresh_student();
    } else {
        swprintf(msg, 256, L"结清失败，请检查部分账期缴费状态后重试。");
        refresh_student();
    }
    set_status(msg);
}

/* 成员电费细分：自动分配度数 / 保存度数 / 填入待缴 / 按不同额度缴费 */
static void on_member_elec_action(int is_student, int action)
{
    char room[16], sid[32] = "", payer[64] = "";
    wchar_t amt[64] = L"", msg[256], wsid[64], wamt[32], wr[16];
    int month, kwh, id_room = is_student ? IDC_S_ROOM : IDC_E_ROOM;
    int id_month = is_student ? IDC_S_E_MONTH : IDC_E_MONTH;
    int id_sid = is_student ? IDC_S_E_SID : IDC_E_SID;
    int id_kwh = is_student ? IDC_S_E_KWH : IDC_E_KWH;
    int id_amt = is_student ? IDC_S_E_AMT : IDC_E_AMT;
    long cents = 0, due;
    int nw = 0, pc = 0, j;

    get_edit_a(id_room, room, sizeof(room));
    month = get_edit_int(id_month);
    if (month <= 0) month = g_s_month;
    get_edit_a(id_sid, sid, sizeof(sid));
    j = (int)strlen(sid);
    while (j > 0 && (sid[j - 1] == ' ' || sid[j - 1] == '\t')) sid[--j] = 0;
    if (room[0] == 0) {
        set_status(L"请先输入 4 位房号。");
        return;
    }
    u8_to_w(room, wr, 16);

    if (action == 0) {
        if (elec_usage_auto_init(month, room) == OK) {
            refresh_member_elec(is_student);
            swprintf(msg, 256, L"%ls 宿舍 %d%02d 已按住宿天数自动分配成员用电度数并重新生成饼图。",
                     wr, month / 100, month % 100);
        } else {
            wcscpy(msg, L"自动分配失败：请确认房号与账期已有抄表记录和账单。");
        }
        set_status(msg);
        return;
    }
    if (sid[0] == 0) {
        set_status(L"请先点击成员明细中的一行，或手动输入该成员的学号。");
        return;
    }
    u8_to_w(sid, wsid, 64);

    if (action == 1) {
        kwh = get_edit_int(id_kwh);
        if (elec_usage_set(month, room, sid, kwh) == OK) {
            refresh_member_elec(is_student);
            swprintf(msg, 256, L"已将 %ls 的用电度数设为 %d 度，其余成员自动守恒重算，饼图已更新。",
                     wsid, kwh);
        } else {
            wcscpy(msg, L"保存度数失败：请核对学号与度数（不得超过房间总用电度数）。");
        }
        set_status(msg);
        return;
    }
    due = elec_due_of(month, room, sid);
    if (action == 2) {
        if (due <= 0) {
            swprintf(msg, 256, L"%ls 当前电费已结清或没有待缴金额。", wsid);
        } else {
            swprintf(wamt, 32, L"%.2f", due / 100.0);
            SetDlgItemTextW(g_hwnd, id_amt, wamt);
            swprintf(msg, 256, L"已填入 %ls 的电费待缴 %ls 元，点「确认缴费」完成。", wsid, wamt);
        }
        set_status(msg);
        return;
    }
    /* action == 3：确认缴费 */
    GetDlgItemTextW(g_hwnd, id_amt, amt, 64);
    if (!parse_yuan_to_cents(amt, &cents)) {
        set_status(L"请输入合法的缴费金额（正数，最多两位小数）。");
        return;
    }
    w_to_u8(g_user_name, payer, sizeof(payer));
    if (elec_payment_add(month, room, sid, cents, payer) == OK) {
        money_str(cents, wamt, 32);
        arrears_check_room(room, 0, &nw, &pc);
        SetDlgItemTextW(g_hwnd, id_amt, L"");
        refresh_all();
        swprintf(msg, 256, L"%ls 成员 %ls 缴费 %ls 元成功，流水已保存%s。",
                 wr, wsid, wamt,
                 (pc && !arrears_power_off(room)) ? L"，宿舍已自动复电" : L"");
    } else {
        wcscpy(msg, L"缴费失败：金额不得超过该成员电费待缴或宿舍剩余待结。");
    }
    set_status(msg);
}

/* 点击成员电费明细行：自动填入学号、用电度数与待缴金额 */
static void on_elec_row_click(int is_student, int row)
{
    wchar_t wsid[64], wamt[32], wname[64], msg[256];
    int id_sid = is_student ? IDC_S_E_SID : IDC_E_SID;
    int id_kwh = is_student ? IDC_S_E_KWH : IDC_E_KWH;
    int id_amt = is_student ? IDC_S_E_AMT : IDC_E_AMT;
    if (row < 0 || row >= g_elec_n) return;
    u8_to_w(g_elec_rows[row].student_id, wsid, 64);
    u8_to_w(g_elec_rows[row].name, wname, 64);
    money_str(g_elec_rows[row].due, wamt, 32);
    SetDlgItemTextW(g_hwnd, id_sid, wsid);
    set_edit_int(id_kwh, g_elec_rows[row].kwh);
    SetDlgItemTextW(g_hwnd, id_amt, wamt);
    swprintf(msg, 256, L"已选择 %ls（%ls，%d 度，电费待缴 %ls 元），可修改金额后确认缴费。",
             wname, wsid, g_elec_rows[row].kwh, wamt);
    set_status(msg);
}

/* 管理员端：执行逾期检查、手动断电/复电 */
static void on_arrears_action(int action)
{
    char room[16], reason[96];
    wchar_t wr[16], msg[256];
    int nw = 0, pc = 0;

    if (action == 0) {
        if (arrears_check_all(0, &nw, &pc) != OK) {
            set_status(L"逾期检查失败，请检查数据文件写入权限。");
            return;
        }
        refresh_arrears();
        swprintf(msg, 256, L"逾期检查完成：本次补发 %d 次警告，供电状态变更 %d 处；当前 %d 个宿舍断电。",
                 nw, pc, g_ar_off_count);
        set_status(msg);
        return;
    }

    get_edit_a(IDC_AR_ROOM, room, sizeof(room));
    if (room[0] == 0) {
        set_status(L"请先输入要操作的 4 位房号。");
        return;
    }
    u8_to_w(room, wr, 16);
    w_to_u8((action == 1) ? L"管理员手动执行断电" : L"管理员手动恢复供电",
            reason, sizeof(reason));
    if (arrears_set_power(room, (action == 1) ? 1 : 0, reason, 0) != OK) {
        set_status(L"供电状态写回失败，请检查 data/power.txt 权限。");
        return;
    }
    refresh_arrears();
    if (action == 1) {
        swprintf(msg, 256, L"已对 %ls 宿舍执行断电，记录已保存。", wr);
    } else {
        swprintf(msg, 256,
                 L"已对 %ls 宿舍恢复供电%s。",
                 wr, (arrears_warn_count(room) >= ARREARS_WARN_CUTOFF &&
                      arrears_latest_overdue(room, 0, NULL, NULL) > 0)
                     ? L"；欠费未结清，下次逾期检查将再次断电" : L"");
    }
    set_status(msg);
}

static void load_price_form(void)
{
    set_edit_int(IDC_P_WATER, (int)price.water_price_cents);
    set_edit_int(IDC_P_L1, price.tier_limit[0]);
    set_edit_int(IDC_P_P1, (int)price.tier_price_cents[0]);
    set_edit_int(IDC_P_L2, price.tier_limit[1]);
    set_edit_int(IDC_P_P2, (int)price.tier_price_cents[1]);
    set_edit_int(IDC_P_P3, (int)price.tier_price_cents[2]);
}

static void switch_tab(int tab)
{
    int count = g_is_student ? STUDENT_NAV_COUNT : NAV_COUNT;
    int i;
    if (tab < 0 || tab >= count) return;
    g_cur_tab = tab;
    g_anim_t0 = GetTickCount64();
    start_indicator(NAV_TOP + tab * NAV_ITEM_H);
    for (i = 0; i < g_ctrl_count; i++) {
        if (g_is_student && g_ctrls[i].tab == -1 &&
            (int)GetDlgCtrlID(g_ctrls[i].hwnd) == IDC_S_ROOM &&
            (tab == 5 || tab == 6 || tab == 7)) {
            ShowWindow(g_ctrls[i].hwnd, SW_HIDE);
        } else if (g_ctrls[i].tab == -1 || g_ctrls[i].tab == tab) {
            ShowWindow(g_ctrls[i].hwnd, SW_SHOW);
        } else {
            ShowWindow(g_ctrls[i].hwnd, SW_HIDE);
        }
    }
    if (!g_is_student && tab == 3) load_price_form();
    refresh_all();
    InvalidateRect(g_hwnd, NULL, FALSE);
    start_anim();
}

/* ---------- 业务操作 ---------- */

static void on_generate_bills(void)
{
    int month = get_edit_int(IDC_MONTH);
    int i, n;
    if (!month_valid(month)) {
        set_status(L"生成失败：账期格式应为 YYYYMM，如 202611。");
        return;
    }
    for (i = 0; i < bill_count; i++) {
        if (bills[i].month == month) {
            set_status(L"生成失败：该账期已出账，请先点击「删除该月账单」。");
            return;
        }
    }
    n = generate_month_bills(month);
    if (n >= 0) {
        save_all();
        refresh_all();
        wchar_t msg[128];
        swprintf(msg, 128, L"生成成功：%d%02d 共生成 %d 条个人账单，已保存到 data/bills.txt。",
                 month / 100, month % 100, n);
        set_status(msg);
    } else {
        set_status(L"生成失败：请检查该账期是否有宿舍抄表、有效成员与合法单价配置。");
    }
}

static void on_delete_bills(void)
{
    int month = get_edit_int(IDC_MONTH);
    int n;
    if (!month_valid(month)) {
        set_status(L"删除失败：账期格式应为 YYYYMM。");
        return;
    }
    n = delete_month_bills(month);
    if (n >= 0) {
        save_all();
        refresh_all();
        wchar_t msg[128];
        swprintf(msg, 128, L"已删除 %d%02d 的 %d 条账单。", month / 100, month % 100, n);
        set_status(msg);
    } else {
        set_status(L"删除失败：账期非法。");
    }
}

static void on_export_bills(void)
{
    int month = get_edit_int(IDC_MONTH);
    if (report_export_txt(month, "data/bills_export.txt") == OK) {
        set_status(L"导出成功：已写入 data/bills_export.txt。");
    } else {
        set_status(L"导出失败：请检查账期与目录权限。");
    }
}

static void on_room_action(int action)
{
    Room r;
    memset(&r, 0, sizeof(r));
    get_edit_a(IDC_R_NO, r.room_no, sizeof(r.room_no));
    get_edit_a(IDC_R_WM, r.water_meter, sizeof(r.water_meter));
    get_edit_a(IDC_R_EM, r.elec_meter, sizeof(r.elec_meter));
    if (action == 0) {
        int ret = room_add(&r);
        set_status(ret == OK ? L"新增房间成功。" : L"新增失败：房号需为4位数字（第2位是楼层），且房号/表号不可重复。");
    } else if (action == 1) {
        int ret = room_update(&r);
        set_status(ret == OK ? L"修改房间成功。" : L"修改失败：房间不存在或表号冲突。");
    } else {
        int ret = room_delete(r.room_no);
        set_status(ret == OK ? L"删除房间成功。" : L"删除失败：房间不存在或仍有成员/抄表/账单引用。");
    }
    save_all();
    refresh_all();
}

static void on_member_action(int action)
{
    Member m;
    memset(&m, 0, sizeof(m));
    get_edit_a(IDC_M_SID, m.student_id, sizeof(m.student_id));
    get_edit_a(IDC_M_NAME, m.name, sizeof(m.name));
    get_edit_a(IDC_M_ROOM, m.room_no, sizeof(m.room_no));
    m.check_in_day = get_edit_int(IDC_M_IN);
    m.check_out_day = get_edit_int(IDC_M_OUT);
    if (action == 0) {
        int ret = member_add(&m);
        set_status(ret == OK ? L"新增成员成功。" : L"新增失败：学号重复、房号不存在或日期非法（退宿日填0表示住到月底）。");
    } else if (action == 1) {
        int ret = member_update(&m);
        set_status(ret == OK ? L"修改成员成功。" : L"修改失败：学号不存在或房号/日期非法。");
    } else {
        int ret = member_delete(m.student_id);
        set_status(ret == OK ? L"删除成员成功。" : L"删除失败：学号不存在或该成员已出账。");
    }
    save_all();
    refresh_all();
}

static void on_price_save(void)
{
    int i;
    if (price_set_water(get_edit_int(IDC_P_WATER)) != OK) {
        set_status(L"保存失败：水价不能为负。");
        return;
    }
    for (i = 0; i < MAX_TIERS; i++) {
        int upper = (i < 2) ? get_edit_int(i == 0 ? IDC_P_L1 : IDC_P_L2) : 999999;
        int cents = get_edit_int(i == 0 ? IDC_P_P1 : (i == 1 ? IDC_P_P2 : IDC_P_P3));
        if (price_set_tier(i, upper, cents) != OK) {
            set_status(L"保存失败：档位上限需递增，单价不能为负。");
            return;
        }
    }
    save_all();
    refresh_all();
    set_status(L"单价与阶梯配置已保存。");
}

static void on_reading_action(int action)
{
    Reading r;
    memset(&r, 0, sizeof(r));
    r.month = get_edit_int(IDC_D_MONTH);
    r.is_public = 0;  /* 按 CodeBuddy 口径：仅宿舍表，不设公共表 */
    r.floor = get_edit_int(IDC_D_FLOOR);
    get_edit_a(IDC_D_ROOM, r.room_no, sizeof(r.room_no));
    if (r.floor == 0 && strlen(r.room_no) == 4 &&
        r.room_no[0] >= '0' && r.room_no[0] <= '9' &&
        r.room_no[1] >= '1' && r.room_no[1] <= '9' &&
        r.room_no[2] >= '0' && r.room_no[2] <= '9' &&
        r.room_no[3] >= '0' && r.room_no[3] <= '9') {
        r.floor = r.room_no[1] - '0';
    }
    r.water_prev = get_edit_int(IDC_D_WP);
    r.water_curr = get_edit_int(IDC_D_WC);
    r.elec_prev = get_edit_int(IDC_D_EP);
    r.elec_curr = get_edit_int(IDC_D_EC);
    if (action == 0) {
        int ret = reading_add(&r);
        set_status(ret == OK ? L"新增抄表成功。" : L"新增失败：读数倒退、房号/楼层不符或同键已存在。");
    } else if (action == 1) {
        int ret = reading_update(&r);
        set_status(ret == OK ? L"修改抄表成功。" : L"修改失败：未找到对应账期的抄表记录。");
    } else {
        int ret = reading_delete(r.month, r.is_public, r.floor, r.room_no);
        set_status(ret == OK ? L"删除抄表成功。" : L"删除失败：记录不存在或对应账期已出账。");
    }
    save_all();
    refresh_all();
}

/* ---------- 现代主题绘制（统一按基准坐标缩放） ---------- */

static void fill_rect(HDC hdc, int x, int y, int w, int h, COLORREF color)
{
    RECT rc;
    rc.left = sx(x); rc.top = sy(y); rc.right = sx(x + w); rc.bottom = sy(y + h);
    FillRect(hdc, &rc, cached_brush(color));
}

/* 圆角矩形：内部强制 NULL_PEN，避免默认黑画笔在浅色底留下黑边 */
static void round_box(HDC hdc, int x, int y, int w, int h, int r, COLORREF color)
{
    HBRUSH old = (HBRUSH)SelectObject(hdc, cached_brush(color));
    HPEN oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    RoundRect(hdc, sx(x), sy(y), sx(x + w), sy(y + h), sx(r), sy(r));
    SelectObject(hdc, oldpen);
    SelectObject(hdc, old);
}

static void gradient_rect(HDC hdc, int x, int y, int w, int h, COLORREF top, COLORREF bot);

/* 柔和极光光晕：同心圆近似径向渐变，为磨砂玻璃提供透色背景 */
static void glass_orb(HDC hdc, int cx, int cy, int radius, COLORREF tint)
{
    int i, steps = 20;
    HPEN oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    for (i = steps; i >= 1; i--) {
        int rr = radius * i / steps;
        double t = (double)i / steps;
        int r = (int)(GetRValue(tint) * (1 - t) + GetRValue(CLR_BG) * t + 0.5);
        int g = (int)(GetGValue(tint) * (1 - t) + GetGValue(CLR_BG) * t + 0.5);
        int b = (int)(GetBValue(tint) * (1 - t) + GetBValue(CLR_BG) * t + 0.5);
        HBRUSH old = (HBRUSH)SelectObject(hdc, cached_brush(RGB(r, g, b)));
        Ellipse(hdc, sx(cx - rr), sy(cy - rr), sx(cx + rr), sy(cy + rr));
        SelectObject(hdc, old);
    }
    SelectObject(hdc, oldpen);
}

/* 玻璃拟态卡片：双层弥散阴影 + 冷白玻璃描边 + 顶部高光棱线 + 微透渐变 */
static void card_box(HDC hdc, int x, int y, int w, int h, int r, COLORREF fill)
{
    HPEN oldpen;
    HRGN rgn;
    (void)fill;
    oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, x + 3, y + 10, w, h, r + 2, CLR_SHADOW);
    round_box(hdc, x + 1, y + 4, w, h, r, RGB(232, 239, 249));
    round_box(hdc, x, y, w, h, r, CLR_BORDER);
    rgn = CreateRoundRectRgn(sx(x + 1), sy(y + 1), sx(x + w - 1), sy(y + h - 1),
                             sx(r > 1 ? r - 1 : 1), sy(r > 1 ? r - 1 : 1));
    if (rgn != NULL) {
        SelectClipRgn(hdc, rgn);
        gradient_rect(hdc, x + 1, y + 1, w - 2, h - 2, CLR_PANEL, CLR_PANEL_BOT);
        fill_rect(hdc, x + 1, y + 1, w - 2, 2, CLR_GLASS_EDGE);
        fill_rect(hdc, x + 1, y + h - 3, w - 2, 2, RGB(240, 246, 255));
        SelectClipRgn(hdc, NULL);
        DeleteObject(rgn);
    }
    SelectObject(hdc, oldpen);
}

/* 冰雾渐变 + 柔和极光光晕 + 极淡细网格，只生成一次并缓存为静态底图 */
static void paint_backdrop_static(HDC hdc)
{
    int gx, gy;
    HPEN pen, oldpen;
    gradient_rect(hdc, 0, 0, BASE_W, BASE_H, CLR_BG, CLR_BG_BOT);
    glass_orb(hdc, 360, 140, 300, RGB(202, 224, 255));
    glass_orb(hdc, 1360, 220, 340, RGB(224, 212, 255));
    glass_orb(hdc, 1220, 800, 320, RGB(206, 240, 244));
    glass_orb(hdc, 560, 840, 280, RGB(255, 230, 214));
    pen = CreatePen(PS_SOLID, 1, RGB(232, 239, 250));
    oldpen = (HPEN)SelectObject(hdc, pen);
    for (gx = NAV_W + 32; gx < BASE_W; gx += 64) {
        MoveToEx(hdc, sx(gx), sy(TOP_H), NULL);
        LineTo(hdc, sx(gx), sy(BASE_H - STATUS_H));
    }
    for (gy = TOP_H + 32; gy < BASE_H - STATUS_H; gy += 64) {
        MoveToEx(hdc, sx(NAV_W), sy(gy), NULL);
        LineTo(hdc, sx(BASE_W), sy(gy));
    }
    SelectObject(hdc, oldpen);
    DeleteObject(pen);
}

/* 垂直渐变（基准坐标），复用缓存画刷 */
static void gradient_rect(HDC hdc, int x, int y, int w, int h, COLORREF top, COLORREF bot)
{
    int ph = sy(h), i;
    int px = sx(x), pw = sx(x + w), py = sy(y);
    for (i = 0; i < ph; i++) {
        double t = (ph > 1) ? (double)i / (ph - 1) : 0.0;
        int rr = (int)(GetRValue(top) + (GetRValue(bot) - GetRValue(top)) * t + 0.5);
        int gg = (int)(GetGValue(top) + (GetGValue(bot) - GetGValue(top)) * t + 0.5);
        int bb = (int)(GetBValue(top) + (GetBValue(bot) - GetBValue(top)) * t + 0.5);
        RECT rc = { px, py + i, pw, py + i + 1 };
        FillRect(hdc, &rc, cached_brush(RGB(rr, gg, bb)));
    }
}

static void draw_text(HDC hdc, const wchar_t *s, int x, int y, HFONT font, COLORREF color)
{
    HFONT old = (HFONT)SelectObject(hdc, font);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);
    TextOutW(hdc, sx(x), sy(y), s, (int)wcslen(s));
    SelectObject(hdc, old);
}

static void draw_wrap(HDC hdc, const wchar_t *s, int x, int y, int w, int h,
                      HFONT font, COLORREF color)
{
    RECT rc;
    HFONT old = (HFONT)SelectObject(hdc, font);
    rc.left = sx(x); rc.top = sy(y); rc.right = sx(x + w); rc.bottom = sy(y + h);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);
    DrawTextW(hdc, s, -1, &rc, DT_LEFT | DT_TOP | DT_WORDBREAK);
    SelectObject(hdc, old);
}

static void draw_center(HDC hdc, const wchar_t *s, int x, int y, int w, int h,
                        HFONT font, COLORREF color)
{
    RECT rc;
    HFONT old = (HFONT)SelectObject(hdc, font);
    rc.left = sx(x); rc.top = sy(y); rc.right = sx(x + w); rc.bottom = sy(y + h);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);
    DrawTextW(hdc, s, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, old);
}

/* 自绘按钮使用物理像素坐标（不再经过缩放） */
static void round_box_px(HDC hdc, int x, int y, int w, int h, int r, COLORREF color)
{
    HBRUSH old = (HBRUSH)SelectObject(hdc, cached_brush(color));
    HPEN oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    RoundRect(hdc, x, y, x + w, y + h, r, r);
    SelectObject(hdc, oldpen);
    SelectObject(hdc, old);
}

static void gradient_box_px(HDC hdc, int x, int y, int w, int h, int r,
                            COLORREF top, COLORREF bot)
{
    int i;
    HRGN rgn = CreateRoundRectRgn(x, y, x + w, y + h, r, r);
    if (rgn == NULL) {
        round_box_px(hdc, x, y, w, h, r, top);
        return;
    }
    SelectClipRgn(hdc, rgn);
    for (i = 0; i < h; i++) {
        double t = (h > 1) ? (double)i / (h - 1) : 0.0;
        int rr = (int)(GetRValue(top) + (GetRValue(bot) - GetRValue(top)) * t + 0.5);
        int gg = (int)(GetGValue(top) + (GetGValue(bot) - GetGValue(top)) * t + 0.5);
        int bb = (int)(GetBValue(top) + (GetBValue(bot) - GetBValue(top)) * t + 0.5);
        RECT rc = { x, y + i, x + w, y + i + 1 };
        FillRect(hdc, &rc, cached_brush(RGB(rr, gg, bb)));
    }
    SelectClipRgn(hdc, NULL);
    DeleteObject(rgn);
}

static void draw_center_px(HDC hdc, const wchar_t *s, int x, int y, int w, int h,
                           HFONT font, COLORREF color)
{
    RECT rc = { x, y, x + w, y + h };
    HFONT old = (HFONT)SelectObject(hdc, font);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);
    DrawTextW(hdc, s, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, old);
}

/* 图标几何按设计坐标绘制，统一经 sx/sy 缩放，保证与徽章/导航块等比对齐 */
static void icon_line(HDC hdc, int x1, int y1, int x2, int y2)
{
    MoveToEx(hdc, sx(x1), sy(y1), NULL);
    LineTo(hdc, sx(x2), sy(y2));
}

static void icon_rect(HDC hdc, int x1, int y1, int x2, int y2)
{
    Rectangle(hdc, sx(x1), sy(y1), sx(x2), sy(y2));
}

static void icon_ellipse(HDC hdc, int x1, int y1, int x2, int y2)
{
    Ellipse(hdc, sx(x1), sy(y1), sx(x2), sy(y2));
}

static void icon_arc(HDC hdc, int x1, int y1, int x2, int y2,
                     int a1, int b1, int a2, int b2)
{
    Arc(hdc, sx(x1), sy(y1), sx(x2), sy(y2), sx(a1), sy(b1), sx(a2), sy(b2));
}

/* 线性导航图标：0总览 1房间 2成员 3单价 4抄表 5查询 6对比 7指南 */
static void draw_icon(HDC hdc, int kind, int x, int y, int size, COLORREF color)
{
    HPEN pen = CreatePen(PS_SOLID, sx(2), color);
    HPEN oldpen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldbr = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    int s = size, x2 = x + s, y2 = y + s, m = s / 2;

    switch (kind) {
    case 0: /* 仪表盘：四宫格 */
        icon_rect(hdc, x + 2, y + 2, x + m - 1, y + m - 1);
        icon_rect(hdc, x + m + 1, y + 2, x2 - 2, y + m - 1);
        icon_rect(hdc, x + 2, y + m + 1, x + m - 1, y2 - 2);
        icon_rect(hdc, x + m + 1, y + m + 1, x2 - 2, y2 - 2);
        break;
    case 1: /* 房间：屋顶 + 门 */
        icon_line(hdc, x + 2, y + m, x + m, y + 2);
        icon_line(hdc, x + m, y + 2, x2 - 2, y + m);
        icon_line(hdc, x + 4, y + m, x + 4, y2 - 2);
        icon_line(hdc, x + 4, y2 - 2, x2 - 4, y2 - 2);
        icon_line(hdc, x2 - 4, y2 - 2, x2 - 4, y + m);
        icon_rect(hdc, x + m - 3, y2 - 11, x + m + 3, y2 - 2);
        break;
    case 2: /* 成员：头 + 肩 */
        icon_ellipse(hdc, x + m - 5, y + 2, x + m + 5, y + 12);
        icon_arc(hdc, x + 2, y + 12, x2 - 2, y2 + 6, x2 - 2, y + m + 1, x + 2, y + m + 1);
        break;
    case 3: /* 单价：价签 */
        icon_line(hdc, x + 3, y + 3, x2 - 8, y + 3);
        icon_line(hdc, x2 - 8, y + 3, x2 - 3, y + 8);
        icon_line(hdc, x2 - 3, y + 8, x2 - 3, y2 - 3);
        icon_line(hdc, x2 - 3, y2 - 3, x + 3, y2 - 3);
        CloseFigure(hdc);
        icon_ellipse(hdc, x2 - 8, y + 6, x2 - 5, y + 9);
        draw_center(hdc, L"¥", x + 2, y + 8, s - 8, s - 10, g_font_small, color);
        break;
    case 4: /* 抄表：圆表盘 + 指针 */
        icon_ellipse(hdc, x + 2, y + 3, x2 - 2, y2 - 1);
        icon_line(hdc, x + m, y + m + 1, x + m + 4, y + 7);
        icon_line(hdc, x + m, y + m + 1, x + m - 3, y + m + 4);
        break;
    case 5: /* 查询：放大镜 */
        icon_ellipse(hdc, x + 2, y + 2, x2 - 7, y2 - 7);
        icon_line(hdc, x2 - 7, y2 - 7, x2 - 2, y2 - 2);
        break;
    case 6: /* 对比：柱状图 */
        icon_line(hdc, x + 2, y2 - 2, x2 - 2, y2 - 2);
        icon_rect(hdc, x + 4, y + m + 2, x + 8, y2 - 3);
        icon_rect(hdc, x + m - 2, y + 7, x + m + 2, y2 - 3);
        icon_rect(hdc, x2 - 9, y + 2, x2 - 5, y2 - 3);
        break;
    case 7: /* 指南：书本 */
        icon_line(hdc, x + 2, y + 4, x + m, y + 7);
        icon_line(hdc, x + m, y + 7, x2 - 2, y + 4);
        icon_line(hdc, x2 - 2, y + 4, x2 - 2, y2 - 3);
        icon_line(hdc, x2 - 2, y2 - 3, x + m, y2 - 1);
        icon_line(hdc, x + m, y2 - 1, x + 2, y2 - 3);
        CloseFigure(hdc);
        icon_line(hdc, x + m, y + 7, x + m, y2 - 1);
        break;
    case 8: /* 余额：钱包 */
        icon_rect(hdc, x + 2, y + 5, x2 - 2, y2 - 2);
        icon_line(hdc, x + 2, y + 5, x2 - 6, y + 5);
        icon_line(hdc, x2 - 6, y + 5, x2 - 6, y + 2);
        icon_line(hdc, x2 - 6, y + 2, x + 2, y + 2);
        CloseFigure(hdc);
        icon_ellipse(hdc, x2 - 8, y + m + 1, x2 - 3, y + m + 6);
        break;
    case 9: /* 逾期断电：闪电 */
        icon_line(hdc, x + m + 2, y + 2, x + 3, y + m + 2);
        icon_line(hdc, x + 3, y + m + 2, x + m - 1, y + m + 2);
        icon_line(hdc, x + m - 1, y + m + 2, x + m - 3, y2 - 2);
        icon_line(hdc, x + m - 3, y2 - 2, x2 - 3, y + m - 1);
        icon_line(hdc, x2 - 3, y + m - 1, x + m + 1, y + m - 1);
        CloseFigure(hdc);
        break;
    case 10: /* 饼图：扇形 + 缺角 */
        icon_line(hdc, x + m, y + m, x + m, y + 2);
        icon_arc(hdc, x + 2, y + 2, x2 - 2, y2 - 2, x + m, y + 2, x2 - 2, y + m);
        icon_line(hdc, x + m, y + 2, x + m, y + m);
        break;
    case 11: /* 消息提醒：铃铛 */
        icon_arc(hdc, x + 3, y + 2, x2 - 3, y2 - 5, x2 - 3, y + m, x + 3, y + m);
        icon_line(hdc, x + 3, y + m, x + 2, y2 - 5);
        icon_line(hdc, x + 2, y2 - 5, x2 - 2, y2 - 5);
        icon_line(hdc, x2 - 2, y2 - 5, x2 - 3, y + m);
        icon_ellipse(hdc, x + m - 2, y2 - 4, x + m + 2, y2);
        break;
    case 12: /* 数据管理：叠层数据库 */
        icon_ellipse(hdc, x + 2, y + 2, x2 - 2, y + 8);
        icon_line(hdc, x + 2, y + 5, x + 2, y + m + 2);
        icon_arc(hdc, x + 2, y + m - 1, x2 - 2, y + m + 5, x2 - 2, y + m + 2, x + 2, y + m + 2);
        icon_line(hdc, x + 2, y + m + 2, x2 - 2, y + 5);
        icon_line(hdc, x + 2, y + m + 2, x + 2, y2 - 2);
        icon_arc(hdc, x + 2, y2 - 5, x2 - 2, y2 + 1, x2 - 2, y2 - 2, x + 2, y2 - 2);
        icon_line(hdc, x + 2, y2 - 2, x2 - 2, y + m + 2);
        break;
    case 13: /* 系统设置：齿轮 */
        icon_ellipse(hdc, x + 4, y + 4, x2 - 4, y2 - 4);
        icon_ellipse(hdc, x + m - 2, y + m - 2, x + m + 2, y + m + 2);
        icon_line(hdc, x + m, y, x + m, y + 4);
        icon_line(hdc, x + m, y2 - 4, x + m, y2);
        icon_line(hdc, x, y + m, x + 4, y + m);
        icon_line(hdc, x2 - 4, y + m, x2, y + m);
        break;
    default:
        icon_ellipse(hdc, x + 2, y + 2, x2 - 2, y2 - 2);
        break;
    }
    SelectObject(hdc, oldbr);
    SelectObject(hdc, oldpen);
    DeleteObject(pen);
}

/* 圆形/圆角图标徽章 */
static void icon_badge(HDC hdc, int kind, int x, int y, int size,
                       COLORREF top, COLORREF bot)
{
    HPEN oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, x, y, size, size, 10, bot);
    round_box(hdc, x, y, size, size - 2, 10, top);
    SelectObject(hdc, oldpen);
    draw_icon(hdc, kind, x + size / 4, y + size / 4, size / 2, CLR_WHITE);
}

static void draw_pill(HDC hdc, const wchar_t *text, int x, int y, int w, int h,
                      COLORREF bg, COLORREF fg)
{
    HPEN oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, x, y, w, h, h / 2, bg);
    SelectObject(hdc, oldpen);
    draw_center(hdc, text, x, y, w, h, g_font_small, fg);
}

static void draw_page_heading(HDC hdc, const wchar_t *text, const wchar_t *sub)
{
    HPEN oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, CX - 2, 99, 9, 32, 4, RGB(220, 232, 252));
    gradient_rect(hdc, CX, 102, 5, 26, CLR_PRIMARY_H, CLR_INDIGO);
    SelectObject(hdc, oldpen);
    draw_text(hdc, text, CX + 18, 98, g_font_h, CLR_TITLE);
    if (sub != NULL) draw_text(hdc, sub, CX + 20, 127, g_font_small, CLR_MUTED);
    fill_rect(hdc, CX, 154, CW, 1, CLR_LINE);
    fill_rect(hdc, CX, 154, 96, 2, CLR_PRIMARY);
}

static void draw_note(HDC hdc, int x, int y, int w, int h, const wchar_t *text)
{
    HPEN oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, x, y, w, h, 12, CLR_BORDER);
    round_box(hdc, x + 1, y + 1, w - 2, h - 2, 11, RGB(249, 252, 255));
    fill_rect(hdc, x + 1, y + 12, 3, h - 24, CLR_PRIMARY);
    SelectObject(hdc, oldpen);
    draw_wrap(hdc, text, x + 20, y + 12, w - 38, h - 20, g_font_small, CLR_BODY);
}

static void draw_form_card(HDC hdc, int y, int h)
{
    card_box(hdc, CX, y, CW, h, 14, CLR_PANEL);
}

static void paint_topbar(HDC hdc)
{
    HPEN oldpen;
    gradient_rect(hdc, 0, 0, BASE_W, TOP_H, RGB(240, 244, 251), RGB(229, 237, 248));
    oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, 17, 13, 56, 56, 16, RGB(224, 234, 252));
    gradient_rect(hdc, 22, 18, 46, 46, CLR_PRIMARY_H, CLR_INDIGO);
    SelectObject(hdc, oldpen);
    draw_center(hdc, L"\u00A5", 22, 18, 46, 46, g_font_logo, CLR_WHITE);
    draw_text(hdc, L"宿舍水电费分摊与账单系统", 86, 12, g_font_title, CLR_TITLE);
    draw_text(hdc, g_is_student ? L"STUDENT PORTAL  \u00B7  宿舍费用查询与在线缴费"
                                : L"DORMITORY UTILITY BILLING  \u00B7  单机课程设计",
              86, 49, g_font_sub, CLR_MUTED);
    SelectObject(hdc, GetStockObject(NULL_PEN));
    if (g_is_student) {
        round_box(hdc, 1080, 18, 230, 48, 12, CLR_BORDER);
        round_box(hdc, 1081, 19, 228, 46, 11, CLR_BLUE_SOFT);
        draw_center(hdc, L"学生端  \u00B7  查询与缴费", 1080, 18, 230, 48,
                    g_font_btn, CLR_PRIMARY_D);
    } else {
        /* 账期胶囊底托 */
        round_box(hdc, 812, 18, 180, 48, 12, CLR_BORDER);
        round_box(hdc, 813, 19, 178, 46, 11, CLR_INPUT_BG);
    }
    SelectObject(hdc, oldpen);
    fill_rect(hdc, 0, TOP_H - 2, BASE_W, 1, CLR_LINE);
    gradient_rect(hdc, 0, TOP_H - 1, BASE_W, 1, CLR_PRIMARY, RGB(220, 230, 250));
}

static int nav_hit_test(int y)
{
    int count = g_is_student ? STUDENT_NAV_COUNT : NAV_COUNT;
    int i;
    if (y < NAV_TOP || y >= NAV_TOP + count * NAV_ITEM_H) return -1;
    i = (y - NAV_TOP) / NAV_ITEM_H;
    return (i >= 0 && i < count) ? i : -1;
}

static void paint_sidebar(HDC hdc)
{
    static const wchar_t *nav_admin[] = {
        L"总览与账单", L"房间档案", L"成员档案", L"单价配置",
        L"抄表记录", L"宿舍费用查询", L"查找与对比", L"余额查询",
        L"逾期与断电", L"成员电费", L"快速上手",
        L"消息提醒", L"数据管理", L"系统设置"
    };
    static const int icon_admin[] = { 0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 7, 11, 12, 13 };
    static const wchar_t *nav_student[] = {
        L"宿舍当前情况", L"费用余额", L"在线缴费", L"成员电费",
        L"逾期与供电", L"消息提醒", L"修改密码", L"学生指南"
    };
    static const int icon_student[] = { 1, 8, 5, 10, 9, 11, 13, 7 };
    const wchar_t **nav = g_is_student ? nav_student : nav_admin;
    const int *icon_kind = g_is_student ? icon_student : icon_admin;
    int count = g_is_student ? STUDENT_NAV_COUNT : NAV_COUNT;
    int i;
    HPEN oldpen;
    int ind_y = (int)(g_ind_y + 0.5);
    double hp = ease_out_cubic(anim_progress(g_hover_t0, 160));

    gradient_rect(hdc, 0, TOP_H, NAV_W, BASE_H - STATUS_H - TOP_H,
                  CLR_SIDEBAR, CLR_NAV_BOT);
    fill_rect(hdc, NAV_W - 2, TOP_H, 1, BASE_H - STATUS_H - TOP_H, CLR_LINE);
    fill_rect(hdc, NAV_W - 1, TOP_H, 1, BASE_H - STATUS_H - TOP_H, RGB(255, 255, 255));

    draw_text(hdc, L"工作区  /  WORKSPACE", 24, 90, g_font_sub, CLR_NAV_MUTED);
    fill_rect(hdc, 24, 107, 28, 1, CLR_PRIMARY);

    oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, 10, ind_y + 4, 8, NAV_ITEM_H - 8, 4, RGB(220, 232, 250));
    round_box(hdc, 12, ind_y + 7, 4, NAV_ITEM_H - 14, 2, CLR_PRIMARY_D);
    for (i = 0; i < count; i++) {
        int y = NAV_TOP + i * NAV_ITEM_H;
        COLORREF fg;
        if (i == g_cur_tab) {
            round_box(hdc, 16, y + 3, NAV_W - 30, NAV_ITEM_H - 6, 10, RGB(224, 232, 246));
            round_box(hdc, 14, y + 2, NAV_W - 28, NAV_ITEM_H - 4, 10, CLR_BORDER);
            round_box(hdc, 15, y + 3, NAV_W - 30, NAV_ITEM_H - 6, 9, CLR_NAV_ACTIVE);
        } else if (i == g_hover_nav) {
            round_box(hdc, 14, y + 2, NAV_W - 28, NAV_ITEM_H - 4, 10,
                      lerp_color(CLR_SIDEBAR, CLR_NAV_HOVER, hp));
        }
        fg = (i == g_cur_tab) ? CLR_TITLE :
             (i == g_hover_nav ? lerp_color(CLR_NAV_MUTED, CLR_NAV_TEXT, hp) : CLR_NAV_MUTED);
        if (i == g_cur_tab) {
            round_box(hdc, 25, y + 7, 28, 28, 9, RGB(224, 234, 255));
            gradient_rect(hdc, 28, y + 10, 22, 22, CLR_PRIMARY, CLR_INDIGO);
            draw_icon(hdc, icon_kind[i], 33, y + 15, 12, CLR_WHITE);
        } else {
            draw_icon(hdc, icon_kind[i], 32, y + 13, 16, fg);
        }
        draw_text(hdc, nav[i], 68, y + 10,
                  (i == g_cur_tab) ? g_font_btn : g_font, fg);
    }
    SelectObject(hdc, oldpen);

    /* 侧栏底部用户卡片：分层玻璃 + 霓虹在线指示 */
    {
        int uy = BASE_H - STATUS_H - 100;
        round_box(hdc, 14, uy, NAV_W - 28, 88, 12, CLR_BORDER);
        round_box(hdc, 15, uy + 1, NAV_W - 30, 86, 11, RGB(255, 255, 255));
        round_box(hdc, 25, uy + 14, 40, 40, 20, RGB(224, 234, 255));
        gradient_rect(hdc, 28, uy + 16, 34, 34, CLR_PRIMARY_H, CLR_INDIGO);
        {
            wchar_t initial[2] = { g_user_name[0], 0 };
            draw_center(hdc, initial, 28, uy + 16, 34, 34, g_font_h, CLR_WHITE);
        }
        draw_text(hdc, g_user_name, 76, uy + 16, g_font_btn, CLR_TITLE);
        draw_text(hdc, g_user_role, 76, uy + 40, g_font_small, CLR_NAV_TEXT);
        round_box(hdc, 188, uy + 16, 8, 8, 4, CLR_DOWN);
        draw_text(hdc, L"在线", 148, uy + 60, g_font_sub, CLR_NAV_MUTED);
    }
}

static void paint_status(HDC hdc)
{
    int y = BASE_H - STATUS_H;
    HPEN oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    gradient_rect(hdc, 0, y, BASE_W, STATUS_H, RGB(255, 255, 255), RGB(255, 255, 255));
    fill_rect(hdc, 0, y, BASE_W, 1, CLR_LINE);
    {
        double sp = anim_progress(g_status_t0, ANIM_STATUS_DUR);
        if (sp < 1.0) {
            int w = (int)(BASE_W * ease_out_cubic(sp));
            fill_rect(hdc, 0, y, w, 2, CLR_PRIMARY_H);
        }
    }
    round_box(hdc, 22, y + 17, 12, 12, 6, RGB(220, 232, 252));
    round_box(hdc, 24, y + 19, 8, 8, 4, CLR_PRIMARY_H);
    SelectObject(hdc, oldpen);
    draw_wrap(hdc, g_status, 46, y + 11, BASE_W - 250, 28, g_font_small, CLR_BODY);
    draw_text(hdc, L"C99 / Win32  \u00B7  单机课程设计", BASE_W - 230, y + 14,
              g_font_sub, CLR_MUTED);
}

static void paint_overview_cards(HDC hdc)
{
    static const wchar_t *labels[] = { L"房间数", L"成员数", L"抄表数", L"账单数" };
    static const wchar_t *units[]  = { L"间在册", L"名成员", L"条记录", L"条明细" };
    static const COLORREF tops[]   = { CLR_PRIMARY_H, CLR_CYAN, CLR_INDIGO, CLR_AMBER };
    static const COLORREF bots[]   = { CLR_PRIMARY_D, RGB(52, 188, 210),
                                       RGB(142, 114, 236), RGB(236, 162, 74) };
    int i;
    for (i = 0; i < 4; i++) {
        int x = CX + i * 310;
        wchar_t num[32];
        int value = (i == 0) ? room_count : (i == 1) ? member_count :
                    (i == 2) ? reading_count : bill_count;
        swprintf(num, 32, L"%d", value);
        card_box(hdc, x, 164, 290, 96, 14, CLR_PANEL);
        round_box(hdc, x + 18, 164, 42, 3, 2, tops[i]);
        icon_badge(hdc, i, x + 18, 180, 40, tops[i], bots[i]);
        draw_text(hdc, labels[i], x + 70, 188, g_font_small, CLR_MUTED);
        draw_text(hdc, num, x + 18, 224, g_font_stat, CLR_TITLE);
        draw_text(hdc, units[i], x + 86, 244, g_font_sub, CLR_MUTED);
    }
}

static void paint_query_cards(HDC hdc)
{
    static const wchar_t *labels[] = { L"水费合计", L"电费合计", L"宿舍总费用" };
    static const COLORREF tops[]   = { CLR_CYAN, CLR_AMBER, CLR_PRIMARY_H };
    static const COLORREF bots[]   = { RGB(52, 188, 210), RGB(236, 162, 74), CLR_INDIGO };
    static const long *vals[]      = { &g_q_water, &g_q_elec, &g_q_total };
    int i;
    for (i = 0; i < 3; i++) {
        int x = CX + i * 414;
        wchar_t num[48];
        money_str(*vals[i], num, 48);
        card_box(hdc, x, 238, 394, 96, 14, CLR_PANEL);
        round_box(hdc, x + 20, 238, 46, 3, 2, tops[i]);
        icon_badge(hdc, (i == 0) ? 5 : (i == 1) ? 4 : 0, x + 20, 254, 44,
                   tops[i], bots[i]);
        draw_text(hdc, labels[i], x + 78, 254, g_font_small, CLR_MUTED);
        draw_text(hdc, num, x + 78, 276, g_font_stat,
                  (i == 2) ? CLR_PRIMARY_D : CLR_TITLE);
        draw_text(hdc, L"元", x + 236, 298, g_font_sub, CLR_MUTED);
    }
}

static void paint_find_cards(HDC hdc)
{
    wchar_t lbl[4][64], num[4][64], pill[64];
    COLORREF tops[4], bots[4], val_color[4], pill_bg;
    int i;

    if (g_find_n > 0) {
        swprintf(lbl[0], 64, L"%ls 水费", g_find_month_label);
        swprintf(lbl[1], 64, L"%ls 电费", g_find_month_label);
        swprintf(lbl[2], 64, L"%ls 宿舍总费用", g_find_month_label);
    } else {
        wcscpy(lbl[0], L"水费");
        wcscpy(lbl[1], L"电费");
        wcscpy(lbl[2], L"宿舍总费用");
    }
    if (g_find_has_prev) {
        wcscpy(lbl[3], L"较上月增减");
        money_str(g_find_diff > 0 ? g_find_diff : -g_find_diff, pill, 48);
        if (g_find_diff > 0) {
            swprintf(num[3], 64, L"+%ls", pill);
            pill_bg = RGB(255, 235, 240);
            val_color[3] = CLR_UP;
        } else if (g_find_diff < 0) {
            swprintf(num[3], 64, L"-%ls", pill);
            pill_bg = RGB(228, 249, 242);
            val_color[3] = CLR_DOWN;
        } else {
            wcscpy(num[3], L"0.00");
            pill_bg = RGB(236, 242, 252);
            val_color[3] = CLR_MUTED;
        }
    } else {
        wcscpy(lbl[3], L"较上月增减");
        wcscpy(num[3], L"--");
        pill_bg = RGB(236, 242, 252);
        val_color[3] = CLR_MUTED;
    }
    money_str(g_find_water, num[0], 64);
    money_str(g_find_elec, num[1], 64);
    money_str(g_find_total, num[2], 64);
    tops[0] = CLR_CYAN;    bots[0] = RGB(52, 188, 210);
    tops[1] = CLR_AMBER;   bots[1] = RGB(226, 142, 58);
    tops[2] = CLR_PRIMARY_H; bots[2] = CLR_INDIGO;
    tops[3] = val_color[3]; bots[3] = (val_color[3] == CLR_UP) ? RGB(238, 118, 144) :
              (val_color[3] == CLR_DOWN) ? RGB(52, 190, 152) : RGB(226, 233, 245);
    val_color[0] = val_color[1] = CLR_TITLE;
    val_color[2] = CLR_PRIMARY_D;

    for (i = 0; i < 4; i++) {
        int x = CX + i * 310;
        card_box(hdc, x, 238, 290, 96, 14, CLR_PANEL);
        round_box(hdc, x + 18, 238, 42, 3, 2, tops[i]);
        icon_badge(hdc, (i == 0) ? 5 : (i == 1) ? 4 : (i == 2) ? 0 : 6,
                   x + 18, 254, 38, tops[i], bots[i]);
        draw_text(hdc, lbl[i], x + 66, 256, g_font_small, CLR_MUTED);
        draw_text(hdc, num[i], x + 18, 296, g_font_stat, val_color[i]);
        if (i == 3) draw_pill(hdc, L"元", x + 210, 314, 46, 22, pill_bg, val_color[i]);
        else draw_text(hdc, L"元", x + 196, 312, g_font_sub, CLR_MUTED);
    }
}

static void paint_find_chart(HDC hdc)
{
    card_box(hdc, CX, 362, CW, 162, 14, CLR_PANEL);
    round_box(hdc, CX + 22, 362, 46, 3, 2, CLR_PRIMARY);
    draw_text(hdc, L"费用趋势对比", CX + 22, 372, g_font_h, CLR_TITLE);
    draw_wrap(hdc, g_find_tip, CX + 174, 378, CW - 200, 26, g_font_small, CLR_MUTED);
    /* 图例 */
    round_box(hdc, CX + CW - 96, 378, 10, 10, 3, CLR_BAR_SOFT);
    draw_text(hdc, L"历史", CX + CW - 82, 374, g_font_sub, CLR_MUTED);
    round_box(hdc, CX + CW - 40, 378, 10, 10, 3, CLR_PRIMARY_H);
    draw_text(hdc, L"本月", CX + CW - 26, 374, g_font_sub, CLR_MUTED);

    if (g_find_n <= 0) {
        draw_center(hdc, g_find_room[0] ? L"未查到该房号的账单，请核对房号或先生成对应账期账单。"
                                        : L"输入房号后，这里将显示该宿舍各月费用柱状图",
                    CX + 20, 414, CW - 40, 90, g_font, CLR_MUTED);
        return;
    }

    {
        int start = (g_find_n > CHART_MONTHS) ? (g_find_n - CHART_MONTHS) : 0;
        int count = g_find_n - start;
        int x0 = CX + 44, chart_w = CW - 88, base_y = 502, max_h = 72;
        long max_v = 1;
        int slot, bar_w, i;
        HPEN oldpen;

        for (i = start; i < g_find_n; i++) {
            if (g_find_months[i].total > max_v) max_v = g_find_months[i].total;
        }
        slot = chart_w / count;
        bar_w = slot * 42 / 100;
        if (bar_w > 88) bar_w = 88;
        if (bar_w < 22) bar_w = 22;

        /* 深色 HUD 水平参考线 */
        for (i = 1; i <= 3; i++) {
            int gy = base_y - i * max_h / 3;
            fill_rect(hdc, x0, gy, chart_w, 1,
                      (i == 3) ? RGB(224, 233, 246) : RGB(232, 239, 250));
        }
        fill_rect(hdc, x0, base_y, chart_w, 1, CLR_BORDER);

        oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
        for (i = start; i < g_find_n; i++) {
            int idx = i - start;
            int cx = x0 + idx * slot + slot / 2;
            int full_h = (int)(g_find_months[i].total * max_h / max_v);
            double bp = ease_out_cubic(anim_progress(g_anim_t0 + (ULONGLONG)idx * 45, 360));
            int h = (int)(full_h * bp + 0.5);
            int is_cur = (i == g_find_n - 1);
            wchar_t lbl[16], amt[32], ml[16];
            HRGN rgn;
            if (h < 3) h = 3;
            /* 霓虹外发光底 + 圆角渐变柱 + 顶部亮线 */
            round_box(hdc, cx - bar_w / 2 - 3, base_y - h - 3,
                      bar_w + 6, h + 5, 10,
                      is_cur ? RGB(224, 236, 252) : RGB(228, 238, 252));
            rgn = CreateRoundRectRgn(sx(cx - bar_w / 2), sy(base_y - h),
                                     sx(cx + bar_w / 2), sy(base_y), sx(8), sy(8));
            if (rgn != NULL) {
                SelectClipRgn(hdc, rgn);
                gradient_rect(hdc, cx - bar_w / 2, base_y - h, bar_w, h,
                              is_cur ? CLR_PRIMARY_H : CLR_CYAN,
                              is_cur ? CLR_INDIGO : CLR_BAR_SOFT);
                fill_rect(hdc, cx - bar_w / 2, base_y - h, bar_w, 3,
                          is_cur ? CLR_WHITE : CLR_PRIMARY_H);
                SelectClipRgn(hdc, NULL);
                DeleteObject(rgn);
            }
            money_str(g_find_months[i].total, amt, 32);
            draw_center(hdc, amt, cx - 70, base_y - h - 22, 140, 20,
                        g_font_small, is_cur ? CLR_PRIMARY_D : CLR_BODY);
            month_label(g_find_months[i].month, ml);
            swprintf(lbl, 16, L"%ls%ls", ml, is_cur ? L" 本月" : L"");
            draw_center(hdc, lbl, cx - 70, base_y + 4, 140, 20,
                        g_font_small, is_cur ? CLR_PRIMARY_D : CLR_MUTED);
        }
        SelectObject(hdc, oldpen);
    }
}

static void paint_balance_cards(HDC hdc)
{
    wchar_t lbl[4][64], num[4][64];
    COLORREF tops[4], bots[4], val_color[4];
    int i;

    if (g_bal_n > 0) {
        swprintf(lbl[0], 64, L"%ls 应缴待结", g_bal_month_label);
    } else {
        wcscpy(lbl[0], L"当前账期应缴待结");
    }
    wcscpy(lbl[1], L"累计应缴待结");
    wcscpy(lbl[2], L"人均应缴待结");
    wcscpy(lbl[3], L"当前账期人数");

    money_str(g_bal_cur_total, num[0], 64);
    money_str(g_bal_all_total, num[1], 64);
    money_str(g_bal_cur_avg, num[2], 64);
    swprintf(num[3], 64, L"%d", g_bal_cur_count);

    tops[0] = CLR_AMBER;     bots[0] = RGB(226, 142, 58);
    tops[1] = CLR_PRIMARY_H; bots[1] = CLR_INDIGO;
    tops[2] = CLR_CYAN;      bots[2] = RGB(52, 188, 210);
    tops[3] = CLR_INDIGO;    bots[3] = RGB(142, 114, 236);
    val_color[0] = CLR_PRIMARY_D;
    val_color[1] = val_color[2] = val_color[3] = CLR_TITLE;

    for (i = 0; i < 4; i++) {
        int x = CX + i * 310;
        card_box(hdc, x, 238, 290, 96, 14, CLR_PANEL);
        round_box(hdc, x + 18, 238, 42, 3, 2, tops[i]);
        icon_badge(hdc, (i == 2) ? 2 : 8, x + 18, 254, 38, tops[i], bots[i]);
        draw_text(hdc, lbl[i], x + 66, 256, g_font_small, CLR_MUTED);
        draw_text(hdc, num[i], x + 18, 296, g_font_stat, val_color[i]);
        draw_pill(hdc, (i == 3) ? L"人" : L"元", x + 208, 314, 46, 22,
                  RGB(235, 242, 255), CLR_PRIMARY_D);
    }
}

/* 管理员「逾期与断电」KPI 卡片 */
static void paint_arrears_cards(HDC hdc)
{
    static const wchar_t *labels[] = { L"断电宿舍", L"逾期宿舍", L"累计警告", L"全部待结" };
    static const wchar_t *units[]  = { L"间断电", L"间逾期", L"次警告", L"元待结" };
    static const COLORREF tops[]   = { CLR_DANGER, CLR_AMBER, CLR_INDIGO, CLR_PRIMARY_H };
    static const COLORREF bots[]   = { RGB(228, 88, 112), RGB(226, 142, 58),
                                       RGB(142, 114, 236), CLR_PRIMARY_D };
    wchar_t num[4][48];
    int i;
    money_str(g_ar_due_total, num[3], 48);
    swprintf(num[0], 48, L"%d", g_ar_off_count);
    swprintf(num[1], 48, L"%d", g_ar_overdue_count);
    swprintf(num[2], 48, L"%d", g_ar_warn_count);
    for (i = 0; i < 4; i++) {
        int x = CX + i * 310;
        COLORREF vc = (i == 0 && g_ar_off_count > 0) ? CLR_DANGER :
                      (i == 1 && g_ar_overdue_count > 0) ? CLR_AMBER : CLR_TITLE;
        card_box(hdc, x, 292, 290, 96, 14, CLR_PANEL);
        round_box(hdc, x + 18, 292, 42, 3, 2, tops[i]);
        icon_badge(hdc, 9, x + 18, 308, 38, tops[i], bots[i]);
        draw_text(hdc, labels[i], x + 66, 310, g_font_small, CLR_MUTED);
        draw_text(hdc, num[i], x + 18, 350, g_font_stat, vc);
        draw_text(hdc, units[i], x + 196, 370, g_font_sub, CLR_MUTED);
    }
}

/* 学生「逾期与供电」顶部状态横幅 */
static void paint_student_ar_banner(HDC hdc)
{
    COLORREF bg = g_s_power_off ? RGB(255, 235, 240) :
                  (g_s_warn_count > 0 ? RGB(255, 246, 232) : RGB(228, 249, 242));
    COLORREF edge = g_s_power_off ? CLR_DANGER :
                    (g_s_warn_count > 0 ? CLR_AMBER : CLR_DOWN);
    wchar_t head[64], brief[96], wd[24];
    HPEN oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, CX, 166, CW, 58, 12, edge);
    round_box(hdc, CX + 1, 167, CW - 2, 56, 11, bg);
    SelectObject(hdc, oldpen);
    draw_text(hdc, L"房号", CX + 24, 184, g_font_small, CLR_BODY);
    if (g_s_power_off) {
        swprintf(head, 64, L"已断电  ·  警告 %d / %d 次", g_s_warn_count, ARREARS_WARN_CUTOFF);
        money_str(g_s_due, wd, 24);
        swprintf(brief, 96, L"请缴清全部 %ls 元欠费，系统将自动恢复供电", wd);
    } else if (g_s_warn_count > 0) {
        swprintf(head, 64, L"逾期警告 %d / %d 次  ·  供电中", g_s_warn_count, ARREARS_WARN_CUTOFF);
        swprintf(brief, 96, L"累计 %d 次警告后仍欠费将执行断电", ARREARS_WARN_CUTOFF);
    } else {
        wcscpy(head, L"正常供电  ·  无逾期警告");
        wcscpy(brief, L"账期次月 10 日截止，请按时缴费");
    }
    draw_pill(hdc, head, CX + 280, 178, 260, 34, edge, CLR_WHITE);
    draw_text(hdc, brief, CX + 560, 184, g_font_small, CLR_BODY);
}

static void paint_guide(HDC hdc)
{
    static const wchar_t *num[] = { L"01", L"02", L"03", L"04" };
    static const wchar_t *head[] = { L"维护档案", L"配置单价", L"抄表录入", L"生成与查询" };
    static const wchar_t *desc[] = {
        L"先在「房间档案」录入 4 位房号 BFSS（如 6321，第 2 位为楼层），再在「成员档案」登记学号、姓名与入住/退宿日。",
        L"在「单价配置」设定水价与三档阶梯电价，全部以「分」为单位，整数运算不产生浮点误差。",
        L"在「抄表记录」按月录入各宿舍水、电表起止读数；类型固定 0，楼层留空按房号第 2 位自动推导。",
        L"顶部选账期后点「生成账单」，按住宿天数把水电费分摊到个人；「查找与对比」按房号查费用与月度涨跌。"
    };
    static const wchar_t *check[] = {
        L"验收：能看到 6321 等房号，楼层自动推导。",
        L"验收：350 表示 3.50 元，档位上限递增。",
        L"验收：本月读数不小于上月读数。",
        L"验收：6321 宿舍 202611 合计 144.00 元。"
    };
    static const COLORREF tops[] = { CLR_PRIMARY_H, CLR_CYAN, CLR_INDIGO, CLR_AMBER };
    static const COLORREF bots[] = { CLR_PRIMARY_D, RGB(52, 188, 210),
                                     RGB(142, 114, 236), RGB(236, 162, 74) };
    int i, x;

    draw_page_heading(hdc, L"快速上手", L"四步上手，用完就能出账  ·  按顺序完成一次完整出账，所有操作随时可回改");

    for (i = 0; i < 4; i++) {
        double p = ease_out_cubic(anim_progress(g_anim_t0 + (ULONGLONG)i * 70, 340));
        int line_w, yoff;
        if (p <= 0.005) continue;
        line_w = (int)(250 * p + 0.5);
        yoff = (int)(16 * (1.0 - p) + 0.5);
        x = CX + i * 310;

        card_box(hdc, x, 174 + yoff, 290, 342, 14, CLR_PANEL);
        round_box(hdc, x + 20, 174 + yoff, 46, 3, 2, tops[i]);
        icon_badge(hdc, i, x + 20, 194 + yoff, 44, tops[i], bots[i]);
        draw_text(hdc, num[i], x + 226, 198 + yoff, g_font_num, RGB(206, 218, 238));
        draw_text(hdc, head[i], x + 20, 252 + yoff, g_font_h, CLR_TITLE);
        round_box(hdc, x + 20, 292 + yoff, 250, 4, 2, RGB(230, 237, 248));
        round_box(hdc, x + 20, 292 + yoff, line_w > 0 ? line_w : 1, 4, 2, tops[i]);
        draw_wrap(hdc, desc[i], x + 20, 314 + yoff, 250, 132, g_font_small, CLR_BODY);
        round_box(hdc, x + 16, 450 + yoff, 258, 50, 10, RGB(249, 252, 255));
        draw_wrap(hdc, check[i], x + 28, 460 + yoff, 234, 36, g_font_small, CLR_PRIMARY_D);
    }

    draw_text(hdc, L"本期口径与验收算例", CX, 540, g_font_h, CLR_TITLE);
    draw_note(hdc, CX, 580, CW, 132,
        L"房号为 4 位数字 BFSS（号楼 1~6、楼层 1~6、宿舍号 01~99）；宿舍水电费由本宿舍成员按住宿天数分担，"
        L"不设楼层公摊。202611 算例：6321 宿舍水 12 吨 × 3.50 元 = 42.00 元，电 180 度按三档阶梯 = 102.00 元，"
        L"合计 144.00 元；四人住宿天数 30/30/30/10，对应个人应缴 43.20 / 43.20 / 43.20 / 14.40 元。");
}

/* 成员电费占比饼状图（环形饼图 + 图例 + 入场动画） */
static void paint_elec_pie(HDC hdc, int y, int h)
{
    static const COLORREF pie_colors[8] = {
        CLR_PRIMARY, CLR_INDIGO, CLR_CYAN, CLR_AMBER,
        RGB(58, 186, 146), RGB(232, 106, 146), RGB(118, 128, 232), RGB(232, 178, 76)
    };
    int pcx, pcy, r, rh, i, row_h, max_rows, start_y;
    double bp, acc;
    HPEN oldpen, sep;
    wchar_t wf[32], wp[32];

    card_box(hdc, CX, y, CW, h, 14, CLR_PANEL);
    round_box(hdc, CX + 22, y, 46, 3, 2, CLR_PRIMARY);
    draw_text(hdc, L"成员电费占比（饼状图）", CX + 22, y + 10, g_font_h, CLR_TITLE);
    draw_wrap(hdc, g_elec_tip, CX + 250, y + 12, CW - 274, 36, g_font_small, CLR_MUTED);

    pcx = sx(CX + 170);
    pcy = sy(y + h / 2 + 12);
    r = sx(68);
    rh = sx(40);

    oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box_px(hdc, pcx - r - 8, pcy - r - 8, (r + 8) * 2, (r + 8) * 2,
                 r + 8, RGB(232, 240, 255));
    SelectObject(hdc, oldpen);

    bp = ease_out_cubic(anim_progress(g_anim_t0, 420));
    if (g_elec_n <= 0 || g_elec_fee_total <= 0) {
        SelectObject(hdc, GetStockObject(NULL_PEN));
        Ellipse(hdc, pcx - r, pcy - r, pcx + r, pcy + r);
        SelectObject(hdc, oldpen);
        Ellipse(hdc, pcx - rh, pcy - rh, pcx + rh, pcy + rh);
        draw_center(hdc, L"--", CX + 100, y + h / 2 - 12, 140, 26, g_font_h, CLR_MUTED);
        draw_center(hdc, L"输入房号后生成成员电费饼图", CX + 340, y + 70,
                    CW - 380, 40, g_font, CLR_MUTED);
        return;
    }

    sep = CreatePen(PS_SOLID, sx(2), CLR_WHITE);
    oldpen = (HPEN)SelectObject(hdc, sep);
    acc = 0.0;
    for (i = 0; i < g_elec_n; i++) {
        double frac = (double)g_elec_rows[i].share / (double)g_elec_fee_total;
        double a0 = (90.0 + 360.0 * acc) * 3.141592653589793 / 180.0;
        double a1 = (90.0 + 360.0 * (acc + frac * bp)) * 3.141592653589793 / 180.0;
        int x1 = pcx + (int)(r * cos(a0) + 0.5);
        int y1 = pcy - (int)(r * sin(a0) + 0.5);
        int x2 = pcx + (int)(r * cos(a1) + 0.5);
        int y2 = pcy - (int)(r * sin(a1) + 0.5);
        COLORREF c = pie_colors[i % 8];
        HBRUSH br = cached_brush(c);
        SelectObject(hdc, br);
        if (frac * bp >= 0.999) {
            Ellipse(hdc, pcx - r, pcy - r, pcx + r, pcy + r);
        } else {
            Pie(hdc, pcx - r, pcy - r, pcx + r, pcy + r, x1, y1, x2, y2);
        }
        acc += frac;
    }
    SelectObject(hdc, oldpen);
    DeleteObject(sep);

    /* 中心镂空，显示房间电费合计 */
    SelectObject(hdc, GetStockObject(NULL_PEN));
    SelectObject(hdc, cached_brush(CLR_PANEL));
    Ellipse(hdc, pcx - rh, pcy - rh, pcx + rh, pcy + rh);
    SelectObject(hdc, oldpen);
    money_str(g_elec_fee_total, wf, 32);
    draw_center(hdc, L"电费合计", CX + 100, y + h / 2 - 24, 140, 22, g_font_small, CLR_MUTED);
    draw_center(hdc, wf, CX + 100, y + h / 2 - 2, 140, 34, g_font_h, CLR_PRIMARY_D);

    /* 右侧图例：颜色、姓名、度数、电费、占比、已缴 */
    start_y = y + 50;
    row_h = (h - 62) / (g_elec_n > 0 ? g_elec_n : 1);
    if (row_h > 32) row_h = 32;
    if (row_h < 22) row_h = 22;
    max_rows = (h - 50) / row_h;
    if (max_rows > g_elec_n) max_rows = g_elec_n;
    for (i = 0; i < max_rows; i++) {
        int ly = start_y + i * row_h;
        int permille = (g_elec_fee_total > 0)
                       ? (int)(g_elec_rows[i].share * 1000 / g_elec_fee_total) : 0;
        wchar_t name[32], info[160], paid_info[96];
        u8_to_w(g_elec_rows[i].name, name, 32);
        money_str(g_elec_rows[i].share, wf, 32);
        money_str(g_elec_rows[i].paid, wp, 32);
        swprintf(info, 160, L"%d 度  \u00B7  %ls 元  \u00B7  %d.%d%%",
                 g_elec_rows[i].kwh, wf, permille / 10, permille % 10);
        swprintf(paid_info, 96, L"已缴 %ls 元", wp);
        round_box(hdc, CX + 340, ly + (row_h - 12) / 2, 12, 12, 4,
                  pie_colors[i % 8]);
        draw_text(hdc, name, CX + 362, ly + (row_h - 20) / 2, g_font_small, CLR_TITLE);
        draw_text(hdc, info, CX + 500, ly + (row_h - 20) / 2,
                  g_font_small, CLR_BODY);
        draw_text(hdc, paid_info, CX + 960, ly + (row_h - 20) / 2,
                  g_font_small, g_elec_rows[i].paid >= g_elec_rows[i].share
                  ? CLR_DOWN : CLR_MUTED);
        if (i < max_rows - 1) {
            fill_rect(hdc, CX + 340, ly + row_h - 2, CW - 370, 1, RGB(238, 243, 250));
        }
    }
}

static void paint_student_cards(HDC hdc, const wchar_t *labels[], const wchar_t *nums[],
                                const wchar_t *units[], long vals[], int colored)
{
    static const COLORREF tops[] = { CLR_PRIMARY_H, CLR_CYAN, CLR_INDIGO, CLR_AMBER };
    static const COLORREF bots[] = { CLR_PRIMARY_D, RGB(52, 188, 210),
                                     RGB(142, 114, 236), RGB(236, 162, 74) };
    int i;
    for (i = 0; i < 4; i++) {
        int x = CX + i * 310;
        COLORREF vc = colored ? (vals[i] > 0 ? CLR_PRIMARY_D : CLR_DOWN) : CLR_TITLE;
        card_box(hdc, x, 236, 290, 96, 14, CLR_PANEL);
        round_box(hdc, x + 18, 236, 42, 3, 2, tops[i]);
        icon_badge(hdc, i, x + 18, 252, 40, tops[i], bots[i]);
        draw_text(hdc, labels[i], x + 70, 260, g_font_small, CLR_MUTED);
        draw_text(hdc, nums[i], x + 18, 296, g_font_stat, vc);
        draw_text(hdc, units[i], x + 210, 316, g_font_sub, CLR_MUTED);
    }
}

static void paint_notice_cards(HDC hdc)
{
    wchar_t n0[32], n1[32], n2[32], n3[32];
    const wchar_t *labels[4], *nums[4], *units[4];
    long vals[4];
    swprintf(n0, 32, L"%d", g_notice_unread);
    swprintf(n1, 32, L"%d", g_notice_new);
    swprintf(n2, 32, L"%d", g_notice_due);
    swprintf(n3, 32, L"%d", g_notice_unpaid);
    labels[0]=L"未读消息"; labels[1]=L"新账单提醒";
    labels[2]=L"临近截止"; labels[3]=L"未缴费提醒";
    nums[0]=n0; nums[1]=n1; nums[2]=n2; nums[3]=n3;
    units[0]=L"条"; units[1]=L"条"; units[2]=L"条"; units[3]=L"条";
    vals[0]=g_notice_unread; vals[1]=g_notice_new;
    vals[2]=g_notice_due; vals[3]=g_notice_unpaid;
    paint_student_cards(hdc, labels, nums, units, vals, 1);
}

static void paint_student_content(HDC hdc)
{
    wchar_t n0[32], n1[32], n2[32], n3[32];
    const wchar_t *labels[4], *units[4], *nums[4];
    long vals[4];

    if (g_cur_tab == 0) {
        draw_page_heading(hdc, L"宿舍当前情况", L"实时查看本宿舍档案、当月水电用量与费用分摊");
        draw_pill(hdc, g_s_power_badge, CX + 1000, 101, 202, 32,
                  g_s_power_off ? CLR_DANGER :
                  (g_s_warn_count > 0 ? CLR_AMBER : RGB(228, 249, 242)),
                  (g_s_power_off || g_s_warn_count > 0) ? CLR_WHITE : CLR_DOWN);
        draw_text(hdc, L"房号", CX + 24, 176, g_font_small, CLR_BODY);
        draw_text(hdc, L"账期", CX + 270, 176, g_font_small, CLR_BODY);
        draw_text(hdc, L"输入 4 位房号与账期即时切换；数据来自已出账账单",
                  CX + 480, 180, g_font_small, CLR_MUTED);
        money_str(g_s_water, n0, 32);
        money_str(g_s_elec, n1, 32);
        money_str(g_s_total, n2, 32);
        money_str(g_s_all_due, n3, 32);
        labels[0]=L"本月水费"; labels[1]=L"本月电费"; labels[2]=L"宿舍合计"; labels[3]=L"本期应缴待结";
        nums[0]=n0; nums[1]=n1; nums[2]=n2; nums[3]=n3;
        units[0]=L"元"; units[1]=L"元"; units[2]=L"元"; units[3]=L"元";
        vals[0]=g_s_water; vals[1]=g_s_elec; vals[2]=g_s_total; vals[3]=g_s_all_due;
        paint_student_cards(hdc, labels, nums, units, vals, 0);
        draw_note(hdc, CX, 350, CW, 54, g_s_tip);
        draw_text(hdc, L"当前账期成员分摊明细", CX, 420, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 448, CW, 420, 14, CLR_PANEL);
    } else if (g_cur_tab == 1) {
        draw_page_heading(hdc, L"费用余额", L"按账期查看应缴、已缴与待结，明细精确到每位成员");
        draw_text(hdc, L"房号", CX + 24, 176, g_font_small, CLR_BODY);
        draw_text(hdc, L"输入 4 位房号即时切换，余额按宿舍汇总",
                  CX + 280, 180, g_font_small, CLR_MUTED);
        money_str(g_s_all_due, n0, 32);
        money_str(g_s_due, n1, 32);
        money_str(g_s_paid, n2, 32);
        swprintf(n3, 32, L"%d", g_s_month_count);
        labels[0]=L"本期应缴待结"; labels[1]=L"累计应缴待结"; labels[2]=L"累计已缴"; labels[3]=L"档案成员";
        nums[0]=n0; nums[1]=n1; nums[2]=n2; nums[3]=n3;
        units[0]=L"元"; units[1]=L"元"; units[2]=L"元"; units[3]=L"人";
        vals[0]=g_s_all_due; vals[1]=g_s_due; vals[2]=g_s_paid; vals[3]=g_s_month_count;
        paint_student_cards(hdc, labels, nums, units, vals, 1);
        draw_note(hdc, CX, 350, CW, 54, g_s_tip);
        draw_text(hdc, L"各账期费用与余额", CX, 420, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 448, CW, 210, 14, CLR_PANEL);
        draw_text(hdc, L"当前账期成员分摊明细", CX, 674, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 702, CW, 170, 14, CLR_PANEL);
    } else if (g_cur_tab == 2) {
        draw_page_heading(hdc, L"在线缴费", L"选择账期并输入金额，缴费后余额与流水即时更新");
        draw_pill(hdc, g_s_power_badge, CX + 1000, 101, 202, 32,
                  g_s_power_off ? CLR_DANGER :
                  (g_s_warn_count > 0 ? CLR_AMBER : RGB(228, 249, 242)),
                  (g_s_power_off || g_s_warn_count > 0) ? CLR_WHITE : CLR_DOWN);
        draw_text(hdc, L"房号", CX + 24, 176, g_font_small, CLR_BODY);
        draw_text(hdc, L"缴费按「宿舍 + 账期」记账，支持分次缴纳，累计不超过应缴",
                  CX + 280, 180, g_font_small, CLR_MUTED);
        card_box(hdc, CX, 236, CW, 180, 14, CLR_PANEL);
        round_box(hdc, CX + 22, 236, 46, 3, 2, CLR_PRIMARY);
        draw_text(hdc, L"发起一笔缴费", CX + 22, 246, g_font_h, CLR_TITLE);
        draw_text(hdc, L"账期", CX + 24, 300, g_font_small, CLR_BODY);
        draw_text(hdc, L"金额(元)", CX + 260, 300, g_font_small, CLR_BODY);
        {
            int pm = get_edit_int(IDC_S_PAY_MONTH);
            wchar_t summary[256], wb[24], wp[24], wd[24];
            if (pm <= 0) pm = g_s_month;
            money_str(payment_billed_room_month(g_s_room, pm), wb, 24);
            money_str(payment_paid_room_month(g_s_room, pm), wp, 24);
            money_str(payment_due_room_month(g_s_room, pm), wd, 24);
            swprintf(summary, 256,
                     L"当前账期 %d%02d：应缴 %ls 元  \u00B7  已缴 %ls 元  \u00B7  待结 %ls 元",
                     pm / 100, pm % 100, wb, wp, wd);
            draw_text(hdc, summary, CX + 24, 356, g_font_small, CLR_PRIMARY_D);
        }
        draw_note(hdc, CX, 436, CW, 54, g_s_pay_tip);
        draw_text(hdc, L"缴费流水", CX, 510, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 538, CW, 334, 14, CLR_PANEL);
    } else if (g_cur_tab == 3) {
        draw_page_heading(hdc, L"成员电费", L"按成员用电度数细分电费 · 选择成员按不同额度缴费 · 饼状图占比");
        draw_text(hdc, L"房号", CX + 24, 176, g_font_small, CLR_BODY);
        draw_text(hdc, L"账期", CX + 270, 176, g_font_small, CLR_BODY);
        draw_text(hdc, L"输入 4 位房号与账期，选择成员行即可为该成员缴纳不同额度电费",
                  CX + 480, 180, g_font_small, CLR_MUTED);
        card_box(hdc, CX, 236, CW, 100, 14, CLR_PANEL);
        draw_text(hdc, L"学号", CX + 20, 252, g_font_small, CLR_BODY);
        draw_text(hdc, L"度数", CX + 240, 252, g_font_small, CLR_BODY);
        draw_text(hdc, L"金额(元)", CX + 20, 302, g_font_small, CLR_BODY);
        draw_text(hdc, L"缴费同步计入宿舍总流水，缴清全部欠费自动复电",
                  CX + 600, 302, g_font_small, CLR_MUTED);
        paint_elec_pie(hdc, 346, 196);
        draw_text(hdc, L"成员电费明细（点击任一行选择成员）", CX, 552, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 580, CW, 140, 14, CLR_PANEL);
        draw_text(hdc, L"成员电费缴费流水", CX, 730, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 758, CW, 114, 14, CLR_PANEL);
    } else if (g_cur_tab == 4) {
        wchar_t n0[32], n1[32], n2[32], n3[32];
        const wchar_t *labels[4], *units[4], *nums[4];
        long vals[4];
        draw_page_heading(hdc, L"逾期与供电", L"逾期警告、断电阈值与复电状态实时提示");
        paint_student_ar_banner(hdc);
        swprintf(n0, 32, L"%d / %d", g_s_warn_count, ARREARS_WARN_CUTOFF);
        swprintf(n1, 32, L"%d 天", g_s_overdue_days);
        if (g_s_overdue_month > 0) swprintf(n2, 32, L"%d%02d", g_s_overdue_month / 100, g_s_overdue_month % 100);
        else wcscpy(n2, L"--");
        money_str(g_s_due, n3, 32);
        labels[0]=L"当前警告次数"; labels[1]=L"最早逾期天数"; labels[2]=L"最早逾期账期"; labels[3]=L"累计应缴待结";
        nums[0]=n0; nums[1]=n1; nums[2]=n2; nums[3]=n3;
        units[0]=L"次"; units[1]=L""; units[2]=L""; units[3]=L"元";
        vals[0]=g_s_warn_count; vals[1]=g_s_overdue_days;
        vals[2]=g_s_overdue_month; vals[3]=g_s_due;
        paint_student_cards(hdc, labels, nums, units, vals, 1);
        draw_text(hdc, L"当前欠费周期警告记录", CX, 354, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 382, CW, 212, 14, CLR_PANEL);
        draw_note(hdc, CX, 614, CW, 56, g_s_ar_tip);
        draw_text(hdc, L"逾期规则说明", CX, 690, g_font_h, CLR_TITLE);
        draw_note(hdc, CX, 718, CW, 130,
            L"账期次月 10 日为缴费截止日。逾期 1~7 天发第 1 次温馨提醒，8~15 天发第 2 次催缴警告，"
            L"16 天及以上发第 3 次最后警告；当前欠费周期累计 3 次警告且仍有逾期欠费时执行断电（对应供电控制接口，"
            L"课程设计以状态记录与界面警示模拟，后续可扩展继电器/GPIO 控制）。"
            L"在「在线缴费」点「结清全部欠费」，缴清所有账期后警告清零并自动恢复供电。");
    } else if (g_cur_tab == 5) {
        draw_page_heading(hdc, L"消息提醒", L"新账单、临近截止与未缴费提醒，仅显示本宿舍相关消息");
        paint_notice_cards(hdc);
        draw_text(hdc, L"消息列表（按时间倒序）", CX, 344, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 372, CW, BASE_H - STATUS_H - 372 - 16, 14, CLR_PANEL);
    } else if (g_cur_tab == 6) {
        draw_page_heading(hdc, L"修改密码", L"修改当前学生账号的登录密码，新密码至少 6 位");
        card_box(hdc, CX, 164, CW, 320, 14, CLR_PANEL);
        draw_text(hdc, L"当前账号", CX + 24, 186, g_font_small, CLR_BODY);
        draw_text(hdc, g_user_name, CX + 120, 184, g_font_btn, CLR_TITLE);
        draw_note(hdc, CX, 520, CW, 110,
                  L"修改成功后立即写回 data/users.txt，下次登录请使用新密码；管理员账号密码需由管理员在系统设置中修改。");
    } else if (g_cur_tab == 7) {
        static const wchar_t *head[] = { L"查本人宿舍", L"核对费用余额", L"在线缴费", L"查看流水" };
        static const wchar_t *desc[] = {
            L"顶部输入 4 位房号（如 6321）与账期，「宿舍当前情况」实时显示水费、电费、宿舍合计与成员分摊。",
            L"在「费用余额」查看各账期应缴、已缴、待结金额，以及当前账期每位成员的账单分摊明细。",
            L"在「在线缴费」选择账期与金额，点「全额结清」自动填入待结金额，再点「确认缴费」完成。",
            L"缴费成功后流水立即写入 data/payments.txt，余额与管理员端同步更新，重启后记录仍保留。"
        };
        static const COLORREF tops[] = { CLR_PRIMARY_H, CLR_CYAN, CLR_INDIGO, CLR_AMBER };
        static const COLORREF bots[] = { CLR_PRIMARY_D, RGB(52, 188, 210),
                                         RGB(142, 114, 236), RGB(236, 162, 74) };
        int i;
        draw_page_heading(hdc, L"学生使用指南", L"查询宿舍费用、按成员细分电费并在线缴费  ·  无需管理员权限");
        for (i = 0; i < 4; i++) {
            int x = CX + i * 310;
            card_box(hdc, x, 174, 290, 320, 14, CLR_PANEL);
            round_box(hdc, x + 20, 174, 46, 3, 2, tops[i]);
            icon_badge(hdc, i, x + 20, 194, 44, tops[i], bots[i]);
            draw_text(hdc, head[i], x + 20, 252, g_font_h, CLR_TITLE);
            round_box(hdc, x + 20, 292, 250, 4, 2, RGB(230, 237, 248));
            round_box(hdc, x + 20, 292, 250, 4, 2, tops[i]);
            draw_wrap(hdc, desc[i], x + 20, 314, 250, 150, g_font_small, CLR_BODY);
        }
        draw_text(hdc, L"计费口径与缴费说明", CX, 520, g_font_h, CLR_TITLE);
        draw_note(hdc, CX, 558, CW, 154,
            L"房号为 4 位数字 BFSS（第 2 位为楼层），宿舍水电费由本宿舍成员按住宿天数分担，不设楼层公摊。"
            L"金额全程以「分」为单位整数运算；账单应缴 = 水费 + 电费，应缴待结 = 账单应缴 - 已缴流水。"
            L"演示账号 student / 123456 默认查看 6321 宿舍，输入本人房号即可切换；缴费仅限不超过该账期应缴待结的金额。");
    }
}

static void paint_content(HDC hdc)
{
    if (g_is_student) {
        paint_student_content(hdc);
        return;
    }
    if (g_cur_tab == 0) {
        draw_page_heading(hdc, L"总览与账单", L"按账期查看个人分摊明细，支持生成、删除与导出账单");
        paint_overview_cards(hdc);
        card_box(hdc, CX, 274, CW, BASE_H - STATUS_H - 274 - 16, 14, CLR_PANEL);
    } else if (g_cur_tab == 1) {
        draw_page_heading(hdc, L"房间档案", L"维护楼栋、楼层与水/电表号，房号第 2 位即楼层");
        card_box(hdc, CX, 164, CW, 330, 14, CLR_PANEL);
        draw_form_card(hdc, 504, 352);
        draw_note(hdc, CX + 20, 708, CW - 40, 56,
                  L"房号第 2 位为楼层，如 6321 = 6 号楼 3 层 21 室；楼层由房号自动推导，房号与表号不可重复。");
    } else if (g_cur_tab == 2) {
        draw_page_heading(hdc, L"成员档案", L"登记学号、姓名与入住/退宿日期，作为住宿天数分摊依据");
        card_box(hdc, CX, 164, CW, 300, 14, CLR_PANEL);
        draw_form_card(hdc, 474, 382);
    } else if (g_cur_tab == 3) {
        draw_page_heading(hdc, L"单价配置", L"水价与三档阶梯电价，全程以「分」为单位整数运算");
        draw_note(hdc, CX, 164, CW, 52,
                  L"金额全程以「分」为单位：350 = 3.50 元；电价按三档阶梯累计，档位上限须递增。");
        draw_form_card(hdc, 226, 470);
        draw_note(hdc, CX, 724, CW, 80,
                  L"当前配置可直接用于「生成账单」。单价变更后需删除该月旧账单并重新生成，历史账单不会自动重算。");
    } else if (g_cur_tab == 4) {
        draw_page_heading(hdc, L"抄表记录", L"按月录入各宿舍水、电表起止读数，作为账单计算来源");
        card_box(hdc, CX, 164, CW, 300, 14, CLR_PANEL);
        draw_form_card(hdc, 474, 382);
    } else if (g_cur_tab == 5) {
        draw_page_heading(hdc, L"宿舍费用查询", L"只输入房号即可查看该宿舍各账期水电费与成员分摊");
        draw_form_card(hdc, 164, 68);
        draw_text(hdc, L"输入 4 位房号（如 6321）即时查询；留空点「查看全部」",
                  CX + 600, 186, g_font_small, CLR_MUTED);
        paint_query_cards(hdc);
        draw_text(hdc, L"按账期费用汇总", CX, 348, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 376, CW, 190, 14, CLR_PANEL);
        draw_text(hdc, L"成员分摊明细", CX, 580, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 608, CW, 264, 14, CLR_PANEL);
    } else if (g_cur_tab == 6) {
        draw_page_heading(hdc, L"查找与月份对比", L"输入房号，自动对比当前月份与历史账期费用变化");
        draw_form_card(hdc, 164, 68);
        draw_text(hdc, L"输入 4 位房号（如 6321）即时查找，自动对比当前月份与历史月份费用",
                  CX + 520, 186, g_font_small, CLR_MUTED);
        paint_find_cards(hdc);
        paint_find_chart(hdc);
        draw_text(hdc, L"各账期费用与环比", CX, 538, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 566, CW, 144, 14, CLR_PANEL);
        draw_text(hdc, L"当前账期成员分摊明细", CX, 714, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 742, CW, 130, 14, CLR_PANEL);
    } else if (g_cur_tab == 7) {
        draw_page_heading(hdc, L"余额查询", L"输入房号，查看该宿舍各账期应缴待结金额与成员明细");
        draw_form_card(hdc, 164, 68);
        draw_text(hdc, L"输入 4 位房号（如 6321）即时查询；待结金额按已出账账单统计",
                  CX + 520, 186, g_font_small, CLR_MUTED);
        paint_balance_cards(hdc);
        draw_note(hdc, CX, 348, CW, 54, g_bal_tip);
        draw_text(hdc, L"各账期应缴待结汇总", CX, 414, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 440, CW, 188, 14, CLR_PANEL);
        draw_text(hdc, L"当前账期成员应缴待结明细", CX, 642, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 670, CW, BASE_H - STATUS_H - 670 - 16, 14, CLR_PANEL);
    } else if (g_cur_tab == 8) {
        draw_page_heading(hdc, L"逾期与断电", L"账期次月 10 日截止 · 3 次警告后断电 · 结清自动复电");
        draw_note(hdc, CX, 164, CW, 54,
                  L"逾期 1~7 天发第 1 次温馨提醒，8~15 天第 2 次催缴警告，16 天及以上第 3 次最后警告；"
                  L"当前欠费周期累计 3 次警告且仍有逾期欠费时执行断电，全部账期结清自动复电。");
        draw_text(hdc, L"房号", CX + 24, 234, g_font_small, CLR_BODY);
        draw_text(hdc, L"可手动断电/复电，或点「执行逾期检查」批量补发警告",
                  CX + 752, 238, g_font_small, CLR_MUTED);
        paint_arrears_cards(hdc);
        draw_text(hdc, L"宿舍欠费与供电状态", CX, 408, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 436, CW, 200, 14, CLR_PANEL);
        draw_text(hdc, L"最近警告流水（倒序）", CX, 652, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 676, CW, 180, 14, CLR_PANEL);
    } else if (g_cur_tab == 9) {
        draw_page_heading(hdc, L"成员电费细分", L"按成员用电度数分摊电费 · 不同额度缴费 · 饼状图可视化");
        card_box(hdc, CX, 164, CW, 110, 14, CLR_PANEL);
        draw_text(hdc, L"房号", CX + 20, 184, g_font_small, CLR_BODY);
        draw_text(hdc, L"账期", CX + 196, 184, g_font_small, CLR_BODY);
        draw_text(hdc, L"学号", CX + 542, 184, g_font_small, CLR_BODY);
        draw_text(hdc, L"度数", CX + 756, 184, g_font_small, CLR_BODY);
        draw_text(hdc, L"金额(元)", CX + 20, 234, g_font_small, CLR_BODY);
        draw_text(hdc, L"点成员明细任一行可填入学号、度数与待缴金额；调整一人度数，其余成员自动按比例守恒",
                  CX + 600, 234, g_font_small, CLR_MUTED);
        paint_elec_pie(hdc, 286, 206);
        draw_text(hdc, L"成员电费明细与用电度数", CX, 502, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 530, CW, 160, 14, CLR_PANEL);
        draw_text(hdc, L"成员电费缴费流水", CX, 700, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 728, CW, 144, 14, CLR_PANEL);
    } else if (g_cur_tab == 10) {
        paint_guide(hdc);
    } else if (g_cur_tab == 11) {
        draw_page_heading(hdc, L"消息提醒", L"新账单、临近截止与未缴费提醒 · 幂等生成，不重复打扰");
        paint_notice_cards(hdc);
        draw_text(hdc, L"消息列表（按时间倒序）", CX, 344, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 372, CW, BASE_H - STATUS_H - 372 - 16, 14, CLR_PANEL);
    } else if (g_cur_tab == 12) {
        draw_page_heading(hdc, L"数据管理", L"CSV 主文件与 TXT 备份恢复");
        draw_note(hdc, CX, 164, CW, 92, g_dm_tip);
        draw_text(hdc, L"TXT 备份目录（选中后点「恢复选中备份」可回滚）", CX, 374, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 420, CW, 380, 14, CLR_PANEL);
        draw_note(hdc, CX, 812, CW, 44,
                  L"主文件：data/iot_store_master.csv（UTF-8 BOM）；备份目录：data/backup/；"
                  L"单月账单 CSV：data/bills_export.csv。");
    } else if (g_cur_tab == 13) {
        draw_page_heading(hdc, L"系统设置", L"修改登录密码 · 设置默认分摊方式与提醒策略");
        draw_text(hdc, L"默认分摊与提醒策略", CX, 186, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 214, CW, 190, 14, CLR_PANEL);
        draw_note(hdc, CX + 480, 240, CW - 500, 140,
                  L"0 = 按住宿天数分摊（R5，默认）；1 = 按成员用电度数分摊（R8，未登记度数时自动回退天数）。"
                  L"保存后新生成的账单按此方式分摊，历史账单保持不变；临近截止天数用于提前生成提醒。");
        draw_text(hdc, L"修改登录密码", CX, 440, g_font_h, CLR_TITLE);
        card_box(hdc, CX, 468, CW, 230, 14, CLR_PANEL);
        draw_note(hdc, CX, 720, CW, 110, g_st_tip);
    }
}

/* ---------- 统一按钮样式与绘制 ---------- */

enum {
    BTN_PRIMARY = 0, BTN_SECONDARY, BTN_SOFT, BTN_DANGER, BTN_TEXT, BTN_SIDEBAR
};

static int button_style(int id)
{
    switch (id) {
    case IDC_BTN_GEN: case IDC_L_LOGIN: case IDC_Q_SEARCH: case IDC_F_SEARCH:
    case IDC_B_SEARCH: case IDC_S_PAY_SUBMIT: case IDC_AR_CHECK: case IDC_S_PAY_ALL:
    case IDC_P_SAVE:  case IDC_R_ADD:   case IDC_M_ADD: case IDC_D_ADD:
    case IDC_E_PAY_SUBMIT: case IDC_S_E_PAY_SUBMIT:
    case IDC_N_SCAN: case IDC_S_N_SCAN: case IDC_ST_SAVE: case IDC_ST_PASS_SUBMIT:
    case IDC_S_PW_SUBMIT: case IDC_DM_IMPORT_CSV: case IDC_DM_RESTORE:
        return BTN_PRIMARY;
    case IDC_BTN_DELBILL: case IDC_R_DEL: case IDC_M_DEL: case IDC_D_DEL:
    case IDC_AR_CUTOFF:
        return BTN_DANGER;
    case IDC_BTN_FIND: case IDC_S_PAY_FULL: case IDC_AR_RESUME: case IDC_S_AR_REFRESH:
    case IDC_LOGOUT: case IDC_E_AUTO: case IDC_S_E_AUTO:
    case IDC_E_PAY_FULL: case IDC_S_E_PAY_FULL:
    case IDC_N_READALL: case IDC_S_N_READALL: case IDC_DM_EXPORT_CSV:
    case IDC_DM_BILLS_CSV: case IDC_DM_BACKUP:
        return BTN_SOFT;
    case IDC_L_CANCEL: case IDC_F_CLR: case IDC_B_CLR: case IDC_R_CLR: case IDC_M_CLR:
    case IDC_D_CLR: case IDC_P_LOAD: case IDC_Q_ALL: case IDC_N_CLEAR:
        return BTN_TEXT;
    case IDC_BTN_REFRESH:
        return BTN_SIDEBAR;
    default:
        return BTN_SECONDARY;
    }
}

static void draw_modern_button(HDC hdc, int w, int h, int style,
                               double hover, int pressed, const wchar_t *text)
{
    int r = sx(10);
    switch (style) {
    case BTN_PRIMARY: {
        COLORREF top = pressed ? CLR_PRIMARY_D : lerp_color(CLR_PRIMARY_H, CLR_PRIMARY, hover);
        COLORREF bot = pressed ? CLR_PRIMARY_D : lerp_color(CLR_INDIGO, CLR_PRIMARY_D, hover);
        /* 柔和投影 + 蓝紫渐变 + 顶部高光 */
        round_box_px(hdc, 0, 3, w, h, r, RGB(214, 224, 246));
        gradient_box_px(hdc, 0, 0, w, h, r, top, bot);
        round_box_px(hdc, 1, 1, w - 2, 2, r > 2 ? r - 2 : 1, RGB(255, 255, 255));
        draw_center_px(hdc, text, 0, 0, w, h, g_font_btn, RGB(255, 255, 255));
        break;
    }
    case BTN_SOFT:
        round_box_px(hdc, 0, 0, w, h, r, lerp_color(CLR_BORDER, CLR_PRIMARY, hover));
        round_box_px(hdc, 1, 1, w - 2, h - 2, r > 1 ? r - 1 : 1,
                     lerp_color(RGB(242, 247, 255), RGB(235, 241, 255), hover));
        draw_center_px(hdc, text, 0, 0, w, h, g_font_btn, CLR_PRIMARY_D);
        break;
    case BTN_DANGER:
        round_box_px(hdc, 0, 0, w, h, r, lerp_color(RGB(248, 208, 218), CLR_DANGER, hover));
        round_box_px(hdc, 1, 1, w - 2, h - 2, r > 1 ? r - 1 : 1,
                     lerp_color(RGB(255, 246, 248), CLR_DANGER, hover));
        draw_center_px(hdc, text, 0, 0, w, h, g_font_btn,
                       lerp_color(CLR_DANGER, CLR_WHITE, hover));
        break;
    case BTN_TEXT:
        if (hover > 0.005) {
            round_box_px(hdc, 0, 0, w, h, r,
                         lerp_color(CLR_PANEL, RGB(232, 240, 255), hover));
        }
        draw_center_px(hdc, text, 0, 0, w, h, g_font,
                       lerp_color(CLR_MUTED, CLR_PRIMARY_D, hover));
        break;
    case BTN_SIDEBAR:
        round_box_px(hdc, 0, 0, w, h, r, lerp_color(CLR_BORDER, CLR_PRIMARY, hover));
        round_box_px(hdc, 1, 1, w - 2, h - 2, r > 1 ? r - 1 : 1,
                     lerp_color(RGB(255, 255, 255), RGB(72, 108, 220), hover));
        draw_center_px(hdc, text, 0, 0, w, h, g_font_btn,
                       lerp_color(CLR_NAV_TEXT, CLR_WHITE, hover));
        break;
    default:
        round_box_px(hdc, 0, 0, w, h, r, lerp_color(CLR_BORDER, CLR_PRIMARY, hover));
        round_box_px(hdc, 1, 1, w - 2, h - 2, r > 1 ? r - 1 : 1,
                     lerp_color(RGB(255, 255, 255), RGB(235, 241, 255), hover));
        draw_center_px(hdc, text, 0, 0, w, h, g_font_btn,
                       lerp_color(CLR_TITLE, CLR_PRIMARY_D, hover));
        break;
    }
}

/* ---------- 登录界面绘制与窗口过程 ---------- */

static void paint_login_static(HDC hdc)
{
    static const wchar_t *feats[] = {
        L"按住宿天数精准分摊", L"阶梯电价 · 分整数运算", L"月度费用趋势一键对比"
    };
    int i, gx, gy;
    HPEN oldpen, gridpen;

    gradient_rect(hdc, 0, 0, LOGIN_W, LOGIN_H, CLR_BG, CLR_BG_BOT);
    glass_orb(hdc, 90, 90, 220, RGB(206, 224, 255));
    glass_orb(hdc, 560, 60, 240, RGB(226, 214, 255));
    glass_orb(hdc, 560, 420, 220, RGB(206, 240, 244));

    /* 左侧柔和磨砂品牌区：细网格 + 波纹光环 + 扫描光带 */
    gradient_rect(hdc, 0, 0, 260, LOGIN_H, RGB(236, 242, 255), RGB(226, 236, 253));
    gridpen = CreatePen(PS_SOLID, sx(1), RGB(220, 230, 248));
    oldpen = (HPEN)SelectObject(hdc, gridpen);
    for (gx = 32; gx < 260; gx += 36) {
        MoveToEx(hdc, sx(gx), 0, NULL);
        LineTo(hdc, sx(gx), sy(LOGIN_H));
    }
    for (gy = 32; gy < LOGIN_H; gy += 36) {
        MoveToEx(hdc, 0, sy(gy), NULL);
        LineTo(hdc, sx(260), sy(gy));
    }
    SelectObject(hdc, oldpen);
    DeleteObject(gridpen);

    oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, -90, LOGIN_H - 170, 280, 280, 140, RGB(218, 232, 254));
    round_box(hdc, -60, LOGIN_H - 140, 220, 220, 110, RGB(208, 224, 252));
    round_box(hdc, 96, -86, 150, 150, 75, RGB(222, 232, 254));
    SelectObject(hdc, oldpen);
    fill_rect(hdc, 259, 0, 1, LOGIN_H, CLR_BORDER);
    fill_rect(hdc, 260, 0, 1, LOGIN_H, RGB(255, 255, 255));

    /* 品牌徽标与柔和蓝紫标题 */
    oldpen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));
    round_box(hdc, 26, 32, 60, 60, 16, RGB(222, 232, 254));
    gradient_rect(hdc, 32, 38, 48, 48, CLR_PRIMARY, CLR_INDIGO);
    SelectObject(hdc, oldpen);
    draw_center(hdc, L"\u00A5", 32, 38, 48, 48, g_font_logo, CLR_WHITE);
    draw_text(hdc, L"宿舍水电费", 32, 112, g_font_title, CLR_TITLE);
    draw_text(hdc, L"分摊与账单系统", 32, 146, g_font_title, CLR_PRIMARY_D);
    fill_rect(hdc, 32, 184, 42, 2, CLR_PRIMARY);
    draw_text(hdc, L"DORMITORY UTILITY BILLING", 32, 198, g_font_sub, CLR_NAV_MUTED);
    draw_text(hdc, L"GLASS DESK  /  V1.0", 32, 218, g_font_sub, RGB(116, 142, 208));

    for (i = 0; i < 3; i++) {
        int fy = 266 + i * 44;
        round_box(hdc, 32, fy + 7, 7, 7, 4, CLR_PRIMARY);
        draw_text(hdc, feats[i], 50, fy, g_font_small, CLR_NAV_TEXT);
    }
    draw_text(hdc, L"C99 / Win32  \u00B7  单机课程设计", 32, LOGIN_H - 42,
              g_font_sub, CLR_NAV_MUTED);

    /* 右侧白玻璃表单卡片 */
    card_box(hdc, 276, 26, LOGIN_W - 300, 420, 16, CLR_PANEL);
    round_box(hdc, 296, 56, 4, 30, 2, CLR_PRIMARY);
    draw_text(hdc, L"欢迎回来", 312, 52, g_font_logo, CLR_TITLE);
    draw_text(hdc, L"登录工作台，继续管理宿舍账单", 296, 100, g_font_small, CLR_MUTED);

    draw_text(hdc, L"用户名", 296, 142, g_font_small, CLR_BODY);
    draw_text(hdc, L"密码", 296, 222, g_font_small, CLR_BODY);
    draw_center(hdc, L"默认账号 admin / 123456    学生账号 student / 123456",
                280, 448, LOGIN_W - 300, 24, g_font_sub, CLR_MUTED);
}

/* 登录页：静态底图只生成一次，每帧只叠加柔和扫描光带与提示文字 */
static void paint_login(HDC hdc)
{
    int w = sx(LOGIN_W), h = sy(LOGIN_H);
    double sp, fade, sweep_y;
    int i, sy_pos;

    if (g_l_bgdc == NULL || g_l_bgw != w || g_l_bgh != h) {
        ensure_buffer(hdc, w, h, &g_l_bgdc, &g_l_bgbmp, &g_l_bgw, &g_l_bgh);
        if (g_l_bgdc != NULL && g_l_bgbmp != NULL) {
            paint_login_static(g_l_bgdc);
        }
    }
    if (g_l_bgdc != NULL && g_l_bgbmp != NULL && g_l_bgw == w && g_l_bgh == h) {
        BitBlt(hdc, 0, 0, w, h, g_l_bgdc, 0, 0, SRCCOPY);
    } else {
        paint_login_static(hdc);
    }

    /* 持续循环的低频柔光扫描，两端渐隐，不刺眼 */
    sp = (double)((GetTickCount64() - g_login_t0) % ANIM_LOGIN_DUR) / (double)ANIM_LOGIN_DUR;
    fade = 1.0 - (sp > 0.5 ? (sp - 0.5) * 2.0 : (0.5 - sp) * 2.0);
    /* fill_rect 内部已按 sx/sy 缩放，这里必须传设计坐标，避免双重缩放侵入右侧卡片 */
    sweep_y = 24.0 + (LOGIN_H - 48.0) * sp;
    sy_pos = (int)(sweep_y + 0.5);
    for (i = 0; i < 4; i++) {
        int off = i * 3;
        double a = fade * (1.0 - i * 0.22) * 0.65;
        COLORREF c = lerp_color(RGB(235, 242, 255), RGB(168, 202, 250), a);
        fill_rect(hdc, 0, sy_pos - off, 259, 2, c);
    }
    if (fade > 0.15) {
        fill_rect(hdc, 0, sy_pos, 259, 1,
                  lerp_color(RGB(228, 236, 253), RGB(150, 190, 248), fade * 0.65));
    }

    if (g_login_err[0] != 0) {
        COLORREF c = (g_login_shake > 0 && g_login_shake % 2 == 0) ? CLR_BODY : CLR_DANGER;
        draw_text(hdc, g_login_err, 296, 298, g_font_small, c);
    } else {
        draw_text(hdc, L"请输入账号与密码后登录", 296, 298, g_font_small, CLR_MUTED);
    }
}

static LRESULT CALLBACK LoginProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_CREATE: {
        HWND h;
        g_login_t0 = GetTickCount64();
        SetTimer(hwnd, TIMER_LOGIN, 33, NULL);
        h = CreateWindowExW(0, L"EDIT", g_login_last_user,
                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                            sx(296), sy(168), sx(308), sy(40), hwnd,
                            (HMENU)(INT_PTR)IDC_L_USER, g_hInst, NULL);
        if (h) {
            SendMessageW(h, WM_SETFONT, (WPARAM)g_font, TRUE);
            modern_edit(h);
            SetWindowTextW(h, g_login_last_user);
        }
        h = CreateWindowExW(0, L"EDIT", L"123456",
                            WS_CHILD | WS_VISIBLE | WS_TABSTOP |
                            ES_PASSWORD | ES_AUTOHSCROLL,
                            sx(296), sy(248), sx(308), sy(40), hwnd,
                            (HMENU)(INT_PTR)IDC_L_PASS, g_hInst, NULL);
        if (h) {
            SendMessageW(h, WM_SETFONT, (WPARAM)g_font, TRUE);
            modern_edit(h);
            SetWindowTextW(h, L"123456");
        }
        h = CreateWindowExW(0, L"BUTTON", L"登  录",
                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW | BS_DEFPUSHBUTTON,
                            sx(296), sy(330), sx(308), sy(44), hwnd,
                            (HMENU)(INT_PTR)IDC_L_LOGIN, g_hInst, NULL);
        if (h) SendMessageW(h, WM_SETFONT, (WPARAM)g_font_btn, TRUE);
        h = CreateWindowExW(0, L"BUTTON", L"取消并退出",
                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                            sx(296), sy(384), sx(308), sy(30), hwnd,
                            (HMENU)(INT_PTR)IDC_L_CANCEL, g_hInst, NULL);
        if (h) SendMessageW(h, WM_SETFONT, (WPARAM)g_font_small, TRUE);
        return 0;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        ensure_buffer(hdc, rc.right, rc.bottom, &g_l_memdc, &g_l_membmp, &g_l_memw, &g_l_memh);
        if (g_l_memdc != NULL && g_l_membmp != NULL) {
            paint_login(g_l_memdc);
            exclude_children(hdc, hwnd);
            BitBlt(hdc, 0, 0, rc.right, rc.bottom, g_l_memdc, 0, 0, SRCCOPY);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_TIMER:
        if (wParam == TIMER_LOGIN) {
            ULONGLONG now = GetTickCount64();
            RECT rc = { sx(0), sy(0), sx(260), sy(LOGIN_H) };
            InvalidateRect(hwnd, &rc, FALSE);
            if (now > g_btn_t0 && now - g_btn_t0 < 170) {
                HWND ob = GetDlgItem(hwnd, g_btn_fade_old);
                HWND nb = GetDlgItem(hwnd, g_btn_fade_new);
                if (ob != NULL) InvalidateRect(ob, NULL, FALSE);
                if (nb != NULL) InvalidateRect(nb, NULL, FALSE);
            }
            if (g_login_shake > 0) {
                g_login_shake--;
                InvalidateRect(hwnd, NULL, FALSE);
            }
        }
        return 0;

    case WM_MOUSEMOVE: {
        int x = ix(LOWORD(lParam)), y = iy(HIWORD(lParam));
        int hover_id = 0;
        if (x >= 296 && x <= 604) {
            if (y >= 330 && y <= 374) hover_id = IDC_L_LOGIN;
            else if (y >= 384 && y <= 414) hover_id = IDC_L_CANCEL;
        }
        if (hover_id != g_login_hover_btn) {
            HWND oldb = GetDlgItem(hwnd, g_login_hover_btn);
            HWND newb = GetDlgItem(hwnd, hover_id);
            g_btn_fade_old = g_login_hover_btn;
            g_btn_fade_new = hover_id;
            g_btn_hover_on = (hover_id != 0);
            g_btn_t0 = GetTickCount64();
            g_login_hover_btn = hover_id;
            if (oldb != NULL) InvalidateRect(oldb, NULL, FALSE);
            if (newb != NULL) InvalidateRect(newb, NULL, FALSE);
        }
        return 0;
    }

    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)lParam;
        int w = dis->rcItem.right - dis->rcItem.left;
        int h = dis->rcItem.bottom - dis->rcItem.top;
        double hover = button_hover_alpha((int)dis->CtlID);
        int pressed = (dis->itemState & ODS_SELECTED) ? 1 : 0;
        const wchar_t *text = (dis->CtlID == IDC_L_LOGIN) ? L"登  录" : L"取消并退出";
        draw_modern_button(dis->hDC, w, h, button_style((int)dis->CtlID),
                           hover, pressed, text);
        return TRUE;
    }

    case WM_CTLCOLORSTATIC: {
        HDC hdc = (HDC)wParam;
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, CLR_BODY);
        return (LRESULT)g_br_panel;
    }
    case WM_CTLCOLORBTN:
    case WM_CTLCOLORSCROLLBAR:
        return (LRESULT)g_br_input;
    case WM_CTLCOLOREDIT: {
        HDC hdc = (HDC)wParam;
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, CLR_TITLE);
        return (LRESULT)g_br_input;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == IDC_L_CANCEL) {
            g_login_ok = 0;
            PostQuitMessage(0);
            return 0;
        }
        if (id == IDC_L_LOGIN) {
            wchar_t u[64] = L"", p[64] = L"";
            char ua[64] = "", pa[64] = "";
            int i;
            GetDlgItemTextW(hwnd, IDC_L_USER, u, 64);
            GetDlgItemTextW(hwnd, IDC_L_PASS, p, 64);
            if (u[0] == 0 || p[0] == 0) {
                wcscpy(g_login_err, L"请输入用户名和密码后再登录。");
                g_login_shake = 10;
                InvalidateRect(hwnd, NULL, FALSE);
                return 0;
            }
            w_to_u8(u, ua, sizeof(ua));
            w_to_u8(p, pa, sizeof(pa));
            for (i = 0; i < g_user_count; i++) {
                if (strcmp(ua, g_users[i].user) == 0 && strcmp(pa, g_users[i].pass) == 0) {
                    wcscpy(g_login_last_user, u);
                    u8_to_w(g_users[i].user, g_user_name, 64);
                    u8_to_w(g_users[i].role, g_user_role, 64);
                    g_is_student = (strcmp(g_users[i].role, "学生") == 0);
                    g_login_ok = 1;
                    DestroyWindow(hwnd);
                    return 0;
                }
            }
            wcscpy(g_login_err, L"用户名或密码错误，请重试。");
            g_login_shake = 10;
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        break;
    }

    case WM_DESTROY:
        KillTimer(hwnd, TIMER_LOGIN);
        if (g_l_bgbmp != NULL) DeleteObject(g_l_bgbmp);
        if (g_l_bgdc != NULL) DeleteDC(g_l_bgdc);
        g_l_bgbmp = NULL;
        g_l_bgdc = NULL;
        g_l_bgw = g_l_bgh = 0;
        if (g_l_membmp != NULL) DeleteObject(g_l_membmp);
        if (g_l_memdc != NULL) DeleteDC(g_l_memdc);
        g_l_membmp = NULL;
        g_l_memdc = NULL;
        g_login_hwnd = NULL;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

/* ---------- 主窗口控件布局 ---------- */

static void build_student_ui(void)
{
    static const wchar_t *bill_cols[] = {L"账期", L"房号", L"学号", L"姓名", L"天数", L"水费", L"电费", L"公摊", L"合计"};
    static const int bill_w[] = {100, 130, 180, 160, 90, 140, 140, 130, 140};
    static const wchar_t *sm_cols[] = {L"账期", L"人数", L"应缴(元)", L"已缴(元)", L"待结(元)", L"状态"};
    static const int sm_w[] = {160, 110, 200, 200, 200, 340};
    static const wchar_t *pay_cols[] = {L"账期", L"房号", L"缴费金额(元)", L"缴费时间", L"缴费人"};
    static const int pay_w[] = {160, 150, 220, 340, 340};
    static const wchar_t *sw_cols[] = {L"警告时间", L"账期", L"级别", L"逾期天数", L"提示内容"};
    static const int sw_w[] = {300, 150, 160, 150, 450};
    static const wchar_t *em_cols[] = {L"学号", L"姓名", L"天数", L"用电度数",
                                       L"电费应缴(元)", L"已缴电费(元)", L"待缴电费(元)", L"占比"};
    static const int em_w[] = {148, 126, 84, 146, 176, 176, 176, 150};
    static const wchar_t *ep_cols[] = {L"账期", L"学号", L"姓名", L"缴费金额(元)", L"缴费时间", L"缴费人"};
    static const int ep_w[] = {126, 146, 126, 166, 310, 310};

    /* 公共房号输入框：三个学生页共享，切换页签时保留 */
    add_edit(IDC_S_ROOM, CX + 84, 172, 160, -1);

    /* S0 宿舍当前情况 */
    add_edit(IDC_S_MONTH, CX + 330, 172, 120, 0);
    add_listview(IDC_S_LV_MEM, CX + 2, 452, CW - 4, 412, 0, bill_cols, bill_w, 9);

    /* S1 费用余额 */
    add_listview(IDC_S_LV_MONTH, CX + 2, 452, CW - 4, 202, 1, sm_cols, sm_w, 6);
    add_listview(IDC_S_LV_DET, CX + 2, 706, CW - 4, 162, 1, bill_cols, bill_w, 9);

    /* S2 在线缴费 */
    add_edit(IDC_S_PAY_MONTH, CX + 84, 286, 140, 2);
    add_edit(IDC_S_PAY_AMT, CX + 354, 286, 180, 2);
    add_button(IDC_S_PAY_FULL, L"全额结清", CX + 560, 282, 140, 2);
    add_button(IDC_S_PAY_SUBMIT, L"确认缴费", CX + 720, 282, 150, 2);
    add_button(IDC_S_PAY_ALL, L"结清全部欠费", CX + 890, 282, 170, 2);
    add_listview(IDC_S_LV_PAY, CX + 2, 542, CW - 4, 326, 2, pay_cols, pay_w, 5);

    /* S3 成员电费（细分度数、差异化缴费与饼状图） */
    add_edit(IDC_S_E_MONTH, CX + 330, 172, 120, 3);
    add_edit(IDC_S_E_SID, CX + 76, 246, 140, 3);
    add_edit(IDC_S_E_KWH, CX + 286, 246, 70, 3);
    add_button(IDC_S_E_SET_KWH, L"保存度数", CX + 372, 244, 110, 3);
    add_button(IDC_S_E_AUTO, L"按天数分配", CX + 496, 244, 140, 3);
    add_edit(IDC_S_E_AMT, CX + 130, 296, 150, 3);
    add_button(IDC_S_E_PAY_FULL, L"结清该成员", CX + 300, 296, 130, 3);
    add_button(IDC_S_E_PAY_SUBMIT, L"确认缴费", CX + 446, 296, 130, 3);
    add_listview(IDC_S_LV_ELEC_MEM, CX + 2, 582, CW - 4, 136, 3, em_cols, em_w, 8);
    add_listview(IDC_S_LV_ELEC_PAY, CX + 2, 760, CW - 4, 110, 3, ep_cols, ep_w, 6);

    /* S4 逾期与供电 */
    add_button(IDC_S_AR_REFRESH, L"刷新逾期状态", CX + 1020, 100, 180, 4);
    add_listview(IDC_S_LV_WARN, CX + 2, 386, CW - 4, 204, 4, sw_cols, sw_w, 5);

    /* S5 消息提醒 */
    {
        static const wchar_t *snc[] = {L"提醒时间", L"类型", L"房号", L"账期", L"状态", L"提醒标题", L"提醒内容"};
        static const int snw[] = {160, 100, 100, 100, 80, 340, 342};
        add_button(IDC_S_N_SCAN, L"扫描提醒", CX + 900, 100, 140, 5);
        add_button(IDC_S_N_READALL, L"全部已读", CX + 1050, 100, 140, 5);
        add_listview(IDC_S_LV_NOTICE, CX + 2, 372, CW - 4, 476, 5, snc, snw, 7);
    }

    /* S6 修改密码 */
    add_label(L"原密码", CX + 120, 250, 90, 6);
    add_edit(IDC_S_PW_OLD, CX + 230, 246, 220, 6);
    add_label(L"新密码(≥6位)", CX + 120, 320, 140, 6);
    add_edit(IDC_S_PW_NEW, CX + 280, 316, 220, 6);
    add_label(L"确认新密码", CX + 120, 390, 120, 6);
    add_edit(IDC_S_PW_NEW2, CX + 260, 386, 220, 6);
    add_button(IDC_S_PW_SUBMIT, L"修改密码", CX + 540, 316, 150, 6);

    SetDlgItemTextW(g_hwnd, IDC_S_ROOM, L"6321");
    set_edit_int(IDC_S_MONTH, g_s_month);
    set_edit_int(IDC_S_PAY_MONTH, g_s_month);
    set_edit_int(IDC_S_E_MONTH, g_s_month);
}

static void build_ui(void)
{
    HWND h;
    static const wchar_t *bill_cols[] = {L"账期", L"房号", L"学号", L"姓名", L"天数", L"水费", L"电费", L"公摊", L"合计"};
    static const int bill_w[] = {100, 130, 180, 160, 90, 140, 140, 130, 140};

    /* 顶栏右侧「退出登录」：管理员与学生均可返回登录界面重新登录 */
    add_ctrl(L"BUTTON", L"退出登录", BS_OWNERDRAW | WS_TABSTOP,
             1364, 20, 110, 44, IDC_LOGOUT, -1);

    if (g_is_student) {
        build_student_ui();
        return;
    }

    h = add_ctrl(L"STATIC", L"账期", SS_LEFT | SS_NOPREFIX, 820, 30, 44, 26, 0, -1);
    if (h != NULL) SendMessageW(h, WM_SETFONT, (WPARAM)g_font_small, TRUE);
    add_edit(IDC_MONTH, 868, 24, 80, -1);
    add_ctrl(L"BUTTON", L"生成账单", BS_OWNERDRAW | WS_TABSTOP,
             958, 22, 92, 38, IDC_BTN_GEN, -1);
    add_button(IDC_BTN_DELBILL, L"删除该月账单", 1058, 22, 104, -1);
    add_button(IDC_BTN_EXPORT, L"导出账单", 1170, 22, 84, -1);
    add_ctrl(L"BUTTON", L"查找对比", BS_OWNERDRAW | WS_TABSTOP,
             1262, 22, 90, 38, IDC_BTN_FIND, -1);
    add_button(IDC_BTN_REFRESH, L"刷新数据", 20, 722, 190, -1);

    /* 页签 0：总览（统计卡片与数字全部自绘，避免控件与文字重叠） */
    add_listview(IDC_LV_OVERVIEW, CX + 2, 278, CW - 4, BASE_H - STATUS_H - 278 - 20,
                 0, bill_cols, bill_w, 9);

    /* 页签 1：房间档案 */
    {
        const wchar_t *t[] = {L"房号", L"楼层", L"水表号", L"电表号"};
        const int w[] = {240, 140, 420, 422};
        add_listview(IDC_LV_ROOM, CX + 2, 168, CW - 4, 322, 1, t, w, 4);
    }
    add_label(L"房号(4位)", CX + 24, 550, 110, 1);
    add_edit(IDC_R_NO, CX + 138, 546, 180, 1);
    add_label(L"水表号", CX + 380, 550, 90, 1);
    add_edit(IDC_R_WM, CX + 474, 546, 220, 1);
    add_label(L"电表号", CX + 760, 550, 90, 1);
    add_edit(IDC_R_EM, CX + 854, 546, 220, 1);
    add_button(IDC_R_ADD, L"新增房间", CX + 24, 640, 140, 1);
    add_button(IDC_R_UPD, L"修改房间", CX + 180, 640, 140, 1);
    add_button(IDC_R_DEL, L"删除房间", CX + 336, 640, 140, 1);
    add_button(IDC_R_CLR, L"清空表单", CX + 492, 640, 140, 1);

    /* 页签 2：成员档案 */
    {
        const wchar_t *t[] = {L"学号", L"姓名", L"房号", L"入住日", L"退宿日"};
        const int w[] = {280, 240, 220, 241, 241};
        add_listview(IDC_LV_MEMBER, CX + 2, 168, CW - 4, 292, 2, t, w, 5);
    }
    add_label(L"学号", CX + 24, 522, 60, 2);
    add_edit(IDC_M_SID, CX + 88, 518, 200, 2);
    add_label(L"姓名", CX + 360, 522, 60, 2);
    add_edit(IDC_M_NAME, CX + 424, 518, 180, 2);
    add_label(L"房号", CX + 680, 522, 60, 2);
    add_edit(IDC_M_ROOM, CX + 744, 518, 180, 2);
    add_label(L"入住日", CX + 24, 586, 80, 2);
    add_edit(IDC_M_IN, CX + 108, 582, 120, 2);
    add_label(L"退宿日", CX + 300, 586, 80, 2);
    add_edit(IDC_M_OUT, CX + 384, 582, 120, 2);
    add_label(L"退宿日填 0 表示住到月底", CX + 580, 586, 400, 2);
    add_button(IDC_M_ADD, L"新增成员", CX + 24, 676, 140, 2);
    add_button(IDC_M_UPD, L"修改成员", CX + 180, 676, 140, 2);
    add_button(IDC_M_DEL, L"删除成员", CX + 336, 676, 140, 2);
    add_button(IDC_M_CLR, L"清空表单", CX + 492, 676, 140, 2);

    /* 页签 3：单价配置 */
    add_label(L"水价(分/吨)", CX + 24, 276, 130, 3);
    add_edit(IDC_P_WATER, CX + 158, 272, 150, 3);
    add_label(L"第1档上限(度)", CX + 24, 342, 150, 3);
    add_edit(IDC_P_L1, CX + 178, 338, 140, 3);
    add_label(L"第1档单价(分)", CX + 390, 342, 150, 3);
    add_edit(IDC_P_P1, CX + 544, 338, 140, 3);
    add_label(L"第2档上限(度)", CX + 24, 408, 150, 3);
    add_edit(IDC_P_L2, CX + 178, 404, 140, 3);
    add_label(L"第2档单价(分)", CX + 390, 408, 150, 3);
    add_edit(IDC_P_P2, CX + 544, 404, 140, 3);
    add_label(L"第3档单价(分)", CX + 24, 474, 150, 3);
    add_edit(IDC_P_P3, CX + 178, 470, 140, 3);
    add_label(L"第3档无上限，超过第2档上限的用电均按此单价计", CX + 390, 474, 600, 3);
    add_button(IDC_P_SAVE, L"保存配置", CX + 24, 560, 140, 3);
    add_button(IDC_P_LOAD, L"读取当前值", CX + 180, 560, 150, 3);

    /* 页签 4：抄表记录 */
    {
        const wchar_t *t[] = {L"账期", L"类型", L"楼层", L"房号", L"水起", L"水止", L"电起", L"电止"};
        const int w[] = {140, 120, 100, 180, 170, 170, 171, 171};
        add_listview(IDC_LV_READING, CX + 2, 168, CW - 4, 292, 4, t, w, 8);
    }
    add_label(L"账期", CX + 24, 522, 56, 4);
    add_edit(IDC_D_MONTH, CX + 84, 518, 120, 4);
    add_label(L"类型", CX + 260, 522, 56, 4);
    add_ctrl(L"EDIT", L"0", ES_READONLY | ES_AUTOHSCROLL,
             CX + 320, 518, 60, 36, IDC_D_TYPE, 4);
    add_label(L"楼层", CX + 440, 522, 56, 4);
    add_edit(IDC_D_FLOOR, CX + 500, 518, 80, 4);
    add_label(L"房号", CX + 640, 522, 56, 4);
    add_edit(IDC_D_ROOM, CX + 700, 518, 150, 4);
    add_label(L"水起", CX + 24, 586, 56, 4);
    add_edit(IDC_D_WP, CX + 84, 582, 120, 4);
    add_label(L"水止", CX + 260, 586, 56, 4);
    add_edit(IDC_D_WC, CX + 320, 582, 120, 4);
    add_label(L"电起", CX + 500, 586, 56, 4);
    add_edit(IDC_D_EP, CX + 560, 582, 120, 4);
    add_label(L"电止", CX + 740, 586, 56, 4);
    add_edit(IDC_D_EC, CX + 800, 582, 120, 4);
    add_button(IDC_D_ADD, L"新增抄表", CX + 24, 676, 140, 4);
    add_button(IDC_D_UPD, L"修改抄表", CX + 180, 676, 140, 4);
    add_button(IDC_D_DEL, L"删除抄表", CX + 336, 676, 140, 4);
    add_button(IDC_D_CLR, L"清空表单", CX + 492, 676, 140, 4);

    /* 页签 5：宿舍费用查询（只输房号） */
    {
        const wchar_t *st[] = {L"账期", L"房号", L"人数", L"水费(元)", L"电费(元)", L"公摊(元)", L"宿舍总费用(元)"};
        const int sw[] = {140, 160, 120, 200, 200, 200, 190};
        add_label(L"房号", CX + 24, 176, 56, 5);
        add_edit(IDC_Q_ROOM, CX + 84, 172, 160, 5);
        add_button(IDC_Q_SEARCH, L"查询宿舍费用", CX + 270, 170, 160, 5);
        add_button(IDC_Q_ALL, L"查看全部", CX + 446, 170, 120, 5);
        add_listview(IDC_LV_RSUM, CX + 2, 380, CW - 4, 182, 5, st, sw, 7);
        add_listview(IDC_LV_RDET, CX + 2, 612, CW - 4, 256, 5, bill_cols, bill_w, 9);
    }

    /* 页签 6：查找与月份对比 */
    {
        const wchar_t *cm[] = {L"账期", L"人数", L"水费(元)", L"电费(元)",
                               L"宿舍总费用(元)", L"较上月(元)", L"环比"};
        const int cw[] = {130, 100, 180, 180, 210, 210, 200};
        add_label(L"房号", CX + 24, 176, 56, 6);
        add_edit(IDC_F_ROOM, CX + 84, 172, 160, 6);
        add_button(IDC_F_SEARCH, L"查找", CX + 270, 170, 110, 6);
        add_button(IDC_F_CLR, L"清空", CX + 396, 170, 100, 6);
        add_listview(IDC_LV_FMONTH, CX + 2, 570, CW - 4, 136, 6, cm, cw, 7);
        add_listview(IDC_LV_FDET, CX + 2, 746, CW - 4, 122, 6, bill_cols, bill_w, 9);
    }

    /* 页签 7：余额查询（应缴待结，纯查询） */
    {
        const wchar_t *bm[] = {L"账期", L"人数", L"水费待结(元)", L"电费待结(元)",
                               L"公摊(元)", L"应缴待结(元)", L"状态"};
        const int bw[] = {130, 100, 180, 180, 160, 232, 228};
        const wchar_t *bd[] = {L"账期", L"房号", L"学号", L"姓名", L"天数",
                               L"水费(元)", L"电费(元)", L"应缴待结(元)"};
        const int bdw[] = {120, 140, 190, 170, 90, 170, 168, 160};
        add_label(L"房号", CX + 24, 176, 56, 7);
        add_edit(IDC_B_ROOM, CX + 84, 172, 160, 7);
        add_button(IDC_B_SEARCH, L"查询余额", CX + 270, 170, 120, 7);
        add_button(IDC_B_CLR, L"清空", CX + 406, 170, 100, 7);
        add_listview(IDC_LV_BMONTH, CX + 2, 442, CW - 4, 184, 7, bm, bw, 7);
        add_listview(IDC_LV_BDET, CX + 2, 672, CW - 4, 182, 7, bd, bdw, 8);
    }

    /* 页签 8：逾期与断电 */
    {
        const wchar_t *ar[] = {L"房号", L"最早逾期账期", L"逾期天数", L"警告次数",
                               L"供电状态", L"累计待结(元)", L"状态原因"};
        const int arw[] = {120, 160, 120, 130, 180, 160, 340};
        const wchar_t *wr[] = {L"警告时间", L"房号", L"账期", L"级别", L"逾期天数", L"提示内容"};
        const int wrw[] = {260, 130, 130, 140, 130, 420};
        add_edit(IDC_AR_ROOM, CX + 84, 228, 160, 8);
        add_button(IDC_AR_CHECK, L"执行逾期检查", CX + 270, 226, 160, 8);
        add_button(IDC_AR_CUTOFF, L"手动断电", CX + 450, 226, 130, 8);
        add_button(IDC_AR_RESUME, L"手动复电", CX + 596, 226, 130, 8);
        add_listview(IDC_LV_AR_ROOM, CX + 2, 440, CW - 4, 192, 8, ar, arw, 7);
        add_listview(IDC_LV_AR_WARN, CX + 2, 678, CW - 4, 176, 8, wr, wrw, 6);
    }

    /* 页签 9：成员电费细分与饼状图 */
    {
        const wchar_t *em[] = {L"学号", L"姓名", L"天数", L"用电度数",
                               L"电费应缴(元)", L"已缴电费(元)", L"待缴电费(元)", L"占比"};
        const int emw[] = {148, 126, 84, 146, 176, 176, 176, 150};
        const wchar_t *ep[] = {L"账期", L"学号", L"姓名", L"缴费金额(元)", L"缴费时间", L"缴费人"};
        const int epw[] = {126, 146, 126, 166, 310, 310};
        add_edit(IDC_E_ROOM, CX + 76, 172, 100, 9);
        add_edit(IDC_E_MONTH, CX + 252, 172, 100, 9);
        add_button(IDC_E_AUTO, L"按天数分配度数", CX + 372, 170, 150, 9);
        add_edit(IDC_E_SID, CX + 596, 172, 140, 9);
        add_edit(IDC_E_KWH, CX + 800, 172, 70, 9);
        add_button(IDC_E_SET_KWH, L"保存度数", CX + 886, 170, 110, 9);
        add_edit(IDC_E_AMT, CX + 130, 222, 150, 9);
        add_button(IDC_E_PAY_FULL, L"结清该成员", CX + 300, 222, 130, 9);
        add_button(IDC_E_PAY_SUBMIT, L"确认缴费", CX + 446, 222, 130, 9);
        add_listview(IDC_LV_ELEC_MEM, CX + 2, 532, CW - 4, 156, 9, em, emw, 8);
        add_listview(IDC_LV_ELEC_PAY, CX + 2, 730, CW - 4, 140, 9, ep, epw, 6);
    }

    /* 页签 11：消息提醒 */
    {
        static const wchar_t *nc[] = {L"提醒时间", L"类型", L"房号", L"账期", L"状态", L"提醒标题", L"提醒内容"};
        static const int nw[] = {160, 100, 100, 100, 80, 340, 342};
        add_button(IDC_N_SCAN, L"扫描生成提醒", CX + 820, 100, 140, 11);
        add_button(IDC_N_READALL, L"全部标为已读", CX + 970, 100, 140, 11);
        add_button(IDC_N_CLEAR, L"清空已读", CX + 1120, 100, 100, 11);
        add_listview(IDC_LV_NOTICE, CX + 2, 372, CW - 4, 476, 11, nc, nw, 7);
    }

    /* 页签 12：数据管理 */
    {
        static const wchar_t *bc[] = {L"备份目录", L"说明"};
        static const int bw[] = {420, 802};
        add_button(IDC_DM_EXPORT_CSV, L"导出CSV主文件", CX + 300, 100, 150, 12);
        add_button(IDC_DM_IMPORT_CSV, L"导入CSV主文件", CX + 460, 100, 150, 12);
        add_button(IDC_DM_BILLS_CSV, L"导出本月账单CSV", CX + 620, 100, 170, 12);
        add_button(IDC_DM_BACKUP, L"备份TXT", CX + 800, 100, 120, 12);
        add_button(IDC_DM_RESTORE, L"恢复选中备份", CX + 930, 100, 150, 12);
        add_listview(IDC_LV_BACKUP, CX + 2, 420, CW - 4, 380, 12, bc, bw, 2);
    }

    /* 页签 13：系统设置 */
    add_label(L"默认分摊方式", CX + 24, 224, 130, 13);
    add_edit(IDC_ST_SPLIT, CX + 170, 220, 80, 13);
    add_label(L"临近截止提前天数", CX + 24, 284, 150, 13);
    add_edit(IDC_ST_DAYS, CX + 170, 280, 80, 13);
    add_label(L"启动自动提醒", CX + 24, 344, 130, 13);
    add_edit(IDC_ST_AUTO, CX + 170, 340, 80, 13);
    add_button(IDC_ST_SAVE, L"保存系统设置", CX + 300, 280, 150, 13);
    add_label(L"登录账号", CX + 24, 500, 90, 13);
    add_edit(IDC_ST_USER, CX + 130, 496, 180, 13);
    add_label(L"原密码", CX + 24, 560, 90, 13);
    add_edit(IDC_ST_OLD, CX + 130, 556, 180, 13);
    add_label(L"新密码(≥6位)", CX + 360, 560, 140, 13);
    add_edit(IDC_ST_NEW, CX + 510, 556, 180, 13);
    add_label(L"确认新密码", CX + 740, 560, 120, 13);
    add_edit(IDC_ST_NEW2, CX + 870, 556, 180, 13);
    add_button(IDC_ST_PASS_SUBMIT, L"修改密码", CX + 130, 630, 150, 13);

    set_edit_int(IDC_MONTH, 202611);
    set_edit_int(IDC_D_MONTH, 202611);
    SetDlgItemTextW(g_hwnd, IDC_E_ROOM, L"6321");
    set_edit_int(IDC_E_MONTH, 202611);
    SetDlgItemTextW(g_hwnd, IDC_F_ROOM, L"6321");
    SetDlgItemTextW(g_hwnd, IDC_B_ROOM, L"6321");
    SetDlgItemTextW(g_hwnd, IDC_AR_ROOM, L"6321");
}

/* ---------- 消息提醒 / 数据管理 / 系统设置操作 ---------- */

static void on_notice_action(int is_student, int action)
{
    int n = 0;
    wchar_t msg[256];
    if (action == 0) {
        notice_scan(0, &n);
        swprintf(msg, 256, L"提醒扫描完成：本次新增 %d 条（当前共 %d 条，未读 %d 条）。",
                 n, notice_count, notice_unread_count(is_student ? g_s_room : NULL));
    } else if (action == 1) {
        n = notice_mark_read_all(is_student ? g_s_room : NULL);
        swprintf(msg, 256, L"已将 %d 条提醒标为已读。", n);
    } else {
        n = notice_clear_read();
        swprintf(msg, 256, L"已清空 %d 条已读提醒。", n);
    }
    refresh_notice(is_student);
    set_status(msg);
}

static int lv_selected_text(HWND lv, wchar_t *out, int cap)
{
    int i, n = ListView_GetItemCount(lv);
    for (i = 0; i < n; i++) {
        if (ListView_GetItemState(lv, i, LVIS_SELECTED) != 0) {
            ListView_GetItemText(lv, i, 0, out, cap);
            return 1;
        }
    }
    return 0;
}

static void on_dataman_action(int action)
{
    wchar_t msg[256], dir[64] = L"";
    char adir[64] = "";
    int month;
    switch (action) {
    case 0: /* 导出 CSV 主文件 */
        if (dataman_export_csv(MASTER_CSV_PATH) == OK) {
            swprintf(g_dm_tip, 512, L"已导出 CSV 主文件：%s（UTF-8 BOM，Excel 可直接打开）。",
                     MASTER_CSV_PATH);
            set_status(L"导出成功：已生成 data/iot_store_master.csv。");
        } else {
            swprintf(g_dm_tip, 512, L"导出失败：%ls", dataman_last_error());
            set_status(L"导出 CSV 主文件失败。");
        }
        break;
    case 1: /* 导入 CSV 主文件 */
        if (dataman_import_csv(MASTER_CSV_PATH) == OK) {
            settings_load_users("data/users.txt");
            swprintf(g_dm_tip, 512, L"已从 CSV 主文件导入全部数据并写回 TXT（导入前已自动备份）。");
            set_status(L"导入成功：CSV 主文件已同步至 TXT 数据文件。");
            refresh_all();
        } else {
            swprintf(g_dm_tip, 512, L"导入失败并已回滚：%ls", dataman_last_error());
            set_status(L"导入 CSV 主文件失败，已自动回滚到导入前状态。");
        }
        break;
    case 2: /* 导出本月账单 CSV */
        month = get_edit_int(IDC_MONTH);
        if (!month_valid(month)) month = g_s_month;
        if (dataman_export_bills_csv(month, "data/bills_export.csv") == OK) {
            swprintf(g_dm_tip, 512, L"已导出 %d%02d 账单 CSV：data/bills_export.csv。",
                     month / 100, month % 100);
            set_status(L"导出成功：本月账单 CSV 已生成。");
        } else {
            swprintf(g_dm_tip, 512, L"导出失败：%ls", dataman_last_error());
            set_status(L"导出账单 CSV 失败。");
        }
        break;
    case 3: /* 备份 TXT */
        if (dataman_backup_txt(adir, sizeof(adir)) == OK) {
            u8_to_w(adir, dir, 64);
            swprintf(g_dm_tip, 512, L"已创建 TXT 全量备份：data/backup/%ls", dir);
            swprintf(msg, 256, L"备份成功：data/backup/%ls", dir);
            set_status(msg);
        } else {
            swprintf(g_dm_tip, 512, L"备份失败：%ls", dataman_last_error());
            set_status(L"备份 TXT 失败。");
        }
        break;
    case 4: /* 恢复选中备份 */
        if (!lv_selected_text(GetDlgItem(g_hwnd, IDC_LV_BACKUP), dir, 64)) {
            set_status(L"请先在下方的备份列表中选择一个备份目录。");
            return;
        }
        w_to_u8(dir, adir, sizeof(adir));
        if (dataman_restore_txt(adir) == OK) {
            swprintf(g_dm_tip, 512, L"已从备份 %ls 恢复全部 TXT 数据（恢复前已自动备份当前数据）。", dir);
            swprintf(msg, 256, L"恢复成功：已载入备份 %ls。", dir);
            set_status(msg);
            refresh_all();
        } else {
            swprintf(g_dm_tip, 512, L"恢复失败：%ls", dataman_last_error());
            set_status(L"恢复备份失败。");
        }
        break;
    default:
        break;
    }
    refresh_dataman();
}

static void on_settings_action(int is_student, int action)
{
    char u[64] = "", o[64] = "", n1[64] = "", n2[64] = "";
    wchar_t msg[256];
    if (is_student) {
        w_to_u8(g_user_name, u, sizeof(u));
        get_edit_a(IDC_S_PW_OLD, o, sizeof(o));
        get_edit_a(IDC_S_PW_NEW, n1, sizeof(n1));
        get_edit_a(IDC_S_PW_NEW2, n2, sizeof(n2));
        if (strcmp(n1, n2) != 0) {
            set_status(L"修改失败：两次输入的新密码不一致。");
            return;
        }
        if (settings_change_password(u, o, n1) != OK) {
            set_status(L"修改失败：请检查原密码，且新密码不少于 6 位并不同于原密码。");
            return;
        }
        SetDlgItemTextW(g_hwnd, IDC_S_PW_OLD, L"");
        SetDlgItemTextW(g_hwnd, IDC_S_PW_NEW, L"");
        SetDlgItemTextW(g_hwnd, IDC_S_PW_NEW2, L"");
        set_status(L"修改成功：学生账号密码已更新并保存到 data/users.txt。");
        return;
    }
    if (action == 0) {
        int mode = get_edit_int(IDC_ST_SPLIT);
        int days = get_edit_int(IDC_ST_DAYS);
        int auto_n = get_edit_int(IDC_ST_AUTO);
        if (settings_set(mode, days, auto_n) != OK) {
            set_status(L"保存失败：分摊方式填 0 或 1，提前天数 0~30，自动提醒填 0 或 1。");
            return;
        }
        g_st_tip[0] = 0;
        refresh_settings_ui();
        swprintf(msg, 256, L"设置已保存：默认按%ls分摊，临近截止提前 %d 天提醒。",
                 mode == SPLIT_BY_KWH ? L"用电度数" : L"住宿天数", days);
        set_status(msg);
    } else {
        get_edit_a(IDC_ST_USER, u, sizeof(u));
        get_edit_a(IDC_ST_OLD, o, sizeof(o));
        get_edit_a(IDC_ST_NEW, n1, sizeof(n1));
        get_edit_a(IDC_ST_NEW2, n2, sizeof(n2));
        if (strcmp(n1, n2) != 0) {
            set_status(L"修改失败：两次输入的新密码不一致。");
            return;
        }
        if (settings_change_password(u, o, n1) != OK) {
            set_status(L"修改失败：请检查账号、原密码，且新密码不少于 6 位并不同于原密码。");
            return;
        }
        SetDlgItemTextW(g_hwnd, IDC_ST_OLD, L"");
        SetDlgItemTextW(g_hwnd, IDC_ST_NEW, L"");
        SetDlgItemTextW(g_hwnd, IDC_ST_NEW2, L"");
        swprintf(g_st_tip, 256, L"账号 %s 的登录密码已修改成功，下次登录请使用新密码。", u);
        swprintf(msg, 256, L"修改成功：账号 %s 的密码已写回 data/users.txt。", u);
        set_status(msg);
    }
}

/* ---------- 主窗口过程 ---------- */

static int hit_button(int x, int y)
{
    int i;
    for (i = 0; i < g_ctrl_count; i++) {
        HWND h = g_ctrls[i].hwnd;
        if (h != NULL && IsWindowVisible(h)) {
            wchar_t cls[32];
            GetClassNameW(h, cls, 32);
            if (wcscmp(cls, L"BUTTON") == 0 &&
                x >= g_ctrls[i].x && x < g_ctrls[i].x + g_ctrls[i].w &&
                y >= g_ctrls[i].y && y < g_ctrls[i].y + g_ctrls[i].h) {
                return (int)GetDlgCtrlID(h);
            }
        }
    }
    return 0;
}

static void request_logout(void)
{
    g_logout_requested = 1;
    if (g_hwnd != NULL) DestroyWindow(g_hwnd);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    int id;
    switch (msg) {
    case WM_CREATE:
        g_hwnd = hwnd;
        build_ui();
        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        ensure_buffer(hdc, rc.right, rc.bottom, &g_memdc, &g_membmp, &g_memw, &g_memh);
        ensure_backdrop(hdc, rc.right, rc.bottom);
        if (g_memdc != NULL && g_membmp != NULL) {
            fill_backdrop(g_memdc);
            paint_topbar(g_memdc);
            paint_sidebar(g_memdc);
            paint_content(g_memdc);
            paint_status(g_memdc);
            exclude_children(hdc, hwnd);
            BitBlt(hdc, 0, 0, rc.right, rc.bottom, g_memdc, 0, 0, SRCCOPY);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_TIMER:
        if (wParam == TIMER_ANIM) {
            ULONGLONG now = GetTickCount64();
            int nav_moving = 0, hover_fading = 0, entering = 0, status_running = 0;
            int btn_fading = (now > g_btn_t0 && now - g_btn_t0 < 170);
            double np = anim_progress(g_ind_t0, ANIM_NAV_DUR);
            g_ind_y = g_ind_from + (g_ind_to - g_ind_from) * ease_out_cubic(np);
            if (np >= 1.0) g_ind_y = g_ind_to;
            else nav_moving = 1;
            hover_fading = (now > g_hover_t0 && now - g_hover_t0 < 170);
            entering = (now > g_anim_t0 && now - g_anim_t0 < ANIM_ENTER_DUR + 260);
            status_running = (now > g_status_t0 && now - g_status_t0 < ANIM_STATUS_DUR);
            if (nav_moving || hover_fading) {
                invalidate_base(0, TOP_H, NAV_W, BASE_H - STATUS_H - TOP_H);
            }
            if (btn_fading) {
                HWND ob = GetDlgItem(hwnd, g_btn_fade_old);
                HWND nb = GetDlgItem(hwnd, g_btn_fade_new);
                if (ob != NULL) InvalidateRect(ob, NULL, FALSE);
                if (nb != NULL) InvalidateRect(nb, NULL, FALSE);
            }
            if (entering) {
                if (g_cur_tab == 9 || (g_cur_tab == 3 && g_is_student) ||
                    (g_cur_tab == 8 && !g_is_student) ||
                    (g_cur_tab >= 10 && !g_is_student) || (g_cur_tab >= 5 && g_is_student))
                    invalidate_base(CX, 136, CW, BASE_H - STATUS_H - 136);
                else if (g_cur_tab == 6 && !g_is_student) invalidate_base(CX, 238, CW, 286);
                else if (g_cur_tab == 7 && !g_is_student) invalidate_base(CX, 238, CW, 620);
            }
            if (status_running) invalidate_base(0, BASE_H - STATUS_H, BASE_W, STATUS_H);
            if (!nav_moving && !hover_fading && !btn_fading && !status_running &&
                !(entering && (g_cur_tab == 9 || (g_cur_tab == 3 && g_is_student) ||
                               (g_cur_tab == 8 && !g_is_student) ||
                               (g_cur_tab >= 10 && !g_is_student) ||
                               (g_cur_tab >= 5 && g_is_student) ||
                               (g_cur_tab == 6 && !g_is_student) ||
                               (g_cur_tab == 7 && !g_is_student)))) {
                KillTimer(hwnd, TIMER_ANIM);
            }
        }
        return 0;

    case WM_MOUSEMOVE: {
        int x = ix(LOWORD(lParam)), y = iy(HIWORD(lParam));
        int hit = (x < NAV_W) ? nav_hit_test(y) : -1;
        int btn_id = hit_button(x, y);
        if (hit != g_hover_nav) {
            g_hover_nav = hit;
            g_hover_t0 = GetTickCount64();
            start_anim();
            invalidate_base(0, TOP_H, NAV_W, BASE_H - STATUS_H - TOP_H);
        }
        if (btn_id != g_hover_btn) {
            HWND oldb = GetDlgItem(hwnd, g_hover_btn);
            HWND newb = GetDlgItem(hwnd, btn_id);
            g_btn_fade_old = g_hover_btn;
            g_btn_fade_new = btn_id;
            g_btn_hover_on = (btn_id != 0);
            g_btn_t0 = GetTickCount64();
            g_hover_btn = btn_id;
            start_anim();
            if (oldb != NULL) InvalidateRect(oldb, NULL, FALSE);
            if (newb != NULL) InvalidateRect(newb, NULL, FALSE);
        }
        return 0;
    }

    case WM_LBUTTONDOWN: {
        int x = ix(LOWORD(lParam)), y = iy(HIWORD(lParam));
        if (x < NAV_W) {
            int hit = nav_hit_test(y);
            if (hit >= 0) switch_tab(hit);
            return 0;
        }
        break;
    }

    case WM_CTLCOLORSTATIC: {
        HDC hdc = (HDC)wParam;
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, CLR_BODY);
        return (LRESULT)g_br_panel;
    }
    case WM_CTLCOLORBTN:
    case WM_CTLCOLORSCROLLBAR:
        return (LRESULT)g_br_input;
    case WM_CTLCOLOREDIT: {
        HDC hdc = (HDC)wParam;
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, CLR_TITLE);
        return (LRESULT)g_br_input;
    }

    case WM_NOTIFY: {
        NMHDR *nh = (NMHDR *)lParam;
        if (nh != NULL && nh->code == NM_CLICK &&
            nh->idFrom == (UINT_PTR)(g_is_student ? IDC_S_LV_ELEC_MEM : IDC_LV_ELEC_MEM)) {
            NMITEMACTIVATE *ni = (NMITEMACTIVATE *)lParam;
            on_elec_row_click(g_is_student, ni->iItem);
            return 0;
        }
        if (nh != NULL && nh->code == NM_CUSTOMDRAW) {
            NMCUSTOMDRAW *cd = (NMCUSTOMDRAW *)lParam;
            if (cd->dwDrawStage == CDDS_PREPAINT) {
                wchar_t cls[32];
                GetClassNameW(nh->hwndFrom, cls, 32);
                return (wcscmp(cls, L"SysHeader32") == 0)
                       ? CDRF_DODEFAULT : CDRF_NOTIFYITEMDRAW;
            }
            if (cd->dwDrawStage == CDDS_ITEMPREPAINT) {
                NMLVCUSTOMDRAW *lvc = (NMLVCUSTOMDRAW *)lParam;
                lvc->clrTextBk = (cd->dwItemSpec % 2 == 0) ? CLR_PANEL : CLR_ROW_ALT;
                lvc->clrText = CLR_BODY;
                return CDRF_DODEFAULT;
            }
        }
        break;
    }

    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)lParam;
        int w = dis->rcItem.right - dis->rcItem.left;
        int h = dis->rcItem.bottom - dis->rcItem.top;
        wchar_t text[64] = L"";
        GetDlgItemTextW(hwnd, (int)dis->CtlID, text, 64);
        draw_modern_button(dis->hDC, w, h, button_style((int)dis->CtlID),
                           button_hover_alpha((int)dis->CtlID),
                           (dis->itemState & ODS_SELECTED) ? 1 : 0, text);
        return TRUE;
    }

    case WM_COMMAND:
        id = LOWORD(wParam);
        if (id == IDC_LOGOUT) {
            request_logout();
            return 0;
        }
        if (g_is_student) {
            if (HIWORD(wParam) == EN_CHANGE && id == IDC_S_ROOM) {
                refresh_student();
                refresh_member_elec(1);
                refresh_notice(1);
                return 0;
            }
            if (HIWORD(wParam) == EN_CHANGE && id == IDC_S_MONTH) {
                set_edit_int(IDC_S_PAY_MONTH, get_edit_int(IDC_S_MONTH));
                set_edit_int(IDC_S_E_MONTH, get_edit_int(IDC_S_MONTH));
                refresh_student();
                refresh_member_elec(1);
                return 0;
            }
            if (HIWORD(wParam) == EN_CHANGE && id == IDC_S_PAY_MONTH) {
                refresh_student();
                return 0;
            }
            if (HIWORD(wParam) == EN_CHANGE && id == IDC_S_E_MONTH) {
                refresh_member_elec(1);
                return 0;
            }
            if (id == IDC_S_E_AUTO)   { on_member_elec_action(1, 0); return 0; }
            if (id == IDC_S_E_SET_KWH){ on_member_elec_action(1, 1); return 0; }
            if (id == IDC_S_E_PAY_FULL){on_member_elec_action(1, 2); return 0; }
            if (id == IDC_S_E_PAY_SUBMIT){on_member_elec_action(1, 3); return 0; }
            if (id == IDC_S_PAY_FULL) {
                on_student_pay(1);
                return 0;
            }
            if (id == IDC_S_PAY_SUBMIT) {
                on_student_pay(0);
                return 0;
            }
            if (id == IDC_S_PAY_ALL) {
                on_student_pay_all();
                return 0;
            }
            if (id == IDC_S_AR_REFRESH) {
                int nw = 0, pc = 0;
                arrears_check_room(g_s_room, 0, &nw, &pc);
                refresh_student();
                set_status(L"已刷新逾期警告与供电状态。");
                return 0;
            }
            if (id == IDC_S_N_SCAN)    { on_notice_action(1, 0); return 0; }
            if (id == IDC_S_N_READALL) { on_notice_action(1, 1); return 0; }
            if (id == IDC_S_PW_SUBMIT) { on_settings_action(1, 0); return 0; }
            return 0;
        }
        if (id == IDC_N_SCAN)    { on_notice_action(0, 0); return 0; }
        if (id == IDC_N_READALL) { on_notice_action(0, 1); return 0; }
        if (id == IDC_N_CLEAR)   { on_notice_action(0, 2); return 0; }
        if (id == IDC_DM_EXPORT_CSV)  { on_dataman_action(0); return 0; }
        if (id == IDC_DM_IMPORT_CSV)  { on_dataman_action(1); return 0; }
        if (id == IDC_DM_BILLS_CSV)   { on_dataman_action(2); return 0; }
        if (id == IDC_DM_BACKUP)      { on_dataman_action(3); return 0; }
        if (id == IDC_DM_RESTORE)     { on_dataman_action(4); return 0; }
        if (id == IDC_ST_SAVE)        { on_settings_action(0, 0); return 0; }
        if (id == IDC_ST_PASS_SUBMIT) { on_settings_action(0, 1); return 0; }
        /* 输入房号即时刷新该宿舍费用，无需额外点击 */
        if (HIWORD(wParam) == EN_CHANGE && id == IDC_Q_ROOM) {
            refresh_room_query();
            return 0;
        }
        if (HIWORD(wParam) == EN_CHANGE && id == IDC_F_ROOM) {
            refresh_find();
            return 0;
        }
        if (HIWORD(wParam) == EN_CHANGE && id == IDC_B_ROOM) {
            refresh_balance();
            return 0;
        }
        if (HIWORD(wParam) == EN_CHANGE && id == IDC_E_ROOM) {
            refresh_member_elec(0);
            return 0;
        }
        if (HIWORD(wParam) == EN_CHANGE && id == IDC_E_MONTH) {
            refresh_member_elec(0);
            return 0;
        }
        switch (id) {
        case IDC_E_AUTO:      on_member_elec_action(0, 0); break;
        case IDC_E_SET_KWH:   on_member_elec_action(0, 1); break;
        case IDC_E_PAY_FULL:  on_member_elec_action(0, 2); break;
        case IDC_E_PAY_SUBMIT:on_member_elec_action(0, 3); break;
        case IDC_BTN_GEN:    on_generate_bills(); break;
        case IDC_BTN_FIND:
            switch_tab(6);
            SetFocus(GetDlgItem(hwnd, IDC_F_ROOM));
            set_status(L"输入房号即可查看该宿舍各月费用与环比变化。");
            break;
        case IDC_F_SEARCH:
        case IDC_F_CLR: {
            int n;
            wchar_t wr[24], wm[48], we[48], wt[48], msg[256];
            if (id == IDC_F_CLR) {
                SetDlgItemTextW(hwnd, IDC_F_ROOM, L"");
                SetFocus(GetDlgItem(hwnd, IDC_F_ROOM));
            }
            n = refresh_find();
            wcscpy(wr, g_find_room[0] ? g_find_room : L"全部宿舍");
            money_str(g_find_water, wm, 48);
            money_str(g_find_elec, we, 48);
            money_str(g_find_total, wt, 48);
            if (n > 0) {
                swprintf(msg, 256, L"%ls 共 %d 个账期；%ls 水费 %ls 元、电费 %ls 元、总费用 %ls 元。",
                         wr, n, g_find_month_label, wm, we, wt);
            } else {
                swprintf(msg, 256, L"未查到 %ls 的账单，请确认房号或先生成对应账期账单。", wr);
            }
            set_status(msg);
            break;
        }
        case IDC_B_SEARCH:
        case IDC_B_CLR: {
            int n;
            wchar_t wr[24], wc[48], wa[48], msg[256];
            if (id == IDC_B_CLR) {
                SetDlgItemTextW(hwnd, IDC_B_ROOM, L"");
                SetFocus(GetDlgItem(hwnd, IDC_B_ROOM));
            }
            n = refresh_balance();
            wcscpy(wr, g_bal_room[0] ? g_bal_room : L"全部宿舍");
            money_str(g_bal_cur_total, wc, 48);
            money_str(g_bal_all_total, wa, 48);
            if (n > 0) {
                swprintf(msg, 256, L"%ls %ls 应缴待结 %ls 元，%d 个账期累计待结 %ls 元。",
                         wr, g_bal_month_label, wc, n, wa);
            } else if (g_bal_room[0] == 0) {
                wcscpy(msg, L"请输入 4 位房号（如 6321）后再查询余额。");
            } else {
                swprintf(msg, 256, L"未查到 %ls 的应缴账单，请确认房号或先生成对应账期账单。", wr);
            }
            set_status(msg);
            break;
        }
        case IDC_AR_CHECK:   on_arrears_action(0); break;
        case IDC_AR_CUTOFF:  on_arrears_action(1); break;
        case IDC_AR_RESUME:  on_arrears_action(2); break;
        case IDC_BTN_DELBILL:on_delete_bills();   break;
        case IDC_BTN_EXPORT: on_export_bills();   break;
        case IDC_BTN_REFRESH:refresh_all(); set_status(L"已刷新显示。"); break;
        case IDC_R_ADD:      on_room_action(0);   break;
        case IDC_R_UPD:      on_room_action(1);   break;
        case IDC_R_DEL:      on_room_action(2);   break;
        case IDC_R_CLR:
            SetDlgItemTextW(hwnd, IDC_R_NO, L"");
            SetDlgItemTextW(hwnd, IDC_R_WM, L"");
            SetDlgItemTextW(hwnd, IDC_R_EM, L"");
            break;
        case IDC_M_ADD:      on_member_action(0); break;
        case IDC_M_UPD:      on_member_action(1); break;
        case IDC_M_DEL:      on_member_action(2); break;
        case IDC_M_CLR:
            SetDlgItemTextW(hwnd, IDC_M_SID, L"");
            SetDlgItemTextW(hwnd, IDC_M_NAME, L"");
            SetDlgItemTextW(hwnd, IDC_M_ROOM, L"");
            SetDlgItemTextW(hwnd, IDC_M_IN, L"");
            SetDlgItemTextW(hwnd, IDC_M_OUT, L"");
            break;
        case IDC_P_SAVE:     on_price_save();     break;
        case IDC_P_LOAD:     load_price_form(); set_status(L"已读取当前单价配置。"); break;
        case IDC_D_ADD:      on_reading_action(0);break;
        case IDC_D_UPD:      on_reading_action(1);break;
        case IDC_D_DEL:      on_reading_action(2);break;
        case IDC_D_CLR:
            SetDlgItemTextW(hwnd, IDC_D_MONTH, L"");
            SetDlgItemTextW(hwnd, IDC_D_TYPE, L"0");
            SetDlgItemTextW(hwnd, IDC_D_FLOOR, L"");
            SetDlgItemTextW(hwnd, IDC_D_ROOM, L"");
            SetDlgItemTextW(hwnd, IDC_D_WP, L"");
            SetDlgItemTextW(hwnd, IDC_D_WC, L"");
            SetDlgItemTextW(hwnd, IDC_D_EP, L"");
            SetDlgItemTextW(hwnd, IDC_D_EC, L"");
            break;
        case IDC_Q_SEARCH:
        case IDC_Q_ALL: {
            int n;
            char room[16];
            wchar_t wr[24], wm[48], we[48], wt[48], msg[256];
            if (id == IDC_Q_ALL) SetDlgItemTextW(hwnd, IDC_Q_ROOM, L"");
            n = refresh_room_query();
            get_edit_a(IDC_Q_ROOM, room, sizeof(room));
            u8_to_w(room[0] ? room : "全部宿舍", wr, 24);
            money_str(g_q_water, wm, 48);
            money_str(g_q_elec, we, 48);
            money_str(g_q_total, wt, 48);
            if (n > 0) {
                swprintf(msg, 256, L"%ls 共 %d 个账期：水费 %ls 元，电费 %ls 元，合计 %ls 元。",
                         wr, n, wm, we, wt);
            } else {
                swprintf(msg, 256, L"未查到 %ls 的账单，请先生成对应账期账单。", wr);
            }
            set_status(msg);
            break;
        }
        }
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, TIMER_ANIM);
        for (id = 0; id < g_brush_count; id++) {
            if (g_brush_cache[id] != NULL) DeleteObject(g_brush_cache[id]);
        }
        g_brush_count = 0;
        if (g_bgbmp != NULL) DeleteObject(g_bgbmp);
        if (g_bgdc != NULL) DeleteDC(g_bgdc);
        g_bgbmp = NULL;
        g_bgdc = NULL;
        g_bgw = g_bgh = 0;
        if (g_membmp != NULL) DeleteObject(g_membmp);
        if (g_memdc != NULL) DeleteDC(g_memdc);
        g_membmp = NULL;
        g_memdc = NULL;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static HFONT make_font(int px, int weight, const wchar_t *name)
{
    int scaled = (int)(px * g_scale + 0.5);
    if (scaled < 9) scaled = 9;
    return CreateFontW(-scaled, 0, 0, 0, weight, 0, 0, 0,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, name);
}

static void destroy_fonts(void)
{
    HFONT *fs[] = { &g_font, &g_font_title, &g_font_sub, &g_font_h,
                    &g_font_num, &g_font_stat, &g_font_small, &g_font_btn, &g_font_logo };
    int i;
    for (i = 0; i < (int)(sizeof(fs) / sizeof(fs[0])); i++) {
        if (*fs[i] != NULL) DeleteObject(*fs[i]);
        *fs[i] = NULL;
    }
}

static void create_fonts(void)
{
    destroy_fonts();
    g_font = make_font(15, FW_NORMAL, L"Microsoft YaHei UI");
    g_font_title = make_font(22, FW_BOLD, L"Microsoft YaHei UI");
    g_font_sub = make_font(12, FW_NORMAL, L"Microsoft YaHei UI");
    g_font_h = make_font(20, FW_BOLD, L"Microsoft YaHei UI");
    g_font_num = make_font(16, FW_BOLD, L"Microsoft YaHei UI");
    g_font_stat = make_font(30, FW_BOLD, L"Microsoft YaHei UI");
    g_font_small = make_font(13, FW_NORMAL, L"Microsoft YaHei UI");
    g_font_btn = make_font(15, FW_BOLD, L"Microsoft YaHei UI");
    g_font_logo = make_font(24, FW_BOLD, L"Microsoft YaHei UI");
}

static HWND create_scaled_window(WNDCLASSEXW *wc, const wchar_t *title,
                                 int bw, int bh, DWORD style)
{
    RECT wr;
    wr.left = 0; wr.top = 0; wr.right = sx(bw); wr.bottom = sy(bh);
    AdjustWindowRectEx(&wr, style, FALSE, 0);
    return CreateWindowExW(0, wc->lpszClassName, title, style,
                           CW_USEDEFAULT, CW_USEDEFAULT,
                           wr.right - wr.left, wr.bottom - wr.top,
                           NULL, NULL, g_hInst, NULL);
}

static void center_window(HWND hwnd)
{
    RECT rc;
    int w, h, x, y;
    GetWindowRect(hwnd, &rc);
    w = rc.right - rc.left;
    h = rc.bottom - rc.top;
    x = (GetSystemMetrics(SM_CXSCREEN) - w) / 2;
    y = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    SetWindowPos(hwnd, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, PWSTR lpCmdLine, int nCmdShow)
{
    WNDCLASSEXW wc, lwc;
    MSG msg;
    INITCOMMONCONTROLSEX icc;
    HWND hwnd;
    int scr_w, scr_h;

    (void)hPrev;
    (void)lpCmdLine;
    g_hInst = hInst;

    scr_w = GetSystemMetrics(SM_CXFULLSCREEN);
    scr_h = GetSystemMetrics(SM_CYFULLSCREEN);
    {
        double sw = (scr_w - 40) / (double)BASE_W;
        double sh = (scr_h - 80) / (double)BASE_H;
        double fit_allow = (sw < sh ? sw : sh); /* 屏幕可容纳的最大倍率 */
        g_base_scale = MAIN_ZOOM;               /* 目标：整体放大 1.25 倍 */
        if (g_base_scale > fit_allow) g_base_scale = fit_allow;
        if (g_base_scale < 0.72) g_base_scale = 0.72;
    }
    g_scale = g_base_scale;
    g_winw = sx(BASE_W);
    g_win_h = sy(BASE_H);

    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icc);

    create_fonts();
    g_br_input = CreateSolidBrush(CLR_INPUT_BG);
    g_br_bg = CreateSolidBrush(CLR_BG);
    g_br_panel = CreateSolidBrush(CLR_PANEL);

    memset(&wc, 0, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = g_br_bg;
    wc.lpszClassName = L"IOT_STORE_GUI";
    RegisterClassExW(&wc);

    memset(&lwc, 0, sizeof(lwc));
    lwc.cbSize = sizeof(lwc);
    lwc.style = CS_HREDRAW | CS_VREDRAW;
    lwc.lpfnWndProc = LoginProc;
    lwc.hInstance = hInst;
    lwc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    lwc.hCursor = LoadCursor(NULL, IDC_ARROW);
    lwc.hbrBackground = g_br_bg;
    lwc.lpszClassName = L"IOT_STORE_LOGIN";
    RegisterClassExW(&lwc);

    load_users();

    /* 登录窗口单独放大，并按屏幕工作区兜底，避免小屏被裁切 */
    g_scale = g_base_scale * LOGIN_ZOOM;
    if (sx(LOGIN_W) > scr_w - 40 || sy(LOGIN_H) > scr_h - 40) {
        double sw = (scr_w - 40) / (double)LOGIN_W;
        double sh = (scr_h - 40) / (double)LOGIN_H;
        g_scale = (sw < sh ? sw : sh);
    }
    {
        double login_scale = g_scale;

        /* 外层循环：登录 -> 主界面 -> 退出登录 -> 返回原登录界面重新登录 */
        for (;;) {
            g_login_ok = 0;
            g_logout_requested = 0;
            g_login_err[0] = 0;
            g_login_shake = 0;
            g_scale = login_scale;
            create_fonts();

            g_login_hwnd = create_scaled_window(&lwc, L"登录 - 宿舍水电费分摊与账单系统",
                                                LOGIN_W, LOGIN_H,
                                                WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU);
            if (g_login_hwnd == NULL) {
                MessageBoxW(NULL, L"登录窗口创建失败。", L"错误", MB_OK | MB_ICONERROR);
                return 1;
            }
            center_window(g_login_hwnd);
            ShowWindow(g_login_hwnd, nCmdShow);
            UpdateWindow(g_login_hwnd);
            SetFocus(GetDlgItem(g_login_hwnd, IDC_L_USER));

            while (g_login_hwnd != NULL && GetMessageW(&msg, NULL, 0, 0) > 0) {
                if (IsDialogMessageW(g_login_hwnd, &msg)) continue;
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (!g_login_ok) break;   /* 登录窗口点「取消并退出」 */

            g_scale = g_base_scale;
            g_winw = sx(BASE_W);
            g_win_h = sy(BASE_H);
            create_fonts();

            {
                DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
                hwnd = create_scaled_window(&wc, g_is_student ? L"宿舍水电费分摊与账单系统 · 学生端"
                                                              : L"宿舍水电费分摊与账单系统",
                                            BASE_W, BASE_H, style);
            }
            if (hwnd == NULL) {
                MessageBoxW(NULL, L"窗口创建失败。", L"错误", MB_OK | MB_ICONERROR);
                return 1;
            }
            (void)g_winw;
            (void)g_win_h;

            if (load_all() != OK) {
                wcscpy(g_status, L"提示：部分数据文件加载异常，已尽量恢复可用数据。");
            } else {
                int latest = 0, i, nw = 0, pc = 0;
                for (i = 0; i < bill_count; i++) {
                    if (bills[i].month > latest) latest = bills[i].month;
                }
                if (latest > 0) g_s_month = latest;
                arrears_check_all(0, &nw, &pc);
                if (g_settings.auto_notice) {
                    int nn = 0;
                    notice_scan(0, &nn);
                }
                if (g_is_student) {
                    wchar_t wr[16];
                    u8_to_w(g_s_room, wr, 16);
                    if (arrears_power_off(g_s_room)) {
                        swprintf(g_status, 256,
                                 L"就绪：欢迎 %ls（学生端）。%ls 宿舍已断电，请缴清欠费恢复供电。",
                                 g_user_name, wr);
                    } else {
                        swprintf(g_status, 256,
                                 L"就绪：欢迎 %ls（学生端），可查询宿舍费用与在线缴费。",
                                 g_user_name);
                    }
                } else {
                    swprintf(g_status, 256,
                             L"就绪：欢迎 %ls（%ls），逾期检查补发 %d 次警告、%d 处供电变更。",
                             g_user_name, g_user_role, nw, pc);
                }
                {
                    wchar_t tail[96];
                    int unread = notice_unread_count(g_is_student ? g_s_room : NULL);
                    swprintf(tail, 96, L" 当前 %d 条未读提醒。", unread);
                    wcsncat(g_status, tail, 256 - wcslen(g_status) - 1);
                }
            }
            g_cur_tab = 0;
            g_hover_nav = -1;
            g_hover_btn = 0;
            g_btn_hover_on = 0;
            g_login_hover_btn = 0;
            g_ind_y = g_ind_from = g_ind_to = NAV_TOP;
            switch_tab(0);
            center_window(hwnd);
            ShowWindow(hwnd, nCmdShow);
            UpdateWindow(hwnd);

            while (GetMessageW(&msg, NULL, 0, 0) > 0) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }

            save_all();
            if (!(msg.message == WM_QUIT && g_logout_requested)) break;
            /* 清理本轮主界面状态，回到登录窗口 */
            g_hwnd = NULL;
            g_logout_requested = 0;
            g_ctrl_count = 0;
            g_cur_tab = 0;
            g_hover_nav = -1;
            g_hover_btn = 0;
            g_btn_hover_on = 0;
            g_find_n = 0;
            g_bal_n = 0;
            g_elec_n = 0;
        }
    }

    destroy_fonts();
    if (g_br_input != NULL) DeleteObject(g_br_input);
    if (g_br_bg != NULL) DeleteObject(g_br_bg);
    if (g_br_panel != NULL) DeleteObject(g_br_panel);
    return 0;
}
