/*
 * minigui-x11: a dependency-light MiniGUI 5.x subset on top of Xlib.
 *
 * This header is a source-compatible subset for the HBD (WebKit) port.
 * It intentionally avoids MiniGUI, GLib, Cairo and okuikit types so that
 * HBD's UI process can be compiled against X11 only.
 */
#ifndef _MINIGUI_X11_COMMON_H
#define _MINIGUI_X11_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <limits.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned char UBYTE;
typedef signed char SBYTE;
typedef unsigned short WORD;
typedef unsigned short UWORD;
typedef int INT;
typedef unsigned int UINT;
typedef unsigned short WORD;
typedef uintptr_t DWORD;
typedef unsigned long ULONG;
typedef intptr_t LINT;
typedef uintptr_t WPARAM;
typedef intptr_t LPARAM;
typedef uintptr_t LRESULT;

typedef uint8_t gal_uint8;
typedef uint16_t gal_uint16;
typedef uint32_t gal_uint32;
typedef int32_t gal_sint32;
typedef uint32_t gal_pixel;

typedef struct _GAL_Color {
    uint8_t r, g, b, a;
} GAL_Color;

typedef gal_pixel GAL_Pixel;
typedef struct _RGB {
    uint8_t r, g, b;
} RGB;

#define GAL_RGBA(r, g, b, a) \
    ((gal_pixel)((((uint32_t)(uint8_t)(a)) << 24) | (((uint32_t)(uint8_t)(r)) << 16) | \
                 (((uint32_t)(uint8_t)(g)) << 8) | ((uint32_t)(uint8_t)(b))))
#define GAL_RGB(r, g, b) GAL_RGBA(r, g, b, 0xff)

#define COLOR_black       GAL_RGB(0, 0, 0)
#define COLOR_white       GAL_RGB(255, 255, 255)
#define COLOR_lightwhite  GAL_RGB(255, 255, 255)
#define COLOR_red         GAL_RGB(255, 0, 0)
#define COLOR_green       GAL_RGB(0, 255, 0)
#define COLOR_blue        GAL_RGB(0, 0, 255)
#define COLOR_lightgray   GAL_RGB(211, 211, 211)
#define COLOR_darkgray    GAL_RGB(169, 169, 169)
#define PIXEL_black       COLOR_black
#define PIXEL_white       COLOR_white
#define PIXEL_lightwhite  COLOR_lightwhite
#define PIXEL_red         COLOR_red
#define PIXEL_green       COLOR_green
#define PIXEL_blue        COLOR_blue

/* ---- basic geometry ---------------------------------------------------- */
typedef struct _POINT {
    int x;
    int y;
} POINT;

typedef struct _SIZE {
    int cx;
    int cy;
} SIZE;

typedef struct _RECT {
    int left;
    int top;
    int right;
    int bottom;
} RECT;

#define RECTW(r)   ((r).right - (r).left)
#define RECTH(r)   ((r).bottom - (r).top)
#define RECTWP(p)  RECTW(*(p))
#define RECTHP(p)  RECTH(*(p))

#define MAKELONG(lo, hi) ((LPARAM)(((uint32_t)(uint16_t)(lo)) | ((uint32_t)(uint16_t)(hi) << 16)))
#define LOWORD(v)        ((uint16_t)((uintptr_t)(v) & 0xffffu))
#define HIWORD(v)        ((uint16_t)(((uintptr_t)(v) >> 16) & 0xffffu))
#define LOSWORD(v)       ((int)(int16_t)((uintptr_t)(v) & 0xffffu))
#define HISWORD(v)       ((int)(int16_t)(((uintptr_t)(v) >> 16) & 0xffffu))
#define FIRSTBYTE(v)     ((char)((uintptr_t)(v) & 0xffu))
#define SECONDBYTE(v)    ((char)(((uintptr_t)(v) >> 8) & 0xffu))
#define THIRDBYTE(v)     ((char)(((uintptr_t)(v) >> 16) & 0xffu))
#define FOURTHBYTE(v)    ((char)(((uintptr_t)(v) >> 24) & 0xffu))

/* ---- opaque handles ---------------------------------------------------- */
typedef uintptr_t HWND;
typedef struct MgDC *HDC;
typedef struct MgCursor *HCURSOR;
typedef struct MgMenu *HMENU;
typedef void *HICON;
typedef void *HFONT;
typedef void *HBITMAP;
typedef void *HPEN;
typedef void *HBRUSH;

#define HWND_NULL    ((HWND)0)
#define HWND_DESKTOP ((HWND)1)
#define HWND_INVALID ((HWND)~(uintptr_t)0)
#define HDC_SCREEN   ((HDC)0)
#define HDC_INVALID  ((HDC)0)

/* ---- MiniGUI configuration / screen constants -------------------------- */
#define MAX_PATH         1024
#define ETCFILENAME      "MiniGUI.cfg"
#define ETC_OK           0
#define ETC_ERR          (-1)
#define GDCAP_DPI_DEFAULT 96
#define GDCAP_DPI_MINIMAL 72
#define MSG_SELECTION_ID_START 1050

extern char ETCFILEPATH[MAX_PATH + 1];

/* ---- messages ---------------------------------------------------------- */
enum {
    MSG_NULL = 0,
    MSG_CREATE,
    MSG_DESTROY,
    MSG_PAINT,
    MSG_CLOSE,
    MSG_ERASEBKGND,
    MSG_KEYDOWN,
    MSG_KEYUP,
    MSG_CHAR,
    MSG_SYSKEYDOWN,
    MSG_SYSKEYUP,
    MSG_SYSCHAR,
    MSG_MOUSEMOVE,
    MSG_LBUTTONDOWN,
    MSG_LBUTTONUP,
    MSG_LBUTTONDBLCLK,
    MSG_MBUTTONDOWN,
    MSG_MBUTTONUP,
    MSG_MBUTTONDBLCLK,
    MSG_RBUTTONDOWN,
    MSG_RBUTTONUP,
    MSG_RBUTTONDBLCLK,
    MSG_HSCROLL,
    MSG_VSCROLL,
    MSG_TIMER,
    MSG_SETFOCUS,
    MSG_KILLFOCUS,
    MSG_SETCURSOR,
    MSG_SHOWWINDOW,
    MSG_SIZECHANGING,
    MSG_COMMAND,
    MSG_QUIT = 0xff00
};

typedef struct _MSG {
    HWND hwnd;
    UINT message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD time;
    POINT pt;
    WPARAM systemInfo;
} MSG, *PMSG;

/* MiniGUI 5.x key status bits (include/minigui/common.h). */
#define KS_RIGHTSHIFT     0x00000001
#define KS_LEFTSHIFT      0x00000002
#define KS_SHIFT          (KS_LEFTSHIFT | KS_RIGHTSHIFT)
#define KS_RIGHTALT       0x00000004
#define KS_LEFTALT        0x00000008
#define KS_ALT            (KS_LEFTALT | KS_RIGHTALT)
#define KS_RIGHTCTRL      0x00000010
#define KS_LEFTCTRL       0x00000020
#define KS_CTRL           (KS_LEFTCTRL | KS_RIGHTCTRL)
#define KS_SCROLLLOCK     0x00000040
#define KS_NUMLOCK        0x00000080
#define KS_CAPSLOCK       0x00000100
#define KS_IMEPOST        0x00000200
#define KS_CAPTURED       0x00000400
#define KS_REPEATED       0x00000800
#define KS_RIGHTMETA      0x00001000
#define KS_LEFTMETA       0x00002000
#define KS_META           (KS_LEFTMETA | KS_RIGHTMETA)
#define KS_LEFTBUTTON     0x00010000
#define KS_RIGHTBUTTON    0x00020000
#define KS_MIDDLEBUTTON   0x00040000
#define MASK_KS_BUTTONS   0x000F0000
#define MASK_KS_SHIFTKEYS 0x0000FFFF

/* ---- scan codes --------------------------------------------------------
 * Values are private to this compatibility layer; HBD only compares them
 * against the constants below.  Starting at 0x100 keeps them clear of KS_*
 * modifier bits because HBD tests (wParam & KS_SHIFT).
 */
enum {
    SCANCODE_VOIDSYMBOL = 0x0100,
    SCANCODE_ESCAPE, SCANCODE_1, SCANCODE_2, SCANCODE_3, SCANCODE_4,
    SCANCODE_5, SCANCODE_6, SCANCODE_7, SCANCODE_8, SCANCODE_9,
    SCANCODE_0, SCANCODE_MINUS, SCANCODE_EQUAL, SCANCODE_BACKSPACE,
    SCANCODE_TAB, SCANCODE_Q, SCANCODE_W, SCANCODE_E, SCANCODE_R,
    SCANCODE_T, SCANCODE_Y, SCANCODE_U, SCANCODE_I, SCANCODE_O,
    SCANCODE_P, SCANCODE_BRACKET_LEFT, SCANCODE_BRACKET_RIGHT,
    SCANCODE_ENTER, SCANCODE_CONTROL, SCANCODE_A, SCANCODE_S,
    SCANCODE_D, SCANCODE_F, SCANCODE_G, SCANCODE_H, SCANCODE_J,
    SCANCODE_K, SCANCODE_L, SCANCODE_SEMICOLON, SCANCODE_APOSTROPHE,
    SCANCODE_QUOTELEFT, SCANCODE_LEFTSHIFT, SCANCODE_BACKSLASH,
    SCANCODE_Z, SCANCODE_X, SCANCODE_C, SCANCODE_V, SCANCODE_B,
    SCANCODE_N, SCANCODE_M, SCANCODE_COMMA, SCANCODE_PERIOD,
    SCANCODE_SLASH, SCANCODE_RIGHTSHIFT, SCANCODE_KEYPADMULTIPLY,
    SCANCODE_LEFTALT, SCANCODE_SPACE, SCANCODE_CAPSLOCK,
    SCANCODE_F1, SCANCODE_F2, SCANCODE_F3, SCANCODE_F4, SCANCODE_F5,
    SCANCODE_F6, SCANCODE_F7, SCANCODE_F8, SCANCODE_F9, SCANCODE_F10,
    SCANCODE_NUMLOCK, SCANCODE_SCROLLLOCK,
    SCANCODE_KEYPAD7, SCANCODE_KEYPAD8, SCANCODE_KEYPAD9,
    SCANCODE_KEYPADMINUS, SCANCODE_KEYPAD4, SCANCODE_KEYPAD5,
    SCANCODE_KEYPAD6, SCANCODE_KEYPADPLUS, SCANCODE_KEYPAD1,
    SCANCODE_KEYPAD2, SCANCODE_KEYPAD3, SCANCODE_KEYPAD0,
    SCANCODE_KEYPADPERIOD, SCANCODE_F11, SCANCODE_F12,
    SCANCODE_KEYPADENTER, SCANCODE_RIGHTCONTROL, SCANCODE_KEYPADDIVIDE,
    SCANCODE_PRINTSCREEN, SCANCODE_RIGHTALT, SCANCODE_HOME,
    SCANCODE_UP, SCANCODE_PAGEUP, SCANCODE_LEFT, SCANCODE_RIGHT,
    SCANCODE_END, SCANCODE_DOWN, SCANCODE_PAGEDOWN, SCANCODE_INSERT,
    SCANCODE_DELETE, SCANCODE_LEFTWIN, SCANCODE_RIGHTWIN,
    SCANCODE_MENU, SCANCODE_PAUSE, SCANCODE_F13, SCANCODE_F14,
    SCANCODE_F15, SCANCODE_F16, SCANCODE_F17, SCANCODE_F18,
    SCANCODE_F19, SCANCODE_F20, SCANCODE_F21, SCANCODE_F22,
    SCANCODE_F23, SCANCODE_F24, SCANCODE_HELP, SCANCODE_CLEAR,
    SCANCODE_EXECUTE, SCANCODE_SELECT, SCANCODE_PRINT,
    SCANCODE_REFRESH, SCANCODE_FAVORITES, SCANCODE_FORWARD,
    SCANCODE_HOMEPAGE, SCANCODE_SEARCH, SCANCODE_STOP, SCANCODE_REWIND,
    SCANCODE_PLAY, SCANCODE_PAUSE2, SCANCODE_MEDIA,
    SCANCODE_PREVIOUSSONG, SCANCODE_NEXTSONG, SCANCODE_MUTE,
    SCANCODE_VOLUMEDOWN, SCANCODE_VOLUMEUP, SCANCODE_POWER,
    SCANCODE_SLEEP, SCANCODE_CANCEL, SCANCODE_DISPLAY_OFF,
    SCANCODE_RECORD, SCANCODE_STOPCD, SCANCODE_SUBTITLE,
    SCANCODE_VIDEO, SCANCODE_RED, SCANCODE_GREEN, SCANCODE_YELLOW,
    SCANCODE_BLUE, SCANCODE_ASCIITILDE, SCANCODE_EXCLAM,
    SCANCODE_AT, SCANCODE_NUMBERSIGN, SCANCODE_DOLLAR,
    SCANCODE_PERCENT, SCANCODE_asciicircum, SCANCODE_ampersand,
    SCANCODE_asterisk, SCANCODE_LEFTPAREN, SCANCODE_PARENRIGHT,
    SCANCODE_UNDERSCORE, SCANCODE_PLUS, SCANCODE_BRACE_LEFT,
    SCANCODE_BRACE_RIGHT, SCANCODE_BAR, SCANCODE_QUOTEDBL,
    SCANCODE_QUOTERIGHT, SCANCODE_LESS, SCANCODE_GREATER,
    SCANCODE_QUESTION, SCANCODE_KPLEFTPAREN, SCANCODE_REMOVE,
    SCANCODE_Hangul, SCANCODE_HANGUL_HANJA, SCANCODE_Kana_Lock,
    SCANCODE_Kana_Shift, SCANCODE_KANJI
};

/* ---- control style / scroll / menu constants -------------------------- */
#define WS_NONE            0x00000000u
#define WS_VISIBLE         0x80000000u
#define WS_CHILD           0x40000000u
#define WS_CAPTION         0x00c00000u
#define WS_HSCROLL         0x00100000u
#define WS_VSCROLL         0x00200000u

#define WS_EX_NONE           0x00000000u
#define WS_EX_CLIPCHILDREN   0x02000000u
#define WS_EX_USEPRIVATECDC  0x00000040u

#define SW_HIDE 0
#define SW_SHOW 5

#define SB_LINEUP    0
#define SB_LINEDOWN  1
#define SB_PAGEUP    2
#define SB_PAGEDOWN  3
#define SB_LINELEFT  4
#define SB_LINERIGHT 5
#define SB_PAGELEFT  6
#define SB_PAGERIGHT 7

#define TPM_LEFTALIGN  0x0000
#define TPM_CENTERALIGN 0x0004
#define TPM_RIGHTALIGN 0x0008
#define TPM_LEFTBUTTON 0x0000
#define TPM_RIGHTBUTTON 0x0002

#define MFT_STRING     0x0000
#define MFT_SEPARATOR  0x0800
#define MIIM_STATE     0x00000001
#define MIIM_ID        0x00000002
#define MIIM_TYPE      0x00000010
#define MIIM_DATA      0x00000020
#define MFS_GRAYED     0x00000003
#define MFS_CHECKED    0x00000008
#define MFS_UNCHECKED  0x00000000

typedef enum {
    IDC_ARROW = 0, IDC_IBEAM, IDC_WAIT, IDC_CROSS, IDC_HAND_POINT,
    IDC_HAND_SELECT, IDC_HELP, IDC_MOVE, IDC_NODROP, IDC_PENCIL,
    IDC_ROW, IDC_COLOMN, IDC_SIZENESW, IDC_SIZENS, IDC_SIZENWSE,
    IDC_SIZEWE, IDC_BUSY, IDC_NONE
} MGCURSOR;

/* ---- window classes / creation ---------------------------------------- */
typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);

typedef struct _WNDCLASS {
    const char *spClassName;
    DWORD dwStyle;
    DWORD dwExStyle;
    union {
        gal_pixel iBkColor;
        DWORD dwBkColor;
    };
    HCURSOR hCursor;
    WNDPROC WinProc;
    int iIcon;
} WNDCLASS, *PWNDCLASS;

typedef struct _MAINWINCREATE {
    DWORD dwStyle;
    DWORD dwExStyle;
    const char *spCaption;
    HMENU hMenu;
    HCURSOR hCursor;
    HICON hIcon;
    WNDPROC MainWindowProc;
    int lx, ty, rx, by;
    gal_pixel iBkColor;
    DWORD dwAddData;
    HWND hHosting;
    int iBkColorEx;
} MAINWINCREATE, *PMAINWINCREATE;

typedef struct _MENUITEMINFO {
    UINT mask;
    UINT type;
    UINT state;
    UINT id;
    DWORD typedata;
    DWORD cch;
    DWORD hSubMenu;
    DWORD dwItemData;
    DWORD dwTypeData;
    UINT fType;
    UINT fState;
    UINT wID;
} MENUITEMINFO, *PMENUITEMINFO;

/* ---- MYBITMAP (32bpp ARGB) -------------------------------------------- */
#define MYBMP_TYPE_RGB     0x00000001u
#define MYBMP_TYPE_BGR     0x00000002u
#define MYBMP_TYPE_RGBA    0x00000004u
#define MYBMP_TYPE_MASK    0x0000000fu
#define MYBMP_FLOW_UP      0x00000000u
#define MYBMP_FLOW_DOWN    0x00000010u

typedef struct _MYBITMAP {
    DWORD flags;
    int frames;
    int depth;
    int transparent;
    RGB *palette;
    int w;
    int h;
    int pitch;
    unsigned char *bits;
    size_t size;
} MYBITMAP, *PMYBITMAP;

/* ---- API: window / message loop --------------------------------------- */
BOOL RegisterWindowClass(PWNDCLASS pWndClass);
BOOL UnregisterWindowClass(const char *spClassName);

HWND CreateMainWindow(PMAINWINCREATE pCreateInfo);
HWND CreateWindowEx(const char *spClassName, const char *spCaption,
                    DWORD dwStyle, DWORD dwExStyle, LINT id,
                    int x, int y, int w, int h, HWND hParent, DWORD dwAddData);
HWND CreateWindow(const char *spClassName, const char *spCaption,
                  DWORD dwStyle, LINT id,
                  int x, int y, int w, int h, HWND hParent, DWORD dwAddData);
BOOL DestroyWindow(HWND hWnd);
BOOL DestroyMainWindow(HWND hWnd);

LRESULT DefaultMainWinProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT DefaultControlProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT DefaultWindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT SendMessage(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
BOOL PostMessage(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
BOOL GetMessage(PMSG pMsg, HWND hWnd);
BOOL PeekMessage(PMSG pMsg, HWND hWnd, BOOL bRemove);
BOOL TranslateMessage(const MSG *pMsg);
LRESULT DispatchMessage(const MSG *pMsg);
BOOL WaitMessage(void);
void PostQuitMessage(int quitCode);

BOOL ShowWindow(HWND hWnd, int iCmdShow);
BOOL UpdateWindow(HWND hWnd, BOOL bUpdate);
BOOL InvalidateRect(HWND hWnd, const RECT *rc, BOOL bEraseBkgnd);
BOOL GetUpdateRect(HWND hWnd, RECT *rc);
BOOL MoveWindow(HWND hWnd, int x, int y, int w, int h, BOOL bRepaint);
BOOL IsWindowVisible(HWND hWnd);
BOOL IsRectEmpty(const RECT *rc);

BOOL GetClientRect(HWND hWnd, RECT *rc);
BOOL GetWindowRect(HWND hWnd, RECT *rc);
RECT GetScreenRect(void);
void ClientToScreen(HWND hWnd, int *x, int *y);
void ScreenToClient(HWND hWnd, int *x, int *y);

DWORD SetWindowAdditionalData(HWND hWnd, DWORD data);
DWORD GetWindowAdditionalData(HWND hWnd);
DWORD SetWindowAdditionalData2(HWND hWnd, DWORD data);
DWORD GetWindowAdditionalData2(HWND hWnd);
DWORD GetWindowStyle(HWND hWnd);
DWORD GetWindowExStyle(HWND hWnd);
void IncludeWindowStyle(HWND hWnd, DWORD style);
void ExcludeWindowStyle(HWND hWnd, DWORD style);
void IncludeWindowExStyle(HWND hWnd, DWORD style);
void ExcludeWindowExStyle(HWND hWnd, DWORD style);

HWND GetActiveWindow(void);
HWND SetActiveWindow(HWND hWnd);
HWND GetFocus(void);
HWND SetFocus(HWND hWnd);
HWND GetFocusChild(HWND hParent);
HWND GetCapture(void);
HWND SetCapture(HWND hWnd);
void ReleaseCapture(void);

BOOL SetTimer(HWND hWnd, LINT id, unsigned int ms);
BOOL KillTimer(HWND hWnd, LINT id);
DWORD GetTickCount(void);
DWORD GetShiftKeyStatus(void);
BOOL IsKeyInDownState(int key);

/* ---- API: cursors ------------------------------------------------------ */
HCURSOR GetSystemCursor(int csrid);
HCURSOR LoadCursorFromPNGMem(void *png, size_t size, int hot_x, int hot_y);
HCURSOR SetCursor(HCURSOR hCursor);
BOOL DestroyCursor(HCURSOR hCursor);

/* ---- API: GDI ---------------------------------------------------------- */
HDC BeginPaint(HWND hWnd);
void EndPaint(HWND hWnd, HDC hdc);
HDC GetDC(HWND hWnd);
void ReleaseDC(HWND hWnd, HDC hdc);
HDC CreateMemDCFromMyBitmap(const MYBITMAP *bmp, const void *palette);
HDC CreateMemDC(int width, int height);
void DeleteMemDC(HDC hdc);
gal_pixel RGBA2Pixel(HDC hdc, UINT r, UINT g, UINT b, UINT a);
gal_pixel SetBrushColor(HDC hdc, gal_pixel color);
gal_pixel GetBrushColor(HDC hdc);
void FillBox(HDC hdc, int x, int y, int w, int h);
void BitBlt(HDC src_dc, int src_x, int src_y, int w, int h,
            HDC dst_dc, int dst_x, int dst_y, int rop);
void SetTextColor(HDC hdc, gal_pixel color);
void SetBkColor(HDC hdc, gal_pixel color);
void SetBkMode(HDC hdc, int mode);

/* ---- API: popup menus -------------------------------------------------- */
HMENU CreatePopupMenu(const MENUITEMINFO *mii);
BOOL InsertMenuItem(HMENU hMenu, int pos, BOOL add, const MENUITEMINFO *mii);
UINT TrackPopupMenu(HMENU hMenu, UINT flags, int x, int y, HWND hWnd);
BOOL DestroyMenu(HMENU hMenu);
BOOL DestroyPopupMenu(HMENU hMenu);

/* ---- API: MiniGUI.cfg parser ------------------------------------------ */
int GetValueFromEtcFile(const char *etcfile, const char *section,
                        const char *key, char *value, int len);
int GetMgEtcValue(const char *section, const char *key, char *value, int len);
int GetMgEtcIntValue(const char *section, const char *key, int *value);

#ifdef __cplusplus
}
#endif

#endif /* _MINIGUI_X11_COMMON_H */